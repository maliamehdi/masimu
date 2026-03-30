// ============================================================================
// UnmixMultiplicitySpectra3.C
// ----------------------------------------------------------------------------
// Version 3: same triangular unmixing logic as UnmixMultiplicitySpectra2.C,
// but measured spectra are taken directly from a single ROOT file containing
// histograms per NEUTRON multiplicity.
//
// Default input histogram pattern (as found in:
//   bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root ):
//   sum_%dNeutronMultiplicityGammaspectrumRes11keVPARIS%d
// where the first %d is neutron multiplicity n, second %d is PARIS id.
//
// Notes:
// - The file contains TH1F. We convert to TH1D for downstream math.
// - If bin errors are missing (all zero) we optionally set Poisson errors.
// - Outputs keep the same summary products as v2 (txt + png/pdf/C).
// ============================================================================

#include "TFile.h"
#include "TH1.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TGraphErrors.h"
#include "TKey.h"
#include "TMath.h"
#include "TString.h"
#include "TRandom3.h"
#include "TSystem.h"
#include "TList.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum class WeightMode { kResponse, kConditional };
enum class UnmixMode  { kSubtract, kSolve };

static WeightMode ParseWeightMode(const char* s)
{
  if (!s) return WeightMode::kConditional;
  const std::string v(s);
  if (v == "response" || v == "Response" || v == "R" || v == "P(n|nu)" || v == "P(n|ν)") return WeightMode::kResponse;
  if (v == "conditional" || v == "Conditional" || v == "fcond" || v == "P(nu|n)" || v == "P(ν|n)") return WeightMode::kConditional;
  return WeightMode::kConditional;
}

static UnmixMode ParseUnmixMode(const char* s)
{
  if (!s) return UnmixMode::kSolve;
  const std::string v(s);
  if (v == "subtract" || v == "Subtract" || v == "sub") return UnmixMode::kSubtract;
  if (v == "solve" || v == "Solve" || v == "divide") return UnmixMode::kSolve;
  return UnmixMode::kSolve;
}

// -------------------------
// Helpers: histogram conversion / sanitization
// -------------------------
static TH1D* ConvertToTH1D_Detach(const TH1* h, const char* name)
{
  if (!h || !name) return nullptr;

  const TAxis* ax = h->GetXaxis();
  if (!ax) return nullptr;

  const int nb = ax->GetNbins();
  TH1D* out = nullptr;

  const TArrayD* bins = ax->GetXbins();
  if (bins && bins->GetSize() > 0) {
    out = new TH1D(name, h->GetTitle(), nb, bins->GetArray());
  } else {
    out = new TH1D(name, h->GetTitle(), nb, ax->GetXmin(), ax->GetXmax());
  }

  out->SetDirectory(nullptr);
  out->Sumw2(true);

  out->GetXaxis()->SetTitle(ax->GetTitle());
  out->GetYaxis()->SetTitle(h->GetYaxis() ? h->GetYaxis()->GetTitle() : "");

  for (int ib = 0; ib <= nb + 1; ++ib) {
    out->SetBinContent(ib, h->GetBinContent(ib));
    out->SetBinError(ib, h->GetBinError(ib));
  }

  return out;
}

static void ClampNegativeBinsToZero(TH1D* h, bool zeroErr=false)
{
  if (!h) return;
  const int nb = h->GetNbinsX();
  for (int i = 1; i <= nb; ++i) {
    if (h->GetBinContent(i) < 0.0) {
      h->SetBinContent(i, 0.0);
      if (zeroErr) h->SetBinError(i, 0.0);
    }
  }
}

static void EnsurePoissonErrorsIfMissing(TH1D* h)
{
  if (!h) return;
  const int nb = h->GetNbinsX();
  bool anyErr = false;
  for (int i = 1; i <= nb; ++i) {
    if (h->GetBinError(i) > 0.0) { anyErr = true; break; }
  }
  if (anyErr) return;

  for (int i = 1; i <= nb; ++i) {
    const double c = h->GetBinContent(i);
    if (c > 0.0) h->SetBinError(i, std::sqrt(c));
  }
}

// -------------------------
// Paper prior P_true and its 1-sigma uncertainties (nu=0..10)
// -------------------------
static const int    kPaperNuMax = 10;

static const double kPaperPtrue[kPaperNuMax + 1] = {
  0.0021767, 0.0259869, 0.1251188, 0.2740459, 0.3050812,
  0.1854741, 0.0658998, 0.0142918, 0.0018219, 0.0001022, 0.0000005
};

static const double kPaperdPtrue[kPaperNuMax + 1] = {
  0.00012, 0.00123, 0.00132, 0.00119, 0.00144,
  0.00119, 0.00065, 0.00096, 0.0003, 0.00017, 0.0000016
};

static bool GetPaperPrior(int nuMax,
                          std::vector<double>& P,
                          std::vector<double>& dP)
{
  P.assign(nuMax + 1, 0.0);
  dP.assign(nuMax + 1, 0.0);

  const int nfill = std::min(nuMax, kPaperNuMax);
  for (int nu = 0; nu <= nfill; ++nu) {
    P[nu]  = kPaperPtrue[nu];
    dP[nu] = kPaperdPtrue[nu];
  }

  double s = 0.0;
  for (double v : P) s += v;
  if (s <= 0.0) return false;
  for (double& v : P) v /= s;

  return true;
}

