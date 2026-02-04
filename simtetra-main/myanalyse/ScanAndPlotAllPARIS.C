// ScanAndPlotAllPARIS.C
//
// But: scan all PARIS detectors and PRODUCE comparison canvases:
//  (1) Measured (hMeas_used) vs Refolded (Bayes/Gold/Direct)  [logY]
//      + ratios: Refold/Meas for each method
//  (2) Unfolded (Bayes/Gold/Direct) [logY]
//      + optional ratios: Gold/Bayes and Direct/Bayes
//
// ASSUMPTION NOW:
//   hMeas_used, hUnfold_*, hRefold_* are ALREADY "per fission" (no extra scaling).
//   Optionally convert everything to /MeV by dividing by bin width (keV->MeV).
//
// Usage:
//   .L ScanAndPlotAllPARIS.C+
//   ScanAndPlotAllPARIS("optionA_UnfoldCompare_PARIS%d.root", "scan_plots", true);

#include "TFile.h"
#include "TH1.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TPad.h"
#include "TLegend.h"
#include "TLine.h"
#include "TString.h"
#include "TStyle.h"
#include "TROOT.h"
#include "TSystem.h"
#include <iostream>
#include <vector>
#include <algorithm>

// ---------------------------
// divide content+errors by bin width (MeV)
// ---------------------------
static void ConvertToPerMeV(TH1D* h)
{
  if (!h) return;
  for (int i=1; i<=h->GetNbinsX(); ++i) {
    const double bw_keV = h->GetBinWidth(i);
    if (bw_keV <= 0) continue;
    const double bw_MeV = bw_keV / 1000.0;
    const double y  = h->GetBinContent(i) / bw_MeV;
    const double ey = h->GetBinError(i)   / bw_MeV;
    h->SetBinContent(i, y);
    h->SetBinError(i, ey);
  }
}

// ---------------------------
// safe ratio num/den (content only); errors ignored here
// ---------------------------
static TH1D* MakeRatio(const TH1D* num, const TH1D* den, const char* name)
{
  if (!num || !den) return nullptr;
  if (num->GetNbinsX() != den->GetNbinsX()) return nullptr;

  TH1D* r = (TH1D*)num->Clone(name);
  r->SetDirectory(nullptr);
  r->Reset();

  for (int i=1; i<=num->GetNbinsX(); ++i) {
    const double a = num->GetBinContent(i);
    const double b = den->GetBinContent(i);
    r->SetBinContent(i, (b>0.0 ? a/b : 0.0));
  }
  return r;
}

