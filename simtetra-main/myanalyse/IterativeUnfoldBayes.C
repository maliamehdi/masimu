// IterativeUnfoldBayes.C
// Bayesian unfolding (D'Agostini) with response already normalized per true bin:
//   - hResp: TH2D, X=Emeas (i), Y=Etrue (j)
//   - R_ij = N_ij / Ngen_j  (efficiency kept)
//     eff_j = Σ_i R_ij
//   - A_ij = P(i|j) = R_ij / eff_j
//
// Update:
//   D_i = Σ_j R_ij f_j
//   f_new(j) = f_old(j) * Σ_i A_ij * (g_i / D_i)
//
// IMPORTANT:
//   Correct global normalization is: Σ_i g_i ≈ Σ_j eff_j * f_j
//   NOT Σ_j f_j.

#include <TH1.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TGraph.h>
#include <TArrayD.h>
#include <TMath.h>

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

// ---------------- Debug helper ----------------
static void DebugSums_Bayes(const std::vector<double>& g,
                           const std::vector<std::vector<double>>& R,
                           const std::vector<double>& eff,
                           const std::vector<double>& f,
                           const char* tag)
{
  const int nbinsX = (int)g.size();
  const int nbinsY = (int)f.size();

  double sumMeas = 0.0;
  for (int i=0;i<nbinsX;++i) sumMeas += g[i];

  double sumTrue = 0.0;
  for (int j=0;j<nbinsY;++j) sumTrue += f[j];

  double sumEffTrue = 0.0;
  for (int j=0;j<nbinsY;++j) sumEffTrue += eff[j]*f[j];

  double sumFold = 0.0;
  for (int i=0;i<nbinsX;++i) {
    double Di = 0.0;
    for (int j=0;j<nbinsY;++j) Di += R[i][j]*f[j];
    sumFold += Di;
  }

  std::cout << "---- DEBUG [Bayes | " << tag << "] ----\n"
            << "Σ g_i              = " << sumMeas << "\n"
            << "Σ f_j              = " << sumTrue << "\n"
            << "Σ eff_j * f_j      = " << sumEffTrue << "   (should ~ Σg)\n"
            << "Σ_i (R f)_i        = " << sumFold    << "   (should ~ Σg)\n"
            << "ratio (Σf / Σg)    = " << (sumMeas>0 ? sumTrue/sumMeas : 0.0) << "\n"
            << "--------------------------------------\n";
}

