// PlotResponseMatrix.C
// ------------------------------------------------------------
// Multi-fichiers via filelist.txt (sans TChain)
// + calcule et écrit un .dat unique contenant les efficacités 3-bins
//   pour les 9 PARIS (parisIndex 0..8).
//
// Important: l'axe énergie du .dat est celui de l'axe TRUE construit
// à partir de detName (ex: PARIS235). Les autres détecteurs sont évalués
// sur ces mêmes centres pour pouvoir regrouper dans un seul tableau.
//
// Usage:
// root -l
// .L PlotResponseMatrix.C+
// PlotResponseMatrix("filelist.txt", 5, 156, 0, 15000, 156, 0, 15000, 1e7,
//                    "plot_testcut_ResponsePARIS235", false, true, true, "PARIS235");

#include <TFile.h>
#include <TTree.h>
#include <TH2D.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TStyle.h>
#include <TPaveText.h>
#include <TMath.h>
#include <TVectorD.h>
#include <TNamed.h>

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <array>
#include <cmath>

// ------------------------------------------------------------
// Helpers: file list parsing (no TChain)
// ------------------------------------------------------------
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
// Lines in txt: path/to/file.root
// Comments starting with # or // are ignored.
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

struct ResParams { double A; double power; };

// Paramètres de résolution PARIS (A, power) (run du 05/08/2024)
static const std::map<std::string, ResParams> parisRes = {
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

void PlotResponseMatrix(const char* fname = "filelist.txt",
                        int  parisIndex   = 5,     // affichage matrice filtrée; -1 => tout
                        int  nbinsTrue    = 156,
                        double trueMin    = 0.0,
                        double trueMax    = 15000.0,
                        int  nbinsMeas    = 156,
                        double measMin    = 0.0,
                        double measMax    = 15000.0,
                        double Ngen       = 1e7,
                        const char* savePrefix = "plot_testcut_ResponsePARIS235",
                        bool useDraw      = false,  // multi-index implémenté pour boucle
                        bool logz         = true,
                        bool resolutionbin = true,
                        const char* detName = "PARIS235")
{
  if (!(Ngen > 0.0)) {
    std::cerr << "[ERROR] Ngen must be > 0 (given " << Ngen << ")\n";
    return;
  }
  if (useDraw) {
    std::cerr << "[WARN] Multi-index efficiencies are implemented for useDraw=false (loop). "
              << "Switching to useDraw=false.\n";
    useDraw = false;
  }

  // -------- files --------
  std::vector<std::string> files = ReadRootFilesFromInput(fname);
  if (files.empty()) {
    std::cerr << "[ERROR] No input ROOT files.\n";
    return;
  }
  std::cout << "[INFO] Input: " << (EndsWith(std::string(fname), ".txt") ? "file list" : "single file")
            << " ; nFiles=" << files.size() << "\n";

  // -------- binning (based on detName) --------
  std::vector<double> trueEdges, measEdges;

  if (resolutionbin) {
    std::string key = detName ? std::string(detName) : std::string();
    auto it = parisRes.find(key);
    if (it == parisRes.end()) {
      std::cerr << "[WARN] resolutionbin=true but detName='" << key
                << "' not found -> uniform binning.\n";
      resolutionbin = false;
    } else {
      double resA = it->second.A;
      double respower = it->second.power;

      if (!(resA != 0.0 && resA < 100.0 && respower != 0.0 && respower < 1.0)) {
        std::cerr << "[WARN] resA/respower out of range -> uniform binning.\n";
        resolutionbin = false;
      } else {
        auto buildEdges = [&](int nbins, double Emin) {
          std::vector<double> edges(nbins+1);
          edges[0] = Emin;
          edges[1] = Emin + 11.0;
          for (int i = 2; i < nbins+1; ++i) {
            double prev = edges[i-1];
            double step = resA * TMath::Power(prev, respower) * prev;
            edges[i] = prev + step;
          }
          return edges;
        };
        trueEdges = buildEdges(nbinsTrue, trueMin);
        measEdges = buildEdges(nbinsMeas, measMin);
        std::cout << "[INFO] Res-binning using " << key
                  << " ; last true edge=" << trueEdges.back()
                  << " ; last meas edge=" << measEdges.back() << "\n";
      }
    }
  }

  const bool useVarBins = (resolutionbin && !trueEdges.empty() && !measEdges.empty());

  // -------- matrices --------
  TH2D* h = nullptr;
  if (useVarBins) {
    h = new TH2D("hResp_Etrue_vs_Emeas",
                 "Response matrix;E_{mes} [keV];E_{true} [keV]",
                 nbinsMeas, measEdges.data(),
                 nbinsTrue, trueEdges.data());
  } else {
    h = new TH2D("hResp_Etrue_vs_Emeas",
                 "Response matrix;E_{mes} [keV];E_{true} [keV]",
                 nbinsMeas, measMin, measMax,
                 nbinsTrue, trueMin, trueMax);
  }
  h->SetDirectory(nullptr);

  const int NPARIS = 9; // indices 0..8
  std::array<TH2D*, NPARIS> hIdx{};
  std::array<TH2D*, NPARIS> hIdxRaw{};

  for (int p=0; p<NPARIS; ++p) {
    TString name  = Form("hResp_idx%d", p);
    TString title = Form("Response idx%d;E_{mes} [keV];E_{true} [keV]", p);
    if (useVarBins) {
      hIdx[p] = new TH2D(name, title,
                         nbinsMeas, measEdges.data(),
                         nbinsTrue, trueEdges.data());
    } else {
      hIdx[p] = new TH2D(name, title,
                         nbinsMeas, measMin, measMax,
                         nbinsTrue, trueMin, trueMax);
    }
    hIdx[p]->SetDirectory(nullptr);
  }

  // -------- fill loop --------
  Long64_t totalEntriesSeen = 0;
  Long64_t filledDisplay = 0;
  int nOpened = 0;

  for (size_t ifi=0; ifi<files.size(); ++ifi) {
    const std::string& fpath = files[ifi];

    TFile* fIn = TFile::Open(fpath.c_str(), "READ");
    if (!fIn || fIn->IsZombie()) {
      std::cerr << "[WARN] Cannot open: " << fpath << " (skip)\n";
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
    std::cout << "[INFO] (" << (ifi+1) << "/" << files.size() << ") " << fpath
              << " entries=" << t->GetEntries() << "\n";

    double Etrue=0, Emeas=0;
    int pIdx=0;

    t->SetBranchAddress("Etrue_keV", &Etrue);
    t->SetBranchAddress("Emeas_keV", &Emeas);
    t->SetBranchAddress("parisIndex", &pIdx);

    const Long64_t n = t->GetEntries();
    for (Long64_t i=0; i<n; ++i) {
      t->GetEntry(i);

      if (pIdx >= 0 && pIdx < NPARIS) {
        hIdx[pIdx]->Fill(Emeas, Etrue);
      }

      if (parisIndex < 0) {
        h->Fill(Emeas, Etrue);
        ++filledDisplay;
      } else {
        if (pIdx == parisIndex) {
          h->Fill(Emeas, Etrue);
          ++filledDisplay;
        }
      }
    }

    fIn->Close();
  }

  if (nOpened <= 0) {
    std::cerr << "[ERROR] No readable ROOT files contained a 'resp' tree.\n";
    delete h;
    for (auto* hh : hIdx) delete hh;
    return;
  }

  std::cout << "[INFO] Total entries seen=" << totalEntriesSeen << "\n";
  std::cout << "[INFO] Filled(display h)=" << filledDisplay << "\n";
  std::cout << "[INFO] Integral(h) raw=" << h->Integral() << "\n";

  // -------- clone raw for Poisson errs --------
  for (int p=0; p<NPARIS; ++p) {
    hIdxRaw[p] = (TH2D*)hIdx[p]->Clone(Form("hResp_idx%d_raw", p));
    hIdxRaw[p]->SetDirectory(nullptr);
  }
  TH2D* hRaw = (TH2D*)h->Clone("ResponseMatrix_raw");
  hRaw->SetDirectory(nullptr);

  // -------- normalize by Ngen --------
  auto NormalizeByNgen = [&](TH2D* hh){
    for (int iy=1; iy<=hh->GetNbinsY(); ++iy)
      for (int ix=1; ix<=hh->GetNbinsX(); ++ix)
        hh->SetBinContent(ix, iy, hh->GetBinContent(ix,iy)/Ngen);
  };
  NormalizeByNgen(h);
  for (int p=0;p<NPARIS;++p) NormalizeByNgen(hIdx[p]);

  h->SetName("ResponseMatrix");
  h->SetTitle("Response matrix (normalized by N_{gen});E_{mes} [keV];E_{true} [keV]");

  // -------- efficiencies 3 bins for each idx --------
  std::array<TH1D*, NPARIS> hEffIdx{};
  for (int p=0;p<NPARIS;++p) {
    TString hn = Form("PhotopeakEff3Bins_idx%d", p);
    TString ht = Form("Photopeak eff proxy (3 bins) idx%d;E_{true} [keV];Efficiency", p);
    if (useVarBins) hEffIdx[p] = new TH1D(hn, ht, nbinsTrue, trueEdges.data());
    else           hEffIdx[p] = new TH1D(hn, ht, nbinsTrue, trueMin, trueMax);
    hEffIdx[p]->SetDirectory(nullptr);
  }

  const int nY = h->GetNbinsY();
  const int nX = h->GetNbinsX();
  const int nMin = std::min(nX, nY);

  for (int iy=1; iy<=nY && iy<=nMin; ++iy) {
    for (int p=0;p<NPARIS;++p) {
      double eff = 0.0;
      double Nsum = 0.0;

      eff += hIdx[p]->GetBinContent(iy, iy);
      if (iy-1 >= 1) eff += hIdx[p]->GetBinContent(iy-1, iy);
      if (iy+1 <= nX) eff += hIdx[p]->GetBinContent(iy+1, iy);

      Nsum += hIdxRaw[p]->GetBinContent(iy, iy);
      if (iy-1 >= 1) Nsum += hIdxRaw[p]->GetBinContent(iy-1, iy);
      if (iy+1 <= nX) Nsum += hIdxRaw[p]->GetBinContent(iy+1, iy);

      double err = (Nsum > 0.0) ? (std::sqrt(Nsum)/Ngen) : 0.0;
      hEffIdx[p]->SetBinContent(iy, eff);
      hEffIdx[p]->SetBinError(iy, err);
    }
  }

  // -------- write ONE combined dat --------
  std::string base = savePrefix;
  std::string outDat = base + "_eff3bins_ALLPARIS.dat";

  std::ofstream fd(outDat);
  fd << "# E_true_center_keV";
  for (int p=0;p<NPARIS;++p) fd << "\tEff_idx" << p << "\tErr_idx" << p;
  fd << "\n";

  for (int i=1; i<=nbinsTrue; ++i) {
    double E = hEffIdx[0]->GetBinCenter(i);
    fd << E;
    for (int p=0;p<NPARIS;++p) {
      fd << "\t" << (100.0*hEffIdx[p]->GetBinContent(i))
         << "\t" << (100.0*hEffIdx[p]->GetBinError(i));
    }
    fd << "\n";
  }
  fd.close();
  std::cout << "[INFO] Wrote combined efficiency .dat: " << outDat << "\n";

  // -------- draw matrix (display h) --------
  gStyle->SetOptStat(0);
  gStyle->SetPalette(kBird);

  TCanvas* c = new TCanvas("cResp", "Response Matrix", 1000, 800);
  if (logz) c->SetLogz();
  h->Draw("COLZ");

  TPaveText* pt = new TPaveText(0.13,0.78,0.55,0.93, "NDC");
  pt->SetFillColor(0);
  pt->SetTextAlign(12);
  pt->AddText(Form("Input: %s", fname));
  pt->AddText(Form("Files opened: %d / %d", nOpened, (int)files.size()));
  pt->AddText(Form("Displayed parisIndex = %d", parisIndex));
  pt->AddText(Form("Binning ref detName = %s", detName));
  pt->AddText(Form("Entries seen: %lld", (long long)totalEntriesSeen));
  pt->AddText(Form("Filled(display): %lld", (long long)filledDisplay));
  pt->AddText(Form("Norm: / Ngen = %.3g", Ngen));
  pt->Draw();

  // -------- save ROOT output --------
  {
    std::string rootOut = base + ".root";
    TFile fout(rootOut.c_str(), "RECREATE");

    hRaw->Write();
    h->Write();

    for (int p=0;p<NPARIS;++p) {
      hIdxRaw[p]->Write();
      hIdx[p]->Write();
      hEffIdx[p]->Write();
    }

    if (useVarBins) {
      TVectorD vTrue(trueEdges.size());
      TVectorD vMeas(measEdges.size());
      for (size_t i=0;i<trueEdges.size(); ++i) vTrue[i]=trueEdges[i];
      for (size_t i=0;i<measEdges.size();  ++i) vMeas[i]=measEdges[i];
      vTrue.Write("TrueBinEdges");
      vMeas.Write("MeasBinEdges");
    }

    std::ostringstream ss;
    ss << "Input files (" << files.size() << "):\n";
    for (auto& p : files) ss << p << "\n";
    TNamed n("InputFileList", ss.str().c_str());
    n.Write();

    fout.Close();
    std::cout << "[INFO] ROOT output saved to: " << rootOut << "\n";
  }

  c->SaveAs((base + ".C").c_str());

  std::cout << "[INFO] Done.\n";
}