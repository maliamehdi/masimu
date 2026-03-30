// PlotUnfoldedMultiplicitySpectra.C
//
// Goal:
//  - For each detector PARISxx and each unfolding method, draw on the SAME canvas:
//      * all unfolded spectra per neutron multiplicity N (from "{N}N_plus_UnfoldCompare_PARISxx.root")
//      * the SUM over N
//      * the reference points from "252Cf_PFG_ref.txt" (same parsing as CompareUnfoldWithReference)
//
// Typical usage in ROOT:
//   .L PlotUnfoldedMultiplicitySpectra.C+
//   PlotUnfoldedMultiplicitySpectra_Scan(".", "mult_plots", "multPlus_statOnly", "252Cf_PFG_ref.txt", true, true);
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
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

static int PickColorMult(int n)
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

static bool ParseMultPlusSpectrumPropertiesFilename(const TString& name,
                                                    const char* outPrefix,
                                                    int& outMultN,
                                                    int& outParis)
{
  // Expected outputs produced by AnalyzeUnfoldedSpectrumProperties_scanAllMultiplicityPlus:
  //   {outPrefix}_{N}N_PARIS{paris}_SpectrumProperties_{method}.root
  // Example:
  //   multPlus_statOnly_0N_PARIS70_SpectrumProperties_Gold.root
  outMultN = -1;
  outParis = -1;

  if (!name.EndsWith(".root")) return false;
  if (!name.Contains("_SpectrumProperties_")) return false;

  if (outPrefix && outPrefix[0] != '\0') {
    const TString pref = TString::Format("%s_", outPrefix);
    if (!name.BeginsWith(pref)) return false;
  }

  const Ssiz_t posNP = name.Index("N_PARIS");
  if (posNP == kNPOS) return false;

  // Parse multiplicity N: digits immediately before the 'N' in "N_PARIS"
  int end = (int)posNP - 1; // points at the character before 'N'
  if (end < 0) return false;
  int start = end;
  while (start >= 0 && std::isdigit((unsigned char)name[start])) --start;
  ++start;
  if (start > end) return false;
  TString multStr = name(start, end - start + 1);
  outMultN = multStr.Atoi();

  // Parse PARIS angle after "PARIS"
  const Ssiz_t posParis = name.Index("PARIS");
  if (posParis == kNPOS) return false;
  TString rest = name(posParis + 5, name.Length() - (posParis + 5));
  TString digits;
  for (int j = 0; j < rest.Length(); ++j) {
    const unsigned char c = (unsigned char)rest[j];
    if (std::isdigit(c)) digits += (char)c;
    else break;
  }
  if (digits.Length() <= 0) return false;
  outParis = digits.Atoi();

  return (outMultN >= 0 && outParis > 0);
}

static TH1D* GetFinalSpectrumPerMeV(TFile& f)
{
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
  return nullptr;
}

static TGraphErrors* ReadReferenceGraph_3cols(const char* refFile, bool refEnergyInMeV)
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
  // Reference points: keep them unobtrusive (small, gray, '+')
  g->SetMarkerStyle(2);   // '+'
  g->SetMarkerSize(0.2);
  // Semi-transparent gray (when supported by ROOT)
  g->SetMarkerColorAlpha(kGray+1, 0.35);
  g->SetLineColorAlpha(kGray+1, 0.35);
  return g;
}

