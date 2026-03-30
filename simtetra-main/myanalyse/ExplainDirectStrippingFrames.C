// ExplainDirectStrippingFrames.C
// --------------------------------------------
// Generate step-by-step explanatory frames for the two direct (stripping) methods:
//  - "Direct"        : DirectSpectralUnfold-style top-down subtraction (i=j diagonal)
//  - "Direct_THESIS" : thesis-style stripping using iDiag = FindBin(Etrue_center)
//
// Each step writes a 2x2 canvas:
//  (1) current residual ("spectre mère") with treated bin highlighted
//  (2) response column for the treated true bin
//  (3) overlay: residual vs subtraction component
//  (4) residual after subtraction
//
// Typical usage (ROOT):
//   root -l
//   .L ExplainDirectStrippingFrames.C+
//   ExplainDirectStrippingFrames_All(
//     "response_matricies_minus318.root", "hResp_PARIS235_smeared",
//     "Normalized_Res0508_promptsumEvents_PARIS_january.root", "norm_sum_Res11keVGamma_PARIS235_perFission",
//     "frames_PARIS235",
//     /*maxSteps=*/200,
//     /*useLogY=*/true,
//     /*nFissions=*/1.0
//   );
//
// Then build a video from frames:
//   bash MakeVideoFromFrames.sh frames_PARIS235 Direct
//   bash MakeVideoFromFrames.sh frames_PARIS235 Direct_THESIS

#include <TFile.h>
#include <TH1.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TPad.h>
#include <TLegend.h>
#include <TAxis.h>
#include <TArrayD.h>
#include <TString.h>
#include <TSystem.h>
#include <TLine.h>
#include <TBox.h>
#include <TLatex.h>
#include <TStyle.h>

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

static void ConfigureHistAxesForLogY(TH1* h, bool useLogY)
{
  if (!h) return;
  if (!useLogY) {
    h->SetMinimum(0.0);
    return;
  }

  double ymax = h->GetMaximum();
  if (!std::isfinite(ymax) || ymax <= 0.0) ymax = 1.0;

  h->SetMaximum(ymax * 1.20);
  h->SetMinimum(ymax * 1e-6);
}

static void ConfigurePadLogY(bool useLogY)
{
  if (useLogY) gPad->SetLogy(true);
}

static double HistMaxPositive(const TH1* h)
{
  if (!h) return 0.0;
  double ymax = 0.0;
  for (int i = 1; i <= h->GetNbinsX(); ++i) {
    const double v = h->GetBinContent(i);
    if (std::isfinite(v) && v > ymax) ymax = v;
  }
  return ymax;
}

static double HistMinPositiveNonZero(const TH1* h)
{
  if (!h) return 0.0;
  double ymin = 0.0;
  for (int i = 1; i <= h->GetNbinsX(); ++i) {
    const double v = h->GetBinContent(i);
    if (!std::isfinite(v) || v <= 0.0) continue;
    if (ymin == 0.0 || v < ymin) ymin = v;
  }
  return ymin;
}

static void ConfigureOverlayAxesForLogY(TH1* hBase, const TH1* hOther, bool useLogY)
{
  if (!hBase) return;
  if (!useLogY) {
    const double ymax = std::max(HistMaxPositive(hBase), HistMaxPositive(hOther));
    hBase->SetMinimum(0.0);
    hBase->SetMaximum((ymax > 0.0) ? ymax * 1.20 : 1.0);
    return;
  }

  const double ymax = std::max(HistMaxPositive(hBase), HistMaxPositive(hOther));
  double ymin = 0.0;
  {
    const double a = HistMinPositiveNonZero(hBase);
    const double b = HistMinPositiveNonZero(hOther);
    if (a > 0.0 && b > 0.0) ymin = std::min(a, b);
    else ymin = (a > 0.0) ? a : b;
  }

  double yMaxUse = (std::isfinite(ymax) && ymax > 0.0) ? ymax : 1.0;
  double yMinUse = (std::isfinite(ymin) && ymin > 0.0) ? ymin * 0.5 : yMaxUse * 1e-12;
  if (yMinUse <= 0.0) yMinUse = yMaxUse * 1e-12;
  if (yMinUse >= yMaxUse) yMinUse = yMaxUse * 1e-6;

  hBase->SetMaximum(yMaxUse * 1.20);
  hBase->SetMinimum(yMinUse);
}

