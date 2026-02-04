// IterativeUnfoldGold.C  (THESIS-EXACT Gold)
// -----------------------------------------
// Gold unfolding as in thesis Table 3.2:
//   f = R u
//   u_{i}^{n+1} = u_{i}^{n} * (r_i / f_i)
// with safeguards when f_i = 0.
//
// Convention kept:
//   hResp: TH2D with X=Emeas (i), Y=Etrue (j)
//   R_ij = hResp(i,j) = N_ij / Ngen(j)  (efficiency kept)
//
// IMPORTANT:
//   Gold-thesis update is index-wise (same i on u and r), so it is
//   meaningful when response is square and X/Y binning is aligned.

#include <TH1.h>
#include <TH2D.h>
#include <TGraph.h>
#include <TMath.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

static double SumVec(const std::vector<double>& v){
  double s=0; for(double x: v) s+=x; return s;
}

static void PrintFewBinsCompare(const std::vector<double>& r,
                                const std::vector<double>& f,
                                int nbins,
                                const char* tag,
                                int n=8)
{
  std::cout << "---- " << tag << " : first/last bins (r vs fold) ----\n";
  for(int i=0;i<std::min(n,nbins);++i){
    std::cout << " i="<<i+1<<" r="<<r[i]<<" f="<<f[i]<<"\n";
  }
  for(int i=std::max(0, nbins-n); i<nbins; ++i){
    std::cout << " i="<<i+1<<" r="<<r[i]<<" f="<<f[i]<<"\n";
  }
  std::cout << "----------------------------------------------\n";
}