TH1D* IterativeUnfoldBayes(const TH1*  hMeas,
                           const TH2D* hResp,
                           int   maxIter     = 100,
                           double tolRelChi2 = 1e-4,
                           bool  enforcePos  = true,
                           bool  verbose     = true,
                           TGraph** gChi2    = nullptr,
                           TGraph** gChi2NDF = nullptr,
                           const TH1*  hPrior = nullptr)
{
  if (!hMeas || !hResp) {
    std::cerr << "[ERROR] IterativeUnfoldBayes: null pointer(s).\n";
    return nullptr;
  }

  const TH1*  hMeas1D = dynamic_cast<const TH1*>(hMeas);
  const TH2D* hR2D    = dynamic_cast<const TH2D*>(hResp);
  if (!hMeas1D || !hR2D) {
    std::cerr << "[ERROR] IterativeUnfoldBayes: wrong histogram types.\n";
    return nullptr;
  }

  const int nbinsX = hR2D->GetNbinsX(); // meas
  const int nbinsY = hR2D->GetNbinsY(); // true

  if (hMeas1D->GetNbinsX() != nbinsX) {
    std::cerr << "[ERROR] IterativeUnfoldBayes: hMeas nbinsX != hResp nbinsX.\n";
    return nullptr;
  }
  if (hPrior && hPrior->GetNbinsX() != nbinsY) {
    std::cerr << "[ERROR] IterativeUnfoldBayes: hPrior nbinsX != hResp nbinsY.\n";
    return nullptr;
  }

  // 1) g_i
  std::vector<double> g(nbinsX, 0.0);
  double sumG = 0.0;
  for (int i=1;i<=nbinsX;++i) {
    double v = hMeas1D->GetBinContent(i);
    if (v < 0) v = 0.0;
    g[i-1] = v;
    sumG  += v;
  }

  // 2) R_ij (already normalized by Ngen_j)
  std::vector<std::vector<double>> R(nbinsX, std::vector<double>(nbinsY, 0.0));
  for (int i=1;i<=nbinsX;++i) {
    for (int j=1;j<=nbinsY;++j) {
      double v = hR2D->GetBinContent(i,j);
      if (v < 0) v = 0.0;
      R[i-1][j-1] = v;
    }
  }

  // eff_j = Σ_i R_ij
  std::vector<double> eff(nbinsY, 0.0);
  for (int j=0;j<nbinsY;++j) {
    double s = 0.0;
    for (int i=0;i<nbinsX;++i) s += R[i][j];
    eff[j] = s;
  }

  // A_ij = R_ij / eff_j
  std::vector<std::vector<double>> A(nbinsX, std::vector<double>(nbinsY, 0.0));
  for (int j=0;j<nbinsY;++j) {
    if (eff[j] <= 0.0) continue;
    for (int i=0;i<nbinsX;++i) A[i][j] = R[i][j] / eff[j];
  }

  if (verbose) {
    double effMin = 1e18, effMax = -1.0;
    for (int j=0;j<nbinsY;++j) { effMin = std::min(effMin, eff[j]); effMax = std::max(effMax, eff[j]); }
    std::cout << "[Bayes] eff range = [" << effMin << ", " << effMax << "]\n";
  }

  // 3) init f
  std::vector<double> f(nbinsY, 0.0);

  if (hPrior) {
    for (int j=0;j<nbinsY;++j) {
      double v = hPrior->GetBinContent(j+1);
      if (v < 0) v = 0.0;
      f[j] = v;
    }

    // ✅ FIX: renorm with efficiency: Σ(eff*f)=Σg
    if (sumG > 0.0) {
      double sumEffPrior = 0.0;
      for (int j=0;j<nbinsY;++j) sumEffPrior += eff[j]*f[j];
      if (sumEffPrior > 0.0) {
        double factor = sumG / sumEffPrior;
        for (int j=0;j<nbinsY;++j) f[j] *= factor;
        if (verbose) std::cout << "[Bayes] Prior renorm (with eff): factor=" << factor
                               << " ; Σg=" << sumG << " ; Σ(eff*prior)=" << sumEffPrior << "\n";
      }
    }
    if (verbose) DebugSums_Bayes(g,R,eff,f,"init(prior)");
  } else {
    double initVal = (nbinsY>0 ? sumG/nbinsY : 0.0);
    for (int j=0;j<nbinsY;++j) f[j] = initVal;
    if (verbose) DebugSums_Bayes(g,R,eff,f,"init(flat)");
  }

  // Chi2 graphs
  TGraph* grChi2    = (gChi2    ? new TGraph() : nullptr);
  TGraph* grChi2NDF = (gChi2NDF ? new TGraph() : nullptr);

  auto computeChi2 = [&](const std::vector<double>& fcur, double& chi2, double& chi2NDF) {
    chi2 = 0.0;
    int nUsed = 0;
    for (int i=0;i<nbinsX;++i) {
      double Di = 0.0;
      for (int j=0;j<nbinsY;++j) Di += R[i][j]*fcur[j];
      double gi = g[i];
      if (gi > 0.0 || Di > 0.0) {
        double denom = (gi > 0.0 ? gi : 1.0);
        double diff  = gi - Di;
        chi2 += (diff*diff)/denom;
        ++nUsed;
      }
    }
    chi2NDF = (nUsed > 0 ? chi2/nUsed : 0.0);
  };

  double prevChi2NDF = -1.0;
  int nIterDone = 0;

  for (int it=0; it<maxIter; ++it) {
    // D_i = Σ_j R_ij f_j
    std::vector<double> D(nbinsX, 0.0);
    for (int i=0;i<nbinsX;++i) {
      double s = 0.0;
      for (int j=0;j<nbinsY;++j) s += R[i][j]*f[j];
      D[i] = s;
    }

    // update
    std::vector<double> fnew(nbinsY, 0.0);
    for (int j=0;j<nbinsY;++j) {
      if (eff[j] <= 0.0) { fnew[j]=0.0; continue; }
      double corr = 0.0;
      for (int i=0;i<nbinsX;++i) {
        if (D[i] <= 0.0) continue;
        corr += A[i][j] * (g[i]/D[i]);
      }
      fnew[j] = f[j] * corr;
    }

    if (enforcePos) for (int j=0;j<nbinsY;++j) if (fnew[j] < 0.0) fnew[j]=0.0;
    f.swap(fnew);
    nIterDone = it+1;

    double chi2=0.0, chi2NDF=0.0;
    computeChi2(f,chi2,chi2NDF);

    if (verbose) {
      std::cout << "[Bayes] Iter " << (it+1) << " : chi2=" << chi2 << " ; chi2/Npts=" << chi2NDF << "\n";
      if (it < 3 || (it+1)%10==0 || (it+1)==maxIter) DebugSums_Bayes(g,R,eff,f,Form("iter %d",it+1));
    }

    if (grChi2)    grChi2->SetPoint(grChi2->GetN(), it+1, chi2);
    if (grChi2NDF) grChi2NDF->SetPoint(grChi2NDF->GetN(), it+1, chi2NDF);

    if (prevChi2NDF > 0 && tolRelChi2 > 0) {
      double relDiff = std::fabs(chi2NDF-prevChi2NDF)/((chi2NDF+prevChi2NDF)/2.0);
      if (relDiff < tolRelChi2) {
        if (verbose) std::cout << "[Bayes] Stop at iter " << (it+1) << " (relΔ=" << relDiff << ")\n";
        break;
      }
    }
    prevChi2NDF = chi2NDF;
  }

  // output hist on TRUE axis
  TH1D* hUnfold = nullptr;
  const TArrayD* yb = hR2D->GetYaxis()->GetXbins();
  if (yb && yb->GetSize()==nbinsY+1) {
    hUnfold = new TH1D("hUnfold_Bayes","Unfolded spectrum (Bayes);E_{true};Counts",nbinsY,yb->GetArray());
  } else {
    hUnfold = new TH1D("hUnfold_Bayes","Unfolded spectrum (Bayes);E_{true};Counts",nbinsY,
                       hR2D->GetYaxis()->GetXmin(),hR2D->GetYaxis()->GetXmax());
  }
  hUnfold->SetDirectory(nullptr);
  for (int j=0;j<nbinsY;++j) hUnfold->SetBinContent(j+1, f[j]);

  if (verbose) {
    std::cout << "[Bayes] Done. Iterations=" << nIterDone << "\n";
    DebugSums_Bayes(g,R,eff,f,"final");
  }

  if (gChi2)    *gChi2    = grChi2;
  if (gChi2NDF) *gChi2NDF = grChi2NDF;

  return hUnfold;
}