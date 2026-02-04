// MakeResponseForUnfolding.C
//
// Lecture multi-fichiers via filelist.txt (sans TChain) pour remplir UNE SEULE matrice hResp.
// Convention : X = Emeas, Y = Etrue
//
// MODIFS (corrigées pour ton cas) :
//  1) Normalisation finale : hResp <- hResp / NgenTotal
//     où NgenTotal = somme sur tous les fichiers du nombre d'events simulés,
//     lu via TTree "Events" (branche "EventID", 1 entrée = 1 event unique).
//     => la matrice stockée est R_ij = N_ij / NgenTotal (efficacité incluse : ε_j = Σ_i R_ij)
//
//  2) Plus besoin d’entrer nbinsTrue/nbinsMeas à la main :
//     - PASS 1 : scan des fichiers pour trouver EtrueMaxSeen et EmeasMaxSeen (après filtre parisIndex)
//     - Construction automatique des edges (résolution) jusqu’à ce que le CENTRE du dernier bin couvre Emax.
//     - nbins = edges.size()-1
//
//  3) Binning “résolution” : seed 11 keV, edges[0]=Emin, edges[1]=Emin+11,
//     step = A * prev^power * prev. Pas de clamp.
//
// Remarque : variable binning => on impose center_last >= EmaxSeen.
//
// Format filelist.txt :
//   /path/to/file1.root
//   /path/to/file2.root
// lignes vides et commentaires (# ou //) ignorés.

#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TVectorD.h>
#include <TMath.h>
#include <TNamed.h>
#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <cmath>      // std::isfinite

struct ResParams { double A; double power; };

static const std::map<std::string, ResParams> parisRes_MR = {
  {"PARIS50",  {1.12145,  -0.441244}},
  {"PARIS70",  {1.80973,  -0.550685}},
  {"PARIS90",  {1.94868,  -0.564616}},
  {"PARIS110", {2.11922,  -0.582147}},
  {"PARIS130", {0.794233, -0.377311}},
  {"PARIS235", {1.30727,  -0.477402}},
  {"PARIS262", {1.76345,  -0.542769}},
  {"PARIS278", {1.98579,  -0.559095}},
  {"PARIS305", {1.9886,   -0.574021}}
};

// -------------------- small helpers --------------------
static std::string TrimCopy(const std::string& s) {
  size_t b = s.find_first_not_of(" \t\r\n");
  if (b == std::string::npos) return "";
  size_t e = s.find_last_not_of(" \t\r\n");
  return s.substr(b, e - b + 1);
}

static bool EndsWith(const std::string& s, const std::string& suf) {
  if (s.size() < suf.size()) return false;
  return std::equal(suf.rbegin(), suf.rend(), s.rbegin());
}

// Read either a single ROOT file, or a .txt list of ROOT files.
static std::vector<std::string> ReadRootFilesFromInput(const char* fnameOrList) {
  std::vector<std::string> files;
  if (!fnameOrList || !fnameOrList[0]) return files;

  std::string in(fnameOrList);

  if (!EndsWith(in, ".txt")) {
    files.push_back(in);
    return files;
  }

  std::ifstream fin(in);
  if (!fin.is_open()) {
    std::cerr << "[ERROR] Cannot open file list: " << in << "\n";
    return files;
  }

  std::string line;
  while (std::getline(fin, line)) {
    std::string t = TrimCopy(line);
    if (t.empty()) continue;
    if (t[0] == '#') continue;
    if (t.size() >= 2 && t[0] == '/' && t[1] == '/') continue;

    std::istringstream iss(t);
    std::string path;
    if (!(iss >> path)) continue;
    files.push_back(path);
  }

  if (files.empty()) {
    std::cerr << "[WARN] filelist is empty: " << in << "\n";
  }
  return files;
}