static void EnforcePositiveFloorAndNormalize(std::vector<double>& p, double floorVal)
{
  if (p.empty()) return;
  if (floorVal <= 0.0) floorVal = 1e-15;
  for (double& v : p) if (v < floorVal) v = floorVal;
  const double s = std::accumulate(p.begin(), p.end(), 0.0);
  if (s > 0.0) for (double& v : p) v /= s;
}

static void SamplePaperPriorGaussian(TRandom3& rng,
                                     const std::vector<double>& P,
                                     const std::vector<double>& dP,
                                     std::vector<double>& Pout,
                                     double floorVal = 1e-18)
{
  const int K = (int)P.size();
  Pout.assign(K, 0.0);

  for (int i = 0; i < K; ++i) {
    const double mu = (i < (int)P.size())  ? P[i]  : 0.0;
    const double sg = (i < (int)dP.size()) ? dP[i] : 0.0;

    double x = (sg > 0.0) ? rng.Gaus(mu, sg) : mu;
    if (x < 0.0) x = 0.0;
    Pout[i] = x;
  }

  for (double& v : Pout) if (v < floorVal) v = floorVal;

  double sum = 0.0;
  for (double v : Pout) sum += v;
  if (sum > 0.0) for (double& v : Pout) v /= sum;
}

// -------------------------
// Read q_det from mult_fissions_per_run.txt (same as v2)
// -------------------------
static bool ReadValidBlocks(const char* path,
                            int nuMax,
                            std::map<std::string, std::vector<double>>& blocksOcc)
{
  blocksOcc.clear();
  if (!path || path[0] == '\0') return false;
  std::ifstream in(path);
  if (!in.is_open()) return false;

  std::string line;
  std::string curKey;

  while (std::getline(in, line)) {
    if (line.empty()) continue;

    if (line.rfind("#", 0) == 0) {
      std::string tmp = line;
      while (!tmp.empty() && (tmp[0] == '#' || std::isspace((unsigned char)tmp[0]))) tmp.erase(tmp.begin());

      if (tmp.rfind("VALID_", 0) == 0) {
        std::istringstream iss(tmp);
        std::string key;
        iss >> key;
        if (!key.empty()) {
          curKey = key;
          blocksOcc[curKey].assign(nuMax + 1, 0.0);
        }
      }
      continue;
    }

    if (curKey.empty()) continue;

    std::istringstream iss(line);
    int n = -1;
    double occ = 0.0;
    if (!(iss >> n >> occ)) continue;
    if (n < 0 || n > nuMax) continue;
    blocksOcc[curKey][n] = std::max(0.0, occ);
  }

  return !blocksOcc.empty();
}

static bool ReadRunByRunTable(const char* path,
                              int nuMax,
                              std::vector<double>& occOut)
{
  occOut.assign(nuMax + 1, 0.0);
  if (!path || path[0] == '\0') return false;

  std::ifstream in(path);
  if (!in.is_open()) return false;

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    if (line[0] == '#') continue;

    std::istringstream iss(line);
    std::string file;
    int run = 0;
    double goodFiss = 0.0;
    if (!(iss >> file >> run >> goodFiss)) continue;

    for (int n = 0; n <= nuMax; ++n) {
      double v = 0.0;
      if (!(iss >> v)) v = 0.0;
      occOut[n] += std::max(0.0, v);
    }
  }

  double sum = std::accumulate(occOut.begin(), occOut.end(), 0.0);
  return (sum > 0.0);
}

static bool GetOccForParis(const std::map<std::string, std::vector<double>>& blocksOcc,
                           int paris,
                           int nuMax,
                           std::vector<double>& occ,
                           std::string* usedKey=nullptr)
{
  occ.assign(nuMax + 1, 0.0);
  std::string key = "VALID_PARIS" + std::to_string(paris);
  auto it = blocksOcc.find(key);
  if (it == blocksOcc.end()) {
    key = "VALID_DEFAULT_FOR_NONVETO_DETS";
    it = blocksOcc.find(key);
  }
  if (it == blocksOcc.end()) return false;
  occ = it->second;
  if (usedKey) *usedKey = key;
  double sum = std::accumulate(occ.begin(), occ.end(), 0.0);
  return (sum > 0.0);
}

static void OccToQdet(const std::vector<double>& occ, std::vector<double>& qDet)
{
  qDet = occ;
  double sum = std::accumulate(qDet.begin(), qDet.end(), 0.0);
  if (sum <= 0.0) {
    if (!qDet.empty()) {
      const double v = 1.0 / (double)qDet.size();
      for (double& x : qDet) x = v;
    }
    return;
  }
  for (double& x : qDet) x /= sum;
}

