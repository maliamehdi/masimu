// MakeResponseMatrixForUnfolding.C
// Response matrix for unfolding from many ROOT files, where EACH file corresponds to ONE E_true.
// E_true is taken from filename (pattern ...E{energy}keV...) or from source.energy_keV.
// E_meas is taken from paris.EdepCeBr_smeared_keV (CeBr only, no NaI).
// Filter by parisIndex (e.g. 5 for PARIS235).

#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TNamed.h>
#include <TMath.h>
#include <TSystem.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>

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

// Helper: extract energy from filename (same spirit as your script)
static double ExtractEnergyFromFilename(const std::string& fullpath) {
  // Accept patterns like:
  //   eff_E1408keV.root
  //   output_eff_E1408keV.root
  //   output_PARIS235_E1408keV.root
  // We'll search "E" then digits then "keV"
  std::string fname = fullpath;
  size_t slash = fname.find_last_of("/\\");
  if (slash != std::string::npos) fname = fname.substr(slash + 1);

  size_t posE = fname.find("E");
  if (posE == std::string::npos) return 0.0;

  size_t posK = fname.find("keV", posE);
  if (posK == std::string::npos) return 0.0;

  std::string sE = fname.substr(posE + 1, posK - (posE + 1));
  // keep only digits and dot just in case
  std::string filtered;
  for (char c : sE) {
    if ((c >= '0' && c <= '9') || c == '.') filtered.push_back(c);
  }
  if (filtered.empty()) return 0.0;
  return atof(filtered.c_str());
}

// Try to read Etrue from source tree
static double ReadEnergyFromSourceTree(TTree* sourceTree) {
  if (!sourceTree) return 0.0;
  if (!sourceTree->GetBranch("energy_keV")) return 0.0;

  double E = 0.0;
  sourceTree->SetBranchAddress("energy_keV", &E);
  // take first entry (energy is constant per file in your setup)
  if (sourceTree->GetEntries() <= 0) return 0.0;
  sourceTree->GetEntry(0);
  return E;
}

