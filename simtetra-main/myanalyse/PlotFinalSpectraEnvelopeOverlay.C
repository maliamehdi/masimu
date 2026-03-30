// ============================================================================
// PlotFinalSpectraEnvelopeOverlay.C
// ----------------------------------------------------------------------------
// Overlay final unfolded spectra (per fission per MeV) for ALL PARIS detectors,
// with an uncertainty "envelope" coming from RespSys3 response variations.
//
// Envelope definition (already implemented in RunUnfolding_RespSys3):
//   sigma_sys(i) = max_k |u_k(i) - u_0(i)|
// and we store a diagonal covariance:
//   Cov_Unfold_<Method>_SysResp(i,i) = sigma_sys(i)^2
//
// This macro:
//   - reads hUnfold_<Method>_perFission from the consolidated RespSys3 files
//   - reads the covariance matrix (SysResp by default, Total optional)
//   - converts spectrum to /MeV (divide by bin width in MeV)
//   - converts per-bin sigma accordingly: sigma(/MeV) = sigma(/bin) / dE
//   - overlays all detectors on one canvas per method.
//
// Usage:
//   root -l
//   .L PlotFinalSpectraEnvelopeOverlay.C+
//   PlotFinalSpectraEnvelopeOverlay_Scan(".", "compare_unfold", "plus_RespSys3", true, false);
//
// Notes:
//   - The x-axis is in keV.
//   - The y-axis is dN/dE per fission per MeV.
// ============================================================================

#include "TFile.h"
#include "TH1.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TSystem.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TList.h"
#include "TMatrixD.h"
#include "TMath.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