static TH2D* CropResponseMatrixX(const TH2D* hResp, int nXuse, const char* newName)
{
  if (!hResp) return nullptr;
  const int nX = hResp->GetNbinsX();
  const int nY = hResp->GetNbinsY();
  if (nXuse <= 0) return nullptr;
  if (nXuse > nX) nXuse = nX;

  const TAxis* axX = hResp->GetXaxis();
  const TAxis* axY = hResp->GetYaxis();

  std::vector<double> xedges;
  xedges.reserve(nXuse + 1);
  xedges.push_back(axX->GetBinLowEdge(1));
  for (int i = 1; i <= nXuse; ++i) xedges.push_back(axX->GetBinUpEdge(i));

  std::vector<double> yedges;
  yedges.reserve(nY + 1);
  yedges.push_back(axY->GetBinLowEdge(1));
  for (int j = 1; j <= nY; ++j) yedges.push_back(axY->GetBinUpEdge(j));

  TH2D* h = new TH2D(newName, hResp->GetTitle(),
                     nXuse, xedges.data(),
                     nY,    yedges.data());
  h->SetDirectory(nullptr);

  for (int i = 1; i <= nXuse; ++i) {
    for (int j = 1; j <= nY; ++j) {
      h->SetBinContent(i, j, hResp->GetBinContent(i, j));
      h->SetBinError  (i, j, hResp->GetBinError(i, j));
    }
  }
  return h;
}

static TH1D* MakeAxisCloneLikeMeas(const TH1* hMeas, const char* name, const char* title)
{
  if (!hMeas) return nullptr;
  const TAxis* ax = hMeas->GetXaxis();
  const int nb = ax->GetNbins();
  TH1D* h = nullptr;
  if (const TArrayD* xb = ax->GetXbins(); xb && xb->GetSize() == nb + 1) {
    h = new TH1D(name, title, nb, xb->GetArray());
  } else {
    h = new TH1D(name, title, nb, ax->GetXmin(), ax->GetXmax());
  }
  h->SetDirectory(nullptr);
  h->Reset();
  return h;
}

static void FillFromVector(TH1D* h, const std::vector<double>& v)
{
  if (!h) return;
  const int nb = h->GetNbinsX();
  for (int i = 1; i <= nb; ++i) {
    const double val = (i < (int)v.size()) ? v[i] : 0.0;
    h->SetBinContent(i, val);
  }
}

static void DrawHighlightBin(const TH1* h, int bin, int color = kOrange + 7)
{
  if (!h) return;
  if (bin < 1 || bin > h->GetNbinsX()) return;

  const double x1 = h->GetXaxis()->GetBinLowEdge(bin);
  const double x2 = h->GetXaxis()->GetBinUpEdge(bin);
  const double ymax = std::max(1e-12, h->GetMaximum());

  TBox* box = new TBox(x1, 0.0, x2, 1.05 * ymax);
  box->SetFillColorAlpha(color, 0.25);
  box->SetLineColor(color);
  box->SetLineWidth(2);
  box->Draw("same");
}

static void DrawStepStamp(const char* methodTag, int stepIdx, int trueBin, double EtrueCenter)
{
  TLatex lat;
  lat.SetNDC(true);
  lat.SetTextSize(0.04);
  lat.SetTextFont(42);
  lat.DrawLatex(0.12, 0.92, Form("%s | step=%d | true bin=%d | E_{true}~%.1f", methodTag, stepIdx, trueBin, EtrueCenter));
}

static bool EnsureDir(const char* outDir)
{
  if (!outDir || !outDir[0]) return false;
  if (gSystem->AccessPathName(outDir) == false) return true;
  return (gSystem->mkdir(outDir, true) == 0);
}

// --- THESIS regularized diagonal (3 bins) ---
static double GetRdiagRegularized_3bins(const TH2D* hResp, int iDiag, int jTrue, bool regularize3bins, double eps=1e-15)
{
  if (!hResp) return 0.0;
  double Rdiag = hResp->GetBinContent(iDiag, jTrue);
  if (!regularize3bins) return Rdiag;
  if (Rdiag > eps) return Rdiag;

  double s = 0.0;
  int n = 0;
  for (int di = -1; di <= +1; ++di) {
    int ii = iDiag + di;
    if (ii < 1 || ii > hResp->GetNbinsX()) continue;
    double v = hResp->GetBinContent(ii, jTrue);
    if (v > eps) {
      s += v;
      n++;
    }
  }
  if (n > 0) return s / n;
  return Rdiag;
}