static TH1D* CloneTH1DDetach(TH1* h, const char* newName)
{
  if (!h) return nullptr;
  auto* h1 = dynamic_cast<TH1D*>(h);
  if (h1) {
    auto* c = dynamic_cast<TH1D*>(h1->Clone(newName));
    if (c) c->SetDirectory(nullptr);
    return c;
  }

  // fallback: clone as TH1 then convert
  auto* hAny = dynamic_cast<TH1*>(h->Clone(newName));
  if (!hAny) return nullptr;
  hAny->SetDirectory(nullptr);

  const int nb = hAny->GetNbinsX();
  const TArrayD* xb = hAny->GetXaxis()->GetXbins();
  TH1D* out = nullptr;
  if (xb && xb->GetSize() == nb + 1) out = new TH1D(newName, hAny->GetTitle(), nb, xb->GetArray());
  else out = new TH1D(newName, hAny->GetTitle(), nb, hAny->GetXaxis()->GetXmin(), hAny->GetXaxis()->GetXmax());

  out->SetDirectory(nullptr);
  out->Sumw2();
  for (int i = 0; i <= nb + 1; ++i) {
    out->SetBinContent(i, hAny->GetBinContent(i));
    out->SetBinError(i, hAny->GetBinError(i));
  }
  delete hAny;
  return out;
}

static void SetLogYMinSafe(TH1D* hFrame, bool useLogY)
{
  if (!hFrame) return;
  if (!useLogY) return;

  // find min positive
  double ymin = 0.0;
  bool found = false;
  for (int i = 1; i <= hFrame->GetNbinsX(); ++i) {
    const double v = hFrame->GetBinContent(i);
    if (v > 0.0) {
      if (!found || v < ymin) { ymin = v; found = true; }
    }
  }

  const double ymax = hFrame->GetMaximum();
  if (!found) {
    // fallback
    hFrame->SetMinimum(1e-12);
    hFrame->SetMaximum((ymax > 0.0) ? ymax * 10.0 : 1.0);
    return;
  }

  hFrame->SetMinimum(ymin * 0.5);
  hFrame->SetMaximum((ymax > 0.0) ? ymax * 5.0 : ymin * 10.0);
}

static void SetYRangeFromHists(TH1D* hFrame,
                              const std::vector<TH1D*>& hists,
                              bool useLogY)
{
  if (!hFrame) return;
  if (hists.empty()) return;

  double ymax = 0.0;
  double yminPos = 0.0;
  bool foundPos = false;

  for (auto* h : hists) {
    if (!h) continue;
    const int nb = h->GetNbinsX();
    for (int i = 1; i <= nb; ++i) {
      const double v = h->GetBinContent(i);
      if (v > ymax) ymax = v;
      if (v > 0.0) {
        if (!foundPos || v < yminPos) { yminPos = v; foundPos = true; }
      }
    }
  }

  if (!useLogY) {
    hFrame->SetMinimum(0.0);
    hFrame->SetMaximum((ymax > 0.0) ? ymax * 1.2 : 1.0);
    return;
  }

  if (!foundPos) {
    hFrame->SetMinimum(1e-12);
    hFrame->SetMaximum((ymax > 0.0) ? ymax * 10.0 : 1.0);
    return;
  }

  hFrame->SetMinimum(yminPos * 0.5);
  hFrame->SetMaximum((ymax > 0.0) ? ymax * 5.0 : yminPos * 10.0);
}

