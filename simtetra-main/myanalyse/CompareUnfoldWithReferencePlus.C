// ============================================================================
// CompareUnfoldWithReferencePlus.C
// ----------------------------------------------------------------------------
// Overlay unfolded spectra (from SpectrumProperties ROOT files) for all PARIS
// detectors, and compare to a reference curve (e.g. 252Cf_PFG_ref.txt).
//
// This macro is designed to work with the outputs of AnalyzeUnfoldedSpectrumProperties.C
// which produces, for each detector and each method, a ROOT file containing:
//   - TH1D "final_spectrum_per_fission_per_MeV"   (x-axis in keV, y in /fission/MeV)
//   - and a per-detector summary text file:
//     <prefix>_PARIS<ang>_SpectrumProperties_properties_summary.txt
//     where the last column gives the per-method ROOT output filename.
//
// Example:
//   root -l
//   .L CompareUnfoldWithReferencePlus.C+
//   CompareUnfoldWithReferencePlus_ScanAllPARIS(".", "compare_unfold", "plus_RespSys3");
// ============================================================================

#include "TFile.h"
#include "TH1.h"
#include "TH1D.h"
#include "TGraphErrors.h"
#include "TCanvas.h"
#include "TLegend.h"
#include "TStyle.h"
#include "TSystem.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TList.h"
#include "TMath.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

static std::string DirnameNoFile(const char* path)
{
  if (!path) return std::string(".");
  std::string s(path);
  const std::string::size_type pos = s.find_last_of("/\\");
  if (pos == std::string::npos) return std::string(".");
  if (pos == 0) return std::string("/");
  return s.substr(0, pos);
}