static void SaveFrame(TCanvas* c, const char* outDir, const char* methodTag, int frameIdx)
{
  if (!c) return;
  if (!EnsureDir(outDir)) {
    std::cerr << "[ExplainDirectStrippingFrames] ERROR: cannot create outDir=" << outDir << "\n";
    return;
  }
  c->SaveAs(Form("%s/%s_%04d.png", outDir, methodTag, frameIdx));
  c->SaveAs(Form("%s/%s_%04d.C",   outDir, methodTag, frameIdx));
}

// ------------------------------------------------------------
// Explain frames for DirectSpectralUnfold-style stripping.
// ------------------------------------------------------------
void ExplainDirectStrippingFrames_Direct(const TH1* hMeasIn,
                                        const TH2D* hRespIn,
                                        const char* outDir = "frames_direct",
                                        bool enforcePos = true,
                                        bool verbose = true,
                                        bool recursiveDiagScale = false,
                                        int maxSteps = -1,
                                        bool useLogY = true,
                                        double nFissions = 1.0)
{
  if (!hMeasIn || !hRespIn) {
    std::cerr << "[ExplainDirectStrippingFrames_Direct] ERROR: null input.\n";
    return;
  }

  const double measScale = (nFissions > 0.0) ? (1.0 / nFissions) : 1.0;
  const char* yTitle = (std::fabs(measScale - 1.0) < 1e-12) ? "Counts" : "Counts / fission";

  const int nMeas = hMeasIn->GetNbinsX();
  const int nRespX = hRespIn->GetNbinsX();
  const int nTrue = hRespIn->GetNbinsY();

  std::unique_ptr<TH2D> hRespCrop;
  const TH2D* hResp = hRespIn;
  if (nRespX != nMeas) {
    if (verbose) {
      std::cout << "[ExplainDirectStrippingFrames_Direct] Cropping response X from " << nRespX
                << " to " << nMeas << " bins (to match measured).\n";
    }
    hRespCrop.reset(CropResponseMatrixX(hRespIn, nMeas, "hResp_Xcropped_explain"));
    if (!hRespCrop) {
      std::cerr << "[ExplainDirectStrippingFrames_Direct] ERROR: crop failed.\n";
      return;
    }
    hResp = hRespCrop.get();
  }

  const int N = std::min(hResp->GetNbinsX(), hResp->GetNbinsY());

  // Copy measured into residual source (1..N)
  std::vector<double> source(N + 1, 0.0);
  for (int i = 1; i <= N; ++i) source[i] = std::max(0.0, hMeasIn->GetBinContent(i) * measScale);

  // Build A(i,j)
  std::vector<std::vector<double>> A(N + 1, std::vector<double>(N + 1, 0.0));
  for (int j = 1; j <= N; ++j) {
    for (int i = 1; i <= N; ++i) {
      double v = hResp->GetBinContent(i, j);
      if (v < 0.0) v = 0.0;
      A[i][j] = v;
    }
  }

  // Optional recursive diagonal scaling (same idea as in DirectSpectralUnfold.C)
  if (recursiveDiagScale) {
    const double eps = 1e-15;
    std::vector<double> r = source;
    for (int j = N; j >= 1; --j) {
      const double Ajj = A[j][j];
      if (Ajj <= eps) continue;
      double sj = r[j] / Ajj;
      if (!std::isfinite(sj) || sj < 0.0) sj = 0.0;

      for (int i = 1; i <= j; ++i) {
        r[i] -= sj * A[i][j];
        if (enforcePos && r[i] < 0.0) r[i] = 0.0;
      }
      for (int i = 1; i <= N; ++i) A[i][j] *= sj;
    }
  }

  std::unique_ptr<TH1D> hResBefore(MakeAxisCloneLikeMeas(hMeasIn, "hResBefore", Form("Residual before subtraction;E_{meas};%s", yTitle)));
  std::unique_ptr<TH1D> hResAfter (MakeAxisCloneLikeMeas(hMeasIn, "hResAfter",  Form("Residual after subtraction;E_{meas};%s", yTitle)));

  int frame = 0;
  int step = 0;
  const double epsCut = 1e-12;

  for (int i = N; i >= 1; --i) {
    if (maxSteps > 0 && step >= maxSteps) break;

    const int trueBin = i;
    const double Etrue = hResp->GetYaxis()->GetBinCenter(trueBin);

    // Skip steps with no residual at the treated measured bin
    const double Si = source[i];
    if (Si <= 0.0) continue;

    const double Adiag = A[i][i];
    if (Adiag <= 0.0) continue;

    const double f = std::max(0.0, Si / Adiag);

    // Build response column histogram (meas axis) and scaled component
    std::unique_ptr<TH1D> hColRaw(hResp->ProjectionX(Form("hColRaw_%d", trueBin), trueBin, trueBin));
    hColRaw->SetDirectory(nullptr);
    std::unique_ptr<TH1D> hColScaled((TH1D*)hColRaw->Clone(Form("hColScaled_%d", trueBin)));
    hColScaled->SetDirectory(nullptr);
    hColScaled->Scale(f);

    // Fill BEFORE residual
    FillFromVector(hResBefore.get(), source);

    // Apply subtraction to get AFTER residual
    std::vector<double> after = source;
    for (int j = 1; j <= i; ++j) {
      double newv = after[j] - f * A[j][i];
      if (enforcePos && newv < epsCut) newv = 0.0;
      after[j] = newv;
    }
    FillFromVector(hResAfter.get(), after);

    // Plot 2x2
    TCanvas* c = new TCanvas(Form("c_direct_%d", frame), "Direct stripping step", 1200, 850);
    c->Divide(2, 2);

    // (1) mother residual
    c->cd(1);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResBeforePad1((TH1D*)hResBefore->Clone(Form("hResBefore_pad1_%d", frame)));
    hResBeforePad1->SetDirectory(nullptr);
    hResBeforePad1->SetLineColor(kBlack);
    hResBeforePad1->SetLineWidth(2);
    hResBeforePad1->SetTitle(Form("Residual BEFORE;E_{meas};%s", yTitle));
    ConfigureHistAxesForLogY(hResBeforePad1.get(), useLogY);
    hResBeforePad1->Draw("hist");
    DrawHighlightBin(hResBeforePad1.get(), i);
    DrawStepStamp("Direct", step, trueBin, Etrue);

    // (2) response column
    c->cd(2);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    hColRaw->SetLineColor(kBlue + 1);
    hColRaw->SetLineWidth(2);
    hColRaw->SetTitle(Form("Response column (true bin=%d);E_{meas};R(i,%d)", trueBin, trueBin));
    ConfigureHistAxesForLogY(hColRaw.get(), useLogY);
    hColRaw->Draw("hist");
    {
      TLatex lat;
      lat.SetNDC(true);
      lat.SetTextFont(42);
      lat.SetTextSize(0.04);
      lat.DrawLatex(0.15, 0.85, Form("f = residual[%d]/A(%d,%d) = %.3g", i, i, i, f));
    }

    // (3) subtraction overlay
    c->cd(3);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResBeforePad3((TH1D*)hResBefore->Clone(Form("hResBefore_pad3_%d", frame)));
    hResBeforePad3->SetDirectory(nullptr);
    hResBeforePad3->SetLineColor(kBlack);
    hResBeforePad3->SetLineWidth(2);
    hResBeforePad3->SetTitle(Form("Subtraction component;E_{meas};%s", yTitle));
    ConfigureOverlayAxesForLogY(hResBeforePad3.get(), hColScaled.get(), useLogY);
    hResBeforePad3->Draw("hist");
    hColScaled->SetLineColor(kRed + 1);
    hColScaled->SetLineWidth(2);
    hColScaled->Draw("hist same");
    {
      TLegend* leg = new TLegend(0.55, 0.72, 0.88, 0.88);
      leg->SetBorderSize(0);
      leg->AddEntry(hResBeforePad3.get(), "Residual before", "l");
      leg->AddEntry(hColScaled.get(),  "Component to subtract", "l");
      leg->Draw();
    }

    // (4) residual after
    c->cd(4);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResAfterPad4((TH1D*)hResAfter->Clone(Form("hResAfter_pad4_%d", frame)));
    hResAfterPad4->SetDirectory(nullptr);
    hResAfterPad4->SetLineColor(kBlack);
    hResAfterPad4->SetLineWidth(2);
    hResAfterPad4->SetTitle(Form("Residual AFTER;E_{meas};%s", yTitle));
    ConfigureHistAxesForLogY(hResAfterPad4.get(), useLogY);
    hResAfterPad4->Draw("hist");
    DrawHighlightBin(hResAfterPad4.get(), i);

    SaveFrame(c, outDir, "Direct", frame);
    delete c;

    // commit subtraction
    source.swap(after);
    frame++;
    step++;
  }

  if (verbose) {
    std::cout << "[ExplainDirectStrippingFrames_Direct] Wrote " << frame << " frames into " << outDir << "\n";
  }
}