static void PlotOneDetectorOneMethod(const char* inputDir,
                                    int paris,
                                    const char* method,
                                    int maxMultN,
                                    TGraphErrors* gRef,
                                    const char* outDir,
                                    const char* outPrefix,
                                    bool useLogY)
{
  if (!method || method[0] == '\0') return;

  struct Item { int N; TH1D* h; };
  std::vector<Item> items;
  items.reserve(maxMultN + 1);

  TH1D* hSum = nullptr;

  for (int N = 0; N <= maxMultN; ++N) {
    TString fpath = TString::Format("%s/%s_%dN_PARIS%d_SpectrumProperties_%s.root",
                                    inputDir,
                                    (outPrefix && outPrefix[0] != '\0') ? outPrefix : "multPlus_statOnly",
                                    N,
                                    paris,
                                    method);
    if (gSystem->AccessPathName(fpath.Data())) continue;

    TFile f(fpath, "READ");
    if (f.IsZombie()) continue;

    TH1D* hIn = GetFinalSpectrumPerMeV(f);
    if (!hIn) {
      std::cerr << "[WARN] Missing final_spectrum_per_fission_per_MeV in: " << fpath << std::endl;
      continue;
    }

    TString hcloneName = TString::Format("h_%s_PARIS%d_%dN", method, paris, N);
    TH1D* h = CloneTH1DDetach(hIn, hcloneName.Data());
    if (!h) continue;

    h->SetLineColor(PickColorMult(N));
    h->SetLineWidth(2);
    h->SetMarkerColor(PickColorMult(N));
    h->SetMarkerStyle(20);
    h->SetMarkerSize(0.35);

    items.push_back({N, h});

    if (!hSum) {
      TString sname = TString::Format("hSum_%s_PARIS%d", method, paris);
      hSum = dynamic_cast<TH1D*>(h->Clone(sname.Data()));
      if (hSum) {
        hSum->SetDirectory(nullptr);
        hSum->Reset();
        hSum->Sumw2();
      }
    }

    if (hSum) {
      if (hSum->GetNbinsX() != h->GetNbinsX()) {
        std::cerr << "[WARN] Binning mismatch for sum: " << fpath << " -> skip this N" << std::endl;
      } else {
        hSum->Add(h);
      }
    }
  }

  if (items.empty() || !hSum) {
    for (auto& it : items) delete it.h;
    delete hSum;
    return;
  }

  std::sort(items.begin(), items.end(), [](const Item& a, const Item& b){ return a.N < b.N; });

  // ------------------ Progressive overlay canvases (0..N) ------------------
  // Save only .png and .C (no .pdf). These are useful for presentations.
  if (outDir && outDir[0] != '\0') {
    gSystem->mkdir(outDir, true);

    // Build quick lookup by N
    std::vector<TH1D*> hByN(maxMultN + 1, nullptr);
    for (const auto& it : items) {
      if (it.N >= 0 && it.N <= maxMultN) hByN[it.N] = it.h;
    }

    int lastUptoNGenerated = -1;

    for (int uptoN = 0; uptoN <= maxMultN; ++uptoN) {
      std::vector<TH1D*> hToDraw;
      hToDraw.reserve(uptoN + 1);
      for (int n = 0; n <= uptoN; ++n) {
        if (n >= 0 && n < (int)hByN.size() && hByN[n]) hToDraw.push_back(hByN[n]);
      }
      if (hToDraw.empty()) continue;
      lastUptoNGenerated = uptoN;

      TString cNameProg = TString::Format("cMultProg_%s_PARIS%d_upto%dN", method, paris, uptoN);
      TString cTitleProg = TString::Format("PARIS%d - %s unfolded progressive overlay up to %dN", paris, method, uptoN);
      auto* cProg = new TCanvas(cNameProg.Data(), cTitleProg.Data(), 1100, 850);
      cProg->SetGrid();
      if (useLogY) cProg->SetLogy();

      // Frame: clone axis from sum, but do not draw the sum itself
      TString frameName = TString::Format("hFrame_%s_PARIS%d_upto%dN", method, paris, uptoN);
      TH1D* hFrame = dynamic_cast<TH1D*>(hSum->Clone(frameName.Data()));
      if (!hFrame) {
        delete cProg;
        continue;
      }
      hFrame->SetDirectory(nullptr);
      hFrame->Reset("ICES");
      hFrame->SetTitle(TString::Format("PARIS%d - %s unfolded progressive overlay;E_{true} [keV];yield / fission / MeV", paris, method));
      hFrame->SetLineColor(0);
      hFrame->SetMarkerStyle(0);

      SetYRangeFromHists(hFrame, hToDraw, useLogY);
      hFrame->Draw("HIST");

      // Draw multiplicities 0..uptoN
      for (auto* h : hToDraw) {
        h->Draw("E1 SAME");
      }

      // Legend
      auto* legProg = new TLegend(0.58, 0.52, 0.88, 0.88);
      legProg->SetBorderSize(0);
      legProg->SetFillStyle(0);
      for (int n = 0; n <= uptoN; ++n) {
        if (n >= 0 && n < (int)hByN.size() && hByN[n]) {
          legProg->AddEntry(hByN[n], TString::Format("%dN", n), "lep");
        }
      }
      legProg->Draw();

      TString baseProg = TString::Format("%s/%s_PARIS%d_%s_progressive_upto%dN",
                                         outDir,
                                         outPrefix ? outPrefix : "mult",
                                         paris,
                                         method,
                                         uptoN);
      cProg->SaveAs(baseProg + ".png");
      cProg->SaveAs(baseProg + ".C");

      delete hFrame;
      delete cProg;
    }

    // Add reference only at the very end, AFTER the last overlay that contains
    // all available multiplicities (i.e. last generated uptoN).
    if (gRef && lastUptoNGenerated >= 0) {
      const int uptoN = lastUptoNGenerated;

      std::vector<TH1D*> hToDraw;
      hToDraw.reserve(uptoN + 1);
      for (int n = 0; n <= uptoN; ++n) {
        if (n >= 0 && n < (int)hByN.size() && hByN[n]) hToDraw.push_back(hByN[n]);
      }

      if (!hToDraw.empty()) {
        TString cNameProg = TString::Format("cMultProg_%s_PARIS%d_upto%dN_withRef", method, paris, uptoN);
        TString cTitleProg = TString::Format("PARIS%d - %s unfolded progressive overlay up to %dN (with reference)", paris, method, uptoN);
        auto* cProg = new TCanvas(cNameProg.Data(), cTitleProg.Data(), 1100, 850);
        cProg->SetGrid();
        if (useLogY) cProg->SetLogy();

        TString frameName = TString::Format("hFrame_%s_PARIS%d_upto%dN_withRef", method, paris, uptoN);
        TH1D* hFrame = dynamic_cast<TH1D*>(hSum->Clone(frameName.Data()));
        if (hFrame) {
          hFrame->SetDirectory(nullptr);
          hFrame->Reset("ICES");
          hFrame->SetTitle(TString::Format("PARIS%d - %s unfolded progressive overlay;E_{true} [keV];yield / fission / MeV", paris, method));
          hFrame->SetLineColor(0);
          hFrame->SetMarkerStyle(0);

          SetYRangeFromHists(hFrame, hToDraw, useLogY);
          hFrame->Draw("HIST");

          // reference only on the final progressive plot
          gRef->Draw("P SAME");

          for (auto* h : hToDraw) {
            h->Draw("E1 SAME");
          }

          auto* legProg = new TLegend(0.58, 0.52, 0.88, 0.88);
          legProg->SetBorderSize(0);
          legProg->SetFillStyle(0);
          for (int n = 0; n <= uptoN; ++n) {
            if (n >= 0 && n < (int)hByN.size() && hByN[n]) {
              legProg->AddEntry(hByN[n], TString::Format("%dN", n), "lep");
            }
          }
          legProg->AddEntry(gRef, "Reference (first 3 cols)", "pe");
          legProg->Draw();

          TString baseProg = TString::Format("%s/%s_PARIS%d_%s_progressive_upto%dN_withRef",
                                             outDir,
                                             outPrefix ? outPrefix : "mult",
                                             paris,
                                             method,
                                             uptoN);
          cProg->SaveAs(baseProg + ".png");
          cProg->SaveAs(baseProg + ".C");

          delete hFrame;
        }
        delete cProg;
      }
    }
  }

  TString cName = TString::Format("cMult_%s_PARIS%d", method, paris);
  TString cTitle = TString::Format("PARIS%d - %s unfolded per multiplicity + sum", paris, method);
  auto* c = new TCanvas(cName.Data(), cTitle.Data(), 1100, 850);
  c->SetGrid();
  if (useLogY) c->SetLogy();

  // frame: use sum to define axes
  hSum->SetTitle(TString::Format("PARIS%d - %s unfolded (sum over multiplicity);E_{true} [keV];yield / fission / MeV", paris, method));
  hSum->SetLineColor(kBlack);
  hSum->SetLineWidth(3);
  hSum->SetMarkerStyle(0);

  SetLogYMinSafe(hSum, useLogY);
  hSum->Draw("HIST");

  // reference (draw under spectra)
  if (gRef) {
    gRef->Draw("P SAME");
  }

  // draw each multiplicity
  for (const auto& it : items) {
    it.h->Draw("E1 SAME");
  }

  // redraw sum on top
  hSum->Draw("HIST SAME");

  // legend
  auto* leg = new TLegend(0.58, 0.52, 0.88, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);

  for (const auto& it : items) {
    leg->AddEntry(it.h, TString::Format("%dN", it.N), "lep");
  }
  leg->AddEntry(hSum, "Sum over N", "l");
  if (gRef) leg->AddEntry(gRef, "Reference (first 3 cols)", "pe");
  leg->Draw();

  // save
  if (outDir && outDir[0] != '\0') {
    gSystem->mkdir(outDir, true);
    TString base = TString::Format("%s/%s_PARIS%d_%s_multSum", outDir, outPrefix ? outPrefix : "mult", paris, method);
    c->SaveAs(base + ".png");
    c->SaveAs(base + ".C");
  }

  // cleanup
  for (auto& it : items) delete it.h;
  delete hSum;
}

