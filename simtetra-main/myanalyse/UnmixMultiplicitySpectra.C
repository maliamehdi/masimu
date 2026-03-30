// ============================================================================
// UnmixMultiplicitySpectra.C
// ----------------------------------------------------------------------------
// Goal:
//   Given measured spectra S_meas(n, E) for detected neutron multiplicity n,
//   reconstruct true spectra S_true(nu, E) for emitted multiplicity nu using
//   a binomial detection model with efficiency epsilon and a prior P_true(nu).
//
// Model:
//   C[n,nu] = P_true(nu) * Binom(nu,n) * eps^n * (1-eps)^(nu-n)   for nu>=n
//   Q_model[n] = sum_nu C[n,nu]
//   f_cond[n,nu] = C[n,nu] / Q_model[n]  = fraction of detected-n coming from true-nu
//
// Mixture assumption for spectra:
//   S_meas(n, E) = sum_{nu>=n} f_cond[n,nu] * S_true(nu, E)
//
// Recursive solve (descending n):
//   S_true(n, E) = ( S_meas(n,E) - sum_{nu>n} f_cond[n,nu]*S_true(nu,E) ) / f_cond[n,n]
//   For the highest multiplicity, f_cond[nmax,nmax]=1.
//
// Uncertainties:
//   Errors are propagated assuming uncorrelated spectra between n bins.
//   ROOT's TH1::Add with Sumw2 handles: var(out) += a^2 var(in).
//
// Input files expected (SpectrumProperties outputs):
//   <prefix>_<n>N_PARIS<angle>_SpectrumProperties_<method>.root
//   containing TH1D "final_spectrum_per_fission_per_MeV" (keV axis).
//
// Example:
//   root -l
//   .L UnmixMultiplicitySpectra.C+
//   UnmixMultiplicitySpectra_Scan("mult_perMev_perFission",
//                                 "mult_true",
//                                 "multPlus_RespSys3",
//                                 "Ptrue.txt",
//                                 0.158,
//                                 10);
// ============================================================================

#include "TFile.h"
#include "TCanvas.h"
#include "TH1D.h"
#include "TGraphErrors.h"
#include "TLegend.h"
#include "TMath.h"
#include "TString.h"
#include "TSystem.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TList.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

// Forward declarations (order matters for ACLiC)
static void EnforcePositivePriorFloor(std::vector<double>& Ptrue, double floorVal);

static bool ReadDetectedMultiplicityFromMultFissionsPerRun(const char* path,
                                                          int nuMax,
                                                          std::vector<double>& qDet,
                                                          double& totalFissions)
{
  qDet.assign(nuMax + 1, 0.0);
  totalFissions = 0.0;

  if (!path || path[0] == '\0') return false;
  std::ifstream in(path);
  if (!in.is_open()) return false;

  std::string line;
  double sumOccAll = 0.0;

  while (std::getline(in, line)) {
    if (line.empty()) continue;
    if (line[0] == '#') continue;

    std::istringstream iss(line);
    std::string file;
    int run = 0;
    double goodFiss = 0.0;
    if (!(iss >> file >> run >> goodFiss)) continue;

    totalFissions += goodFiss;

    // Then Nmult0 ... NmultK columns follow
    for (int n = 0; n <= nuMax; ++n) {
      double v = 0.0;
      if (!(iss >> v)) v = 0.0;
      qDet[n] += v;
      sumOccAll += v;
    }
  }

  // We want qDet to be a proper distribution (sum over n = 1) consistent with
  // the spectra selection (n=0..nuMax). If there is a tail n>nuMax, sumOccAll
  // can be < totalFissions.
  if (totalFissions > 0.0 && sumOccAll > 0.0) {
    const double frac = sumOccAll / totalFissions;
    const double rel = std::fabs(sumOccAll - totalFissions) / totalFissions;
    if (rel > 1e-3) {
      std::cerr << "[WARN] mult_fissions_per_run: sum(occurrences n<=nuMax)=" << std::fixed << std::setprecision(0)
                << sumOccAll << " differs from total good fissions=" << totalFissions
                << " (frac covered=" << std::setprecision(4) << frac << ")\n";
    }
  }

  const double norm = sumOccAll;
  if (norm <= 0.0) return false;
  for (double& v : qDet) v /= norm;
  return true;
}