// ---------------------------
// draw 2-pad canvas: top logY spectra, bottom ratios
// ratios are list of TH1D*, all divided by hMeas
// ---------------------------
static void DrawMeasVsRefoldsWithRatios(const char* cname,
                                       TH1D* hMeas,
                                       TH1D* hRefBay,
                                       TH1D* hRefGold,
                                       TH1D* hRefDir,
                                       const char* outPrefix,
                                       bool useLogY=true)
{
  if (!hMeas) return;

  TCanvas* c = new TCanvas(cname, cname, 1100, 900);
  c->cd();

  TPad* p1 = new TPad(Form("%s_top", cname), "top", 0, 0.30, 1, 1.0);
  TPad* p2 = new TPad(Form("%s_bot", cname), "bot", 0, 0.00, 1, 0.30);
  p1->SetBottomMargin(0.02);
  p2->SetTopMargin(0.02);
  p2->SetBottomMargin(0.30);
  p1->Draw(); p2->Draw();

  // ---- TOP: spectra
  p1->cd();
  if (useLogY) p1->SetLogy();

  hMeas->SetLineColor(kBlack);
  hMeas->SetLineWidth(3);
  hMeas->SetTitle("Measured vs Refolded;E_{meas} [keV];#gamma / fission (or /MeV)");
  hMeas->Draw("HIST");

  auto styleRef = [&](TH1D* h, int col, int ls){
    if (!h) return;
    h->SetLineColor(col);
    h->SetLineWidth(2);
    h->SetLineStyle(ls);
    h->Draw("HIST SAME");
  };

  styleRef(hRefBay,  kBlue+1, 2);
  styleRef(hRefGold, kRed+1,  9);
  styleRef(hRefDir,  kGreen+2,7);

  // y-range robust
  double ymin = 1e99, ymax = 0;
  auto scanMinMax = [&](TH1D* h){
    if (!h) return;
    for(int i=1;i<=h->GetNbinsX();++i){
      double v=h->GetBinContent(i);
      if (v>0 && v<ymin) ymin=v;
      if (v>ymax) ymax=v;
    }
  };
  scanMinMax(hMeas); scanMinMax(hRefBay); scanMinMax(hRefGold); scanMinMax(hRefDir);
  if (!(ymin<1e98)) ymin = 1e-12;
  hMeas->SetMinimum(ymin*0.5);
  hMeas->SetMaximum(ymax*5.0);

  TLegend* leg = new TLegend(0.55,0.70,0.88,0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);
  leg->AddEntry(hMeas, "Measured (hMeas_used)", "l");
  if (hRefBay)  leg->AddEntry(hRefBay,  "Refold Bayes",  "l");
  if (hRefGold) leg->AddEntry(hRefGold, "Refold Gold",   "l");
  if (hRefDir)  leg->AddEntry(hRefDir,  "Refold Direct", "l");
  leg->Draw();
  gPad->GetListOfPrimitives()->Add(leg);
  gPad->Modified();
  gPad->Update();

  // ---- BOTTOM: ratios
  p2->cd();
  p2->SetGridy();

  TH1D* rBay  = (hRefBay  ? MakeRatio(hRefBay,  hMeas, "rBay")  : nullptr);
  TH1D* rGold = (hRefGold ? MakeRatio(hRefGold, hMeas, "rGold") : nullptr);
  TH1D* rDir  = (hRefDir  ? MakeRatio(hRefDir,  hMeas, "rDir")  : nullptr);

  // frame
  TH1D* frame = (TH1D*)hMeas->Clone("ratio_frame");
  frame->Reset();
  frame->SetTitle("");
  frame->GetYaxis()->SetTitle("Refold / Meas");
  frame->GetYaxis()->SetNdivisions(505);
  frame->GetYaxis()->SetTitleSize(0.10);
  frame->GetYaxis()->SetLabelSize(0.08);
  frame->GetYaxis()->SetTitleOffset(0.45);
  frame->GetXaxis()->SetTitle("E_{meas} [keV]");
  frame->GetXaxis()->SetTitleSize(0.12);
  frame->GetXaxis()->SetLabelSize(0.10);
  frame->SetMinimum(0.0);
  frame->SetMaximum(2.0);
  frame->Draw("AXIS");

  auto drawR = [&](TH1D* r, int col, int ls){
    if (!r) return;
    r->SetLineColor(col);
    r->SetLineWidth(2);
    r->SetLineStyle(ls);
    r->Draw("HIST SAME");
  };
  drawR(rBay,  kBlue+1, 2);
  drawR(rGold, kRed+1,  9);
  drawR(rDir,  kGreen+2,7);

  TLine* l1 = new TLine(hMeas->GetXaxis()->GetXmin(), 1.0,
                        hMeas->GetXaxis()->GetXmax(), 1.0);
  l1->SetLineStyle(2);
  l1->Draw("SAME");

  // save
  if (outPrefix && outPrefix[0]) {
    c->SaveAs(TString(outPrefix)+".png");
    c->SaveAs(TString(outPrefix)+".pdf");
  }

  delete rBay; delete rGold; delete rDir;
}

