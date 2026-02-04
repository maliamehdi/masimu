// DirectSpectralUnfold_THESIS.C
// --------------------------------------------
// "Bin-by-bin / stripping" consistent with LQiang thesis Eq.(4.11):
//   f_j = (g_iDiag - g_bg,iDiag) / R(iDiag, j)
//
// Convention:
//   hResp: TH2D with X = E_meas (i), Y = E_true (j)
//   hResp(i,j) = R_ij = N_ij / Ngen(j)   (eff included)
//
// IMPORTANT for Direct:
//   - We use a diagonal mapping iDiag = FindBin(Etrue_center_j) on measured axis.
//   - If diagonal is tiny, we can "regularize" by averaging over 3 measured bins:
//       iDiag-1, iDiag, iDiag+1   (this is your "3 bins" option)
//
// Outputs:
//   - hTrue: unfolded spectrum on TRUE axis
//   - hBkg_Direct: accumulated background on measured axis
//   - hResidual_Direct: residual g - bkg (floored at 0 if enforcePos)
//   - hRefold_Direct_THESIS: refold check (R * f)

#include "TH1.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TAxis.h"
#include "TArrayD.h"
#include "TMath.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

static double GetRdiagRegularized_3bins(const TH2D* hResp,
                                       int iDiag, int jTrue,
                                       bool regularize3bins,
                                       double eps=1e-15)
{
  double Rdiag = hResp->GetBinContent(iDiag, jTrue);
  if (!regularize3bins) return Rdiag;

  // If diagonal is too small, try local average in measured axis around iDiag
  if (Rdiag > eps) return Rdiag;

  double s = 0.0;
  int n = 0;
  for (int di = -1; di <= +1; ++di) { // 3 bins: iDiag-1, iDiag, iDiag+1
    int ii = iDiag + di;
    if (ii < 1 || ii > hResp->GetNbinsX()) continue;
    double v = hResp->GetBinContent(ii, jTrue);
    if (v > eps) { s += v; n++; }
  }
  if (n > 0) return s / n;
  return Rdiag; // still ~0
}