// Build variable edges until the CENTER of the last bin reaches (or exceeds) EmaxCenter.
static std::vector<double> BuildResEdgesUpToMaxCenter(double resA, double respower,
                                                      double Emin,
                                                      double EmaxCenter,
                                                      int nbinsMaxSafety = 5000)
{
  std::vector<double> edges;
  edges.reserve(512);

  if (!(EmaxCenter > Emin)) {
    edges = {Emin, Emin + 11.0};
    return edges;
  }

  edges.push_back(Emin);
  edges.push_back(Emin + 11.0);

  for (int k = 2; k <= nbinsMaxSafety; ++k) {
    double prev = edges.back();
    double step = resA * TMath::Power(prev, respower) * prev;
    double next = prev + step;

    if (!(next > prev) || !std::isfinite(next)) {
      next = prev + 11.0; // fallback anti-boucle
    }

    edges.push_back(next);

    double centerLast = 0.5 * (edges[k-1] + edges[k]);
    if (centerLast >= EmaxCenter) break;
  }

  return edges; // size = nbins+1
}

// ============================================================
// MAIN
// ============================================================
void MakeResponseForUnfolding(const char* inFileOrList = "filelist.txt",
                              const char* outFile     = "318plus_new_Response_PARIS235.root",
                              bool  resolutionbin     = true,
                              const char* detName     = "PARIS235",
                              int   parisIndex        = 5,
                              double trueMin          = 0.0,
                              double measMin          = 0.0,
                              double bwUniform_keV    = 11.0,
                              // Si >0 : on force la valeur utilisée pour la normalisation finale.
                              // Si <=0 : on calcule NgenTotal = somme(GetEntries("Events")) sur tous les fichiers.
                              double NgenOverride     = -1.0,
                              bool doSmooth           = false,
                              int  nSmooth            = 1)
{
  // -------- Build file list --------
  std::vector<std::string> files = ReadRootFilesFromInput(inFileOrList);
  if (files.empty()) {
    std::cerr << "[ERROR] No input ROOT files.\n";
    return;
  }
  std::cout << "[INFO] Input interpreted as "
            << (EndsWith(std::string(inFileOrList), ".txt") ? "file list" : "single file")
            << " ; nFiles=" << files.size() << "\n";

  // =========================================================
  // PASS 0: compute NgenTotal from ALL files using TTree "Events"
  // =========================================================
  double NgenTotal = 0.0;
  int nEventsTreesOK = 0;

  if (NgenOverride > 0.0) {
    NgenTotal = NgenOverride;
    std::cout << "[INFO] Using NgenOverride=" << NgenTotal << "\n";
  } else {
    for (size_t ifi = 0; ifi < files.size(); ++ifi) {
      const std::string& fpath = files[ifi];
      TFile* fIn = TFile::Open(fpath.c_str(), "READ");
      if (!fIn || fIn->IsZombie()) { if (fIn) fIn->Close(); continue; }

      TTree* tEv = dynamic_cast<TTree*>(fIn->Get("Events"));
      if (!tEv) {
        std::cerr << "[WARN] TTree 'Events' not found in " << fpath << " (skip for Ngen)\n";
        fIn->Close();
        continue;
      }

      Long64_t nEv = tEv->GetEntries(); // 1 entry in EventID == 1 unique event (your convention)

      // Optional sanity check: EventID exists (not mandatory for counting, but helps catch mistakes)
      if (!tEv->GetBranch("EventID")) {
        std::cerr << "[WARN] Branch 'EventID' not found in 'Events' for " << fpath
                  << " -> still using Events.GetEntries()=" << nEv << "\n";
      }

      NgenTotal += (double)nEv;
      ++nEventsTreesOK;

      fIn->Close();
    }

    if (nEventsTreesOK <= 0 || !(NgenTotal > 0.0)) {
      std::cerr << "[ERROR] Could not compute NgenTotal from 'Events'. "
                << "Provide NgenOverride > 0.\n";
      return;
    }

    std::cout << "[INFO] Computed NgenTotal from 'Events' over " << nEventsTreesOK
              << " file(s): NgenTotal=" << NgenTotal << "\n";
  }

  // =========================================================
  // PASS 1: scan Etrue/Emeas maxima (after parisIndex filter)
  // =========================================================
  double EtrueMaxSeen = -1.0;
  double EmeasMaxSeen = -1.0;
  int nOpenedScan = 0;

  for (size_t ifi = 0; ifi < files.size(); ++ifi) {
    const std::string& fpath = files[ifi];
    TFile* fIn = TFile::Open(fpath.c_str(), "READ");
    if (!fIn || fIn->IsZombie()) { if (fIn) fIn->Close(); continue; }

    TTree* t = dynamic_cast<TTree*>(fIn->Get("resp"));
    if (!t) { fIn->Close(); continue; }

    ++nOpenedScan;

    double Etrue=0.0, Emeas=0.0;
    int pIdx = 0;

    t->SetBranchAddress("Etrue_keV", &Etrue);
    t->SetBranchAddress("Emeas_keV", &Emeas);

    bool hasParisIndex = (t->GetBranch("parisIndex") != nullptr);
    if (hasParisIndex) t->SetBranchAddress("parisIndex", &pIdx);

    Long64_t n = t->GetEntries();
    for (Long64_t i=0;i<n;++i) {
      t->GetEntry(i);
      if (hasParisIndex && parisIndex >= 0 && pIdx != parisIndex) continue;
      if (Etrue > EtrueMaxSeen) EtrueMaxSeen = Etrue;
      if (Emeas > EmeasMaxSeen) EmeasMaxSeen = Emeas;
    }

    fIn->Close();
  }

  if (nOpenedScan <= 0) {
    std::cerr << "[ERROR] No readable ROOT files contained a 'resp' tree.\n";
    return;
  }
  if (EtrueMaxSeen <= 0.0) {
    std::cerr << "[ERROR] Could not determine EtrueMaxSeen (check branches/inputs).\n";
    return;
  }
  if (EmeasMaxSeen <= 0.0) {
    std::cerr << "[WARN] Could not determine EmeasMaxSeen properly; using EmeasMaxSeen=EtrueMaxSeen.\n";
    EmeasMaxSeen = EtrueMaxSeen;
  }

  std::cout << "[INFO] Scan PASS1 done: EtrueMaxSeen=" << EtrueMaxSeen
            << " keV ; EmeasMaxSeen=" << EmeasMaxSeen << " keV\n";

  // =========================================================
  // Build binning (resolution or uniform), auto nbins
  // =========================================================
  std::vector<double> trueEdges;
  std::vector<double> measEdges;
  int nbinsTrue = 0;
  int nbinsMeas = 0;

  if (resolutionbin) {
    std::string key = detName ? std::string(detName) : std::string();
    auto it = parisRes_MR.find(key);
    if (it == parisRes_MR.end()) {
      std::cerr << "[WARN] resolutionbin=true but detName='" << key
                << "' not found in map. Falling back to uniform binning.\n";
      resolutionbin = false;
    } else {
      double resA     = it->second.A;
      double respower = it->second.power;

      if (!(resA != 0.0 && std::fabs(resA) < 100.0 && respower != 0.0 && std::fabs(respower) < 1.0)) {
        std::cerr << "[WARN] resA/respower out of range, fallback to uniform.\n";
        resolutionbin = false;
      } else {
        trueEdges = BuildResEdgesUpToMaxCenter(resA, respower, trueMin, EtrueMaxSeen);
        measEdges = BuildResEdgesUpToMaxCenter(resA, respower, measMin, EmeasMaxSeen);

        nbinsTrue = (int)trueEdges.size() - 1;
        nbinsMeas = (int)measEdges.size() - 1;

        double trueCenterLast = 0.5*(trueEdges[nbinsTrue-1] + trueEdges[nbinsTrue]);
        double measCenterLast = 0.5*(measEdges[nbinsMeas-1] + measEdges[nbinsMeas]);

        std::cout << "[INFO] Using resolution binning for " << key
                  << " : resA=" << resA << " power=" << respower << "\n";
        std::cout << "[INFO] Auto nbinsTrue=" << nbinsTrue
                  << " ; last TRUE bin center ~ " << trueCenterLast << " keV\n";
        std::cout << "[INFO] Auto nbinsMeas=" << nbinsMeas
                  << " ; last MEAS bin center ~ " << measCenterLast << " keV\n";
      }
    }
  }

  if (!resolutionbin) {
    if (!(bwUniform_keV > 0.0)) bwUniform_keV = 11.0;
    nbinsTrue = (int)std::ceil((EtrueMaxSeen - trueMin) / bwUniform_keV);
    nbinsMeas = (int)std::ceil((EmeasMaxSeen - measMin) / bwUniform_keV);

    if (nbinsTrue < 1) nbinsTrue = 1;
    if (nbinsMeas < 1) nbinsMeas = 1;

    double trueMax = trueMin + nbinsTrue * bwUniform_keV;
    double measMax = measMin + nbinsMeas * bwUniform_keV;

    std::cout << "[INFO] Uniform fallback binning:\n";
    std::cout << "       bw=" << bwUniform_keV << " keV\n";
    std::cout << "       nbinsTrue=" << nbinsTrue << " ; trueMax=" << trueMax << "\n";
    std::cout << "       nbinsMeas=" << nbinsMeas << " ; measMax=" << measMax << "\n";
  }

  // =========================================================
  // Create response TH2D (counts first)
  // =========================================================
  TH2D* hResp = nullptr;
  if (resolutionbin && !trueEdges.empty() && !measEdges.empty()) {
    hResp = new TH2D("hResp", "Response counts N_{ij};E_{meas} [keV];E_{true} [keV]",
                     nbinsMeas, measEdges.data(),
                     nbinsTrue, trueEdges.data());
  } else {
    double trueMax = trueMin + nbinsTrue * bwUniform_keV;
    double measMax = measMin + nbinsMeas * bwUniform_keV;
    hResp = new TH2D("hResp", "Response counts N_{ij};E_{meas} [keV];E_{true} [keV]",
                     nbinsMeas, measMin, measMax,
                     nbinsTrue, trueMin, trueMax);
  }
  hResp->SetDirectory(nullptr);

  // =========================================================
  // PASS 2: fill response with ALL files into THE SAME matrix
  // =========================================================
  Long64_t totalEntriesSeen = 0;
  Long64_t totalFilled = 0;
  int nOpened = 0;

  bool decidedHasParisIndex = false;
  bool hasParisIndexRef = false;

  for (size_t ifi = 0; ifi < files.size(); ++ifi) {
    const std::string& fpath = files[ifi];

    TFile* fIn = TFile::Open(fpath.c_str(), "READ");
    if (!fIn || fIn->IsZombie()) {
      std::cerr << "[WARN] Cannot open input file: " << fpath << " (skip)\n";
      if (fIn) fIn->Close();
      continue;
    }

    TTree* t = dynamic_cast<TTree*>(fIn->Get("resp"));
    if (!t) {
      std::cerr << "[WARN] TTree 'resp' not found in " << fpath << " (skip)\n";
      fIn->Close();
      continue;
    }

    ++nOpened;
    totalEntriesSeen += t->GetEntries();
    std::cout << "[INFO] (" << (ifi+1) << "/" << files.size() << ") Opened " << fpath
              << ", resp entries = " << t->GetEntries() << "\n";

    double Etrue=0.0, Emeas=0.0;
    int pIdx = 0;

    t->SetBranchAddress("Etrue_keV", &Etrue);
    t->SetBranchAddress("Emeas_keV", &Emeas);

    bool hasParisIndex = (t->GetBranch("parisIndex") != nullptr);
    if (!decidedHasParisIndex) {
      hasParisIndexRef = hasParisIndex;
      decidedHasParisIndex = true;
      std::cout << "[INFO] Branch 'parisIndex' " << (hasParisIndexRef ? "FOUND":"NOT found")
                << " (from first valid file)\n";
    } else {
      if (hasParisIndex != hasParisIndexRef) {
        std::cerr << "[WARN] File " << fpath
                  << " hasParisIndex=" << hasParisIndex
                  << " differs from first file (" << hasParisIndexRef
                  << "). Will follow first-file behavior.\n";
      }
    }

    if (hasParisIndexRef) {
      t->SetBranchAddress("parisIndex", &pIdx);
    }

    const Long64_t n = t->GetEntries();
    Long64_t nfillThis = 0;
    for (Long64_t i=0; i<n; ++i) {
      t->GetEntry(i);
      if (hasParisIndexRef && parisIndex >= 0 && pIdx != parisIndex) continue;
      hResp->Fill(Emeas, Etrue);
      ++nfillThis;
    }
    totalFilled += nfillThis;

    fIn->Close();
  }

  if (nOpened <= 0) {
    std::cerr << "[ERROR] No readable ROOT files contained a 'resp' tree.\n";
    delete hResp;
    return;
  }

  std::cout << "[INFO] Filled hResp from " << nOpened << " file(s).\n";
  std::cout << "[INFO] Total entries seen (sum over files) = " << totalEntriesSeen << "\n";
  std::cout << "[INFO] Total filled (after parisIndex filter) = " << totalFilled << "\n";
  std::cout << "[INFO] hResp integral (counts) = " << hResp->Integral() << "\n";

  // --- smoothing (optional) ---
  if (doSmooth) {
    if (nSmooth < 1) nSmooth = 1;
    std::cout << "[INFO] Applying TH2::Smooth(" << nSmooth << ") on response matrix (counts).\n";
    hResp->Smooth(nSmooth);
    std::cout << "[INFO] After Smooth, integral (counts-ish) = " << hResp->Integral() << "\n";
  }

  // =========================================================
  // NORMALISATION: R_ij = N_ij / NgenTotal
  // =========================================================
  if (!(NgenTotal > 0.0)) {
    std::cerr << "[ERROR] NgenTotal <= 0, cannot normalize.\n";
    delete hResp;
    return;
  }
  hResp->Scale(1.0 / NgenTotal);
  std::cout << "[INFO] Normalized: hResp <- hResp / NgenTotal with NgenTotal=" << NgenTotal << "\n";
  std::cout << "[INFO] hResp integral (after /NgenTotal) = " << hResp->Integral() << "\n";

  // =========================================================
  // Save outputs
  // =========================================================
  TFile fOut(outFile, "RECREATE");
  hResp->Write("hResp");

  if (resolutionbin && !trueEdges.empty() && !measEdges.empty()) {
    TVectorD vTrue(trueEdges.size());
    TVectorD vMeas(measEdges.size());
    for (size_t i=0;i<trueEdges.size();++i) vTrue[i]=trueEdges[i];
    for (size_t i=0;i<measEdges.size();++i) vMeas[i]=measEdges[i];
    vTrue.Write("TrueBinEdges");
    vMeas.Write("MeasBinEdges");
  }

  // bookkeeping
  {
    std::ostringstream ss;
    ss << "Input files (" << files.size() << "):\n";
    for (auto& p : files) ss << p << "\n";
    ss << "detName=" << (detName?detName:"") << "\n";
    ss << "parisIndex=" << parisIndex << "\n";
    ss << "resolutionbin=" << (resolutionbin ? "true":"false") << "\n";
    ss << "NgenOverride=" << NgenOverride << "\n";
    ss << "NgenTotal=" << NgenTotal << "  (computed from TTree 'Events')\n";
    ss << "EtrueMaxSeen=" << EtrueMaxSeen << "\n";
    ss << "EmeasMaxSeen=" << EmeasMaxSeen << "\n";
    TNamed n("ResponseMeta", ss.str().c_str());
    n.Write();
  }

  fOut.Close();
  std::cout << "[INFO] Response histogram saved to " << outFile << "\n";
}