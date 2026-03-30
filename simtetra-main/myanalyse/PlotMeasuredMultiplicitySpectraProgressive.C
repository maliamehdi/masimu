// PlotMeasuredMultiplicitySpectraProgressive.C
//
// Goal:
//  - From a measured/normalized ROOT file containing histograms like:
//      norm_sum{N}NeutronMultiplicityGammaspectrum<Variant>PARIS{ang}_perFission
//    (or _perMult), produce progressive overlay canvases in log-y.
//  - Use the same multiplicity color palette as PlotUnfoldedMultiplicitySpectra.C
//  - Use open-circle markers ('o') for the measured spectra.
//  - Save only .png and .C (no .pdf).
//
// Typical usage in ROOT:
//   .L PlotMeasuredMultiplicitySpectraProgressive.C+
//   PlotMeasuredMultiplicitySpectraProgressive_Scan(
//     "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
//     "meas_mult_plots",
//     "SameRes50",
//     "perFission",
//     true,
//     12
//   );

#include <TFile.h>
#include <TH1.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TKey.h>
#include <TList.h>
#include <TString.h>
#include <TStyle.h>
#include <TSystem.h>

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

static int PickColorMult_Meas(int n)
{
  static const int colors[] = {
    kBlue + 1,
    kRed + 1,
    kGreen + 2,
    kMagenta + 1,
    kOrange + 7,
    kCyan + 2,
    kViolet + 1,
    kAzure + 7,
    kPink + 7,
    kTeal + 3,
    kSpring + 5,
    kGray + 2
  };
  const int ncol = (int)(sizeof(colors) / sizeof(colors[0]));
  if (n < 0) n = 0;
  return colors[n % ncol];
}

static bool ExtractIntAfterToken(const TString& s, const char* token, int& out)
{
  out = -1;
  if (!token || token[0] == '\0') return false;
  const Ssiz_t pos = s.Index(token);
  if (pos == kNPOS) return false;
  const Ssiz_t start = pos + (Ssiz_t)std::strlen(token);
  if (start < 0 || start >= s.Length()) return false;

  TString digits;
  for (int i = (int)start; i < s.Length(); ++i) {
    const unsigned char c = (unsigned char)s[i];
    if (std::isdigit(c)) digits += (char)c;
    else break;
  }
  if (digits.Length() <= 0) return false;
  out = digits.Atoi();
  return (out >= 0);
}

static bool ParseMeasuredMultHistName(const TString& keyName,
                                     const char* variant,
                                     const char* normKind,
                                     int& outN,
                                     int& outParis)
{
  // Examples:
  //   norm_sum3NeutronMultiplicityGammaspectrumSameRes50PARIS70_perFission
  //   norm_sum0NeutronMultiplicityGammaspectrumPARIS50_perMult

  outN = -1;
  outParis = -1;

  if (!keyName.BeginsWith("norm_sum")) return false;
  if (!keyName.Contains("NeutronMultiplicityGammaspectrum")) return false;
  if (!keyName.Contains("PARIS")) return false;

  const TString v = (variant && variant[0] != '\0') ? variant : "";
  const TString nk = (normKind && normKind[0] != '\0') ? normKind : "perFission";

  // Require normalization tag
  const TString wantSuffix = "_" + nk;
  if (!keyName.EndsWith(wantSuffix)) return false;

  // If a variant is specified, require it to be present between '...spectrum' and 'PARIS'
  if (!v.IsNull()) {
    if (!keyName.Contains("Gammaspectrum" + v + "PARIS")) return false;
  }

  // N after 'norm_sum'
  if (!ExtractIntAfterToken(keyName, "norm_sum", outN)) return false;

  // PARIS after 'PARIS'
  if (!ExtractIntAfterToken(keyName, "PARIS", outParis)) return false;

  return (outN >= 0 && outParis > 0);
}

static TH1* CloneDetachTH1(const TH1* h, const char* newName)
{
  if (!h) return nullptr;
  TH1* c = dynamic_cast<TH1*>(h->Clone(newName));
  if (!c) return nullptr;
  c->SetDirectory(nullptr);
  return c;
}