// -------------------------
// Response P(n|nu, eps)
// -------------------------
static void BuildResponse(double eps, int nuMax, std::vector<std::vector<double>>& R)
{
  R.assign(nuMax + 1, std::vector<double>(nuMax + 1, 0.0));
  const double oneMinus = 1.0 - eps;
  for (int n = 0; n <= nuMax; ++n) {
    for (int nu = n; nu <= nuMax; ++nu) {
      R[n][nu] = TMath::Binomial(nu, n) * std::pow(eps, n) * std::pow(oneMinus, nu - n);
    }
  }
}

// -------------------------
// Infer P_true from q_det by EM:
//   q_det(n) = sum_nu P_true(nu) R[n,nu]
// -------------------------
static bool InferPtrue_EM(const std::vector<double>& qDet,
                          const std::vector<std::vector<double>>& R,
                          int nuMax,
                          int nIter,
                          std::vector<double>& PtrueOut)
{
  if ((int)qDet.size() < nuMax + 1) return false;

  std::vector<double> P(nuMax + 1, 1.0 / (nuMax + 1));
  std::vector<double> denom(nuMax + 1, 0.0);

  for (int it = 0; it < std::max(1, nIter); ++it) {

    for (int n = 0; n <= nuMax; ++n) {
      double d = 0.0;
      for (int mu = 0; mu <= nuMax; ++mu) d += R[n][mu] * P[mu];
      denom[n] = d;
    }

    std::vector<double> Pnew(nuMax + 1, 0.0);
    for (int nu = 0; nu <= nuMax; ++nu) {
      double s = 0.0;
      for (int n = 0; n <= nuMax; ++n) {
        if (denom[n] > 0.0) s += qDet[n] * (R[n][nu] / denom[n]);
      }
      Pnew[nu] = P[nu] * s;
    }

    EnforcePositiveFloorAndNormalize(Pnew, 1e-15);
    P.swap(Pnew);
  }

  PtrueOut = P;
  return true;
}

// -------------------------
// Build f_cond(n,nu)=P(nu|n)
// -------------------------
static void BuildFcond(const std::vector<double>& Ptrue,
                       const std::vector<std::vector<double>>& R,
                       int nuMax,
                       std::vector<std::vector<double>>& fcond)
{
  fcond.assign(nuMax + 1, std::vector<double>(nuMax + 1, 0.0));

  for (int n = 0; n <= nuMax; ++n) {
    double sum = 0.0;
    for (int nu = n; nu <= nuMax; ++nu) {
      const double c = Ptrue[nu] * R[n][nu];
      fcond[n][nu] = c;
      sum += c;
    }
    if (sum > 0.0) {
      for (int nu = 0; nu <= nuMax; ++nu) fcond[n][nu] /= sum;
    }
  }
}

// -------------------------
// Load measured spectrum from neutron-multiplicity ROOT file
// -------------------------
static TH1D* LoadMeasuredSpectrumFromFile(const char* spectraFile,
                                          const char* histTemplate,
                                          int n,
                                          int paris,
                                          bool assumePoissonErrorsIfMissing)
{
  if (!spectraFile || spectraFile[0] == '\0') return nullptr;
  if (!histTemplate || histTemplate[0] == '\0') return nullptr;

  TFile f(spectraFile, "READ");
  if (f.IsZombie()) return nullptr;

  TString hpath = TString::Format(histTemplate, n, paris);
  TH1* hIn = dynamic_cast<TH1*>(f.Get(hpath.Data()));
  if (!hIn) return nullptr;

  TString outName = TString::Format("hMeas_PARIS%d_n%d", paris, n);
  TH1D* h = ConvertToTH1D_Detach(hIn, outName.Data());
  if (!h) return nullptr;

  if (h->GetSumw2N() <= 0) h->Sumw2(true);
  if (assumePoissonErrorsIfMissing) EnsurePoissonErrorsIfMissing(h);

  return h;
}

static bool ParseParisFromKeyName(const TString& name, int& outParis)
{
  outParis = -1;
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
  return (outParis > 0);
}

// -------------------------
// One-step triangular unmix (analytic spectrum errors via TH1)
// -------------------------
static bool TriangularUnmix_OneDetector_FromMemory(int nuMax,
                                                   const std::vector<std::vector<double>>& W,
                                                   UnmixMode unmixMode,
                                                   const std::vector<TH1D*>& Smeas,
                                                   std::vector<TH1D*>& StrueOut)
{
  if ((int)Smeas.size() < nuMax + 1) return false;
  for (int n = 0; n <= nuMax; ++n) if (!Smeas[n]) return false;

  std::vector<TH1D*> Strue(nuMax + 1, nullptr);
  for (int n = nuMax; n >= 0; --n) {
    TString name = TString::Format("final_trueSpectrum_nu%d", n);
    TH1D* h = dynamic_cast<TH1D*>(Smeas[n]->Clone(name.Data()));
    if (!h) {
      for (auto* x : Strue) delete x;
      return false;
    }
    h->SetDirectory(nullptr);
    if (h->GetSumw2N() <= 0) h->Sumw2(true);

    for (int nu = n + 1; nu <= nuMax; ++nu) {
      const double w = W[n][nu];
      if (w == 0.0) continue;
      if (!Strue[nu]) {
        std::cerr << "[ERROR] Internal: Strue[" << nu << "] not built yet.\n";
        for (auto* x : Strue) delete x;
        delete h;
        return false;
      }
      h->Add(Strue[nu], -w);
    }

    if (unmixMode == UnmixMode::kSolve) {
      const double wdiag = W[n][n];
      if (wdiag <= 0.0) {
        std::cerr << "[ERROR] W[" << n << "," << n << "]=0 -> cannot divide (unmixMode=solve).\n";
        for (auto* x : Strue) delete x;
        delete h;
        return false;
      }
      h->Scale(1.0 / wdiag);
    }

    ClampNegativeBinsToZero(h, false);
    Strue[n] = h;
  }

  StrueOut.swap(Strue);
  return true;
}