TH1D* IterativeUnfoldGold(const TH1*  hMeas,
                          const TH2D* hResp,
                          const TH1*  hPrior /*= nullptr*/,
                          int   maxIter       /*= 40*/,
                          double tolRelChi2   /*= 1e-6*/,
                          bool  enforcePos    /*= true*/,
                          bool  verbose       /*= true*/,
                          TGraph** gChi2      /*= nullptr*/,
                          TGraph** gChi2NDF   /*= nullptr*/)
{
  if (!hMeas || !hResp) {
    std::cerr << "[ERROR] IterativeUnfoldGold(THESIS): null pointer(s).\n";
    return nullptr;
  }

  const TH1*  hMeas1D = dynamic_cast<const TH1*>(hMeas);
  const TH2D* hR2D    = dynamic_cast<const TH2D*>(hResp);
  if (!hMeas1D || !hR2D) {
    std::cerr << "[ERROR] IterativeUnfoldGold(THESIS): wrong types.\n";
    return nullptr;
  }

  const int nbinsX = hR2D->GetNbinsX(); // measured
  const int nbinsY = hR2D->GetNbinsY(); // true

  if (hMeas1D->GetNbinsX() != nbinsX) {
    std::cerr << "[ERROR] IterativeUnfoldGold(THESIS): hMeas nbinsX != hResp nbinsX.\n";
    return nullptr;
  }

  // Gold-thesis needs "index-compatible" update u_i <- u_i * (r_i/f_i)
  // => we require square matrix OR at least min(nX,nY) and we only update common part.
  const int N = std::min(nbinsX, nbinsY);
  if (nbinsX != nbinsY && verbose) {
    std::cout << "[Gold(THESIS)][WARN] Response is not square (nX="<<nbinsX<<", nY="<<nbinsY<<"). "
              << "Will update only first N="<<N<<" bins with u_i *= r_i/f_i.\n";
  }

  if (hPrior && hPrior->GetNbinsX() != nbinsY) {
    std::cerr << "[ERROR] IterativeUnfoldGold(THESIS): hPrior nbinsX != hResp nbinsY.\n";
    return nullptr;
  }

  // measured r_i (size nbinsX)
  std::vector<double> r(nbinsX,0.0);
  for(int i=1;i<=nbinsX;++i){
    double v=hMeas1D->GetBinContent(i);
    if(v<0) v=0;
    r[i-1]=v;
  }
  const double sumR = SumVec(r);

  // Read R_ij
  std::vector<std::vector<double>> R(nbinsX,std::vector<double>(nbinsY,0.0));
  for(int i=1;i<=nbinsX;++i){
    for(int j=1;j<=nbinsY;++j){
      double v=hR2D->GetBinContent(i,j);
      if(v<0) v=0;
      R[i-1][j-1]=v;
    }
  }

  // Init u (size nbinsY)
  std::vector<double> u(nbinsY,0.0);

  if (hPrior) {
    double sumP=0;
    for(int j=0;j<nbinsY;++j){
      double v=hPrior->GetBinContent(j+1);
      if(v<0) v=0;
      u[j]=v; sumP+=v;
    }
    if(sumP>0 && sumR>0){
      double scale=sumR/sumP;
      for(int j=0;j<nbinsY;++j){
        u[j]*=scale;
        if(enforcePos && u[j]<0) u[j]=0;
      }
    } else {
      double init=(nbinsY>0?sumR/nbinsY:0);
      for(int j=0;j<nbinsY;++j) u[j]=init;
    }
    if(verbose) std::cout<<"[Gold(THESIS)] Using external prior (scaled to sum(meas)).\n";
  } else {
    // Thesis says D^(0)=I => u^(0)=r (in index space).
    // Here u lives on Y (true) bins; under square aligned-binning assumption,
    // we set u_j = r_j for j<=N, and 0 beyond.
    for(int j=0;j<nbinsY;++j){
      u[j] = (j < nbinsX ? r[j] : 0.0);
      if(enforcePos && u[j]<0) u[j]=0;
    }
    if(verbose) std::cout<<"[Gold(THESIS)] No prior -> u^(0)=r (copied on common bins).\n";
  }

  // graphs
  TGraph* grChi2    = (gChi2    ? new TGraph() : nullptr);
  TGraph* grChi2NDF = (gChi2NDF ? new TGraph() : nullptr);

  auto foldWithR = [&](const std::vector<double>& ucur)->std::vector<double>{
    std::vector<double> f(nbinsX,0.0);
    for(int i=0;i<nbinsX;++i){
      double s=0;
      for(int j=0;j<nbinsY;++j) s += R[i][j]*ucur[j];
      f[i]=s;
    }
    return f;
  };

  auto computeChi2 = [&](const std::vector<double>& ucur, double& chi2, double& chi2NDF){
    chi2=0; int nUsed=0;
    auto f = foldWithR(ucur);
    for(int i=0;i<nbinsX;++i){
      double ri=r[i], fi=f[i];
      if(ri>0 || fi>0){
        double denom=(fi>0?fi:1.0);
        double diff=ri-fi;
        chi2 += (diff*diff)/denom;
        nUsed++;
      }
    }
    chi2NDF=(nUsed>0?chi2/nUsed:0.0);
  };

  if(verbose){
    std::cout << "[Gold(THESIS)][DEBUG] sumR="<<sumR<<" sumU0="<<SumVec(u)<<"\n";
  }

  double prevChi2NDF=-1;
  int nIterDone=0;

  const double eps = 1e-15;

  for(int it=0; it<maxIter; ++it){
    auto f = foldWithR(u);

    // u_i <- u_i * (r_i / f_i)   for i in common index range
    int nF0=0;
    double fmin=1e99,fmax=-1;

    for(int i=0;i<nbinsX;++i){
      fmin=std::min(fmin,f[i]);
      fmax=std::max(fmax,f[i]);
      if (f[i] <= eps) nF0++;
    }

    std::vector<double> unew = u;

    // Apply thesis-Gold multiplicative correction on the first N bins (aligned indices)
    for(int k=0; k<N; ++k){
      if (f[k] > eps) {
        double corr = r[k]/f[k];
        unew[k] = u[k] * corr;
      } else {
        // thesis-style safeguard: if f_i=0 -> keep D_ii=1 => u stays unchanged
        unew[k] = u[k];
      }
      if(!std::isfinite(unew[k]) || unew[k] < 0) unew[k] = 0.0;
    }

    // bins > N (if any) unchanged
    u.swap(unew);
    nIterDone=it+1;

    double chi2=0, chi2NDFv=0;
    computeChi2(u, chi2, chi2NDFv);

    if(verbose){
      std::cout << "[Gold(THESIS)] Iter "<<it+1
                << " chi2="<<chi2
                << " chi2/Npts="<<chi2NDFv
                << " sum(u)="<<SumVec(u)
                << " fold[min,max]=["<<fmin<<","<<fmax<<"] nFold<=0="<<nF0
                << "\n";
    }
    if(grChi2)    grChi2   ->SetPoint(grChi2->GetN(), it+1, chi2);
    if(grChi2NDF) grChi2NDF->SetPoint(grChi2NDF->GetN(), it+1, chi2NDFv);

    if(prevChi2NDF>0 && tolRelChi2>0){
      double rel=std::fabs(chi2NDFv-prevChi2NDF)/((chi2NDFv+prevChi2NDF)/2.0);
      if(rel<tolRelChi2){
        if(verbose) std::cout<<"[Gold(THESIS)] Stop: rel d(chi2/Npts)="<<rel<<" < "<<tolRelChi2<<"\n";
        break;
      }
    }
    prevChi2NDF=chi2NDFv;
  }

  if(verbose){
    auto ffinal = foldWithR(u);
    std::cout << "[Gold(THESIS)][DEBUG] final: sum(r)="<<sumR
              << " sum(fold)="<<SumVec(ffinal)
              << " sum(u)="<<SumVec(u)<<"\n";
    PrintFewBinsCompare(r, ffinal, nbinsX, "Gold(THESIS) final fold check");
    std::cout<<"[Gold(THESIS)] Done. Iterations="<<nIterDone<<"\n";
  }

  // output histogram on TRUE axis (Y)
  TH1D* hUnfold = nullptr;
  const auto* ybins = hR2D->GetYaxis()->GetXbins();
  if (ybins && ybins->GetSize()>0) {
    hUnfold = new TH1D("hUnfold_Gold",
                       "Unfolded spectrum (Gold THESIS);E_{true};Counts",
                       nbinsY, ybins->GetArray());
  } else {
    hUnfold = new TH1D("hUnfold_Gold",
                       "Unfolded spectrum (Gold THESIS);E_{true};Counts",
                       nbinsY, hR2D->GetYaxis()->GetXmin(), hR2D->GetYaxis()->GetXmax());
  }
  hUnfold->SetDirectory(nullptr);
  for(int j=0;j<nbinsY;++j) hUnfold->SetBinContent(j+1, u[j]);

  if (gChi2)    *gChi2    = grChi2;
  if (gChi2NDF) *gChi2NDF = grChi2NDF;

  return hUnfold;
}