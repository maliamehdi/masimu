// PlotAllPARISFinalSpectraWithReference.C
//
// Superpose, for each unfolding method, the histogram
//   "final_spectrum_per_fission_per_MeV"
// from all PARIS *SpectrumProperties*.root files in a directory,
// together with reference points.
//
// Typical usage in ROOT:
//   .L PlotAllPARISFinalSpectraWithReference.C+
//   PlotAllPARISFinalSpectra_AllMethods(".", "seuil80keV", "252Cf_PFG_ref.txt", true);
//

#include <TFile.h>
#include <TH1.h>
#include <TH1D.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TGraphErrors.h>
#include <TString.h>
#include <TStyle.h>
#include <TSystem.h>
#include <TSystemDirectory.h>
#include <TSystemFile.h>
#include <TList.h>

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static std::string BasenameNoDir2(const char* path)
{
  if (!path) return std::string();
  std::string s(path);
  const std::string::size_type pos = s.find_last_of("/\\");
  if (pos == std::string::npos) return s;
  return s.substr(pos + 1);
}

static std::string ExtractPARISFromFilename(const char* filename)
{
  const std::string base = BasenameNoDir2(filename);
  const std::string key = "PARIS";
  const std::string::size_type pos = base.find(key);
  if (pos == std::string::npos) return std::string();

  std::string out = "PARIS";
  for (std::size_t i = pos + key.size(); i < base.size(); ++i) {
    const unsigned char c = (unsigned char)base[i];
    if (std::isdigit(c)) out.push_back((char)c);
    else break;
  }

  return (out.size() > 5) ? out : std::string();
}

static TGraphErrors* ReadReferenceGraph(const char* refFile, bool refEnergyInMeV)
{
  if (!refFile || refFile[0] == '\0') return nullptr;

  std::ifstream fin(refFile);
  if (!fin.is_open()) {
    std::cerr << "[ERROR] Cannot open reference file: " << refFile << std::endl;
    return nullptr;
  }

  std::vector<double> vx, vy, vex, vey;

  std::string line;
  bool firstLine = true;
  while (std::getline(fin, line)) {
    if (line.empty()) continue;

    if (firstLine) {
      firstLine = false;
      bool hasAlpha = false;
      for (char c : line) {
        if (std::isalpha((unsigned char)c)) { hasAlpha = true; break; }
      }
      if (hasAlpha) continue;
    }

    std::istringstream iss(line);
    double E = 0.0, val = 0.0, err = 0.0;
    if (!(iss >> E >> val >> err)) continue;

    const double EkeV = refEnergyInMeV ? (E * 1000.0) : E;
    vx.push_back(EkeV);
    vy.push_back(val);
    vex.push_back(0.0);
    vey.push_back(err);
  }

  if (vx.empty()) {
    std::cerr << "[ERROR] No valid reference points read from " << refFile << std::endl;
    return nullptr;
  }

  auto* g = new TGraphErrors((int)vx.size(), vx.data(), vy.data(), vex.data(), vey.data());
  g->SetName("gReference");
  g->SetTitle("Reference");
  g->SetMarkerStyle(20);
  g->SetMarkerSize(1.0);
  g->SetMarkerColor(kBlack);
  g->SetLineColor(kBlack);

  return g;
}

static bool MatchMethodFile(const TString& name, const char* outPrefix, const char* method)
{
  if (!method || method[0] == '\0') return false;

  const TString meth = TString::Format("_%s.root", method);
  if (!name.EndsWith(meth)) return false;

  if (!name.Contains("PARIS")) return false;

  // Prefer the new naming (SpectrumProperties), but accept old ones too.
  const bool hasSpectrumProperties = name.Contains("SpectrumProperties");
  const bool hasProperties = name.Contains("properties");
  if (!hasSpectrumProperties && !hasProperties) return false;

  if (outPrefix && outPrefix[0] != '\0') {
    if (!name.BeginsWith(TString::Format("%s_", outPrefix))) {
      // tolerate e.g. seuil80keV_PARIS110_SpectrumProperties_Bayes.root
      // which begins with outPrefix + "_".
      return false;
    }
  }

  return true;
}