// ---------------------------
// Unfolded overlay + optional ratios to Bayes
// ---------------------------
static void DrawUnfoldedComparison(const char* cname,
                                  TH1D* hBay,
                                  TH1D* hGold,
                                  TH1D* hDir,
                                  const char* outPrefix,
                                  bool useLogY=true,
                                  bool doRatios=true)
{
  if (!hBay && !hGold && !hDir) return;

  if (!doRatios) {
    TCanvas* c = new TCanvas(cname, cname, 1100, 800);
    if (useLogY) c->SetLogy();
    TH1D* href = (hBay ? hBay : (hGold ? hGold : hDir));
    href->SetTitle("Unfolded spectra;E_{true} [keV];#gamma / fission (or /MeV)");
    href->Draw("HIST");
    if (hBay)  { hBay->SetLineColor(kBlue+1);  hBay->SetLineStyle(2);  hBay->SetLineWidth(2);  hBay->Draw("HIST SAME"); }
    if (hGold) { hGold->SetLineColor(kRed+1);  hGold->SetLineStyle(9);  hGold->SetLineWidth(2); hGold->Draw("HIST SAME"); }
    if (hDir)  { hDir->SetLineColor(kGreen+2); hDir->SetLineStyle(7);  hDir->SetLineWidth(2);  hDir->Draw("HIST SAME"); }

    TLegend* leg = new TLegend(0.55,0.70,0.88,0.88);
    leg->SetBorderSize(0); leg->SetFillStyle(0);
    if (hBay)  leg->AddEntry(hBay,  "Bayes",  "l");
    if (hGold) leg->AddEntry(hGold, "Gold",   "l");
    if (hDir)  leg->AddEntry(hDir,  "Direct", "l");
    leg->Draw();
    gPad->GetListOfPrimitives()->Add(leg);
    gPad->Modified();
    gPad->Update();
    if (outPrefix && outPrefix[0]) {
      c->SaveAs(TString(outPrefix)+".png");
      c->SaveAs(TString(outPrefix)+".pdf");
    }
    return;
  }

  // with ratio pads (Gold/Bayes, Direct/Bayes)
  TCanvas* c = new TCanvas(cname, cname, 1100, 900);
  TPad* p1 = new TPad(Form("%s_top", cname), "top", 0, 0.30, 1, 1.0);
  TPad* p2 = new TPad(Form("%s_bot", cname), "bot", 0, 0.00, 1, 0.30);
  p1->SetBottomMargin(0.02);
  p2->SetTopMargin(0.02);
  p2->SetBottomMargin(0.30);
  p1->Draw(); p2->Draw();

  p1->cd();
  if (useLogY) p1->SetLogy();

  TH1D* href = (hBay ? hBay : (hGold ? hGold : hDir));
  href->SetTitle("Unfolded spectra;E_{true} [keV];#gamma / fission (or /MeV)");
  href->Draw("HIST");
  if (hBay)  { hBay->SetLineColor(kBlue+1);  hBay->SetLineStyle(2);  hBay->SetLineWidth(2);  hBay->Draw("HIST SAME"); }
  if (hGold) { hGold->SetLineColor(kRed+1);  hGold->SetLineStyle(9);  hGold->SetLineWidth(2); hGold->Draw("HIST SAME"); }
  if (hDir)  { hDir->SetLineColor(kGreen+2); hDir->SetLineStyle(7);  hDir->SetLineWidth(2);  hDir->Draw("HIST SAME"); }

  TLegend* leg = new TLegend(0.55,0.70,0.88,0.88);
  leg->SetBorderSize(0); leg->SetFillStyle(0);
  if (hBay)  leg->AddEntry(hBay,  "Bayes",  "l");
  if (hGold) leg->AddEntry(hGold, "Gold",   "l");
  if (hDir)  leg->AddEntry(hDir,  "Direct", "l");
  leg->Draw();
  gPad->GetListOfPrimitives()->Add(leg);
  gPad->Modified();
  gPad->Update();
  p2->cd();
  p2->SetGridy();

  TH1D* rGold = (hBay && hGold) ? MakeRatio(hGold, hBay, "rGoldOverBayes") : nullptr;
  TH1D* rDir  = (hBay && hDir ) ? MakeRatio(hDir,  hBay, "rDirOverBayes")  : nullptr;

  TH1D* frame = (TH1D*)href->Clone("ratio_frame_unfold");
  frame->Reset();
  frame->SetTitle("");
  frame->GetYaxis()->SetTitle("Method / Bayes");
  frame->GetYaxis()->SetNdivisions(505);
  frame->GetYaxis()->SetTitleSize(0.10);
  frame->GetYaxis()->SetLabelSize(0.08);
  frame->GetYaxis()->SetTitleOffset(0.45);
  frame->GetXaxis()->SetTitle("E_{true} [keV]");
  frame->GetXaxis()->SetTitleSize(0.12);
  frame->GetXaxis()->SetLabelSize(0.10);
  frame->SetMinimum(0.0);
  //frame->SetMaximum(2 2.0);
  frame->Draw("AXIS");

  if (rGold) { rGold->SetLineColor(kRed+1);  rGold->SetLineStyle(9);  rGold->SetLineWidth(2); rGold->Draw("HIST SAME"); }
  if (rDir)  { rDir->SetLineColor(kGreen+2); rDir->SetLineStyle(7);  rDir->SetLineWidth(2); rDir->Draw("HIST SAME"); }

  TLine* l1 = new TLine(href->GetXaxis()->GetXmin(), 1.0,
                        href->GetXaxis()->GetXmax(), 1.0);
  l1->SetLineStyle(2);
  l1->Draw("SAME");

  if (outPrefix && outPrefix[0]) {
    c->SaveAs(TString(outPrefix)+".C");
    c->SaveAs(TString(outPrefix)+".png");
  }

  delete rGold;
  delete rDir;
}