// -------------------------
// Welford per-bin accumulator
// -------------------------
struct WelfordBins {
  std::vector<long long> n;
  std::vector<double> mean;
  std::vector<double> M2;

  explicit WelfordBins(int nb=0): n(nb,0), mean(nb,0.0), M2(nb,0.0) {}

  void add(int idx, double x) {
    if (idx < 0 || idx >= (int)mean.size()) return;
    n[idx]++;
    const double d = x - mean[idx];
    mean[idx] += d / (double)n[idx];
    const double d2 = x - mean[idx];
    M2[idx] += d * d2;
  }

  double var(int idx) const {
    if (idx < 0 || idx >= (int)mean.size()) return 0.0;
    return (n[idx] > 1) ? (M2[idx] / (double)(n[idx]-1)) : 0.0;
  }
};

// -------------------------
// Gamma sampler + Dirichlet sampling (portable)
// -------------------------
static double SampleGamma_MT(TRandom3& rng, double k, double theta)
{
  if (k <= 0.0 || theta <= 0.0) return 0.0;

  if (k < 1.0) {
    const double u = std::max(1e-16, rng.Rndm());
    return SampleGamma_MT(rng, k + 1.0, theta) * std::pow(u, 1.0 / k);
  }

  const double d = k - 1.0 / 3.0;
  const double c = 1.0 / std::sqrt(9.0 * d);

  while (true) {
    double x = rng.Gaus(0.0, 1.0);
    double v = 1.0 + c * x;
    if (v <= 0.0) continue;
    v = v * v * v;

    const double u = rng.Rndm();

    if (u < 1.0 - 0.0331 * (x * x) * (x * x)) {
      return theta * d * v;
    }

    if (std::log(u) < 0.5 * x * x + d * (1.0 - v + std::log(v))) {
      return theta * d * v;
    }
  }
}

static void SampleDirichlet(TRandom3& rng,
                            const std::vector<double>& occ,
                            std::vector<double>& qOut)
{
  const int K = (int)occ.size();
  qOut.assign(K, 0.0);

  double sum = 0.0;
  for (int i = 0; i < K; ++i) {
    const double alpha = std::max(0.0, occ[i]) + 1.0;
    const double g = SampleGamma_MT(rng, alpha, 1.0);
    qOut[i] = g;
    sum += g;
  }

  if (sum <= 0.0) {
    const double v = 1.0 / (double)K;
    for (double& x : qOut) x = v;
    return;
  }
  for (double& x : qOut) x /= sum;
}

// -------------------------
// Derived quantities: Ngamma and <E>
// -------------------------
struct SpecProps {
  double Ngamma = 0.0;
  double SigNgamma = 0.0;
  double Ebar_keV = 0.0;
  double SigEbar_keV = 0.0;
};

static SpecProps ComputeNgammaAndMeanE(const TH1D* h, double Emin_keV)
{
  SpecProps out;
  if (!h) return out;

  const double xmax = h->GetXaxis()->GetXmax();
  const bool xIsKeV = (xmax > 200.0);
  const double Emin_MeV = Emin_keV / 1000.0;

  double N = 0.0, varN = 0.0;
  double M = 0.0, varM = 0.0;
  double covMN = 0.0;

  const int nb = h->GetNbinsX();
  for (int ib = 1; ib <= nb; ++ib) {
    const double xcenter = h->GetXaxis()->GetBinCenter(ib);
    const double bw      = h->GetXaxis()->GetBinWidth(ib);

    const double E_MeV  = xIsKeV ? (xcenter / 1000.0) : xcenter;
    const double dE_MeV = xIsKeV ? (bw / 1000.0)      : bw;

    if (E_MeV < Emin_MeV) continue;

    const double y  = h->GetBinContent(ib);
    const double ey = h->GetBinError(ib);

    const double a = dE_MeV;
    const double b = E_MeV * dE_MeV;

    N    += y * a;
    varN += (ey * a) * (ey * a);

    M    += y * b;
    varM += (ey * b) * (ey * b);

    covMN += (a * b) * (ey * ey);
  }

  out.Ngamma = N;
  out.SigNgamma = (varN > 0.0) ? std::sqrt(varN) : 0.0;

  if (N > 0.0) {
    const double Ebar_MeV = M / N;

    double varEbar =
        varM / (N * N)
      + (M * M) * varN / (N * N * N * N)
      - 2.0 * M * covMN / (N * N * N);

    if (varEbar < 0.0) varEbar = 0.0;

    out.Ebar_keV     = Ebar_MeV * 1000.0;
    out.SigEbar_keV  = std::sqrt(varEbar) * 1000.0;
  }

  return out;
}