TH1D* DirectSpectralUnfold_THESIS(const TH1*  hMeas,
                                 const TH2D* hResp,
                                 const char* nameOut = "hUnfold_Direct_THESIS",
                                 bool enforcePos = true,
                                 bool verbose    = true,
                                 bool regularize3bins = true,
                                 TH1D** hBkgOut = nullptr,
                                 TH1D** hResidualOut = nullptr,
                                 TH1D** hRefoldOut = nullptr)
{
  if (!hMeas || !hResp) {
    std::cerr << "[Direct_THESIS] ERROR: null input.\n";
    return nullptr;
  }

  const TAxis* axX = hResp->GetXaxis(); // meas
  const TAxis* axY = hResp->GetYaxis(); // true

  const int nX = hResp->GetNbinsX();
  const int nY = hResp->GetNbinsY();

  if (hMeas->GetNbinsX() != nX) {
    std::cerr << "[Direct_THESIS] ERROR: hMeas nbinsX=" << hMeas->GetNbinsX()
              << " != hResp nbinsX=" << nX << "\n";
    return nullptr;
  }

  // Output TRUE spectrum (same binning as Y axis)
  TH1D* hTrue = nullptr;
  if (const TArrayD* yb = axY->GetXbins(); yb && yb->GetSize() == nY+1) {
    hTrue = new TH1D(nameOut, "Direct unfolded (thesis stripping);E_{true};Counts", nY, yb->GetArray());
  } else {
    hTrue = new TH1D(nameOut, "Direct unfolded (thesis stripping);E_{true};Counts", nY, axY->GetXmin(), axY->GetXmax());
  }
  hTrue->SetDirectory(nullptr);
  hTrue->Reset();

  // Build measured vector g_i
  std::vector<double> g(nX+1, 0.0);
  double sumG = 0.0;
  for (int i=1; i<=nX; ++i) {
    g[i] = std::max(0.0, hMeas->GetBinContent(i));
    sumG += g[i];
  }

  // Background accumulator g_bg on measured axis
  std::vector<double> gbg(nX+1, 0.0);

  // Optional histograms for debug/output
  TH1D* hBkg = nullptr;
  TH1D* hRes = nullptr;

  if (hBkgOut || hResidualOut) {
    const TArrayD* xb = axX->GetXbins();
    if (xb && xb->GetSize() == nX+1) {
      hBkg = new TH1D("hBkg_Direct", "Accumulated background;E_{meas};Counts", nX, xb->GetArray());
      hRes = new TH1D("hResidual_Direct", "Residual g - bkg;E_{meas};Counts", nX, xb->GetArray());
    } else {
      hBkg = new TH1D("hBkg_Direct", "Accumulated background;E_{meas};Counts", nX, axX->GetXmin(), axX->GetXmax());
      hRes = new TH1D("hResidual_Direct", "Residual g - bkg;E_{meas};Counts", nX, axX->GetXmin(), axX->GetXmax());
    }
    hBkg->SetDirectory(nullptr);
    hRes->SetDirectory(nullptr);
    hBkg->Reset();
    hRes->Reset();
  }

  const double eps = 1e-15;

  if (verbose) {
    std::cout << "[Direct_THESIS] Start stripping: nX=" << nX << " nY=" << nY
              << " regularize3bins=" << (regularize3bins?"YES":"NO") << "\n";
    std::cout << "[Direct_THESIS] Σg=" << sumG << "\n";
  }

  // ------------------------------------------------------------
  // Stripping from high true energy to low
  // ------------------------------------------------------------
  for (int j = nY; j >= 1; --j) {

    const double Etrue_c = axY->GetBinCenter(j);

    // mapping: photopeak should be near Etrue_center on measured axis
    int iDiag = axX->FindBin(Etrue_c);
    if (iDiag < 1) iDiag = 1;
    if (iDiag > nX) iDiag = nX;

    double resid = g[iDiag] - gbg[iDiag];
    if (enforcePos && resid < 0) resid = 0.0;

    double Rdiag = GetRdiagRegularized_3bins(hResp, iDiag, j, regularize3bins, eps);

    if (Rdiag <= eps) {
      if (verbose && (j==nY || j==1 || (j%20==0))) {
        std::cout << "[Direct_THESIS] j=" << j
                  << " Etrue~" << Etrue_c
                  << " iDiag=" << iDiag
                  << " resid=" << resid
                  << " Rdiag~0 => skip\n";
      }
      continue;
    }

    double f = resid / Rdiag;
    if (!std::isfinite(f) || f < 0) f = 0.0;
    if (enforcePos && f < 0) f = 0.0;

    hTrue->SetBinContent(j, f);

    // update background for ALL measured bins: gbg[i] += R(i,j) * f
    for (int i = 1; i <= nX; ++i) {
      double Rij = hResp->GetBinContent(i, j);
      if (Rij < 0) Rij = 0.0;
      gbg[i] += Rij * f;
    }

    if (hBkg) {
      for (int i=1; i<=nX; ++i) hBkg->SetBinContent(i, gbg[i]);
      for (int i=1; i<=nX; ++i) {
        double r = g[i] - gbg[i];
        if (enforcePos && r < 0) r = 0.0;
        hRes->SetBinContent(i, r);
      }
    }

    if (verbose && (j==nY || j==nY-1 || j==1 || (j%20==0))) {
      std::cout << "[Direct_THESIS] j=" << j
                << " Etrue~" << Etrue_c
                << " iDiag=" << iDiag
                << " g=" << g[iDiag]
                << " bkg=" << gbg[iDiag]
                << " resid=" << resid
                << " Rdiag=" << Rdiag
                << " => f=" << f << "\n";
    }
  }

  // ------------------------------------------------------------
  // Refold check: g'_i = Σ_j R_ij * f_j
  // ------------------------------------------------------------
  TH1D* hRef = nullptr;
  {
    const TArrayD* xb = axX->GetXbins();
    if (xb && xb->GetSize() == nX+1) {
      hRef = new TH1D("hRefold_Direct_THESIS", "Refolded from Direct_THESIS;E_{meas};Counts", nX, xb->GetArray());
    } else {
      hRef = new TH1D("hRefold_Direct_THESIS", "Refolded from Direct_THESIS;E_{meas};Counts", nX, axX->GetXmin(), axX->GetXmax());
    }
    hRef->SetDirectory(nullptr);
    hRef->Reset();

    for (int i=1; i<=nX; ++i) {
      double s = 0.0;
      for (int j=1; j<=nY; ++j) {
        double f = hTrue->GetBinContent(j);
        if (f <= 0) continue;
        double Rij = hResp->GetBinContent(i, j);
        if (Rij < 0) Rij = 0.0;
        s += Rij * f;
      }
      hRef->SetBinContent(i, s);
    }
  }

  if (verbose) {
    double sumRef=0.0;
    for (int i=1;i<=nX;++i) sumRef += hRef->GetBinContent(i);

    // residual sum after full stripping:
    double sumRes=0.0;
    for (int i=1;i<=nX;++i) {
      double r = g[i] - gbg[i];
      if (enforcePos && r < 0) r = 0.0;
      sumRes += r;
    }

    std::cout << "[Direct_THESIS] Σg=" << sumG << " ; Σrefold=" << sumRef
              << " ; ratio(refold/g)=" << (sumG>0? sumRef/sumG : 0) << "\n";
    std::cout << "[Direct_THESIS] Σresidual(after)=" << sumRes << "\n";
  }

  if (hBkgOut)      *hBkgOut      = hBkg;
  if (hResidualOut) *hResidualOut = hRes;
  if (hRefoldOut)   *hRefoldOut   = hRef;

  return hTrue;
}