static bool ReadValidMultiplicityBlocksFromSummary(const char* path,
                                                   int nuMax,
                                                   std::map<std::string, std::vector<double>>& blocks,
                                                   std::map<std::string, double>* validTotalsOut = nullptr)
{
  blocks.clear();
  if (validTotalsOut) validTotalsOut->clear();
  if (!path || path[0] == '\0') return false;
  std::ifstream in(path);
  if (!in.is_open()) return false;

  std::string line;
  std::string currentKey;
  bool expectHeader = false;

  while (std::getline(in, line)) {
    if (line.empty()) {
      currentKey.clear();
      expectHeader = false;
      continue;
    }

    // We parse blocks like:
    //   # VALID_PARIS130
    //   # MULT\tVALID
    //   0  974600619
    //   ...
    if (line.rfind("# VALID_", 0) == 0) {
      // Examples:
      //   "# VALID_PARIS130 1826872507"
      //   "# VALID_DEFAULT_FOR_NONVETO_DETS 1926594397"
      std::istringstream iss(line.substr(2)); // strip "# "
      std::string key;
      double totalValidFissions = 0.0;
      if (!(iss >> key)) continue;
      if (iss >> totalValidFissions) {
        if (validTotalsOut) (*validTotalsOut)[key] = totalValidFissions;
      }

      currentKey = key;
      blocks[currentKey] = std::vector<double>(nuMax + 1, 0.0);
      expectHeader = true;
      continue;
    }

    if (!currentKey.empty() && line.rfind("#", 0) == 0) {
      // skip comment lines inside the block (e.g. "# MULT\tVALID")
      expectHeader = false;
      continue;
    }

    if (currentKey.empty()) continue;
    (void)expectHeader;

    std::istringstream iss(line);
    int mult = -1;
    double val = 0.0;
    if (!(iss >> mult >> val)) continue;
    if (mult >= 0 && mult <= nuMax) {
      blocks[currentKey][mult] = val;
    }
  }

  // drop empty blocks
  for (auto it = blocks.begin(); it != blocks.end(); ) {
    double sum = 0.0;
    for (double v : it->second) sum += v;
    if (sum <= 0.0) it = blocks.erase(it);
    else ++it;
  }
  return !blocks.empty();
}

static bool GetQdetForParisFromValidBlocks(const std::map<std::string, std::vector<double>>& blocks,
                                          const std::map<std::string, double>* validTotals,
                                          int paris,
                                          int nuMax,
                                          std::vector<double>& qDet)
{
  qDet.assign(nuMax + 1, 0.0);

  auto pickKey = [&](int p) -> std::string {
    // Only some detectors have veto-skipped subsets. Others use default.
    if (p == 130 || p == 262 || p == 278 || p == 305) {
      return std::string("VALID_PARIS") + std::to_string(p);
    }
    return "VALID_DEFAULT_FOR_NONVETO_DETS";
  };

  const std::string key = pickKey(paris);
  auto it = blocks.find(key);
  if (it == blocks.end()) return false;
  qDet = it->second;

  double sumOcc = 0.0;
  for (double v : qDet) sumOcc += v;
  if (sumOcc <= 0.0) return false;

  // For inference we need a proper distribution over the *used* multiplicity bins
  // (n=0..nuMax), so we normalize by sumOcc. The VALID total is used as a sanity
  // check: if sumOcc != VALID total, it likely means a tail n>nuMax exists or the
  // multiplicity definition differs.
  if (validTotals) {
    auto itTot = validTotals->find(key);
    if (itTot != validTotals->end() && itTot->second > 0.0) {
      const double validTot = itTot->second;
      const double frac = sumOcc / validTot;
      const double rel = std::fabs(sumOcc - validTot) / validTot;
      if (rel > 1e-3) {
        std::cerr << "[WARN] " << key << ": sum(occurrences n<=nuMax)=" << std::fixed << std::setprecision(0)
                  << sumOcc << " differs from VALID total fissions=" << validTot
                  << " (frac covered=" << std::setprecision(4) << frac << ")\n";
      }
    }
  }

  const double norm = sumOcc;
  for (double& v : qDet) v /= norm;
  return true;
}

static bool InferPtrueFromDetectedMultiplicity_Binomial(const std::vector<double>& qDet,
                                                       double epsilon,
                                                       int nuMax,
                                                       std::vector<double>& PtrueOut)
{
  PtrueOut.assign(nuMax + 1, 0.0);
  if ((int)qDet.size() < nuMax + 1) return false;
  if (epsilon <= 0.0 || epsilon >= 1.0) return false;

  // Model: qDet[n] = Sum_{nu>=n} Ptrue[nu] * Binom(nu,n) * eps^n * (1-eps)^(nu-n)
  // Upper-triangular system in nu, solve by back-substitution from nuMax down.
  const double oneMinus = 1.0 - epsilon;
  for (int n = nuMax; n >= 0; --n) {
    const double diag = std::pow(epsilon, n); // Binom(n,n)=1 and (1-eps)^0=1
    if (diag <= 0.0) return false;

    double rhs = qDet[n] / diag;
    for (int nu = n + 1; nu <= nuMax; ++nu) {
      const double term = PtrueOut[nu]
        * TMath::Binomial(nu, n)
        * std::pow(oneMinus, nu - n);
      rhs -= term;
    }

    if (rhs < 0.0) rhs = 0.0; // enforce non-negativity
    PtrueOut[n] = rhs;
  }

  double sum = 0.0;
  for (double v : PtrueOut) sum += v;
  if (sum <= 0.0) return false;
  for (double& v : PtrueOut) v /= sum;
  return true;
}