// ============================================================
// MAIN
// ============================================================
void MatthieuResponseMatrix(const char* inFileOrList = "filelist.txt",
                                   const char* outFile      = "Response_PARIS235.root",
                                   int nbinsTrue            = 156,
                                   double trueMin           = 0.0,
                                   double trueMax           = 15000.0,
                                   int nbinsMeas            = 156,
                                   double measMin           = 0.0,
                                   double measMax           = 15000.0,
                                   int parisIndexWanted     = 5,
                                   double threshold_keV     = 1.0,
                                   bool useSmeared          = true)
{
  std::vector<std::string> files = ReadRootFilesFromInput(inFileOrList);
  if (files.empty()) {
    std::cerr << "[ERROR] No input ROOT files.\n";
    return;
  }

  std::cout << "[INFO] nFiles=" << files.size()
            << " (input is " << (EndsWith(std::string(inFileOrList), ".txt") ? "file list" : "single file") << ")\n";

  // Response matrix: X = Emeas, Y = Etrue
  TH2D* hResp = new TH2D("hResp",
                         Form("Response matrix;E_{meas} [keV];E_{true} [keV] (PARIS index %d)", parisIndexWanted),
                         nbinsMeas, measMin, measMax,
                         nbinsTrue, trueMin, trueMax);
  hResp->SetDirectory(nullptr);

  Long64_t totalParisEntries = 0;
  Long64_t totalSelectedHits = 0;
  Long64_t totalFilesUsed    = 0;

  for (size_t ifi = 0; ifi < files.size(); ++ifi) {
    const std::string& fpath = files[ifi];
    TFile* f = TFile::Open(fpath.c_str(), "READ");
    if (!f || f->IsZombie()) {
      std::cerr << "[WARN] Cannot open " << fpath << " (skip)\n";
      if (f) f->Close();
      continue;
    }

    TTree* tParis  = (TTree*)f->Get("paris");
    TTree* tSource = (TTree*)f->Get("source");
    if (!tParis || !tSource) {
      std::cerr << "[WARN] Missing tree paris/source in " << fpath << " (skip)\n";
      f->Close();
      continue;
    }

    // Determine Etrue for this file
    double Etrue_file = ExtractEnergyFromFilename(fpath);
    if (Etrue_file <= 0.0) {
      Etrue_file = ReadEnergyFromSourceTree(tSource);
    }
    if (Etrue_file <= 0.0) {
      std::cerr << "[WARN] Could not determine Etrue for " << fpath << " (skip)\n";
      f->Close();
      continue;
    }

    // Branches we need from paris
    if (!tParis->GetBranch("parisIndex")) {
      std::cerr << "[WARN] No branch parisIndex in " << fpath << " (skip)\n";
      f->Close();
      continue;
    }

    bool hasSmeared = (tParis->GetBranch("EdepCeBr_smeared_keV") != nullptr);
    bool hasRaw     = (tParis->GetBranch("EdepCeBr_keV") != nullptr);
    if (useSmeared && !hasSmeared) {
      std::cerr << "[WARN] Requested smeared but branch EdepCeBr_smeared_keV missing in " << fpath << " (skip)\n";
      f->Close();
      continue;
    }
    if (!useSmeared && !hasRaw) {
      std::cerr << "[WARN] Requested raw but branch EdepCeBr_keV missing in " << fpath << " (skip)\n";
      f->Close();
      continue;
    }

    int parisIndex = -1;
    double Emeas = 0.0;

    tParis->SetBranchAddress("parisIndex", &parisIndex);
    if (useSmeared) tParis->SetBranchAddress("EdepCeBr_smeared_keV", &Emeas);
    else            tParis->SetBranchAddress("EdepCeBr_keV", &Emeas);

    Long64_t n = tParis->GetEntries();
    totalParisEntries += n;

    Long64_t nFillThis = 0;
    for (Long64_t i = 0; i < n; ++i) {
      tParis->GetEntry(i);

      if (parisIndex != parisIndexWanted) continue;
      if (Emeas <= threshold_keV) continue;

      hResp->Fill(Emeas, Etrue_file);
      ++nFillThis;
    }

    ++totalFilesUsed;
    totalSelectedHits += nFillThis;

    std::cout << "[INFO] (" << (ifi+1) << "/" << files.size() << ") "
              << fpath << " | Etrue=" << Etrue_file
              << " keV | paris entries=" << n
              << " | filled hits=" << nFillThis << "\n";

    f->Close();
  }

  if (totalFilesUsed == 0) {
    std::cerr << "[ERROR] No usable files.\n";
    delete hResp;
    return;
  }

  std::cout << "[INFO] Total files used=" << totalFilesUsed << "\n";
  std::cout << "[INFO] Total paris entries (sum)=" << totalParisEntries << "\n";
  std::cout << "[INFO] Total selected hits filled=" << totalSelectedHits << "\n";
  std::cout << "[INFO] hResp integral=" << hResp->Integral() << "\n";

  // Save output
  TFile fOut(outFile, "RECREATE");
  hResp->Write("hResp");

  // Store a text block of what we did
  std::ostringstream ss;
  ss << "Input=" << inFileOrList << "\n"
     << "nFilesUsed=" << totalFilesUsed << "\n"
     << "parisIndexWanted=" << parisIndexWanted << "\n"
     << "Emeas=" << (useSmeared ? "EdepCeBr_smeared_keV" : "EdepCeBr_keV") << "\n"
     << "threshold_keV=" << threshold_keV << "\n"
     << "binning: nbinsMeas=" << nbinsMeas << " [" << measMin << "," << measMax << "]\n"
     << "binning: nbinsTrue=" << nbinsTrue << " [" << trueMin << "," << trueMax << "]\n"
     << "Files:\n";
  for (auto& p : files) ss << p << "\n";

  TNamed meta("BuildInfo", ss.str().c_str());
  meta.Write();

  fOut.Close();

  std::cout << "[INFO] Saved response matrix to " << outFile << "\n";
}