// ============================================================
// MAIN SCAN: for each PARIS, produce comparison plots
// ============================================================
void ScanAndPlotAllPARIS(const char* unfoldFilePattern = "optionA_UnfoldCompare_PARIS%d.root",
                         const char* outDir = "scan_plots",
                         bool convertToPerMeV = true)
{
  gStyle->SetOptStat(0);
  gSystem->Exec(Form("mkdir -p %s", outDir));

  const std::vector<int> parisAngles = {50,70,90,110,130,235,262,278,305};

  for (int ang : parisAngles) {
    TString inFile = Form(unfoldFilePattern, ang);
    TFile* f = TFile::Open(inFile, "READ");
    if (!f || f->IsZombie()) {
      std::cerr << "[WARN] Cannot open " << inFile << "\n";
      continue;
    }

    TH1D* hMeas = dynamic_cast<TH1D*>(f->Get("hMeas_used"));
    TH1D* rBay  = dynamic_cast<TH1D*>(f->Get("hRefold_Bayes"));
    TH1D* rGold = dynamic_cast<TH1D*>(f->Get("hRefold_Gold"));
    TH1D* rDir  = dynamic_cast<TH1D*>(f->Get("hRefold_Direct"));

    TH1D* uBay  = dynamic_cast<TH1D*>(f->Get("hUnfold_Bayes"));
    TH1D* uGold = dynamic_cast<TH1D*>(f->Get("hUnfold_Gold"));
    TH1D* uDir  = dynamic_cast<TH1D*>(f->Get("hUnfold_Direct"));

    auto clone1 = [&](TH1D* h, const char* name)->TH1D*{
      if(!h) return nullptr;
      TH1D* c = (TH1D*)h->Clone(name);
      c->SetDirectory(nullptr);
      return c;
    };

    TH1D* hMeasC = clone1(hMeas, Form("hMeas_used_PARIS%d", ang));
    TH1D* rBayC  = clone1(rBay,  Form("hRefold_Bayes_PARIS%d", ang));
    TH1D* rGoldC = clone1(rGold, Form("hRefold_Gold_PARIS%d", ang));
    TH1D* rDirC  = clone1(rDir,  Form("hRefold_Direct_PARIS%d", ang));

    TH1D* uBayC  = clone1(uBay,  Form("hUnfold_Bayes_PARIS%d", ang));
    TH1D* uGoldC = clone1(uGold, Form("hUnfold_Gold_PARIS%d", ang));
    TH1D* uDirC  = clone1(uDir,  Form("hUnfold_Direct_PARIS%d", ang));

    if (convertToPerMeV) {
      ConvertToPerMeV(hMeasC);
      ConvertToPerMeV(rBayC);
      ConvertToPerMeV(rGoldC);
      ConvertToPerMeV(rDirC);
      ConvertToPerMeV(uBayC);
      ConvertToPerMeV(uGoldC);
      ConvertToPerMeV(uDirC);
    }

    TString out1 = Form("%s/PARIS%d_MeasVsRefold%s",
                        outDir, ang, (convertToPerMeV ? "_perMeV" : ""));
    TString out2 = Form("%s/PARIS%d_UnfoldedCompare%s",
                        outDir, ang, (convertToPerMeV ? "_perMeV" : ""));

    DrawMeasVsRefoldsWithRatios(Form("cMeasVsRefold_PARIS%d", ang),
                               hMeasC, rBayC, rGoldC, rDirC,
                               out1.Data(), true);

    DrawUnfoldedComparison(Form("cUnfolded_PARIS%d", ang),
                           uBayC, uGoldC, uDirC,
                           out2.Data(), true, true);

    delete hMeasC; delete rBayC; delete rGoldC; delete rDirC;
    delete uBayC; delete uGoldC; delete uDirC;

    f->Close();
    delete f;

    // cleanup canvases to avoid name collisions in ROOT interactive
    gROOT->GetListOfCanvases()->Delete();
  }
}