// ------------------------------------------------------------
// Explain frames for thesis-style stripping.
// ------------------------------------------------------------
void ExplainDirectStrippingFrames_Direct_THESIS(const TH1* hMeasIn,
                                               const TH2D* hRespIn,
                                               const char* outDir = "frames_direct_thesis",
                                               bool enforcePos = true,
                                               bool verbose = true,
                                               bool regularize3bins = true,
                                               int maxSteps = -1,
                                               bool useLogY = true,
                                               double nFissions = 1.0)
{
  if (!hMeasIn || !hRespIn) {
    std::cerr << "[ExplainDirectStrippingFrames_Direct_THESIS] ERROR: null input.\n";
    return;
  }

  const double measScale = (nFissions > 0.0) ? (1.0 / nFissions) : 1.0;
  const char* yTitle = (std::fabs(measScale - 1.0) < 1e-12) ? "Counts" : "Counts / fission";

  const int nMeas = hMeasIn->GetNbinsX();
  const int nRespX = hRespIn->GetNbinsX();

  std::unique_ptr<TH2D> hRespCrop;
  const TH2D* hResp = hRespIn;
  if (nRespX != nMeas) {
    if (verbose) {
      std::cout << "[ExplainDirectStrippingFrames_Direct_THESIS] Cropping response X from " << nRespX
                << " to " << nMeas << " bins (to match measured).\n";
    }
    hRespCrop.reset(CropResponseMatrixX(hRespIn, nMeas, "hResp_Xcropped_explain_thesis"));
    if (!hRespCrop) {
      std::cerr << "[ExplainDirectStrippingFrames_Direct_THESIS] ERROR: crop failed.\n";
      return;
    }
    hResp = hRespCrop.get();
  }

  const TAxis* axX = hResp->GetXaxis();
  const TAxis* axY = hResp->GetYaxis();
  const int nX = hResp->GetNbinsX();
  const int nY = hResp->GetNbinsY();

  // Build measured vector g_i
  std::vector<double> g(nX + 1, 0.0);
  for (int i = 1; i <= nX; ++i) g[i] = std::max(0.0, hMeasIn->GetBinContent(i) * measScale);

  // Background accumulator g_bg
  std::vector<double> gbg(nX + 1, 0.0);

  std::unique_ptr<TH1D> hResBefore(MakeAxisCloneLikeMeas(hMeasIn, "hResBeforeTh", Form("Residual before;E_{meas};%s", yTitle)));
  std::unique_ptr<TH1D> hResAfter (MakeAxisCloneLikeMeas(hMeasIn, "hResAfterTh",  Form("Residual after;E_{meas};%s", yTitle)));

  const double eps = 1e-15;
  int frame = 0;
  int step = 0;

  for (int jTrue = nY; jTrue >= 1; --jTrue) {
    if (maxSteps > 0 && step >= maxSteps) break;

    const double Etrue = axY->GetBinCenter(jTrue);

    int iDiag = axX->FindBin(Etrue);
    if (iDiag < 1) iDiag = 1;
    if (iDiag > nX) iDiag = nX;

    const double residAtDiag = std::max(0.0, g[iDiag] - gbg[iDiag]);
    const double Rdiag = GetRdiagRegularized_3bins(hResp, iDiag, jTrue, regularize3bins, eps);
    if (Rdiag <= eps) continue;

    double f = residAtDiag / Rdiag;
    if (!std::isfinite(f) || f < 0.0) f = 0.0;

    // mother residual: r_i = g_i - gbg_i
    std::vector<double> rBefore(nX + 1, 0.0);
    for (int i = 1; i <= nX; ++i) {
      double r = g[i] - gbg[i];
      if (enforcePos && r < 0.0) r = 0.0;
      rBefore[i] = r;
    }
    FillFromVector(hResBefore.get(), rBefore);

    // response column and scaled component
    std::unique_ptr<TH1D> hColRaw(hResp->ProjectionX(Form("hColRawTh_%d", jTrue), jTrue, jTrue));
    hColRaw->SetDirectory(nullptr);
    std::unique_ptr<TH1D> hColScaled((TH1D*)hColRaw->Clone(Form("hColScaledTh_%d", jTrue)));
    hColScaled->SetDirectory(nullptr);
    hColScaled->Scale(f);

    // after: gbg <- gbg + col*f
    std::vector<double> gbgAfter = gbg;
    for (int i = 1; i <= nX; ++i) {
      double Rij = hResp->GetBinContent(i, jTrue);
      if (Rij < 0.0) Rij = 0.0;
      gbgAfter[i] += Rij * f;
    }
    std::vector<double> rAfter(nX + 1, 0.0);
    for (int i = 1; i <= nX; ++i) {
      double r = g[i] - gbgAfter[i];
      if (enforcePos && r < 0.0) r = 0.0;
      rAfter[i] = r;
    }
    FillFromVector(hResAfter.get(), rAfter);

    // Plot 2x2
    TCanvas* c = new TCanvas(Form("c_thesis_%d", frame), "Direct_THESIS stripping step", 1200, 850);
    c->Divide(2, 2);

    c->cd(1);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResBeforePad1((TH1D*)hResBefore->Clone(Form("hResBeforeTh_pad1_%d", frame)));
    hResBeforePad1->SetDirectory(nullptr);
    hResBeforePad1->SetLineColor(kBlack);
    hResBeforePad1->SetLineWidth(2);
    hResBeforePad1->SetTitle(Form("Residual BEFORE;E_{meas};%s", yTitle));
    ConfigureHistAxesForLogY(hResBeforePad1.get(), useLogY);
    hResBeforePad1->Draw("hist");
    DrawHighlightBin(hResBeforePad1.get(), iDiag);
    DrawStepStamp("Direct_THESIS", step, jTrue, Etrue);

    c->cd(2);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    hColRaw->SetLineColor(kBlue + 1);
    hColRaw->SetLineWidth(2);
    hColRaw->SetTitle(Form("Response column (true bin=%d);E_{meas};R(i,%d)", jTrue, jTrue));
    ConfigureHistAxesForLogY(hColRaw.get(), useLogY);
    hColRaw->Draw("hist");
    {
      TLatex lat;
      lat.SetNDC(true);
      lat.SetTextFont(42);
      lat.SetTextSize(0.04);
      lat.DrawLatex(0.15, 0.85, Form("iDiag=FindBin(Etrue)= %d", iDiag));
      lat.DrawLatex(0.15, 0.80, Form("resid(diag)=%.3g  Rdiag=%.3g  => f=%.3g", residAtDiag, Rdiag, f));
      lat.DrawLatex(0.15, 0.75, Form("regularize3bins=%s", regularize3bins ? "YES" : "NO"));
    }

    c->cd(3);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResBeforePad3((TH1D*)hResBefore->Clone(Form("hResBeforeTh_pad3_%d", frame)));
    hResBeforePad3->SetDirectory(nullptr);
    hResBeforePad3->SetLineColor(kBlack);
    hResBeforePad3->SetLineWidth(2);
    hResBeforePad3->SetTitle(Form("Subtraction component;E_{meas};%s", yTitle));
    ConfigureOverlayAxesForLogY(hResBeforePad3.get(), hColScaled.get(), useLogY);
    hResBeforePad3->Draw("hist");
    hColScaled->SetLineColor(kRed + 1);
    hColScaled->SetLineWidth(2);
    hColScaled->Draw("hist same");
    {
      TLegend* leg = new TLegend(0.55, 0.72, 0.88, 0.88);
      leg->SetBorderSize(0);
      leg->AddEntry(hResBeforePad3.get(), "Residual before", "l");
      leg->AddEntry(hColScaled.get(),  "Component to subtract", "l");
      leg->Draw();
    }

    c->cd(4);
    ConfigurePadLogY(useLogY);
    gPad->SetGrid();
    std::unique_ptr<TH1D> hResAfterPad4((TH1D*)hResAfter->Clone(Form("hResAfterTh_pad4_%d", frame)));
    hResAfterPad4->SetDirectory(nullptr);
    hResAfterPad4->SetLineColor(kBlack);
    hResAfterPad4->SetLineWidth(2);
    hResAfterPad4->SetTitle(Form("Residual AFTER;E_{meas};%s", yTitle));
    ConfigureHistAxesForLogY(hResAfterPad4.get(), useLogY);
    hResAfterPad4->Draw("hist");
    DrawHighlightBin(hResAfterPad4.get(), iDiag);

    SaveFrame(c, outDir, "Direct_THESIS", frame);
    delete c;

    // commit
    gbg.swap(gbgAfter);
    frame++;
    step++;
  }

  if (verbose) {
    std::cout << "[ExplainDirectStrippingFrames_Direct_THESIS] Wrote " << frame << " frames into " << outDir << "\n";
  }
}