static bool InferPtrueFromDetectedMultiplicity_Bayes(const std::vector<double>& qDet,
                                                    double epsilon,
                                                    int nuMax,
                                                    std::vector<double>& PtrueOut,
                                                    int nIter = 30,
                                                    const std::vector<double>* priorIn = nullptr)
{
  PtrueOut.assign(nuMax + 1, 0.0);
  if ((int)qDet.size() < nuMax + 1) return false;
  if (epsilon <= 0.0 || epsilon >= 1.0) return false;
  if (nIter <= 0) nIter = 1;

  // Response R[n,nu] = P(n | nu, eps) (binomial detection)
  // with n<=nu and nu in [0..nuMax].
  std::vector<std::vector<double>> R(nuMax + 1, std::vector<double>(nuMax + 1, 0.0));
  const double oneMinus = 1.0 - epsilon;
  for (int n = 0; n <= nuMax; ++n) {
    for (int nu = n; nu <= nuMax; ++nu) {
      R[n][nu] = TMath::Binomial(nu, n)
        * std::pow(epsilon, n)
        * std::pow(oneMinus, nu - n);
    }
  }

  // Initialize prior
  std::vector<double> P(nuMax + 1, 0.0);
  if (priorIn && (int)priorIn->size() >= nuMax + 1) {
    P = *priorIn;
  } else {
    for (int nu = 0; nu <= nuMax; ++nu) P[nu] = 1.0;
  }
  EnforcePositivePriorFloor(P, 1e-15);

  // Iterative Bayes (D'Agostini)
  for (int it = 0; it < nIter; ++it) {
    std::vector<double> qPred(nuMax + 1, 0.0);
    for (int n = 0; n <= nuMax; ++n) {
      double s = 0.0;
      for (int nu = 0; nu <= nuMax; ++nu) s += P[nu] * R[n][nu];
      qPred[n] = s;
    }

    std::vector<double> Pnew(nuMax + 1, 0.0);
    for (int nu = 0; nu <= nuMax; ++nu) {
      double corr = 0.0;
      for (int n = 0; n <= nuMax; ++n) {
        const double r = R[n][nu];
        if (r <= 0.0) continue;
        const double qp = qPred[n];
        if (qp <= 0.0) continue;
        corr += qDet[n] * (r / qp);
      }
      Pnew[nu] = P[nu] * corr;
    }

    EnforcePositivePriorFloor(Pnew, 1e-15);
    P.swap(Pnew);
  }

  PtrueOut = P;
  return true;
}

static bool WritePtrueToTextFile(const char* path, const std::vector<double>& Ptrue)
{
  if (!path || path[0] == '\0') return false;
  std::ofstream out(path);
  if (!out.is_open()) return false;
  out << "# nu\tP_true(nu)\n";
  out << std::setprecision(12);
  for (int nu = 0; nu < (int)Ptrue.size(); ++nu) {
    out << nu << "\t" << Ptrue[nu] << "\n";
  }
  return true;
}

static void EnforcePositivePriorFloor(std::vector<double>& Ptrue, double floorVal = 1e-15)
{
  if (Ptrue.empty()) return;
  if (floorVal <= 0.0) floorVal = 1e-15;
  for (double& v : Ptrue) {
    if (v < floorVal) v = floorVal;
  }
  double sum = 0.0;
  for (double v : Ptrue) sum += v;
  if (sum > 0.0) {
    for (double& v : Ptrue) v /= sum;
  }
}

static void ClampNegativeBinsToZero(TH1D* h, bool zeroError = false)
{
  if (!h) return;
  const int nb = h->GetNbinsX();
  for (int i = 1; i <= nb; ++i) {
    const double c = h->GetBinContent(i);
    if (c < 0.0) {
      h->SetBinContent(i, 0.0);
      if (zeroError) h->SetBinError(i, 0.0);
    }
  }
}

struct TrueSummary
{
  int    bMin = 0;
  int    bMax = 0;
  double Ngamma = 0.0;
  double SigNgamma = 0.0;
  double Ebar_keV = 0.0;
  double SigEbar_keV = 0.0;
};

static TrueSummary ComputeNgammaAndMeanE(const TH1D* h, double Emin_keV)
{
  TrueSummary out;
  if (!h) return out;

  const int nb = h->GetNbinsX();
  out.bMin = std::max(1, h->GetXaxis()->FindBin(Emin_keV));
  out.bMax = nb;

  double N = 0.0;
  double varN = 0.0;
  double M = 0.0;      // integral of E * spectrum dE, in MeV/fission
  double varM = 0.0;
  double covMN = 0.0;

  for (int i = out.bMin; i <= out.bMax; ++i) {
    const double c = h->GetBinContent(i);
    const double e = h->GetBinError(i);
    const double width_MeV  = h->GetBinWidth(i) / 1000.0;
    const double center_MeV = h->GetXaxis()->GetBinCenter(i) / 1000.0;

    const double a = width_MeV;
    const double b = center_MeV * width_MeV;

    N += c * a;
    varN += (e * a) * (e * a);

    M += c * b;
    varM += (e * b) * (e * b);
    covMN += (a * b) * (e * e);
  }

  out.Ngamma = N;
  out.SigNgamma = (varN > 0.0) ? std::sqrt(varN) : 0.0;

  if (N > 0.0) {
    const double mean_MeV = M / N;
    double varMean = varM / (N * N) + (M * M) * varN / (N * N * N * N) - 2.0 * M * covMN / (N * N * N);
    if (varMean < 0.0) varMean = 0.0;
    out.Ebar_keV = mean_MeV * 1000.0;
    out.SigEbar_keV = std::sqrt(varMean) * 1000.0;
  }

  return out;
}