static bool EndsWith(const std::string& s, const std::string& suffix)
{
  if (s.size() < suffix.size()) return false;
  return s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static bool StartsWith(const std::string& s, const std::string& prefix)
{
  if (s.size() < prefix.size()) return false;
  return s.compare(0, prefix.size(), prefix) == 0;
}

static bool ExtractPARISAngle(const std::string& filename, int& angleOut)
{
  // Expect something like: <prefix>_PARIS70_SpectrumProperties_...
  angleOut = -1;
  const std::string key = "_PARIS";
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

static TGraphErrors* ReadReferenceGraph(const char* refTxt,
                                       bool refEnergyInMeV = true,
                                       bool convertXToKeV = true)
{
  if (!refTxt || refTxt[0] == '\0') return nullptr;

  std::ifstream in(refTxt);
  if (!in.is_open()) {
    std::cerr << "[ERROR] Cannot open reference file: " << refTxt << "\n";
    return nullptr;
  }

  std::vector<double> x, y, ey;
  x.reserve(512);
  y.reserve(512);
  ey.reserve(512);

  double e = 0.0, v = 0.0, sv = 0.0;
  while (in >> e >> v >> sv) {
    double xVal = e;
    if (refEnergyInMeV && convertXToKeV) xVal *= 1000.0;
    if (!refEnergyInMeV && !convertXToKeV) {
      // keep as-is
    }
    x.push_back(xVal);
    y.push_back(v);
    ey.push_back(sv);
  }

  if (x.empty()) {
    std::cerr << "[WARN] Reference file has no points: " << refTxt << "\n";
    return nullptr;
  }

  auto* g = new TGraphErrors(static_cast<int>(x.size()));
  g->SetName("gReference");
  for (int i = 0; i < (int)x.size(); ++i) {
    g->SetPoint(i, x[i], y[i]);
    g->SetPointError(i, 0.0, ey[i]);
  }

  g->SetMarkerStyle(20);
  g->SetMarkerSize(0.9);
  g->SetLineWidth(2);

  return g;
}

static TH1D* GetFinalSpectrumFromProperties(const char* filePath)
{
  if (!filePath || filePath[0] == '\0') return nullptr;

  TFile* f = TFile::Open(filePath, "READ");
  if (!f || f->IsZombie()) {
    std::cerr << "[WARN] Cannot open properties file: " << filePath << "\n";
    return nullptr;
  }

  TH1* hIn = dynamic_cast<TH1*>(f->Get("final_spectrum_per_fission_per_MeV"));
  if (!hIn) hIn = dynamic_cast<TH1*>(f->Get("final_spectrum_per_fission"));
  if (!hIn) {
    std::cerr << "[WARN] Missing histogram in properties file: " << filePath << "\n";
    f->Close();
    return nullptr;
  }

  auto* h = dynamic_cast<TH1D*>(hIn->Clone((std::string("h_") + gSystem->BaseName(filePath)).c_str()));
  if (h) h->SetDirectory(nullptr);
  f->Close();

  return h;
}

static bool ParseSummaryFile_MethodToOutRoot(const char* summaryPath,
                                            std::map<std::string, std::string>& methodToRootOut)
{
  methodToRootOut.clear();
  if (!summaryPath || summaryPath[0] == '\0') return false;

  std::ifstream in(summaryPath);
  if (!in.is_open()) {
    std::cerr << "[WARN] Cannot open summary file: " << summaryPath << "\n";
    return false;
  }

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    if (!line.empty() && line[0] == '#') continue;

    // The summary is tab-separated (produced by AnalyzeUnfoldedSpectrumProperties),
    // and the last column is the per-method output ROOT file.
    // Example first token: Bayes
    // Example last token: plus_RespSys3_PARIS70_SpectrumProperties_Bayes.root

    // Split on whitespace as a robust fallback (tabs/spaces).
    std::vector<std::string> tokens;
    tokens.reserve(32);

    std::string cur;
    for (std::size_t i = 0; i < line.size(); ++i) {
      const char c = line[i];
      if (std::isspace(static_cast<unsigned char>(c))) {
        if (!cur.empty()) {
          tokens.push_back(cur);
          cur.clear();
        }
      } else {
        cur.push_back(c);
      }
    }
    if (!cur.empty()) tokens.push_back(cur);

    if (tokens.size() < 2) continue;

    const std::string method = tokens.front();
    const std::string outRoot = tokens.back();

    if (EndsWith(outRoot, ".root")) {
      methodToRootOut[method] = outRoot;
    }
  }

  return !methodToRootOut.empty();
}

static int ColorForIndex(int idx)
{
  // ROOT standard palette-like cycling.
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

static void DrawOverlayOneMethod(const std::string& method,
                                 const std::vector<int>& parisAngles,
                                 const std::map<int, std::map<std::string, std::string>>& outRootsByParis,
                                 const char* inDir,
                                 const char* outDir,
                                 const char* prefix,
                                 TGraphErrors* gRef,
                                 bool useLogY)
{
  std::vector<std::pair<int, TH1D*>> hists;
  hists.reserve(parisAngles.size());

  const std::string baseDir = (inDir && inDir[0] != '\0') ? std::string(inDir) : std::string(".");

  for (int angle : parisAngles) {
    auto itParis = outRootsByParis.find(angle);
    if (itParis == outRootsByParis.end()) continue;

    auto itMethod = itParis->second.find(method);
    if (itMethod == itParis->second.end()) continue;

    std::string fpath = itMethod->second;
    if (!fpath.empty() && fpath[0] != '/' && !(fpath.size() > 1 && fpath[1] == ':')) {
      fpath = baseDir + "/" + fpath;
    }

    TH1D* h = GetFinalSpectrumFromProperties(fpath.c_str());
    if (!h) continue;

    h->SetLineColor(ColorForIndex((int)hists.size()));
    h->SetMarkerColor(h->GetLineColor());
    h->SetLineWidth(2);
    h->SetMarkerStyle(20);
    h->SetMarkerSize(0.5);

    hists.push_back({angle, h});
  }

  if (hists.empty()) {
    std::cerr << "[WARN] No spectra found for method '" << method << "'. Skipping.\n";
    return;
  }

  double xMin = 0.0, xMax = 0.0;
  double yMax = 0.0;
  double yMinPos = 1e99;

  for (const auto& p : hists) {
    const TH1D* h = p.second;
    xMin = (xMin == 0.0) ? h->GetXaxis()->GetXmin() : std::min(xMin, h->GetXaxis()->GetXmin());
    xMax = std::max(xMax, h->GetXaxis()->GetXmax());

    for (int b = 1; b <= h->GetNbinsX(); ++b) {
      const double y = h->GetBinContent(b);
      if (y > yMax) yMax = y;
      if (y > 0 && y < yMinPos) yMinPos = y;
    }
  }

  if (gRef) {
    const int n = gRef->GetN();
    for (int i = 0; i < n; ++i) {
      double xr = 0, yr = 0;
      gRef->GetPoint(i, xr, yr);
      if (yr > yMax) yMax = yr;
      if (yr > 0 && yr < yMinPos) yMinPos = yr;
      xMin = (xMin == 0.0) ? xr : std::min(xMin, xr);
      xMax = std::max(xMax, xr);
    }
  }

  if (yMax <= 0.0) yMax = 1.0;
  if (!TMath::Finite(yMinPos) || yMinPos <= 0.0 || yMinPos > yMax) yMinPos = yMax * 1e-6;

  const double yMin = useLogY ? yMinPos * 0.5 : 0.0;
  const double yTop = yMax * (useLogY ? 10.0 : 1.3);

  auto* c = new TCanvas((std::string("c_") + method).c_str(), "", 1000, 700);
  c->SetTicks(1, 1);
  if (useLogY) c->SetLogy();

  TH1D* frame = (TH1D*)hists.front().second->Clone("frame");
  frame->Reset("ICES");
  frame->SetTitle((std::string(prefix ? prefix : "") + " - " + method + " (all PARIS)").c_str());
  frame->GetXaxis()->SetTitle("Energy (keV)");
  frame->GetYaxis()->SetTitle("dN/dE per fission per MeV");
  frame->GetXaxis()->SetLimits(xMin, xMax);
  frame->SetMinimum(yMin);
  frame->SetMaximum(yTop);
  frame->Draw("AXIS");

  auto* leg = new TLegend(0.62, 0.60, 0.88, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);

  for (const auto& p : hists) {
    const int angle = p.first;
    TH1D* h = p.second;
    h->Draw("HIST SAME");
    leg->AddEntry(h, (std::string("PARIS") + std::to_string(angle)).c_str(), "l");
  }

  if (gRef) {
    gRef->SetLineColor(kGray + 2);
    gRef->SetMarkerColor(kGray + 2);
    gRef->Draw("P SAME");
    leg->AddEntry(gRef, "Reference", "p");
  }

  leg->Draw();

  gSystem->mkdir(outDir, true);

  const std::string outBase = std::string(outDir) + "/" + (prefix ? prefix : "") + std::string("_overlayAllDetectors_") + method;
  c->SaveAs((outBase + ".png").c_str());
  c->SaveAs((outBase + ".pdf").c_str());

  delete frame;
  // Keep the canvas alive in interactive sessions; ROOT will also own it via gROOT.
}

void CompareUnfoldWithReferencePlus_ScanAllPARIS(const char* inDir = ".",
                                                const char* outDir = "compare_unfold",
                                                const char* prefix = "plus_RespSys3",
                                                const char* refTxt = "252Cf_PFG_ref.txt",
                                                bool refEnergyInMeV = true,
                                                bool useLogY = true)
{
  gStyle->SetOptStat(0);

  const std::string baseDir = (inDir && inDir[0] != '\0') ? std::string(inDir) : std::string(".");
  const std::string prefixStr = prefix ? std::string(prefix) : std::string();

  // 1) Find summary files for the given prefix.
  std::vector<std::string> summaryFiles;
  {
    TSystemDirectory dir("inDir", baseDir.c_str());
    TList* files = dir.GetListOfFiles();
    if (!files) {
      std::cerr << "[ERROR] Cannot list directory: " << baseDir << "\n";
      return;
    }

    TIter next(files);
    while (TSystemFile* f = (TSystemFile*)next()) {
      const TString name = f->GetName();
      if (f->IsDirectory()) continue;

      const std::string s = name.Data();
      if (!StartsWith(s, prefixStr + "_PARIS")) continue;
      if (!EndsWith(s, "_SpectrumProperties_properties_summary.txt")) continue;

      summaryFiles.push_back(baseDir + "/" + s);
    }
  }

  if (summaryFiles.empty()) {
    std::cerr << "[ERROR] No summary files found for prefix '" << prefixStr
              << "' in directory: " << baseDir << "\n";
    std::cerr << "        Expected: " << prefixStr << "_PARIS*_SpectrumProperties_properties_summary.txt\n";
    return;
  }

  // 2) Parse each summary file -> map PARIS angle -> (method -> outRoot)
  std::map<int, std::map<std::string, std::string>> outRootsByParis;
  std::vector<int> parisAngles;
  for (const auto& summaryPath : summaryFiles) {
    int angle = -1;
    if (!ExtractPARISAngle(summaryPath, angle)) {
      std::cerr << "[WARN] Cannot parse PARIS angle from: " << summaryPath << "\n";
      continue;
    }

    std::map<std::string, std::string> methodToRoot;
    if (!ParseSummaryFile_MethodToOutRoot(summaryPath.c_str(), methodToRoot)) {
      std::cerr << "[WARN] No methods found in summary: " << summaryPath << "\n";
      continue;
    }

    outRootsByParis[angle] = methodToRoot;
    parisAngles.push_back(angle);
  }

  if (outRootsByParis.empty()) {
    std::cerr << "[ERROR] No valid summary files parsed.\n";
    return;
  }

  std::sort(parisAngles.begin(), parisAngles.end());
  parisAngles.erase(std::unique(parisAngles.begin(), parisAngles.end()), parisAngles.end());

  // 3) Read reference.
  TGraphErrors* gRef = ReadReferenceGraph(refTxt, refEnergyInMeV, /*convertXToKeV=*/true);

  // 4) Draw one canvas per method.
  const std::vector<std::string> methods = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  for (const auto& m : methods) {
    DrawOverlayOneMethod(m, parisAngles, outRootsByParis, baseDir.c_str(), outDir, prefix, gRef, useLogY);
  }

  // gRef intentionally not deleted: it is owned by the session.
  std::cout << "[INFO] Done. Outputs written to: " << outDir << "\n";
}