static void WriteSummaryAndPlots(const char* baseDir,
                                 const char* prefix,
                                 int paris,
                                 const char* method,
                                 int nuMax,
                                 const std::vector<TH1D*>& Strue,
                                 double Emin_keV = 100.0)
{
  if (!baseDir || baseDir[0] == '\0') return;

  std::vector<double> xNu, exNu, yN, eyN, yE, eyE;
  xNu.reserve(nuMax + 1);
  exNu.reserve(nuMax + 1);
  yN.reserve(nuMax + 1);
  eyN.reserve(nuMax + 1);
  yE.reserve(nuMax + 1);
  eyE.reserve(nuMax + 1);

  const double Emax_keV = (!Strue.empty() && Strue[0]) ? Strue[0]->GetXaxis()->GetXmax() : 0.0;
  const double Emax_MeV = (Emax_keV > 200.0) ? (Emax_keV / 1000.0) : Emax_keV;

  TString txtPath = TString::Format("%s/true_properties_summary.txt", baseDir);
  std::ofstream txt(txtPath.Data());
  if (txt.is_open()) {
    txt << "# prefix=" << (prefix ? prefix : "")
        << "  detector=PARIS" << paris
        << "  method=" << (method ? method : "")
        << "  Emin_keV=" << Emin_keV
        << "  Emax_axis_keV_or_MeV=" << Emax_keV
        << "  Emax_axis_as_MeV~=" << Emax_MeV
        << "\n";
    txt << "# nu  Ngamma_true  SigNgamma_true  Ebar_keV  SigEbar_keV\n";
  }

  for (int nu = 0; nu <= nuMax; ++nu) {
    const TH1D* h = (nu < (int)Strue.size()) ? Strue[nu] : nullptr;
    if (!h) continue;

    const SpecProps p = ComputeNgammaAndMeanE(h, Emin_keV);

    xNu.push_back((double)nu);
    exNu.push_back(0.0);

    yN.push_back(p.Ngamma);
    eyN.push_back(p.SigNgamma);

    yE.push_back(p.Ebar_keV);
    eyE.push_back(p.SigEbar_keV);

    if (txt.is_open()) {
      txt << nu << "  "
          << std::setprecision(12) << p.Ngamma << "  "
          << std::setprecision(12) << p.SigNgamma << "  "
          << std::setprecision(12) << p.Ebar_keV << "  "
          << std::setprecision(12) << p.SigEbar_keV << "\n";
    }
  }
  if (txt.is_open()) txt.close();

  const int n = (int)xNu.size();
  if (n <= 0) return;

  {
    TCanvas c("cNgamma", "Ngamma vs nu", 900, 650);
    TGraphErrors gr(n, xNu.data(), yN.data(), exNu.data(), eyN.data());
    gr.SetTitle(TString::Format("PARIS%d %s : N_{#gamma,true} (E>%.0f keV) vs #nu_{true};#nu_{true};N_{#gamma,true} (arb.)",
                                paris, method, Emin_keV));
    gr.SetMarkerStyle(20);
    gr.SetMarkerSize(1.1);
    gr.SetLineWidth(2);
    c.SetGrid();
    gr.Draw("AP");
    c.SaveAs(TString::Format("%s/Ngamma_true_vs_nu.png", baseDir));
    c.SaveAs(TString::Format("%s/Ngamma_true_vs_nu.pdf", baseDir));
    c.SaveAs(TString::Format("%s/Ngamma_true_vs_nu.C", baseDir));
  }

  {
    TCanvas c("cEbar", "Ebar vs nu", 900, 650);
    TGraphErrors gr(n, xNu.data(), yE.data(), exNu.data(), eyE.data());
    gr.SetTitle(TString::Format("PARIS%d %s : <E>_{true} (E>%.0f keV) vs #nu_{true};#nu_{true};<E>_{true} [keV]",
                                paris, method, Emin_keV));
    gr.SetMarkerStyle(20);
    gr.SetMarkerSize(1.1);
    gr.SetLineWidth(2);
    c.SetGrid();
    gr.Draw("AP");
    c.SaveAs(TString::Format("%s/Ebar_true_vs_nu.png", baseDir));
    c.SaveAs(TString::Format("%s/Ebar_true_vs_nu.pdf", baseDir));
    c.SaveAs(TString::Format("%s/Ebar_true_vs_nu.C", baseDir));
  }

  {
    TCanvas c("cEbarVsN", "Ebar vs Ngamma", 900, 650);
    TGraphErrors gr(n, yN.data(), yE.data(), eyN.data(), eyE.data());
    gr.SetTitle(TString::Format("PARIS%d %s : <E>_{true} vs N_{#gamma,true} (E>%.0f keV);N_{#gamma,true} (arb.);<E>_{true} [keV]",
                                paris, method, Emin_keV));
    gr.SetMarkerStyle(20);
    gr.SetMarkerSize(1.1);
    gr.SetLineWidth(2);
    c.SetGrid();
    gr.Draw("AP");
    c.SaveAs(TString::Format("%s/Ebar_true_vs_Ngamma.png", baseDir));
    c.SaveAs(TString::Format("%s/Ebar_true_vs_Ngamma.pdf", baseDir));
    c.SaveAs(TString::Format("%s/Ebar_true_vs_Ngamma.C", baseDir));
  }
}