static int PickColor(int idx)
{
  // avoid 0/white; keep distinct basics
  static const int cols[] = {kRed + 1, kBlue + 1, kGreen + 2, kMagenta + 1, kOrange + 7, kCyan + 1, kViolet + 2};
  const int n = (int)(sizeof(cols) / sizeof(cols[0]));
  return cols[(idx >= 0 ? idx : 0) % n];
}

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

static bool ReadPtrueFile(const char* path, int nuMax, std::vector<double>& Ptrue)
{
  Ptrue.assign(nuMax + 1, 0.0);

  if (!path || path[0] == '\0') return false;
  std::ifstream in(path);
  if (!in.is_open()) {
    std::cerr << "[WARN] Cannot open Ptrue file: " << path << "\n";
    return false;
  }

  // Accept formats:
  //   (a) one column: P0 P1 ... (line-wise)
  //   (b) two columns: nu  P(nu)
  //   (c) with comments starting with '#'

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) continue;
    if (line[0] == '#') continue;

    std::istringstream iss(line);
    int nu = -1;
    double p = 0.0;

    // Try "nu p" first.
    if ((iss >> nu >> p)) {
      if (nu >= 0 && nu <= nuMax) Ptrue[nu] = p;
      continue;
    }

    // Otherwise try single value.
    iss.clear();
    iss.str(line);
    if (iss >> p) {
      // fill next available slot
      for (int i = 0; i <= nuMax; ++i) {
        if (Ptrue[i] == 0.0) { Ptrue[i] = p; break; }
      }
    }
  }

  // Normalize
  double sum = 0.0;
  for (double v : Ptrue) sum += v;
  if (sum <= 0.0) return false;
  for (double& v : Ptrue) v /= sum;
  return true;
}

static void BuildFcond(const std::vector<double>& Ptrue,
                       double epsilon,
                       int nuMax,
                       std::vector<std::vector<double>>& fcond)
{
  fcond.assign(nuMax + 1, std::vector<double>(nuMax + 1, 0.0));

  const double eps = epsilon;
  const double oneMinus = 1.0 - eps;

  std::vector<double> Q(nuMax + 1, 0.0);

  for (int n = 0; n <= nuMax; ++n) {
    for (int nu = n; nu <= nuMax; ++nu) {
      const double c = Ptrue[nu]
        * TMath::Binomial(nu, n)
        * std::pow(eps, n)
        * std::pow(oneMinus, nu - n);
      fcond[n][nu] = c;
      Q[n] += c;
    }
  }

  for (int n = 0; n <= nuMax; ++n) {
    if (Q[n] <= 0.0) continue;
    for (int nu = 0; nu <= nuMax; ++nu) fcond[n][nu] /= Q[n];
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
                                 dir,
                                 prefix,
                                 n,
                                 paris,
                                 method);
  if (gSystem->AccessPathName(path.Data())) return nullptr;

  TFile f(path.Data(), "READ");
  if (f.IsZombie()) return nullptr;

  TH1D* hIn = GetFinalSpectrumPerMeV(f);
  if (!hIn) return nullptr;

  TString hname = TString::Format("hMeas_%s_PARIS%d_%dN", method, paris, n);
  return CloneDetach(hIn, hname.Data());
}

