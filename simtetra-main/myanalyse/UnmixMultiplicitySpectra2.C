// ============================================================================
// UnmixMultiplicitySpectra_TriangularToys.C
// ----------------------------------------------------------------------------
// Goal (THIS matches your description):
//   Starting from the highest detected multiplicity nmax (taken as "true-ish"),
//   reconstruct true spectra S_true(nu,E) by descending back-substitution:
//     S_meas(n,E) = sum_{nu>=n} f_cond(n,nu) * S_true(nu,E)
//   where
//     f_cond(n,nu) = P(nu|n) ∝ P_true(nu) * Binom(nu,n)*eps^n*(1-eps)^(nu-n).
//
// Unmixing (descending n):
//   S_true(n,E) = [ S_meas(n,E) - sum_{nu>n} f_cond(n,nu) * S_true(nu,E) ] / f_cond(n,n)
//
// Uncertainties:
//   - Statistical spectrum uncertainties propagate analytically via TH1::Add/Scale (Sumw2).
//   - Weight uncertainties (eps, and q_det -> P_true -> f_cond) are propagated by toys:
//       * fluctuate spectra bins with Gaussian(mu=content, sigma=error) (clipped >=0)
//       * fluctuate epsilon with Gaussian(eps_nom, eps_sigma) (clipped to (0,1))
//       * fluctuate q_det(n) using Dirichlet(alpha = occurrences + 1)
//       * infer P_true from q_det with EM
//       * rebuild f_cond
//       * re-run triangular unmix
//     Welford accumulation provides per-bin variance (robust).
//
// Inputs:
//   - Spectra: <prefix>_<n>N_PARIS<id>_SpectrumProperties_<method>.root
//     histogram: "final_spectrum_per_fission_per_MeV" (x-axis keV, content per MeV)
//   - Multiplicity summary: mult_fissions_per_run.txt (your provided file)
//
// Example:
//   root -l
//   .L UnmixMultiplicitySpectra_TriangularToys.C+
//   UnmixMultiplicitySpectra_Scan("mult_perMev_perFission",
//                                 "mult_true_triangular",
//                                 "multPlus_RespSys3",
//                                 "",                        // pTrueFile (optional)
//                                 "mult_fissions_per_run.txt",
//                                 0.157, 0.002,              // eps_nom, eps_sigma
//                                 10,                        // nuMax
//                                 60,                        // nIterPriorEM
//                                 300,                       // nToys
//                                 false);                    // useToyMeanAsCentral
// ============================================================================

#include "TFile.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TGraphErrors.h"
#include "TMath.h"
#include "TString.h"
#include "TRandom3.h"
#include "TSystem.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TList.h"
#include "TRandom.h"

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
// Helpers: histogram IO
// -------------------------
static TH1D* GetFinalSpectrumPerMeV(TFile& f)
{
  const char* names[] = {
    "final_spectrum_per_fission_per_MeV",
    "final_spectrum_per_fission_per_Mev",
    "final_spectrum_per_fission_per_meV",
    "final_spectrum_per_fission",
    nullptr
  };
  for (int i = 0; names[i]; ++i) {
    auto* h = dynamic_cast<TH1D*>(f.Get(names[i]));
    if (h) return h;
  }
  return nullptr;
}