// -------------------------
// Main worker: nominal + toy uncertainties on weights
// -------------------------
static bool UnmixOneDetector_Toys_FromFile(const char* spectraFile,
                                          const char* histTemplate,
                                          const char* outDir,
                                          const char* prefix,
                                          const char* methodTag,
                                          int paris,
                                          int nuMax,
                                          const std::vector<double>& occDet,
                                          const std::vector<double>& PtrueFixedOrEmpty,
                                          bool useFixedPtrue,
                                          double epsNom,
                                          double epsSigma,
                                          int nIterPriorEM,
                                          int nToys,
                                          bool useToyMeanAsCentral,
                                          ULong64_t seed,
                                          WeightMode weightMode,
                                          UnmixMode unmixMode,
                                          bool assumePoissonErrorsIfMissing)
{
  // Load measured spectra from file
  std::vector<TH1D*> Smeas(nuMax + 1, nullptr);
  for (int n = 0; n <= nuMax; ++n) {
    Smeas[n] = LoadMeasuredSpectrumFromFile(spectraFile, histTemplate, n, paris, assumePoissonErrorsIfMissing);
    if (!Smeas[n]) {
      for (auto* h : Smeas) delete h;
      return false;
    }
  }
  const int nb = Smeas[0]->GetNbinsX();

  // ---------- Nominal weights (epsNom + Ptrue) ----------
  std::vector<std::vector<double>> Rnom;
  BuildResponse(epsNom, nuMax, Rnom);

  std::vector<double> PtrueNom(nuMax + 1, 0.0);
  std::vector<double> dPpaper;
  std::vector<std::vector<double>> Wnom;

  if (weightMode == WeightMode::kResponse) {
    Wnom = Rnom;

    if (useFixedPtrue && (int)PtrueFixedOrEmpty.size() >= nuMax + 1) {
      PtrueNom = PtrueFixedOrEmpty;
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);
    }
  } else {
    if (useFixedPtrue) {
      PtrueNom = PtrueFixedOrEmpty;
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);

      std::vector<double> tmpP;
      GetPaperPrior(nuMax, tmpP, dPpaper);
    } else {
      std::vector<double> qDetNom;
      OccToQdet(occDet, qDetNom);
      if (!InferPtrue_EM(qDetNom, Rnom, nuMax, nIterPriorEM, PtrueNom)) {
        PtrueNom.assign(nuMax + 1, 1.0);
        for (double& v : PtrueNom) v /= (nuMax + 1);
      }
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);
    }

    BuildFcond(PtrueNom, Rnom, nuMax, Wnom);
  }

  // ---------- Nominal unmix (analytic stat only) ----------
  std::vector<TH1D*> StrueNom;
  if (!TriangularUnmix_OneDetector_FromMemory(nuMax, Wnom, unmixMode, Smeas, StrueNom)) {
    for (auto* h : Smeas) delete h;
    return false;
  }

  // ---------- Toys (captures spectra + weight uncertainties) ----------
  std::vector<WelfordBins> acc;
  if (nToys > 0) {
    acc.reserve(nuMax + 1);
    for (int nu = 0; nu <= nuMax; ++nu) acc.emplace_back(nb);
  }

  TRandom3 rng(seed ? seed : 0);

  for (int itoy = 0; itoy < nToys; ++itoy) {

    double epsToy = epsNom;
    if (epsSigma > 0.0) {
      epsToy = rng.Gaus(epsNom, epsSigma);
      if (epsToy <= 1e-6) epsToy = 1e-6;
      if (epsToy >= 1.0 - 1e-6) epsToy = 1.0 - 1e-6;
    }

    std::vector<std::vector<double>> Rtoy;
    BuildResponse(epsToy, nuMax, Rtoy);

    std::vector<std::vector<double>> Wtoy;
    if (weightMode == WeightMode::kResponse) {
      Wtoy = Rtoy;
    } else {
      std::vector<double> PtrueToy(nuMax + 1, 0.0);
      if (useFixedPtrue) {
        SamplePaperPriorGaussian(rng, PtrueNom, dPpaper, PtrueToy, 1e-18);
        EnforcePositiveFloorAndNormalize(PtrueToy, 1e-15);
      } else {
        std::vector<double> qToy;
        SampleDirichlet(rng, occDet, qToy);
        if (!InferPtrue_EM(qToy, Rtoy, nuMax, nIterPriorEM, PtrueToy)) {
          PtrueToy = PtrueNom;
        }
        EnforcePositiveFloorAndNormalize(PtrueToy, 1e-15);
      }
      BuildFcond(PtrueToy, Rtoy, nuMax, Wtoy);
    }

    // toy input spectra
    std::vector<TH1D*> SmeasToy(nuMax + 1, nullptr);
    for (int n = 0; n <= nuMax; ++n) {
      SmeasToy[n] = dynamic_cast<TH1D*>(Smeas[n]->Clone(TString::Format("hToy_%d_n%d", itoy, n)));
      SmeasToy[n]->SetDirectory(nullptr);
      SmeasToy[n]->Reset("ICES");
      for (int ib = 1; ib <= nb; ++ib) {
        const double mu = Smeas[n]->GetBinContent(ib);
        const double sg = Smeas[n]->GetBinError(ib);
        double x = (sg > 0.0) ? rng.Gaus(mu, sg) : mu;
        if (x < 0.0) x = 0.0;
        SmeasToy[n]->SetBinContent(ib, x);
        SmeasToy[n]->SetBinError(ib, sg);
      }
    }

    // unmix on toys
    std::vector<TH1D*> StrueToy(nuMax + 1, nullptr);
    for (int n = nuMax; n >= 0; --n) {
      TH1D* h = dynamic_cast<TH1D*>(SmeasToy[n]->Clone(TString::Format("hTrueToy_%d_nu%d", itoy, n)));
      h->SetDirectory(nullptr);
      for (int nu = n + 1; nu <= nuMax; ++nu) {
        const double w = Wtoy[n][nu];
        if (w == 0.0) continue;
        h->Add(StrueToy[nu], -w);
      }
      if (unmixMode == UnmixMode::kSolve) {
        const double wdiag = Wtoy[n][n];
        if (wdiag > 0.0) h->Scale(1.0 / wdiag);
      }
      ClampNegativeBinsToZero(h, false);
      StrueToy[n] = h;
    }

    for (int nu = 0; nu <= nuMax; ++nu) {
      for (int ib = 1; ib <= nb; ++ib) {
        acc[nu].add(ib-1, StrueToy[nu]->GetBinContent(ib));
      }
    }

    for (auto* h : SmeasToy) delete h;
    for (auto* h : StrueToy) delete h;
  }

  // ---------- Build final output spectra with toy errors ----------
  std::vector<TH1D*> StrueFinal = StrueNom;

  if (nToys > 0) {
    for (int nu = 0; nu <= nuMax; ++nu) {
      for (int ib = 1; ib <= nb; ++ib) {
        const double var = acc[nu].var(ib-1);
        const double err = (var > 0.0) ? std::sqrt(var) : 0.0;
        StrueFinal[nu]->SetBinError(ib, err);
        if (useToyMeanAsCentral) {
          StrueFinal[nu]->SetBinContent(ib, acc[nu].mean[ib-1]);
        }
      }
    }
  }

  // ---------- Write output ----------
  TString baseDir = TString::Format("%s/PARIS%d/%s/Triangular", outDir, paris, methodTag);
  gSystem->mkdir(baseDir.Data(), true);

  TString outPath = TString::Format("%s/%s_true_PARIS%d_%s_Triangular.root",
                                    baseDir.Data(), prefix, paris, methodTag);
  TFile out(outPath.Data(), "RECREATE");
  if (out.IsZombie()) {
    std::cerr << "[ERROR] Cannot create output: " << outPath << "\n";
    for (auto* h : Smeas) delete h;
    for (auto* h : StrueFinal) delete h;
    return false;
  }

  if (std::accumulate(PtrueNom.begin(), PtrueNom.end(), 0.0) > 0.0) {
    TH1D hP("Ptrue_prior", "P_{true}(#nu);#nu;Probability", nuMax+1, -0.5, nuMax+0.5);
    for (int nu = 0; nu <= nuMax; ++nu) hP.SetBinContent(nu+1, PtrueNom[nu]);
    hP.Write();
  }

  std::vector<double> qDetNom;
  OccToQdet(occDet, qDetNom);
  TH1D hQ("qdet_detected", "q_{det}(n);n;Probability", nuMax+1, -0.5, nuMax+0.5);
  for (int n = 0; n <= nuMax; ++n) hQ.SetBinContent(n+1, qDetNom[n]);
  hQ.Write();

  for (int nu = 0; nu <= nuMax; ++nu) {
    StrueFinal[nu]->Write(TString::Format("final_trueSpectrum_nu%d", nu));
  }

  out.Close();

  WriteSummaryAndPlots(baseDir.Data(), prefix, paris, methodTag, nuMax, StrueFinal, /*Emin_keV=*/100.0);

  for (auto* h : Smeas) delete h;
  for (auto* h : StrueFinal) delete h;

  std::cout << "[OK] Wrote: " << outPath << "\n";
  return true;
}