static bool UnmixOneDetectorOneMethod(const char* inputDir,
                                     const char* outDir,
                                     const char* prefix,
                                     const char* method,
                                     int paris,
                                     int nuMax,
                                     const std::vector<std::vector<double>>& fcond,
                                     bool divideByDiag = true)
{
  const double Emin_keV_forSummary = 100.0;

  std::vector<TH1D*> Smeas(nuMax + 1, nullptr);
  for (int n = 0; n <= nuMax; ++n) {
    Smeas[n] = LoadMeasuredSpectrum(inputDir, prefix, n, paris, method);
    if (!Smeas[n]) {
      // if any required n is missing, abort this method/detector
      for (auto* h : Smeas) delete h;
      return false;
    }
  }

  TString baseDir = TString::Format("%s/PARIS%d/%s", outDir, paris, method);
  gSystem->mkdir(baseDir.Data(), true);

  TString summaryPath = TString::Format("%s/true_properties_summary.txt", baseDir.Data());
  std::ofstream summary(summaryPath.Data());
  if (!summary.is_open()) {
    std::cerr << "[WARN] Cannot open summary for writing: " << summaryPath << "\n";
  } else {
    summary << "# Parent inputs: " << inputDir << " prefix=" << prefix << " PARIS" << paris << " method=" << method << "\n";
    summary << "# Columns:\tNu\tHist\tbMin\tbMax\tUseEmin\tEmin_keV\tNgamma_true\tSigNgamma_true\tEbar_keV\tSigEbar\tOutROOT\n";
  }

  // Solve true spectra
  std::vector<TH1D*> Strue(nuMax + 1, nullptr);
  for (int n = nuMax; n >= 0; --n) {
    TString name = TString::Format("hTrue_%s_PARIS%d_nu%d", method, paris, n);
    TH1D* h = CloneDetach(Smeas[n], name.Data());
    if (!h) {
      for (auto* x : Smeas) delete x;
      for (auto* x : Strue) delete x;
      return false;
    }

    for (int nu = n + 1; nu <= nuMax; ++nu) {
      const double w = fcond[n][nu];
      if (w == 0.0) continue;
      if (!Strue[nu]) {
        std::cerr << "[ERROR] Internal: Strue[" << nu << "] not solved yet.\n";
        for (auto* x : Smeas) delete x;
        for (auto* x : Strue) delete x;
        delete h;
        return false;
      }
      h->Add(Strue[nu], -w);
    }

    // Make step-by-step diagnostic plot before clamping (keep raw residual visible)
    {
      TString tag = TString::Format("PARIS%d_%s_n%d", paris, method, n);
      TString cname = TString::Format("c_unmix_%s", tag.Data());
      auto* c = new TCanvas(cname.Data(), cname.Data(), 1100, 750);
      c->SetGrid(0, 0);

      auto* hMeas = CloneDetach(Smeas[n], TString::Format("h_meas_%s", tag.Data()));
      auto* hSubTot = CloneDetach(Smeas[n], TString::Format("h_subtot_%s", tag.Data()));
      if (hSubTot) hSubTot->Reset("ICES");

      std::vector<TH1D*> contrib;
      int colIdx = 0;
      for (int nu = n + 1; nu <= nuMax; ++nu) {
        const double w = fcond[n][nu];
        if (w == 0.0) continue;
        auto* hc = CloneDetach(Strue[nu], TString::Format("h_c_%s_nu%d", tag.Data(), nu));
        if (!hc) continue;
        hc->Scale(w);
        hc->SetLineColor(PickColor(colIdx++));
        hc->SetLineWidth(2);
        contrib.push_back(hc);
        if (hSubTot) hSubTot->Add(hc);
      }

      auto* hResidual = CloneDetach(Smeas[n], TString::Format("h_res_%s", tag.Data()));
      if (hResidual && hSubTot) hResidual->Add(hSubTot, -1.0);

      auto* hTrueRaw = CloneDetach(hResidual ? hResidual : h, TString::Format("h_trueraw_%s", tag.Data()));
      if (hTrueRaw && divideByDiag) {
        const double wdiag = fcond[n][n];
        if (wdiag > 0.0) hTrueRaw->Scale(1.0 / wdiag);
      }

      if (hMeas) {
        hMeas->SetTitle(TString::Format("Unmix step: PARIS%d  %s  n=%d;E_{#gamma} (keV);Counts / MeV / fission", paris, method, n));
        hMeas->SetLineColor(kBlack);
        hMeas->SetLineWidth(3);
      }
      if (hSubTot) {
        hSubTot->SetLineColor(kGray + 2);
        hSubTot->SetLineStyle(2);
        hSubTot->SetLineWidth(3);
      }
      if (hResidual) {
        hResidual->SetLineColor(kBlue + 2);
        hResidual->SetLineWidth(3);
      }
      if (hTrueRaw) {
        hTrueRaw->SetLineColor(kRed + 1);
        hTrueRaw->SetLineWidth(4);
      }

      // y-range spanning all components
      double ymin = 0.0;
      double ymax = 0.0;
      auto upd = [&](const TH1D* hh) {
        if (!hh) return;
        ymax = std::max(ymax, hh->GetMaximum());
        ymin = std::min(ymin, hh->GetMinimum());
      };
      upd(hMeas);
      upd(hSubTot);
      for (auto* hc : contrib) upd(hc);
      upd(hResidual);
      upd(hTrueRaw);

      if (hMeas) {
        const double ypad = (ymax > 0.0) ? 0.20 * ymax : 1.0;
        hMeas->SetMinimum((ymin < 0.0) ? (ymin - ypad) : 0.0);
        hMeas->SetMaximum(ymax + ypad);
        hMeas->Draw("hist");
      }
      for (auto* hc : contrib) hc->Draw("hist same");
      if (hSubTot) hSubTot->Draw("hist same");
      if (hResidual) hResidual->Draw("hist same");
      if (hTrueRaw) hTrueRaw->Draw("hist same");

      auto* leg = new TLegend(0.55, 0.62, 0.89, 0.89);
      leg->SetBorderSize(0);
      leg->SetFillStyle(0);
      if (hMeas) leg->AddEntry(hMeas, "Measured S_{meas}(n)", "l");
      for (auto* hc : contrib) leg->AddEntry(hc, hc->GetName(), "l");
      if (hSubTot) leg->AddEntry(hSubTot, "Sum subtracted", "l");
      if (hResidual) leg->AddEntry(hResidual, "Residual", "l");
      if (hTrueRaw) leg->AddEntry(hTrueRaw, "True (raw)", "l");
      leg->Draw();

      TString outPng = TString::Format("%s/step_n%d.png", baseDir.Data(), n);
      TString outPdf = TString::Format("%s/step_n%d.pdf", baseDir.Data(), n);
      c->SaveAs(outPng.Data());
      c->SaveAs(outPdf.Data());

      delete leg;
      delete hMeas;
      delete hSubTot;
      for (auto* hc : contrib) delete hc;
      delete hResidual;
      delete hTrueRaw;
      delete c;
    }

    if (divideByDiag) {
      const double wdiag = fcond[n][n];
      if (wdiag > 0.0) {
        h->Scale(1.0 / wdiag);
      } else {
        std::cerr << "[WARN] fcond[" << n << "," << n << "]=0 -> cannot divide; leaving unscaled\n";
      }
    }

    // Enforce physical non-negativity recursively
    ClampNegativeBinsToZero(h, /*zeroError=*/false);

    Strue[n] = h;
  }

  TString outPath = TString::Format("%s/%s_true_PARIS%d_%s.root", baseDir.Data(), prefix, paris, method);
  TFile out(outPath.Data(), "RECREATE");
  if (out.IsZombie()) {
    std::cerr << "[ERROR] Cannot create output: " << outPath << "\n";
    for (auto* h : Smeas) delete h;
    for (auto* h : Strue) delete h;
    return false;
  }

  out.cd();
  for (int nu = 0; nu <= nuMax; ++nu) {
    if (Strue[nu]) Strue[nu]->Write(TString::Format("final_trueSpectrum_nu%d", nu));
  }
  out.Close();

  if (summary.is_open()) {
    summary << std::setprecision(8);
    for (int nu = 0; nu <= nuMax; ++nu) {
      if (!Strue[nu]) continue;
      const TrueSummary s = ComputeNgammaAndMeanE(Strue[nu], Emin_keV_forSummary);
      summary
        << nu << "\t"
        << TString::Format("final_trueSpectrum_nu%d", nu) << "\t"
        << s.bMin << "\t" << s.bMax << "\t"
        << 1 << "\t" << Emin_keV_forSummary << "\t"
        << s.Ngamma << "\t" << s.SigNgamma << "\t"
        << s.Ebar_keV << "\t" << s.SigEbar_keV << "\t"
        << outPath.Data() << "\n";
    }
    summary.close();
  }

  // Summary plots: Ngamma_true(nu), Ebar(nu), Ebar(Ngamma_true)
  {
    std::vector<double> xNu;
    std::vector<double> yN;
    std::vector<double> eyN;
    std::vector<double> yE;
    std::vector<double> eyE;

    std::vector<double> xN;
    std::vector<double> exN;
    std::vector<double> yE2;
    std::vector<double> eyE2;

    xNu.reserve(nuMax + 1);
    yN.reserve(nuMax + 1);
    eyN.reserve(nuMax + 1);
    yE.reserve(nuMax + 1);
    eyE.reserve(nuMax + 1);

    for (int nu = 0; nu <= nuMax; ++nu) {
      if (!Strue[nu]) continue;
      const TrueSummary s = ComputeNgammaAndMeanE(Strue[nu], Emin_keV_forSummary);

      xNu.push_back((double)nu);
      yN.push_back(s.Ngamma);
      eyN.push_back(s.SigNgamma);
      yE.push_back(s.Ebar_keV);
      eyE.push_back(s.SigEbar_keV);

      if (s.Ngamma > 0.0) {
        xN.push_back(s.Ngamma);
        exN.push_back(s.SigNgamma);
        yE2.push_back(s.Ebar_keV);
        eyE2.push_back(s.SigEbar_keV);
      }
    }

    if (!xNu.empty()) {
      auto* gN = new TGraphErrors((int)xNu.size());
      for (int i = 0; i < (int)xNu.size(); ++i) {
        gN->SetPoint(i, xNu[i], yN[i]);
        gN->SetPointError(i, 0.0, eyN[i]);
      }
      gN->SetTitle(TString::Format("PARIS%d %s : N_{#gamma}^{true}(E>%.0f keV) vs #nu_{true};#nu_{true};N_{#gamma}^{true} per fission",
                                   paris, method, Emin_keV_forSummary));
      gN->SetMarkerStyle(20);
      gN->SetMarkerSize(1.0);
      gN->SetLineWidth(2);

      auto* cN = new TCanvas(TString::Format("cNgamma_PARIS%d_%s", paris, method), "", 900, 650);
      cN->SetGrid();
      gN->Draw("AP");
      TString outPng = TString::Format("%s/Ngamma_true_vs_nu.png", baseDir.Data());
      TString outPdf = TString::Format("%s/Ngamma_true_vs_nu.pdf", baseDir.Data());
      cN->SaveAs(outPng.Data());
      cN->SaveAs(outPdf.Data());
      delete cN;
      delete gN;
    }

    if (!xNu.empty()) {
      auto* gE = new TGraphErrors((int)xNu.size());
      for (int i = 0; i < (int)xNu.size(); ++i) {
        gE->SetPoint(i, xNu[i], yE[i]);
        gE->SetPointError(i, 0.0, eyE[i]);
      }
      gE->SetTitle(TString::Format("PARIS%d %s : <E>_{true}(E>%.0f keV) vs #nu_{true};#nu_{true};<E>_{true} (keV)",
                                   paris, method, Emin_keV_forSummary));
      gE->SetMarkerStyle(20);
      gE->SetMarkerSize(1.0);
      gE->SetLineWidth(2);

      auto* cE = new TCanvas(TString::Format("cEbar_PARIS%d_%s", paris, method), "", 900, 650);
      cE->SetGrid();
      gE->Draw("AP");
      TString outPng = TString::Format("%s/Ebar_vs_nu.png", baseDir.Data());
      TString outPdf = TString::Format("%s/Ebar_vs_nu.pdf", baseDir.Data());
      cE->SaveAs(outPng.Data());
      cE->SaveAs(outPdf.Data());
      delete cE;
      delete gE;
    }

    if (!xN.empty()) {
      auto* gEN = new TGraphErrors((int)xN.size());
      for (int i = 0; i < (int)xN.size(); ++i) {
        gEN->SetPoint(i, xN[i], yE2[i]);
        gEN->SetPointError(i, exN[i], eyE2[i]);
      }
      gEN->SetTitle(TString::Format("PARIS%d %s : <E>_{true} vs N_{#gamma}^{true} (E>%.0f keV);N_{#gamma}^{true} per fission;<E>_{true} (keV)",
                                    paris, method, Emin_keV_forSummary));
      gEN->SetMarkerStyle(20);
      gEN->SetMarkerSize(1.0);
      gEN->SetLineWidth(2);

      auto* cEN = new TCanvas(TString::Format("cEbarVsNgamma_PARIS%d_%s", paris, method), "", 900, 650);
      cEN->SetGrid();
      gEN->Draw("AP");
      TString outPng = TString::Format("%s/Ebar_vs_Ngamma_true.png", baseDir.Data());
      TString outPdf = TString::Format("%s/Ebar_vs_Ngamma_true.pdf", baseDir.Data());
      cEN->SaveAs(outPng.Data());
      cEN->SaveAs(outPdf.Data());
      delete cEN;
      delete gEN;
    }
  }

  for (auto* h : Smeas) delete h;
  for (auto* h : Strue) delete h;

  std::cout << "[OK] Wrote: " << outPath << "\n";
  return true;
}