static TH1D* CloneDetach(TH1D* h, const char* name)
{
  if (!h) return nullptr;
  auto* c = dynamic_cast<TH1D*>(h->Clone(name));
  if (!c) return nullptr;
  c->SetDirectory(nullptr);
  if (c->GetSumw2N() <= 0) c->Sumw2(true);
  return c;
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
  const bool xIsKeV = (xmax > 200.0);              // heuristique robuste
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

    const double y  = h->GetBinContent(ib);   // /MeV/fission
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

  // texte récap
  const double Emax_keV = (!Strue.empty() && Strue[0]) ? Strue[0]->GetXaxis()->GetXmax() : 0.0;
  const double Emax_MeV = (Emax_keV > 200.0) ? (Emax_keV / 1000.0) : Emax_keV; // if x axis is already MeV, keep value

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

  // 1) Ngamma vs nu
  {
    TCanvas c("cNgamma", "Ngamma vs nu", 900, 650);
    TGraphErrors gr(n, xNu.data(), yN.data(), exNu.data(), eyN.data());
    gr.SetTitle(TString::Format("PARIS%d %s : N_{#gamma,true} (E>%.0f keV) vs #nu_{true};#nu_{true};N_{#gamma,true} per fission",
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

  // 2) Emean vs nu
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

  // 3) <E> vs Ngamma
  {
    TCanvas c("cEbarVsN", "Ebar vs Ngamma", 900, 650);
    TGraphErrors gr(n, yN.data(), yE.data(), eyN.data(), eyE.data());
    gr.SetTitle(TString::Format("PARIS%d %s : <E>_{true} vs N_{#gamma,true} (E>%.0f keV);N_{#gamma,true} per fission;<E>_{true} [keV]",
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

static bool ParseParisAndMultFromName(const TString& name,
                                      const char* prefix,
                                      int& outN,
                                      int& outParis)
{
  outN = -1;
  outParis = -1;
  if (!name.EndsWith(".root")) return false;
  if (!name.Contains("_SpectrumProperties_")) return false;

  if (prefix && prefix[0] != '\0') {
    const TString pref = TString::Format("%s_", prefix);
    if (!name.BeginsWith(pref)) return false;
  }

  const Ssiz_t posNP = name.Index("N_PARIS");
  if (posNP == kNPOS) return false;

  int end = (int)posNP - 1;
  int start = end;
  while (start >= 0 && std::isdigit((unsigned char)name[start])) --start;
  ++start;
  if (start > end) return false;
  TString multStr = name(start, end - start + 1);
  outN = multStr.Atoi();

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

  return (outN >= 0 && outParis > 0);
}

static TH1D* LoadMeasuredSpectrum(const char* dir,
                                  const char* prefix,
                                  int n,
                                  int paris,
                                  const char* method)
{
  TString path = TString::Format("%s/%s_%dN_PARIS%d_SpectrumProperties_%s.root",
                                 dir, prefix, n, paris, method);
  if (gSystem->AccessPathName(path.Data())) return nullptr;

  TFile f(path.Data(), "READ");
  if (f.IsZombie()) return nullptr;

  TH1D* hIn = GetFinalSpectrumPerMeV(f);
  if (!hIn) return nullptr;

  TString hname = TString::Format("hMeas_%s_PARIS%d_%dN", method, paris, n);
  return CloneDetach(hIn, hname.Data());
}

// -------------------------
// Read Ptrue (optional) from file
// Accept formats:
//  - one column: P0 P1 ...
//  - two columns: nu  P(nu)
// -------------------------
static bool ReadPtrueFile(const char* path, int nuMax, std::vector<double>& Ptrue)
{
  Ptrue.assign(nuMax + 1, 0.0);
  if (!path || path[0] == '\0') return false;

  std::ifstream in(path);
  if (!in.is_open()) return false;

  std::string line;
  int nextIndex = 0;
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    if (line[0] == '#') continue;

    std::istringstream iss(line);
    int nu = -1;
    double p = 0.0;

    if ((iss >> nu >> p)) {
      if (nu >= 0 && nu <= nuMax) Ptrue[nu] = p;
      continue;
    }

    iss.clear();
    iss.str(line);
    if (iss >> p) {
      if (nextIndex <= nuMax) Ptrue[nextIndex++] = p;
    }
  }

  const double sum = std::accumulate(Ptrue.begin(), Ptrue.end(), 0.0);
  if (sum <= 0.0) return false;
  for (double& v : Ptrue) v /= sum;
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

  // Fill what we can from the paper arrays
  const int nfill = std::min(nuMax, kPaperNuMax);
  for (int nu = 0; nu <= nfill; ++nu) {
    P[nu]  = kPaperPtrue[nu];
    dP[nu] = kPaperdPtrue[nu];
  }

  // If nuMax > 10: leave higher nus at ~0 (tiny floor applied later)
  // Normalize P (important)
  double s = 0.0;
  for (double v : P) s += v;
  if (s <= 0.0) return false;
  for (double& v : P) v /= s;

  return true;
}

// Sample a fluctuated prior from (P, dP), assuming independent Gaussian errors.
// Then clamp >=0 and renormalize.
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

  // Apply tiny floor to avoid exact zeros (helps stability of fcond division)
  for (double& v : Pout) if (v < floorVal) v = floorVal;

  // Renormalize
  double sum = 0.0;
  for (double v : Pout) sum += v;
  if (sum > 0.0) for (double& v : Pout) v /= sum;
}

// -------------------------
// Read q_det from your mult_fissions_per_run.txt
// Two ways:
//   (A) VALID blocks (preferred): "# VALID_PARIS130" etc, then lines "n  occ"
//   (B) run-by-run table fallback: sum Nmult0..NmultK
//
// We also return occurrences (unnormalized) to build Dirichlet for toys.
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
      // strip "# " and leading spaces
      while (!tmp.empty() && (tmp[0] == '#' || std::isspace((unsigned char)tmp[0]))) tmp.erase(tmp.begin());

      if (tmp.rfind("VALID_", 0) == 0) {
        std::istringstream iss(tmp);
        std::string key;
        iss >> key; // e.g. VALID_PARIS130 or VALID_DEFAULT_FOR_NONVETO_DETS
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
                       std::vector<std::vector<double>>& fcond,
                       std::vector<double>* QmodelOut=nullptr)
{
  fcond.assign(nuMax + 1, std::vector<double>(nuMax + 1, 0.0));
  std::vector<double> Q(nuMax + 1, 0.0);

  for (int n = 0; n <= nuMax; ++n) {
    double sum = 0.0;
    for (int nu = n; nu <= nuMax; ++nu) {
      const double c = Ptrue[nu] * R[n][nu];
      fcond[n][nu] = c;
      sum += c;
    }
    Q[n] = sum;
    if (sum > 0.0) {
      for (int nu = 0; nu <= nuMax; ++nu) fcond[n][nu] /= sum;
    }
  }
  if (QmodelOut) *QmodelOut = Q;
}

// -------------------------
// One-step triangular unmix (with analytic spectrum-error propagation only)
// Uses f_cond weights and divides by diagonal.
// -------------------------
static bool TriangularUnmix_OneDetector(const char* inputDir,
                                       const char* outDir,
                                       const char* prefix,
                                       const char* method,
                                       int paris,
                                       int nuMax,
                                       const std::vector<std::vector<double>>& W,
                                       UnmixMode unmixMode,
                                       std::vector<TH1D*>& StrueOut)
{
  std::vector<TH1D*> Smeas(nuMax + 1, nullptr);
  for (int n = 0; n <= nuMax; ++n) {
    Smeas[n] = LoadMeasuredSpectrum(inputDir, prefix, n, paris, method);
    if (!Smeas[n]) {
      for (auto* h : Smeas) delete h;
      return false;
    }
  }

  std::vector<TH1D*> Strue(nuMax + 1, nullptr);
  for (int n = nuMax; n >= 0; --n) {
    TString name = TString::Format("final_trueSpectrum_nu%d", n);
    TH1D* h = CloneDetach(Smeas[n], name.Data());
    if (!h) {
      for (auto* x : Smeas) delete x;
      for (auto* x : Strue) delete x;
      return false;
    }

    for (int nu = n + 1; nu <= nuMax; ++nu) {
      const double w = W[n][nu];
      if (w == 0.0) continue;
      if (!Strue[nu]) {
        std::cerr << "[ERROR] Internal: Strue[" << nu << "] not built yet.\n";
        for (auto* x : Smeas) delete x;
        for (auto* x : Strue) delete x;
        delete h;
        return false;
      }
      // Propagates var: var(h) += w^2 var(Strue[nu])
      h->Add(Strue[nu], -w);
    }

    if (unmixMode == UnmixMode::kSolve) {
      const double wdiag = W[n][n];
      if (wdiag <= 0.0) {
        std::cerr << "[ERROR] W[" << n << "," << n << "]=0 -> cannot divide (unmixMode=solve).\n";
        for (auto* x : Smeas) delete x;
        for (auto* x : Strue) delete x;
        delete h;
        return false;
      }
      // Propagates var scaling: var /= wdiag^2
      h->Scale(1.0 / wdiag);
    }

    ClampNegativeBinsToZero(h, false);
    Strue[n] = h;
  }

  for (auto* h : Smeas) delete h;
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

  void reset(int nb) { n.assign(nb,0); mean.assign(nb,0.0); M2.assign(nb,0.0); }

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
// Dirichlet sampling for q_det from occurrences
// alpha_i = occ_i + 1
// sample via gamma draws
// -------------------------
// -------------------------
// Gamma sampler (portable): Marsaglia-Tsang for k>=1,
// and k<1 via boost: Gamma(k) = Gamma(k+1)*U^(1/k).
// theta is scale (mean = k*theta).
// -------------------------
static double SampleGamma_MT(TRandom3& rng, double k, double theta)
{
  if (k <= 0.0 || theta <= 0.0) return 0.0;

  // k < 1: use boost
  if (k < 1.0) {
    const double u = std::max(1e-16, rng.Rndm());
    return SampleGamma_MT(rng, k + 1.0, theta) * std::pow(u, 1.0 / k);
  }

  // Marsaglia-Tsang for k >= 1
  const double d = k - 1.0 / 3.0;
  const double c = 1.0 / std::sqrt(9.0 * d);

  while (true) {
    double x = rng.Gaus(0.0, 1.0);
    double v = 1.0 + c * x;
    if (v <= 0.0) continue;
    v = v * v * v;

    const double u = rng.Rndm();

    // Squeeze test
    if (u < 1.0 - 0.0331 * (x * x) * (x * x)) {
      return theta * d * v;
    }

    // Log test
    if (std::log(u) < 0.5 * x * x + d * (1.0 - v + std::log(v))) {
      return theta * d * v;
    }
  }
}

// -------------------------
// Dirichlet sampling for q_det from occurrences
// alpha_i = occ_i + 1
// sample via gamma draws (portable).
// -------------------------
static void SampleDirichlet(TRandom3& rng,
                            const std::vector<double>& occ,
                            std::vector<double>& qOut)
{
  const int K = (int)occ.size();
  qOut.assign(K, 0.0);

  double sum = 0.0;
  for (int i = 0; i < K; ++i) {
    const double alpha = std::max(0.0, occ[i]) + 1.0;
    const double g = SampleGamma_MT(rng, alpha, 1.0); // theta=1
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
// Main worker: nominal + toy uncertainties on weights
// -------------------------
static bool UnmixOneDetectorOneMethod_Toys(const char* inputDir,
                                          const char* outDir,
                                          const char* prefix,
                                          const char* method,
                                          int paris,
                                          int nuMax,
                                          const std::vector<double>& occDet,   // occurrences for q_det toys
                                          const std::vector<double>& PtrueFixedOrEmpty,
                                          bool useFixedPtrue,
                                          double epsNom,
                                          double epsSigma,
                                          int nIterPriorEM,
                                          int nToys,
                                          bool useToyMeanAsCentral,
                                          ULong64_t seed,
                                          WeightMode weightMode,
                                          UnmixMode unmixMode)
{
  // Load measured spectra
  std::vector<TH1D*> Smeas(nuMax + 1, nullptr);
  for (int n = 0; n <= nuMax; ++n) {
    Smeas[n] = LoadMeasuredSpectrum(inputDir, prefix, n, paris, method);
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
    // Python WEIGHT_MODE='response': W[n,nu]=P(n|nu)
    Wnom = Rnom;

    // Optional: record a fixed P_true if the caller provided one (for bookkeeping only).
    if (useFixedPtrue && (int)PtrueFixedOrEmpty.size() >= nuMax + 1) {
      PtrueNom = PtrueFixedOrEmpty;
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);
    }
  } else {
    // Python WEIGHT_MODE='conditional': W[n,nu]=P(nu|n)
    if (useFixedPtrue) {
      PtrueNom = PtrueFixedOrEmpty;
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);

      std::vector<double> tmpP;
      GetPaperPrior(nuMax, tmpP, dPpaper); // dPpaper filled (used only if fixed prior)
    } else {
      // infer from nominal q_det (from occurrences)
      std::vector<double> qDetNom;
      OccToQdet(occDet, qDetNom);
      if (!InferPtrue_EM(qDetNom, Rnom, nuMax, nIterPriorEM, PtrueNom)) {
        // fallback flat
        PtrueNom.assign(nuMax + 1, 1.0);
        for (double& v : PtrueNom) v /= (nuMax + 1);
      }
      EnforcePositiveFloorAndNormalize(PtrueNom, 1e-15);
    }

    BuildFcond(PtrueNom, Rnom, nuMax, Wnom);
  }

  // ---------- Nominal unmix (analytic stat only) ----------
  std::vector<TH1D*> StrueNom;
  if (!TriangularUnmix_OneDetector(inputDir, outDir, prefix, method, paris, nuMax, Wnom, unmixMode, StrueNom)) {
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

    // fluctuate eps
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
      // fluctuate q_det -> infer Ptrue unless fixed
      std::vector<double> PtrueToy(nuMax + 1, 0.0);
      if (useFixedPtrue) {
        // Fluctuate paper prior using its 1-sigma uncertainties
        SamplePaperPriorGaussian(rng, PtrueNom, dPpaper, PtrueToy, 1e-18);
        EnforcePositiveFloorAndNormalize(PtrueToy, 1e-15);
      } else {
        std::vector<double> qToy;
        SampleDirichlet(rng, occDet, qToy);

        if (!InferPtrue_EM(qToy, Rtoy, nuMax, nIterPriorEM, PtrueToy)) {
          PtrueToy = PtrueNom; // fallback to nominal
        }
        EnforcePositiveFloorAndNormalize(PtrueToy, 1e-15);
      }

      BuildFcond(PtrueToy, Rtoy, nuMax, Wtoy);
    }

    // build toy spectra: clone once, fill fluctuated content+error
    std::vector<TH1D*> SmeasToy(nuMax + 1, nullptr);
    for (int n = 0; n <= nuMax; ++n) {
      SmeasToy[n] = CloneDetach(Smeas[n], TString::Format("hToy_%d_n%d", itoy, n));
      SmeasToy[n]->Reset("ICES");
      for (int ib = 1; ib <= nb; ++ib) {
        const double mu = Smeas[n]->GetBinContent(ib);
        const double sg = Smeas[n]->GetBinError(ib);
        double x = (sg > 0.0) ? rng.Gaus(mu, sg) : mu;
        if (x < 0.0) x = 0.0;
        SmeasToy[n]->SetBinContent(ib, x);
        // keep same sigma as "known measurement uncertainty" for the toy input
        SmeasToy[n]->SetBinError(ib, sg);
      }
    }

    // triangular unmix using toy fcond
    std::vector<TH1D*> StrueToy(nuMax + 1, nullptr);
    // manual unmix but using SmeasToy already in memory:
    for (int n = nuMax; n >= 0; --n) {
      TH1D* h = CloneDetach(SmeasToy[n], TString::Format("hTrueToy_%d_nu%d", itoy, n));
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

    // accumulate
    for (int nu = 0; nu <= nuMax; ++nu) {
      for (int ib = 1; ib <= nb; ++ib) {
        acc[nu].add(ib-1, StrueToy[nu]->GetBinContent(ib));
      }
    }

    for (auto* h : SmeasToy) delete h;
    for (auto* h : StrueToy) delete h;
  }

  // ---------- Build final output spectra with toy errors ----------
  // Start from nominal as central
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
  TString baseDir = TString::Format("%s/PARIS%d/%s/Triangular", outDir, paris, method);
  gSystem->mkdir(baseDir.Data(), true);

  TString outPath = TString::Format("%s/%s_true_PARIS%d_%s_Triangular.root",
                                    baseDir.Data(), prefix, paris, method);
  TFile out(outPath.Data(), "RECREATE");
  if (out.IsZombie()) {
    std::cerr << "[ERROR] Cannot create output: " << outPath << "\n";
    for (auto* h : Smeas) delete h;
    for (auto* h : StrueFinal) delete h;
    return false;
  }

  // save priors and qdet used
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

  // Produce Python-like summary products (txt + Ngamma/Ebar plots)
  WriteSummaryAndPlots(baseDir.Data(), prefix, paris, method, nuMax, StrueFinal, /*Emin_keV=*/100.0);

  for (auto* h : Smeas) delete h;
  for (auto* h : StrueFinal) delete h;

  std::cout << "[OK] Wrote: " << outPath << "\n";
  return true;
}

// -------------------------
// Scan driver
// -------------------------
void UnmixMultiplicitySpectra_Scan(const char* inputDir   = "mult_perMev_perFission",
                                   const char* outDir     = "mult_pythonlike_solve",
                                   const char* prefix     = "multPlus_RespSys3",
                                   const char* pTrueFile  = "",                       // optional (paper prior)
                                   const char* multRuns   = "mult_fissions_per_run.txt",
                                   double epsNom          = 0.16286, // 16.286% efficiency
                                   double epsSigma        = 0.002,
                                   int nuMax              = 10,
                                   int nIterPriorEM       = 60,
                                   int nToys              = 500,
                                   bool useToyMeanAsCentral = false,
                                   bool doBayes           = true,
                                   bool doGold            = true,
                                   bool doDirect          = true,
                                   bool doDirectThesis    = true,
                                   const char* weightMode = "response", //never use conditional
                                   const char* unmixMode  = "solve",//"subtract",
                                   bool forcePaperPrior   = true)
{
  if (epsNom > 1.0) { std::cout << "[INFO] epsNom>1 interpreted as percent\n"; epsNom /= 100.0; }
  if (epsNom <= 0.0 || epsNom >= 1.0) {
    std::cerr << "[ERROR] Invalid epsNom=" << epsNom << " (must be in (0,1))\n";
    return;
  }

  const char* methods[] = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  const bool doMethod[] = {doBayes, doGold, doDirect, doDirectThesis};

  const WeightMode wMode = ParseWeightMode(weightMode);
  const UnmixMode uMode = ParseUnmixMode(unmixMode);

  // Find detectors present from filenames
  std::vector<int> parisList;
  {
    TSystemDirectory dir("in", inputDir);
    TList* list = dir.GetListOfFiles();
    if (!list) { std::cerr << "[ERROR] Cannot list directory: " << inputDir << "\n"; return; }

    TIter it(list);
    while (auto* obj = it()) {
      auto* sf = dynamic_cast<TSystemFile*>(obj);
      if (!sf) continue;
      if (sf->IsDirectory()) continue;

      const TString name = sf->GetName();
      int n=-1, paris=-1;
      if (!ParseParisAndMultFromName(name, prefix, n, paris)) continue;
      if (n != 0) continue;
      parisList.push_back(paris);
    }
  }
  if (parisList.empty()) {
    std::cerr << "[ERROR] No input files found in " << inputDir << " for prefix=" << prefix << "\n";
    return;
  }
  std::sort(parisList.begin(), parisList.end());
  parisList.erase(std::unique(parisList.begin(), parisList.end()), parisList.end());

  // --------- Prior handling ---------
  // There is no external Ptrue file in your workflow: when forcePaperPrior==true,
  // we always use the hardcoded paper prior (at least for recording in outputs).
  std::vector<double> PtruePaper, dPtruePaper;
  bool useFixedPtrue = false;
  if (forcePaperPrior) {
    if (pTrueFile && pTrueFile[0] != '\0') {
      std::cout << "[INFO] pTrueFile argument ignored (paper prior forced).\n";
    }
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
  } else if (wMode == WeightMode::kConditional) {
    // optional external Ptrue file (legacy)
    if (pTrueFile && pTrueFile[0] != '\0') {
      if (!ReadPtrueFile(pTrueFile, nuMax, PtruePaper)) {
        std::cerr << "[WARN] Could not read pTrueFile=" << pTrueFile << " -> will infer P_true from q_det.\n";
        PtruePaper.clear();
      } else {
        useFixedPtrue = true;
      }
    }
  }

  // Read VALID blocks once (preferred), else fallback run-by-run
  std::map<std::string, std::vector<double>> blocksOcc;
  const bool haveBlocks = ReadValidBlocks(multRuns, nuMax, blocksOcc);
  if (haveBlocks) std::cout << "[INFO] Found VALID_* blocks in " << multRuns << "\n";
  else std::cout << "[INFO] No VALID blocks found in " << multRuns << " (will fallback to run-by-run table)\n";

  std::cout << "[INFO] Settings: epsNom=" << epsNom << " epsSigma=" << epsSigma
            << " nuMax=" << nuMax << " nIterPriorEM=" << nIterPriorEM
            << " nToys=" << nToys << "\n";

  // Loop
  for (int paris : parisList) {

    // Build occurrences for this detector (needed even if fixed prior, for qdet saving / optional toys)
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

    for (int im = 0; im < 4; ++im) {
      if (!doMethod[im]) continue;
      const char* method = methods[im];

      const bool ok = UnmixOneDetectorOneMethod_Toys(inputDir, outDir, prefix, method, paris, nuMax,
                                                     occDet,
                                                     PtruePaper,
                                                     useFixedPtrue, // fixed only relevant for conditional
                                                     epsNom, epsSigma,
                                                     nIterPriorEM,
                                                     nToys,
                                                     useToyMeanAsCentral,
                                                     0,
                                                     wMode,
                                                     uMode);

      if (!ok) {
        std::cerr << "[WARN] Skipped PARIS" << paris << " method=" << method << " (missing inputs?)\n";
      }
    }
  }

  std::cout << "[INFO] Done. Outputs in: " << outDir << "\n";
}

// Convenience wrapper matching the provided Python defaults:
//   WEIGHT_MODE='response' and UNMIX_MODE='subtract'
// (no need for P_true; you can also set nToys=0 to match the Python analytic-only run)
void UnmixMultiplicitySpectra_Scan_PythonLike(const char* inputDir   = "mult_perMev_perFission",
                                             const char* outDir     = "mult_true_pythonlike",
                                             const char* prefix     = "multPlus_RespSys3",
                                             const char* multRuns   = "mult_fissions_per_run.txt",
                                             double epsNom          = 0.16286,
                                             double epsSigma        = 0.0,
                                             int nuMax              = 10,
                                             int nIterPriorEM       = 60,
                                             int nToys              = 0,
                                             bool useToyMeanAsCentral = false,
                                             bool doBayes           = true,
                                             bool doGold            = true,
                                             bool doDirect          = true,
                                             bool doDirectThesis    = true)
{
  UnmixMultiplicitySpectra_Scan(inputDir, outDir, prefix,
                               "", multRuns,
                               epsNom, epsSigma,
                               nuMax,
                               nIterPriorEM,
                               nToys,
                               useToyMeanAsCentral,
                               doBayes, doGold, doDirect, doDirectThesis,
                               "response", "subtract",
                               /*forcePaperPrior=*/true);
}