static bool EndsWithStr(const std::string& s, const std::string& suffix)
{
  if (s.size() < suffix.size()) return false;
  return s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static bool StartsWithDigit(const std::string& s)
{
  return !s.empty() && std::isdigit(static_cast<unsigned char>(s[0]));
}

static bool IsTraceRespFile(const std::string& name)
{
  return EndsWithStr(name, "_resp0.root") || EndsWithStr(name, "_resp1.root") || EndsWithStr(name, "_resp2.root");
}

static bool IsMultiplicityRespSys3File(const std::string& name)
{
  // Example: "3N_plus_RespSys3_UnfoldCompare_PARIS70.root"
  if (!StartsWithDigit(name)) return false;
  return (name.find("N_plus_RespSys3_UnfoldCompare_PARIS") != std::string::npos);
}

static bool ExtractPARISAngle(const std::string& filename, int& angleOut)
{
  angleOut = -1;
  const std::string key = "PARIS";
  const auto pos = filename.find(key);
  if (pos == std::string::npos) return false;

  std::size_t i = pos + key.size();
  if (i >= filename.size()) return false;

  std::string digits;
  while (i < filename.size() && std::isdigit(static_cast<unsigned char>(filename[i]))) {
    digits.push_back(filename[i]);
    ++i;
  }
  if (digits.empty()) return false;

  angleOut = std::atoi(digits.c_str());
  return (angleOut > 0);
}

static int ColorForIndex(int idx)
{
  static const int colors[] = {
    kBlack,
    kRed + 1,
    kBlue + 1,
    kGreen + 2,
    kMagenta + 1,
    kOrange + 7,
    kCyan + 2,
    kViolet + 1,
    kAzure + 2,
    kSpring + 5,
    kPink + 6
  };
  const int n = (int)(sizeof(colors) / sizeof(colors[0]));
  if (idx < 0) idx = 0;
  return colors[idx % n];
}

static void NormalizePerMeV_InPlace(TH1D* h)
{
  if (!h) return;
  for (int i = 0; i <= h->GetNbinsX() + 1; ++i) {
    const double bw_keV = h->GetBinWidth(i);
    if (bw_keV <= 0.0) continue;
    const double dE_MeV = bw_keV / 1000.0;
    const double y = h->GetBinContent(i) / dE_MeV;
    const double ey = h->GetBinError(i) / dE_MeV;
    h->SetBinContent(i, y);
    h->SetBinError(i, ey);
  }
}

static bool ApplyErrorsFromCovDiag_PerMeV(TH1D* hPerMeV, const TMatrixD& covPerBin)
{
  if (!hPerMeV) return false;
  const int n = hPerMeV->GetNbinsX();
  if (covPerBin.GetNrows() != n || covPerBin.GetNcols() != n) return false;

  for (int i = 1; i <= n; ++i) {
    const double bw_keV = hPerMeV->GetBinWidth(i);
    if (bw_keV <= 0.0) {
      hPerMeV->SetBinError(i, 0.0);
      continue;
    }
    const double dE_MeV = bw_keV / 1000.0;
    const double v = covPerBin(i - 1, i - 1);
    const double s_perBin = (v > 0.0) ? std::sqrt(v) : 0.0;
    hPerMeV->SetBinError(i, s_perBin / dE_MeV);
  }
  return true;
}

static TH1D* LoadSpectrumPerMeV_WithEnvelope(const char* filePath,
                                            const char* hNamePerFission,
                                            const char* covName,
                                            bool preferCov,
                                            bool& usedCov)
{
  usedCov = false;
  if (!filePath || !hNamePerFission || filePath[0] == '\0' || hNamePerFission[0] == '\0') return nullptr;

  TFile* f = TFile::Open(filePath, "READ");
  if (!f || f->IsZombie()) {
    std::cerr << "[WARN] Cannot open: " << filePath << "\n";
    return nullptr;
  }

  auto* hIn = dynamic_cast<TH1D*>(f->Get(hNamePerFission));
  if (!hIn) {
    f->Close();
    return nullptr;
  }

  auto* h = (TH1D*)hIn->Clone((std::string("h_") + gSystem->BaseName(filePath) + "_" + hNamePerFission).c_str());
  h->SetDirectory(nullptr);

  // Convert to /MeV
  NormalizePerMeV_InPlace(h);
  h->GetXaxis()->SetTitle("Energy (keV)");
  h->GetYaxis()->SetTitle("dN/dE per fission per MeV");

  // Apply envelope errors from covariance diagonal if available
  if (preferCov && covName && covName[0] != '\0') {
    auto* m = dynamic_cast<TMatrixD*>(f->Get(covName));
    if (m) {
      usedCov = ApplyErrorsFromCovDiag_PerMeV(h, *m);
    }
  }

  f->Close();
  return h;
}

static void DrawOverlayMethod(const std::string& method,
                             const std::vector<std::pair<int, std::string>>& files,
                             const char* outDir,
                             const char* outPrefix,
                             bool useLogY,
                             bool useTotalInsteadOfSys)
{
  const std::string hName = std::string("hUnfold_") + method + "_perFission";
  const std::string covName = std::string("Cov_Unfold_") + method + (useTotalInsteadOfSys ? "_Total" : "_SysResp");

  struct Item { int angle; std::unique_ptr<TH1D> h; bool usedCov; };
  std::vector<Item> items;
  items.reserve(files.size());

  for (const auto& af : files) {
    const int angle = af.first;
    const std::string& fpath = af.second;

    bool used = false;
    TH1D* h = LoadSpectrumPerMeV_WithEnvelope(fpath.c_str(), hName.c_str(), covName.c_str(), /*preferCov=*/true, used);
    if (!h) continue;

    items.push_back({angle, std::unique_ptr<TH1D>(h), used});
  }

  if (items.empty()) {
    std::cerr << "[WARN] No spectra found for method " << method << "\n";
    return;
  }

  std::sort(items.begin(), items.end(), [](const Item& a, const Item& b){ return a.angle < b.angle; });

  // Determine y-range
  double yMax = 0.0;
  double yMinPos = 1e99;
  for (const auto& it : items) {
    const TH1D* h = it.h.get();
    for (int b = 1; b <= h->GetNbinsX(); ++b) {
      const double y = h->GetBinContent(b);
      const double ey = h->GetBinError(b);
      const double yp = y + ey;
      if (yp > yMax) yMax = yp;
      const double ym = y - ey;
      if (ym > 0.0 && ym < yMinPos) yMinPos = ym;
    }
  }
  if (yMax <= 0.0) yMax = 1.0;
  if (!TMath::Finite(yMinPos) || yMinPos <= 0.0 || yMinPos > yMax) yMinPos = yMax * 1e-6;

  auto* c = new TCanvas((std::string("cEnv_") + method).c_str(), "", 1100, 800);
  c->SetTicks(1, 1);
  c->SetGrid();
  if (useLogY) c->SetLogy();

  // Frame from first hist
  TH1D* frame = (TH1D*)items.front().h->Clone("frame");
  frame->Reset("ICES");
  frame->SetTitle((std::string(outPrefix ? outPrefix : "") + " - " + method + " (envelope overlay)").c_str());
  frame->GetXaxis()->SetTitle("Energy (keV)");
  frame->GetYaxis()->SetTitle("dN/dE per fission per MeV");
  frame->SetMinimum(useLogY ? yMinPos * 0.5 : 0.0);
  frame->SetMaximum(useLogY ? yMax * 10.0 : yMax * 1.3);
  frame->Draw("AXIS");

  auto* leg = new TLegend(0.60, 0.55, 0.88, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);

  for (std::size_t i = 0; i < items.size(); ++i) {
    TH1D* h = items[i].h.get();
    const int col = ColorForIndex((int)i);

    h->SetLineColor(col);
    h->SetMarkerColor(col);
    h->SetLineWidth(2);
    h->SetMarkerStyle(20);
    h->SetMarkerSize(0.25);

    // draw envelope as a light band + line
    h->SetFillStyle(3004);
#if ROOT_VERSION_CODE >= ROOT_VERSION(6,0,0)
    h->SetFillColorAlpha(col, 0.18);
#else
    h->SetFillColor(col);
#endif

    h->Draw("E2 SAME");
    h->Draw("HIST SAME");

    const std::string lbl = std::string("PARIS") + std::to_string(items[i].angle)
                          + (items[i].usedCov ? "" : " (no cov)");
    leg->AddEntry(h, lbl.c_str(), "lf");
  }

  leg->Draw();

  gSystem->mkdir(outDir, true);
  const std::string outBase = std::string(outDir) + "/" + (outPrefix ? outPrefix : "")
                            + std::string("_envelopeOverlay_") + method
                            + (useTotalInsteadOfSys ? "_Total" : "_SysResp");
  c->SaveAs((outBase + ".png").c_str());
  c->SaveAs((outBase + ".pdf").c_str());

  delete frame;
}

void PlotFinalSpectraEnvelopeOverlay_Scan(const char* inputDir = ".",
                                         const char* outDir   = "compare_unfold",
                                         const char* prefixFilter = "plus_RespSys3",
                                         bool useLogY = true,
                                         bool useTotalInsteadOfSys = false)
{
  gStyle->SetOptStat(0);

  const std::string dirPath = (inputDir && inputDir[0] != '\0') ? std::string(inputDir) : std::string(".");
  const std::string pref = (prefixFilter && prefixFilter[0] != '\0') ? std::string(prefixFilter) : std::string();

  // Collect consolidated RespSys3 files (exclude multiplicities and trace files)
  std::vector<std::pair<int, std::string>> files; // (angle, filepath)
  {
    TSystemDirectory dir("in", dirPath.c_str());
    TList* list = dir.GetListOfFiles();
    if (!list) {
      std::cerr << "[ERROR] Cannot list directory: " << dirPath << "\n";
      return;
    }

    TIter it(list);
    while (auto* obj = it()) {
      auto* sf = dynamic_cast<TSystemFile*>(obj);
      if (!sf) continue;
      if (sf->IsDirectory()) continue;

      const std::string name = sf->GetName();
      if (!EndsWithStr(name, ".root")) continue;
      if (IsTraceRespFile(name)) continue;
      if (IsMultiplicityRespSys3File(name)) continue;
      if (name.find("RespSys3") == std::string::npos) continue;
      if (name.find("UnfoldCompare_PARIS") == std::string::npos) continue;
      if (!pref.empty() && name.find(pref) == std::string::npos) continue;

      int angle = -1;
      if (!ExtractPARISAngle(name, angle)) continue;

      files.push_back({angle, dirPath + "/" + name});
    }
  }

  if (files.empty()) {
    std::cerr << "[ERROR] No RespSys3 consolidated files found in: " << dirPath << "\n";
    std::cerr << "        Expect something like '*RespSys3*_UnfoldCompare_PARIS*.root' (excluding multiplicities + _resp0/_resp1/_resp2).\n";
    return;
  }

  std::sort(files.begin(), files.end(), [](const auto& a, const auto& b){ return a.first < b.first; });

  const std::vector<std::string> methods = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  for (const auto& m : methods) {
    DrawOverlayMethod(m, files, outDir, pref.c_str(), useLogY, useTotalInsteadOfSys);
  }

  std::cout << "[OK] Done. Outputs in: " << outDir << "\n";
}