void UnmixMultiplicitySpectra_Scan(const char* inputDir = "mult_perMev_perFission",
                                  const char* outDir   = "mult_true",
                                  const char* prefix   = "multPlus_RespSys3",
                                  const char* pTrueFile= "Ptrue.txt",
                                  double epsilon       = 0.157,
                                  int nuMax            = 10,
                                  int priorInferMode   = 1,   // 0=back-substitution, 1=Bayes iterative
                                  int priorBayesIters  = 30,
                                  bool doBayes         = true,
                                  bool doGold          = true,
                                  bool doDirect        = true,
                                  bool doDirectThesis  = true,
                                  bool divideByDiag    = true)
{
  if (epsilon > 1.0) {
    std::cout << "[INFO] epsilon=" << epsilon << " (>1) -> interpreted as percent\n";
    epsilon /= 100.0;
  }
  if (epsilon <= 0.0 || epsilon >= 1.0) {
    std::cerr << "[ERROR] Invalid epsilon=" << epsilon << " (must be in (0,1))\n";
    return;
  }

  // Load / define P_true (either from file, or auto-inferred per detector)
  std::vector<double> PtrueFromFile;
  const bool havePtrueFile = ReadPtrueFile(pTrueFile, nuMax, PtrueFromFile);
  if (havePtrueFile) {
    EnforcePositivePriorFloor(PtrueFromFile, 1e-15);
    std::cout << "[INFO] Using P_true from file: " << pTrueFile << "\n";
  }

  // If no Ptrue file: parse VALID blocks from mult_fissions_per_run.txt once.
  std::map<std::string, std::vector<double>> validBlocks;
  std::map<std::string, double> validTotals;
  TString mf1 = "mult_fissions_per_run.txt";
  TString mf2 = TString::Format("%s/mult_fissions_per_run.txt", inputDir);
  bool haveValidBlocks = false;
  if (!havePtrueFile) {
    if (!gSystem->AccessPathName(mf1.Data())) {
      haveValidBlocks = ReadValidMultiplicityBlocksFromSummary(mf1.Data(), nuMax, validBlocks, &validTotals);
      if (haveValidBlocks) std::cout << "[INFO] Parsed VALID multiplicity blocks from: " << mf1 << "\n";
    }
    if (!haveValidBlocks && !gSystem->AccessPathName(mf2.Data())) {
      haveValidBlocks = ReadValidMultiplicityBlocksFromSummary(mf2.Data(), nuMax, validBlocks, &validTotals);
      if (haveValidBlocks) std::cout << "[INFO] Parsed VALID multiplicity blocks from: " << mf2 << "\n";
    }
    if (!haveValidBlocks) {
      std::cerr << "[WARN] No Ptrue file and could not parse VALID blocks; will fallback to run-by-run q_det or flat prior.\n";
    }
  }

  // Find detectors present by scanning filenames
  std::vector<int> parisList;
  {
    TSystemDirectory dir("in", inputDir);
    TList* list = dir.GetListOfFiles();
    if (!list) {
      std::cerr << "[ERROR] Cannot list directory: " << inputDir << "\n";
      return;
    }

    TIter it(list);
    while (auto* obj = it()) {
      auto* sf = dynamic_cast<TSystemFile*>(obj);
      if (!sf) continue;
      if (sf->IsDirectory()) continue;

      const TString name = sf->GetName();
      int n = -1, paris = -1;
      if (!ParseParisAndMultFromName(name, prefix, n, paris)) continue;
      if (n != 0) continue; // only need one to detect PARIS list
      parisList.push_back(paris);
    }
  }

  if (parisList.empty()) {
    std::cerr << "[ERROR] No input files found in " << inputDir << " for prefix=" << prefix << "\n";
    return;
  }

  std::sort(parisList.begin(), parisList.end());
  parisList.erase(std::unique(parisList.begin(), parisList.end()), parisList.end());

  const char* methods[] = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  const bool doMethod[] = {doBayes, doGold, doDirect, doDirectThesis};

  for (int paris : parisList) {
    // Build fcond for this detector
    std::vector<double> Ptrue;
    if (havePtrueFile) {
      Ptrue = PtrueFromFile;
    } else {
      bool okPrior = false;
      TString parisDir = TString::Format("%s/PARIS%d", outDir, paris);
      gSystem->mkdir(parisDir.Data(), true);

      // 1) Prefer the per-detector VALID multiplicity blocks (as requested)
      if (haveValidBlocks) {
        std::vector<double> qDet;
        if (GetQdetForParisFromValidBlocks(validBlocks, &validTotals, paris, nuMax, qDet)) {
          std::vector<double> Pauto;
          const bool ok = (priorInferMode == 0)
            ? InferPtrueFromDetectedMultiplicity_Binomial(qDet, epsilon, nuMax, Pauto)
            : InferPtrueFromDetectedMultiplicity_Bayes(qDet, epsilon, nuMax, Pauto, priorBayesIters, /*priorIn=*/nullptr);
          if (ok) {
            Ptrue = Pauto;
            okPrior = true;
            std::cout << "[INFO] PARIS" << paris << ": inferred P_true(nu) from VALID block using eps=" << epsilon
                      << (priorInferMode == 0 ? " (back-sub)" : " (Bayes iters)") << "\n";
            TString outP = TString::Format("%s/Ptrue_inferred_from_VALID.txt", parisDir.Data());
            (void)WritePtrueToTextFile(outP.Data(), Ptrue);
          }
        }
      }

      // 2) If not available, fallback to run-by-run sum over mult_fissions_per_run.txt
      if (!okPrior) {
        std::vector<double> qDet;
        double totalFiss = 0.0;
        bool haveQ = false;
        if (!gSystem->AccessPathName(mf1.Data())) {
          haveQ = ReadDetectedMultiplicityFromMultFissionsPerRun(mf1.Data(), nuMax, qDet, totalFiss);
        }
        if (!haveQ && !gSystem->AccessPathName(mf2.Data())) {
          haveQ = ReadDetectedMultiplicityFromMultFissionsPerRun(mf2.Data(), nuMax, qDet, totalFiss);
        }
        if (haveQ) {
          std::vector<double> Pauto;
          const bool ok = (priorInferMode == 0)
            ? InferPtrueFromDetectedMultiplicity_Binomial(qDet, epsilon, nuMax, Pauto)
            : InferPtrueFromDetectedMultiplicity_Bayes(qDet, epsilon, nuMax, Pauto, priorBayesIters, /*priorIn=*/nullptr);
          if (ok) {
            Ptrue = Pauto;
            okPrior = true;
            std::cout << "[INFO] PARIS" << paris << ": inferred P_true(nu) from run-by-run q_det using eps=" << epsilon
                      << (priorInferMode == 0 ? " (back-sub)" : " (Bayes iters)") << "\n";
            TString outP = TString::Format("%s/Ptrue_inferred_from_runbyrun.txt", parisDir.Data());
            (void)WritePtrueToTextFile(outP.Data(), Ptrue);
          }
        }
      }

      // 3) Final fallback: flat
      if (!okPrior) {
        std::cerr << "[WARN] PARIS" << paris << ": using flat P_true (no file, no valid q_det)\n";
        Ptrue.assign(nuMax + 1, 1.0);
        for (double& v : Ptrue) v /= (nuMax + 1);
      }

      EnforcePositivePriorFloor(Ptrue, 1e-15);
    }

    std::vector<std::vector<double>> fcond;
    BuildFcond(Ptrue, epsilon, nuMax, fcond);

    for (int im = 0; im < 4; ++im) {
      if (!doMethod[im]) continue;
      const char* method = methods[im];
      const bool ok = UnmixOneDetectorOneMethod(inputDir, outDir, prefix, method, paris, nuMax, fcond, divideByDiag);
      if (!ok) {
        std::cerr << "[WARN] Skipped PARIS" << paris << " method=" << method
                  << " (missing inputs?)\n";
      }
    }
  }

  std::cout << "[INFO] Done. True spectra written to: " << outDir << "\n";
}