// -------------------------
// Driver: detect PARIS list from file (using n=0 hist), then unmix
// -------------------------
void UnmixMultiplicitySpectra3_Scan(const char* spectraFile  = "bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
                                   const char* outDir       = "mult_true_rawspectra",
                                   const char* prefix       = "bckgnd",
                                   const char* multRuns     = "mult_fissions_per_run.txt",
                                   const char* histTemplate = "sum_%dNeutronMultiplicityGammaspectrumRes11keVPARIS%d",
                                   const char* methodTag    = "NeutronMultiplicityRes11keV",
                                   double epsNom            = 0.16286,
                                   double epsSigma          = 0.0,
                                   int nuMax                = 10,
                                   int nIterPriorEM         = 60,
                                   int nToys                = 0,
                                   bool useToyMeanAsCentral = false,
                                   const char* weightMode   = "response",
                                   const char* unmixMode    = "subtract",
                                   bool forcePaperPrior     = true,
                                   bool assumePoissonErrorsIfMissing = true)
{
  if (epsNom > 1.0) { std::cout << "[INFO] epsNom>1 interpreted as percent\n"; epsNom /= 100.0; }
  if (epsNom <= 0.0 || epsNom >= 1.0) {
    std::cerr << "[ERROR] Invalid epsNom=" << epsNom << " (must be in (0,1))\n";
    return;
  }

  const WeightMode wMode = ParseWeightMode(weightMode);
  const UnmixMode uMode  = ParseUnmixMode(unmixMode);

  // Discover detectors from file keys (by presence of n=0 histogram)
  std::vector<int> parisList;
  {
    TFile f(spectraFile, "READ");
    if (f.IsZombie()) {
      std::cerr << "[ERROR] Cannot open spectraFile=" << spectraFile << "\n";
      return;
    }

    TIter it(f.GetListOfKeys());
    while (auto* obj = it()) {
      auto* k = dynamic_cast<TKey*>(obj);
      if (!k) continue;
      TString name = k->GetName();
      if (!name.BeginsWith("sum_0NeutronMultiplicityGammaspectrumRes11keVPARIS")) continue;
      int paris = -1;
      if (!ParseParisFromKeyName(name, paris)) continue;
      parisList.push_back(paris);
    }
  }
  if (parisList.empty()) {
    std::cerr << "[ERROR] No PARIS detectors discovered from key prefix sum_0NeutronMultiplicity... in " << spectraFile << "\n";
    std::cerr << "        If your histogram names differ, adjust histTemplate/methodTag and this discovery rule.\n";
    return;
  }
  std::sort(parisList.begin(), parisList.end());
  parisList.erase(std::unique(parisList.begin(), parisList.end()), parisList.end());

  // --------- Prior handling ---------
  std::vector<double> PtruePaper, dPtruePaper;
  bool useFixedPtrue = false;
  if (forcePaperPrior) {
    const bool havePaper = GetPaperPrior(nuMax, PtruePaper, dPtruePaper);
    if (!havePaper) {
      std::cerr << "[ERROR] Could not build paper prior (internal).\n";
      return;
    }
    EnforcePositiveFloorAndNormalize(PtruePaper, 1e-15);
    useFixedPtrue = true;
    std::cout << "[INFO] Using FIXED paper P_true (hardcoded) for nu=0.." << nuMax << "\n";
    if (wMode == WeightMode::kResponse) {
      std::cout << "[INFO] weightMode=response: P_true is recorded but not used in W=P(n|nu).\n";
    }
  }

  // Occurrences from multRuns (VALID blocks preferred)
  std::map<std::string, std::vector<double>> blocksOcc;
  const bool haveBlocks = ReadValidBlocks(multRuns, nuMax, blocksOcc);
  if (haveBlocks) std::cout << "[INFO] Found VALID_* blocks in " << multRuns << "\n";
  else std::cout << "[INFO] No VALID blocks found in " << multRuns << " (fallback to run-by-run table)\n";

  std::cout << "[INFO] Settings: epsNom=" << epsNom << " epsSigma=" << epsSigma
            << " nuMax=" << nuMax << " nIterPriorEM=" << nIterPriorEM
            << " nToys=" << nToys << " spectraFile=" << spectraFile << "\n";

  for (int paris : parisList) {

    std::vector<double> occDet(nuMax + 1, 0.0);
    std::string usedKey;

    bool gotOcc = false;
    if (haveBlocks) {
      gotOcc = GetOccForParis(blocksOcc, paris, nuMax, occDet, &usedKey);
      if (gotOcc) std::cout << "[INFO] PARIS" << paris << ": occurrences from block " << usedKey << "\n";
    }
    if (!gotOcc) {
      gotOcc = ReadRunByRunTable(multRuns, nuMax, occDet);
      if (gotOcc) std::cout << "[INFO] PARIS" << paris << ": occurrences from run-by-run table\n";
    }
    if (!gotOcc) {
      std::cerr << "[WARN] PARIS" << paris << ": cannot read multiplicity occurrences -> using flat occ\n";
      for (double& v : occDet) v = 1.0;
    }

    const bool ok = UnmixOneDetector_Toys_FromFile(spectraFile,
                                                   histTemplate,
                                                   outDir,
                                                   prefix,
                                                   methodTag,
                                                   paris,
                                                   nuMax,
                                                   occDet,
                                                   PtruePaper,
                                                   useFixedPtrue,
                                                   epsNom,
                                                   epsSigma,
                                                   nIterPriorEM,
                                                   nToys,
                                                   useToyMeanAsCentral,
                                                   0,
                                                   wMode,
                                                   uMode,
                                                   assumePoissonErrorsIfMissing);

    if (!ok) {
      std::cerr << "[WARN] Skipped PARIS" << paris << " (missing inputs?)\n";
    }
  }

  std::cout << "[INFO] Done. Outputs in: " << outDir << "\n";
}