// ------------------------------------------------------------
// File-based convenience wrappers.
// ------------------------------------------------------------
static TH1D* GetTH1D(TFile& f, const char* name)
{
  if (!name || !name[0]) return nullptr;
  TH1* h = nullptr;
  f.GetObject(name, h);
  if (!h) return nullptr;
  if (auto* h1 = dynamic_cast<TH1D*>(h)) {
    auto* hc = (TH1D*)h1->Clone(Form("%s_clone", name));
    hc->SetDirectory(nullptr);
    return hc;
  }
  // Accept TH1F/TH1 etc.
  auto* hc = (TH1D*)h->Clone(Form("%s_clone", name));
  hc->SetDirectory(nullptr);
  return hc;
}

static TH2D* GetTH2D(TFile& f, const char* name)
{
  if (!name || !name[0]) return nullptr;
  TH2* h = nullptr;
  f.GetObject(name, h);
  if (!h) return nullptr;
  if (auto* h2 = dynamic_cast<TH2D*>(h)) {
    auto* hc = (TH2D*)h2->Clone(Form("%s_clone", name));
    hc->SetDirectory(nullptr);
    return hc;
  }
  auto* hc = (TH2D*)h->Clone(Form("%s_clone", name));
  hc->SetDirectory(nullptr);
  return hc;
}