static TH1D* GetFinalSpectrumHist(TFile& f)
{
  // Canonical name written by AnalyzeUnfoldedSpectrumProperties.C
  const char* candidates[] = {
    "final_spectrum_per_fission_per_MeV",
    "final_spectrum_per_fission_per_Mev",
    "final_spectrum_per_fission_per_meV",
    nullptr
  };

  for (int i = 0; candidates[i]; ++i) {
    auto* h = dynamic_cast<TH1D*>(f.Get(candidates[i]));
    if (h) return h;
  }

  // Fallback: accept TH1, then clone to TH1D if needed
  auto* hAny = dynamic_cast<TH1*>(f.Get("final_spectrum_per_fission_per_MeV"));
  if (hAny) {
    return dynamic_cast<TH1D*>(hAny);
  }

  return nullptr;
}

static int PickColor(int i)
{
  // A cycle of readable colors on white background.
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
  const int n = (int)(sizeof(colors) / sizeof(colors[0]));
  return colors[(i % n + n) % n];
}

static int PickLineStyle(int i)
{
  static const int styles[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
  const int n = (int)(sizeof(styles) / sizeof(styles[0]));
  return styles[(i % n + n) % n];
}

void PlotAllPARISFinalSpectra_OneMethod(const char* inputDir = ".",
                                       const char* outPrefix = "plus_seuil80keV",
                                       const char* method = "Bayes",
                                       const char* refFile = "252Cf_PFG_ref.txt",
                                       bool refEnergyInMeV = true,
                                       bool useLogY = true)
{
  gStyle->SetOptStat(0);

  const TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] Input directory does not exist: " << dirPath << std::endl;
    return;
  }

  // Scan files.
  TSystemDirectory dir("in", dirPath);
  TList* list = dir.GetListOfFiles();
  if (!list) {
    std::cerr << "[ERROR] Cannot list files in: " << dirPath << std::endl;
    return;
  }

  struct Item {
    TString file;
    TString paris;
    TH1D* h;
  };

  std::vector<Item> items;
  TIter it(list);
  while (auto* obj = it()) {
    auto* sf = dynamic_cast<TSystemFile*>(obj);
    if (!sf) continue;
    if (sf->IsDirectory()) continue;

    const TString name = sf->GetName();
    if (!MatchMethodFile(name, outPrefix, method)) continue;

    const TString full = dirPath + "/" + name;
    const std::string paris = ExtractPARISFromFilename(name.Data());
    if (paris.empty()) continue;

    TFile f(full, "READ");
    if (f.IsZombie()) {
      std::cerr << "[WARN] Cannot open: " << full << std::endl;
      continue;
    }

    TH1D* hIn = GetFinalSpectrumHist(f);
    if (!hIn) {
      std::cerr << "[WARN] Missing final spectrum in: " << full << std::endl;
      continue;
    }

    TString hname = TString::Format("h_%s_%s", method, paris.c_str());
    auto* h = dynamic_cast<TH1D*>(hIn->Clone(hname));
    if (!h) continue;
    h->SetDirectory(nullptr);

    Item item;
    item.file = full;
    item.paris = paris.c_str();
    item.h = h;
    items.push_back(item);
  }

  if (items.empty()) {
    std::cerr << "[ERROR] No PARIS spectra found for method=" << method
              << " with outPrefix=" << outPrefix
              << " in dir=" << dirPath << std::endl;
    return;
  }

  // Sort by PARIS id numeric if possible.
  std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
    auto toInt = [](const TString& s) -> int {
      std::string ss = s.Data();
      const std::string key = "PARIS";
      auto pos = ss.find(key);
      if (pos == std::string::npos) return 0;
      pos += key.size();
      int v = 0;
      while (pos < ss.size() && std::isdigit((unsigned char)ss[pos])) {
        v = v * 10 + (ss[pos] - '0');
        ++pos;
      }
      return v;
    };
    return toInt(a.paris) < toInt(b.paris);
  });

  // Reference
  TGraphErrors* gRef = ReadReferenceGraph(refFile, refEnergyInMeV);

  // Style and range computation
  double ymin = 1e300;
  double ymax = 0.0;
  for (std::size_t i = 0; i < items.size(); ++i) {
    auto* h = items[i].h;
    h->SetLineColor(PickColor((int)i));
    h->SetLineWidth(2);
    h->SetLineStyle(PickLineStyle((int)i));

    const double localMax = h->GetMaximum();
    if (localMax > ymax) ymax = localMax;

    // Find min positive
    for (int b = 1; b <= h->GetNbinsX(); ++b) {
      const double v = h->GetBinContent(b);
      if (v > 0.0 && v < ymin) ymin = v;
    }
  }

  if (gRef) {
    for (int i = 0; i < gRef->GetN(); ++i) {
      double x = 0.0, y = 0.0;
      gRef->GetPoint(i, x, y);
      if (y > ymax) ymax = y;
      if (y > 0.0 && y < ymin) ymin = y;
    }
  }

  if (!(ymin < 1e299) || ymin <= 0.0) ymin = (ymax > 0.0 ? ymax * 1e-8 : 1e-12);
  if (ymax <= 0.0) ymax = 1.0;

  // Canvas
  const TString cName = TString::Format("cAllPARIS_%s", method);
  const TString cTitle = TString::Format("All PARIS final spectra (%s)", method);
  auto* c = new TCanvas(cName, cTitle, 1100, 850);
  c->SetGrid();
  c->SetLogy(useLogY);

  // Draw frame using first hist.
  items[0].h->SetTitle(TString::Format("%s: final_spectrum_per_fission_per_MeV;E_{true} [keV];#gamma / (fission.MeV)", method));
  items[0].h->SetMinimum(useLogY ? ymin * 0.5 : 0.0);
  items[0].h->SetMaximum(useLogY ? ymax * 5.0 : ymax * 1.15);
  items[0].h->Draw("HIST");

  for (std::size_t i = 1; i < items.size(); ++i) {
    items[i].h->Draw("HIST SAME");
  }

  if (gRef) gRef->Draw("P SAME");

  // Legend
  const int ncol = (items.size() > 10 ? 2 : 1);
  auto* leg = new TLegend(0.55, 0.60, 0.89, 0.89);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);
  leg->SetNColumns(ncol);
  for (const auto& item : items) {
    leg->AddEntry(item.h, item.paris, "l");
  }
  if (gRef) leg->AddEntry(gRef, "Reference", "pe");
  leg->Draw();

  // Save
  const TString baseOut = TString::Format("%s_CompareAllPARIS_%s", outPrefix, method);
  c->SaveAs(baseOut + ".png");
  c->SaveAs(baseOut + ".pdf");

  TFile fOut(baseOut + ".root", "RECREATE");
  if (!fOut.IsZombie()) {
    fOut.cd();
    c->Write();
    for (const auto& item : items) {
      if (item.h) item.h->Write(item.paris);
    }
    if (gRef) gRef->Write();
    fOut.Close();
  }

  std::cout << "[OK] Wrote: " << baseOut << ".png/.pdf/.root" << std::endl;
}

void PlotAllPARISFinalSpectra_AllMethods(const char* inputDir = "perMeVperFission_cathodefilter/cathodefilter_20260311_114635/",
                                        const char* outPrefix = "cathodefilter_allMethods",
                                        const char* refFile = "252Cf_PFG_ref.txt",
                                        bool refEnergyInMeV = true,
                                        bool doBayes = true,
                                        bool doGold = true,
                                        bool doDirect = true,
                                        bool doDirectThesis = true,
                                        bool useLogY = true)
{
  if (doBayes)        PlotAllPARISFinalSpectra_OneMethod(inputDir, outPrefix, "Bayes", refFile, refEnergyInMeV, useLogY);
  if (doGold)         PlotAllPARISFinalSpectra_OneMethod(inputDir, outPrefix, "Gold", refFile, refEnergyInMeV, useLogY);
  if (doDirect)       PlotAllPARISFinalSpectra_OneMethod(inputDir, outPrefix, "Direct", refFile, refEnergyInMeV, useLogY);
  if (doDirectThesis) PlotAllPARISFinalSpectra_OneMethod(inputDir, outPrefix, "Direct_THESIS", refFile, refEnergyInMeV, useLogY);
}