static void SetLogYMinSafeHist(TH1* hFrame, bool useLogY)
{
  if (!hFrame || !useLogY) return;

  double yminPos = 0.0;
  bool found = false;
  const int nb = hFrame->GetNbinsX();
  for (int i = 1; i <= nb; ++i) {
    const double v = hFrame->GetBinContent(i);
    if (v > 0.0) {
      if (!found || v < yminPos) { yminPos = v; found = true; }
    }
  }
  const double ymax = hFrame->GetMaximum();

  if (!found) {
    hFrame->SetMinimum(1e-12);
    hFrame->SetMaximum((ymax > 0.0) ? ymax * 10.0 : 1.0);
    return;
  }

  hFrame->SetMinimum(yminPos * 0.5);
  hFrame->SetMaximum((ymax > 0.0) ? ymax * 5.0 : yminPos * 10.0);
}

static void PlotMeasuredOneDetectorProgressive(const char* rootFile,
                                              int paris,
                                              const char* variant,
                                              const char* normKind,
                                              const char* outDir,
                                              bool useLogY,
                                              int maxMultN)
{
  if (!rootFile || rootFile[0] == '\0') return;
  if (paris <= 0) return;

  TFile f(rootFile, "READ");
  if (f.IsZombie()) {
    std::cerr << "[ERROR] Cannot open ROOT file: " << rootFile << "\n";
    return;
  }

  const TString v = (variant && variant[0] != '\0') ? variant : "";
  const TString nk = (normKind && normKind[0] != '\0') ? normKind : "perFission";

  // Collect hists by N
  std::vector<TH1*> hByN(maxMultN + 1, nullptr);
  TIter nextKey(f.GetListOfKeys());
  while (TObject* obj = nextKey()) {
    TKey* key = dynamic_cast<TKey*>(obj);
    if (!key) continue;

    const TString name = key->GetName();
    int N = -1;
    int p = -1;
    if (!ParseMeasuredMultHistName(name, v.Data(), nk.Data(), N, p)) continue;
    if (p != paris) continue;
    if (N < 0 || N > maxMultN) continue;

    TH1* hIn = dynamic_cast<TH1*>(f.Get(name));
    if (!hIn) continue;

    TString newName = TString::Format("hMeas_PARIS%d_%dN", paris, N);
    TH1* h = CloneDetachTH1(hIn, newName.Data());
    if (!h) continue;

    const int col = PickColorMult_Meas(N);
    h->SetLineColor(col);
    h->SetLineWidth(2);
    h->SetMarkerColor(col);
    h->SetMarkerStyle(24); // open circle 'o'
    h->SetMarkerSize(0.55);

    // keep only first occurrence if duplicates exist
    if (!hByN[N]) hByN[N] = h;
    else delete h;
  }

  // Determine which N exist
  int lastN = -1;
  for (int N = 0; N <= maxMultN; ++N) {
    if (hByN[N]) lastN = N;
  }
  if (lastN < 0) {
    std::cerr << "[WARN] No measured multiplicity spectra found for PARIS" << paris
              << " in " << rootFile << " (variant=" << v << ", norm=" << nk << ")\n";
    return;
  }

  if (outDir && outDir[0] != '\0') gSystem->mkdir(outDir, true);

  // Build a frame from the first available histogram
  TH1* hFirst = nullptr;
  for (int N = 0; N <= maxMultN; ++N) {
    if (hByN[N]) { hFirst = hByN[N]; break; }
  }
  if (!hFirst) {
    for (auto* h : hByN) delete h;
    return;
  }

  // Progressive overlays
  for (int uptoN = 0; uptoN <= lastN; ++uptoN) {
    std::vector<TH1*> hToDraw;
    hToDraw.reserve(uptoN + 1);
    for (int n = 0; n <= uptoN; ++n) {
      if (hByN[n]) hToDraw.push_back(hByN[n]);
    }
    if (hToDraw.empty()) continue;

    TString cName = TString::Format("cMeasMultProg_PARIS%d_upto%dN", paris, uptoN);
    TString cTitle = TString::Format("PARIS%d measured multiplicity progressive overlay up to %dN", paris, uptoN);
    auto* c = new TCanvas(cName.Data(), cTitle.Data(), 1100, 850);
    c->SetGrid();
    if (useLogY) c->SetLogy();

    TString frameName = TString::Format("hFrameMeas_PARIS%d_upto%dN", paris, uptoN);
    TH1* hFrame = CloneDetachTH1(hFirst, frameName.Data());
    if (!hFrame) {
      delete c;
      continue;
    }
    hFrame->Reset("ICES");

    TString vtag = v.IsNull() ? "" : (" " + v);
    TString ytag = nk.EqualTo("perFission") ? "yield / fission" : nk;
    hFrame->SetTitle(TString::Format("PARIS%d measured multiplicity spectra%s (%s);E [keV];%s",
                                     paris, vtag.Data(), nk.Data(), ytag.Data()));
    hFrame->SetLineColor(0);
    hFrame->SetMarkerStyle(0);

    // Set y-range based on drawn hists
    double ymax = 0.0;
    double yminPos = 0.0;
    bool foundPos = false;
    for (auto* h : hToDraw) {
      const int nb = h->GetNbinsX();
      for (int i = 1; i <= nb; ++i) {
        const double val = h->GetBinContent(i);
        if (val > ymax) ymax = val;
        if (val > 0.0) {
          if (!foundPos || val < yminPos) { yminPos = val; foundPos = true; }
        }
      }
    }
    if (!useLogY) {
      hFrame->SetMinimum(0.0);
      hFrame->SetMaximum((ymax > 0.0) ? ymax * 1.2 : 1.0);
    } else {
      hFrame->SetMinimum(foundPos ? (yminPos * 0.5) : 1e-12);
      hFrame->SetMaximum((ymax > 0.0) ? ymax * 5.0 : (foundPos ? yminPos * 10.0 : 1.0));
      SetLogYMinSafeHist(hFrame, true);
    }

    hFrame->Draw("HIST");

    for (auto* h : hToDraw) {
      h->Draw("E1 SAME");
    }

    auto* leg = new TLegend(0.58, 0.52, 0.88, 0.88);
    leg->SetBorderSize(0);
    leg->SetFillStyle(0);
    for (int n = 0; n <= uptoN; ++n) {
      if (hByN[n]) leg->AddEntry(hByN[n], TString::Format("%dN", n), "lep");
    }
    leg->Draw();

    if (outDir && outDir[0] != '\0') {
      const TString vSuffix = v.IsNull() ? "" : ("_" + v);
      TString base = TString::Format("%s/meas_PARIS%d_%s%s_progressive_upto%dN",
                                     outDir,
                                     paris,
                                     nk.Data(),
                                     vSuffix.Data(),
                                     uptoN);
      c->SaveAs(base + ".png");
      c->SaveAs(base + ".C");
    }

    delete hFrame;
    delete c;
  }

  for (auto* h : hByN) delete h;
}