void PlotUnfoldedMultiplicitySpectra_Scan(const char* inputDir  = ".",
                                         const char* outDir    = "mult_plots_10itcathodefilter",
                                         const char* outPrefix = "10itcathodefilter_mult_RespSys3",//"multPlus_statOnly",
                                         const char* refFile   = "252Cf_PFG_ref.txt",
                                         bool refEnergyInMeV   = true,
                                         bool useLogY          = true,
                                         bool doBayes          = true,
                                         bool doGold           = true,
                                         bool doDirect         = true,
                                         bool doDirectThesis   = true,
                                         int  maxMultN         = 10)
{
  gStyle->SetOptStat(0);

  const TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] Input directory does not exist: " << dirPath << std::endl;
    return;
  }

  // Find available PARIS detectors by scanning filenames.
  std::vector<int> parisList;
  {
    TSystemDirectory dir("in", dirPath);
    TList* list = dir.GetListOfFiles();
    if (!list) {
      std::cerr << "[ERROR] Cannot list files in: " << dirPath << std::endl;
      return;
    }

    TIter it(list);
    while (auto* obj = it()) {
      auto* sf = dynamic_cast<TSystemFile*>(obj);
      if (!sf) continue;
      if (sf->IsDirectory()) continue;

      const TString name = sf->GetName();
      int N = -1, paris = -1;
      if (!ParseMultPlusSpectrumPropertiesFilename(name, outPrefix, N, paris)) continue;
      if (paris > 0) parisList.push_back(paris);
    }
  }

  if (parisList.empty()) {
    std::cerr << "[ERROR] No files matching "
              << (outPrefix ? outPrefix : "(null)")
              << "_*N_PARIS*_SpectrumProperties_*.root in " << dirPath << std::endl;
    return;
  }

  std::sort(parisList.begin(), parisList.end());
  parisList.erase(std::unique(parisList.begin(), parisList.end()), parisList.end());

  // Reference points
  TGraphErrors* gRef = ReadReferenceGraph_3cols(refFile, refEnergyInMeV);

  std::cout << "[INFO] Detectors found: ";
  for (size_t i=0;i<parisList.size();++i) {
    std::cout << "PARIS" << parisList[i] << (i+1<parisList.size()?", ":"\n");
  }

  const char* methods[4] = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  const bool doMethod[4] = {doBayes, doGold, doDirect, doDirectThesis};

  for (int paris : parisList) {
    for (int im = 0; im < 4; ++im) {
      if (!doMethod[im]) continue;
      PlotOneDetectorOneMethod(dirPath.Data(), paris, methods[im], maxMultN, gRef, outDir, outPrefix, useLogY);
    }
  }

  delete gRef;
  std::cout << "[OK] Done. Plots saved to: " << outDir << std::endl;
}