void ExplainDirectStrippingFrames_All(const char* responseFile,
                                     const char* hRespName,
                                     const char* dataFile,
                                     const char* hMeasName,
                                     const char* outDirBase = "frames_explain",
                                     int maxSteps = 200,
                                     bool useLogY = true,
                                     double nFissions = 1926593664.0)
{
  if (!responseFile || !hRespName || !dataFile || !hMeasName) {
    std::cerr << "[ExplainDirectStrippingFrames_All] ERROR: missing args.\n";
    return;
  }

  TFile fR(responseFile, "READ");
  if (fR.IsZombie()) {
    std::cerr << "[ExplainDirectStrippingFrames_All] ERROR: cannot open responseFile=" << responseFile << "\n";
    return;
  }

  TFile fD(dataFile, "READ");
  if (fD.IsZombie()) {
    std::cerr << "[ExplainDirectStrippingFrames_All] ERROR: cannot open dataFile=" << dataFile << "\n";
    return;
  }

  std::unique_ptr<TH2D> hResp(GetTH2D(fR, hRespName));
  std::unique_ptr<TH1D> hMeas(GetTH1D(fD, hMeasName));
  if (!hResp || !hMeas) {
    std::cerr << "[ExplainDirectStrippingFrames_All] ERROR: cannot load hResp/hMeas.\n";
    std::cerr << "  hRespName=" << hRespName << "\n";
    std::cerr << "  hMeasName=" << hMeasName << "\n";
    return;
  }

  TString outDirDirect = TString(outDirBase) + "/Direct";
  TString outDirThesis = TString(outDirBase) + "/Direct_THESIS";

  gStyle->SetOptStat(0);

  ExplainDirectStrippingFrames_Direct(hMeas.get(), hResp.get(), outDirDirect.Data(), true, true, false, maxSteps, useLogY, nFissions);
  ExplainDirectStrippingFrames_Direct_THESIS(hMeas.get(), hResp.get(), outDirThesis.Data(), true, true, true, maxSteps, useLogY, nFissions);
}