void PlotMeasuredMultiplicitySpectraProgressive_Scan(
    const char* rootFile = "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
    const char* outDir   = "meas_mult_plots",
    const char* variant  = "SameRes50",
    const char* normKind = "perFission",
    bool useLogY         = true,
    int  maxMultN        = 12)
{
  gStyle->SetOptStat(0);

  if (!rootFile || rootFile[0] == '\0') {
    std::cerr << "[ERROR] rootFile is empty\n";
    return;
  }

  TFile f(rootFile, "READ");
  if (f.IsZombie()) {
    std::cerr << "[ERROR] Cannot open ROOT file: " << rootFile << "\n";
    return;
  }

  const TString v = (variant && variant[0] != '\0') ? variant : "";
  const TString nk = (normKind && normKind[0] != '\0') ? normKind : "perFission";

  // Discover available PARIS detectors by scanning key names
  std::vector<int> parisList;
  TIter nextKey(f.GetListOfKeys());
  while (TObject* obj = nextKey()) {
    TKey* key = dynamic_cast<TKey*>(obj);
    if (!key) continue;

    const TString name = key->GetName();
    int N = -1;
    int p = -1;
    if (!ParseMeasuredMultHistName(name, v.Data(), nk.Data(), N, p)) continue;
    if (p > 0) parisList.push_back(p);
  }

  if (parisList.empty()) {
    std::cerr << "[ERROR] No keys matching measured multiplicity spectra in " << rootFile << "\n";
    std::cerr << "        Expected names like: norm_sum{N}NeutronMultiplicityGammaspectrum";
    if (!v.IsNull()) std::cerr << v;
    std::cerr << "PARIS{ang}_" << nk << "\n";
    return;
  }

  std::sort(parisList.begin(), parisList.end());
  parisList.erase(std::unique(parisList.begin(), parisList.end()), parisList.end());

  std::cout << "[INFO] Found detectors: ";
  for (size_t i = 0; i < parisList.size(); ++i) {
    std::cout << "PARIS" << parisList[i] << (i + 1 < parisList.size() ? ", " : "\n");
  }

  if (outDir && outDir[0] != '\0') gSystem->mkdir(outDir, true);

  for (int paris : parisList) {
    PlotMeasuredOneDetectorProgressive(rootFile, paris, v.Data(), nk.Data(), outDir, useLogY, maxMultN);
  }

  std::cout << "[OK] Done. Plots saved to: " << outDir << "\n";
}
