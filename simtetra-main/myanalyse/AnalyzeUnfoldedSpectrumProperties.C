// ============================================================================
// AnalyzeUnfoldedSpectrumProperties.C
// ----------------------------------------------------------------------------
// Objectif (mode "stat-only"):
//   - Lire des spectres UNFOLDÉS (souvent déjà normalisés /fission).
//   - Utiliser UNIQUEMENT les incertitudes statistiques déjà stockées
//     dans les BinError() des histogrammes (par ex. issues de toys MC).
//   - (Optionnel) Si un spectre n'est PAS normalisé /fission, on peut
//     le normaliser en passant nfissions > 0 et alreadyPerFission=false.
//   - Convertir ensuite en densité (/MeV) si demandé.
//   - Calculer Ngamma/fission (intégrales), énergie moyenne, énergie totale,
//     et écrire un fichier ROOT de propriétés par méthode et un résumé texte.
//   - Calculer des ratios Refold/Meas et Meas/Refold (pour contrôle qualité).
//
// Ce script est volontairement "nettoyé" :
//   - PAS de construction artificielle d'erreurs via sqrt(N) ou fracSyst.
//   - PAS de propagation "counts + syst" : on suppose que l'histo porte
//     déjà la meilleure estimation statistique de ses erreurs.
//
// IMPORTANT :
//   - Si tes erreurs proviennent de toys, elles intègrent déjà la propagation
//     de l'erreur expérimentale à travers l'unfolding.
//   - Les intégrales/paramètres calculés ici utilisent par défaut la diagonale
//     (somme des e_i^2) en supposant indépendance. Si tu veux utiliser la
//     covariance complète (Cov_Unfold_*), on pourra ajouter un mode dédié.
// ============================================================================

#include "TFile.h"
#include "TH1.h"
#include "TH1D.h"
#include "TH2D.h"
#include "TCanvas.h"
#include "TPad.h"
#include "TLegend.h"
#include "TLine.h"
#include "TLatex.h"
#include "TMatrixD.h"
#include "TObjString.h"
#include "TParameter.h"
#include "TStyle.h"
#include "TSystem.h"
#include "TDatime.h"
#include "TSystemDirectory.h"
#include "TSystemFile.h"
#include "TList.h"
#include "TMath.h"

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <algorithm>

// Keep-alive storage for interactive drawing:
// if we draw a histogram on a canvas and then delete it, the canvas ends up empty.
static std::vector<TCanvas*> gFinalSpectrumCanvases;
static std::vector<TH1D*>    gFinalSpectrumHists;

// ----------------------------------------------------------------------------
// Small helper: strip directory from path
// ----------------------------------------------------------------------------
static std::string BasenameNoDir(const char* path)
{
  if (!path) return std::string();
  std::string s(path);
  const std::string::size_type pos = s.find_last_of("/\\");
  if (pos == std::string::npos) return s;
  return s.substr(pos + 1);
}

// ----------------------------------------------------------------------------
// Helpers: output directories
// ----------------------------------------------------------------------------
static bool EnsureParentDirForPath(const char* path)
{
  if (!path || path[0] == '\0') return false;
  if (!gSystem) return false;

  TString dir = gSystem->DirName(path);
  if (dir.IsNull() || dir == ".") return true;
  // mkdir -p behavior
  gSystem->mkdir(dir.Data(), /*recursive*/true);
  return true;
}

static TString MakeTimestampTag()
{
  const TDatime dt;
  return Form("%04d%02d%02d_%02d%02d%02d",
              dt.GetYear(), dt.GetMonth(), dt.GetDay(),
              dt.GetHour(), dt.GetMinute(), dt.GetSecond());
}

// Creates and returns a unique run directory like: <parent>/<tag>_<timestamp>
static TString MakeAndCreateRunOutputDir(const char* parentDir, const char* tag)
{
  TString parent = (parentDir && parentDir[0] != '\0') ? parentDir : ".";
  TString t = (tag && tag[0] != '\0') ? tag : "run";
  t.ReplaceAll(" ", "_");
  t.ReplaceAll("/", "_");

  const TString runDir = parent + "/" + t + "_" + MakeTimestampTag();
  gSystem->mkdir(runDir.Data(), /*recursive*/true);
  return runDir;
}

// ----------------------------------------------------------------------------
// Small helper: sum in [b1,b2] of bin contents and compute sigma by quadrature
// of bin errors. This assumes bins are uncorrelated (diagonal-only).
// ----------------------------------------------------------------------------
static void IntegralWithSigma_DiagOnly(const TH1D* h,
                                      double& I, double& sigI,
                                      int b1=1, int b2=-1)
{
  I = 0.0; sigI = 0.0;
  if (!h) return;
  if (b2 < 0) b2 = h->GetNbinsX();

  double var = 0.0;
  for (int i=b1; i<=b2; ++i) {
    I += h->GetBinContent(i);
    const double e = h->GetBinError(i);
    var += e*e;
  }
  sigI = std::sqrt(var);
}

// ----------------------------------------------------------------------------
// Integral of a density histogram (per MeV):
// I = Σ_i y_i * ΔE_i  where y_i = dN/dE [#/fission/MeV], ΔE_i in MeV
// sigma^2 = Σ_i (sigma_i * ΔE_i)^2  (diag-only)
// ----------------------------------------------------------------------------
static void IntegralWithSigmaWidthMeV_DiagOnly(const TH1D* h,
                                              double& I, double& sigI,
                                              int b1=1, int b2=-1)
{
  I = 0.0; sigI = 0.0;
  if (!h) return;
  if (b2 < 0) b2 = h->GetNbinsX();

  double var = 0.0;
  for (int i=b1; i<=b2; ++i) {
    const double bw_keV = h->GetBinWidth(i);
    if (bw_keV <= 0) continue;
    const double dE_MeV = bw_keV / 1000.0;

    const double y  = h->GetBinContent(i);
    const double ey = h->GetBinError(i);

    I   += y * dE_MeV;
    var += (ey * dE_MeV) * (ey * dE_MeV);
  }
  sigI = std::sqrt(var);
}

// ----------------------------------------------------------------------------
// Mean energy with diagonal-only uncertainty.
// A = Σ N_i E_i,  B = Σ N_i,  Ebar = A/B
// var(A) = Σ (E_i^2 * sigma_i^2), var(B) = Σ sigma_i^2 (diag-only)
// sigma(Ebar)^2 ≈ (sigmaA/B)^2 + (A*sigmaB/B^2)^2
// ----------------------------------------------------------------------------
static void MeanEnergyWithSigma_DiagOnly(const TH1D* h,
                                        double& Ebar_keV, double& sigEbar_keV,
                                        int b1=1, int b2=-1)
{
  Ebar_keV = 0.0; sigEbar_keV = 0.0;
  if (!h) return;
  if (b2 < 0) b2 = h->GetNbinsX();

  double A = 0.0;
  double B = 0.0;
  double varA = 0.0;
  double varB = 0.0;

  for (int i=b1; i<=b2; ++i) {
    const double Ni  = h->GetBinContent(i);
    const double sig = h->GetBinError(i);
    const double Ei  = h->GetBinCenter(i);

    A += Ni * Ei;
    B += Ni;

    varA += (Ei*Ei) * (sig*sig);
    varB += (sig*sig);
  }

  if (B <= 0.0) return;

  Ebar_keV = A / B;

  const double sigA = std::sqrt(varA);
  const double sigB = std::sqrt(varB);

  const double term1 = sigA / B;
  const double term2 = (A * sigB) / (B*B);
  sigEbar_keV = std::sqrt(term1*term1 + term2*term2);
}

// ----------------------------------------------------------------------------
// Normalize a histogram and its errors by nfissions:
//   y = N / F
//   sigma_y = sigma_N / F     (stat-only here, we do NOT add sigmaF)
// ----------------------------------------------------------------------------
static void NormalizePerFission_StatOnly(TH1D* h, double nfissions)
{
  if (!h) return;
  if (nfissions <= 0.0) return;

  for (int i=0; i<=h->GetNbinsX()+1; ++i) {
    const double y  = h->GetBinContent(i) / nfissions;
    const double ey = h->GetBinError(i)   / nfissions;
    h->SetBinContent(i, y);
    h->SetBinError(i, ey);
  }
}

// ----------------------------------------------------------------------------
// Convert to density per MeV (divide content AND errors by bin width in MeV).
// ----------------------------------------------------------------------------
static void NormalizePerMeV(TH1D* h)
{
  if (!h) return;
  for (int i=0; i<=h->GetNbinsX()+1; ++i) {
    const double bw_keV = h->GetBinWidth(i);
    if (bw_keV <= 0) continue;
    const double bw_MeV = bw_keV / 1000.0;

    const double y  = h->GetBinContent(i) / bw_MeV;
    const double ey = h->GetBinError(i)   / bw_MeV;

    h->SetBinContent(i, y);
    h->SetBinError(i, ey);
  }
}

// ----------------------------------------------------------------------------
// Safe ratio hist (bin-by-bin) WITHOUT propagating errors (pure diagnostic):
//   r_i = num_i / den_i if den_i>0 else 0
// Also computes mean ratio over [b1,b2] on valid bins (den>0).
// ----------------------------------------------------------------------------
static TH1D* MakeSafeRatio_NoErr(const TH1D* hNum, const TH1D* hDen,
                                const char* nameOut,
                                double& meanRatio,
                                int b1=1, int b2=-1)
{
  meanRatio = 0.0;
  if (!hNum || !hDen) return nullptr;
  if (hNum->GetNbinsX() != hDen->GetNbinsX()) return nullptr;

  TH1D* hR = (TH1D*)hNum->Clone(nameOut);
  hR->SetDirectory(nullptr);
  hR->Reset();
  hR->Sumw2(false);

  if (b2 < 0) b2 = hNum->GetNbinsX();
  b1 = std::max(1, b1);
  b2 = std::min(hNum->GetNbinsX(), b2);

  int nValid = 0;
  double sum = 0.0;

  for (int i=0; i<=hNum->GetNbinsX()+1; ++i) {
    const double num = hNum->GetBinContent(i);
    const double den = hDen->GetBinContent(i);

    if (den > 0.0) {
      const double r = num / den;
      hR->SetBinContent(i, r);

      if (i >= b1 && i <= b2) {
        sum += r;
        nValid++;
      }
    } else {
      hR->SetBinContent(i, 0.0);
    }
  }

  meanRatio = (nValid > 0) ? (sum / nValid) : 0.0;
  return hR;
}

// ----------------------------------------------------------------------------
// Parse PARIS id from filename like "plus_UnfoldCompare_PARIS70.root"
// ----------------------------------------------------------------------------
static std::string StripSuffix(const std::string& s, const std::string& suffix)
{
  if (suffix.empty()) return s;
  if (s.size() >= suffix.size() &&
      s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0) {
    return s.substr(0, s.size() - suffix.size());
  }
  return s;
}

static std::string ExtractPARISNameFromUnfoldFilename(const char* filename)
{
  const std::string base = BasenameNoDir(filename);
  const std::string key  = "PARIS";

  const std::string::size_type pos = base.find(key);
  if (pos == std::string::npos) return std::string();

  std::string rest = base.substr(pos); // PARIS...
  rest = StripSuffix(rest, ".root");

  if (rest.rfind("PARIS", 0) != 0) return std::string();

  std::string out = "PARIS";
  for (std::size_t i=5; i<rest.size(); ++i) {
    const char c = rest[i];
    if (c >= '0' && c <= '9') out.push_back(c);
    else break;
  }
  if (out.size() <= 5) return std::string();
  return out;
}

// ----------------------------------------------------------------------------
// Parse multiplicity from filename like "3N_plus_UnfoldCompare_PARIS70.root"
// Returns N>=0 on success, else -1.
// ----------------------------------------------------------------------------
static int ExtractMultNFromUnfoldFilename(const char* filename)
{
  const std::string base = BasenameNoDir(filename);
  // quick sanity: accept both conventions:
  //   "{N}N_plus_UnfoldCompare_PARIS..."
  //   "{N}N_plus_RespSys3_UnfoldCompare_PARIS..."
  const bool okLegacy  = (base.find("N_plus_UnfoldCompare_PARIS") != std::string::npos);
  const bool okRespSys = (base.find("N_plus_RespSys3_UnfoldCompare_PARIS") != std::string::npos);
  if (!okLegacy && !okRespSys) return -1;

  // Fast path: filename begins with "{N}N_..."
  {
    std::size_t i = 0;
    while (i < base.size() && std::isdigit((unsigned char)base[i])) ++i;
    if (i > 0 && i < base.size() && base[i] == 'N') {
      try {
        return std::stoi(base.substr(0, i));
      } catch (...) {
        // fallthrough
      }
    }
  }

  // Robust path: allow prefixes, e.g. "10itcathodefilter_0N_plus_..."
  // Parse digits immediately preceding the "N_plus_" token.
  const std::string key = "N_plus_";
  const std::size_t posN = base.find(key);
  if (posN == std::string::npos) return -1;
  if (posN == 0) return -1;

  std::size_t start = posN;
  while (start > 0 && std::isdigit((unsigned char)base[start - 1])) --start;
  if (start == posN) return -1;

  try {
    return std::stoi(base.substr(start, posN - start));
  } catch (...) {
    return -1;
  }
}

// ----------------------------------------------------------------------------
// Parse true neutron multiplicity nu from filename like:
//   "RespSys3_true_UnfoldCompare_PARIS70_nu3.root"
// Returns nu>=0 on success, else -1.
// ----------------------------------------------------------------------------
static int ExtractTrueNuFromUnfoldFilename(const char* filename)
{
  const std::string base = BasenameNoDir(filename);
  // Look for "_nu" token, then parse digits.
  std::size_t pos = base.find("_nu");
  if (pos == std::string::npos) pos = base.find("nu");
  if (pos == std::string::npos) return -1;

  // advance to first digit after 'nu'
  pos = base.find_first_of("0123456789", pos);
  if (pos == std::string::npos) return -1;

  std::size_t end = pos;
  while (end < base.size() && std::isdigit((unsigned char)base[end])) ++end;
  try {
    return std::stoi(base.substr(pos, end - pos));
  } catch (...) {
    return -1;
  }
}

static bool IsRespSys3TraceFileName(const TString& fileName)
{
  // RunUnfolding_RespSys3 writes trace files "..._resp0.root", "..._resp1.root", "..._resp2.root".
  // We don't want to analyze those.
  return fileName.EndsWith("_resp0.root") || fileName.EndsWith("_resp1.root") || fileName.EndsWith("_resp2.root");
}

static void CollectFilesRecursive_(const TString& dirPath, std::vector<TString>& out)
{
  TSystemDirectory dir("scan", dirPath.Data());
  TList* lst = dir.GetListOfFiles();
  if (!lst) return;

  TIter it(lst);
  while (TObject* obj = it()) {
    TSystemFile* f = dynamic_cast<TSystemFile*>(obj);
    if (!f) continue;
    const TString name = f->GetName();
    if (name == "." || name == "..") continue;
    if (name.BeginsWith(".")) continue;

    const TString full = dirPath + "/" + name;
    if (f->IsDirectory()) {
      CollectFilesRecursive_(full, out);
    } else {
      out.push_back(full);
    }
  }
}

// ----------------------------------------------------------------------------
// Guess the covariance object name from the unfolded histogram name.
// Convention written by RunUnfolding.C:
//   Cov_Unfold_Bayes, Cov_Unfold_Gold, Cov_Unfold_Direct, Cov_Unfold_Direct_THESIS
// ----------------------------------------------------------------------------
static std::string GuessCovNameFromHistName(const char* histName)
{
  if (!histName) return std::string();
  const std::string s(histName);
  if (s.find("Bayes") != std::string::npos) return "Cov_Unfold_Bayes";
  if (s.find("Gold")  != std::string::npos) return "Cov_Unfold_Gold";
  if (s.find("Direct_THESIS") != std::string::npos) return "Cov_Unfold_Direct_THESIS";
  if (s.find("Direct") != std::string::npos) return "Cov_Unfold_Direct";
  return std::string();
}

static bool ReadCovMatrixFromFile(const char* unfoldFile, const char* covName, TMatrixD& out)
{
  if (!unfoldFile || !covName || covName[0] == '\0') return false;
  TFile f(unfoldFile, "READ");
  if (f.IsZombie()) return false;
  auto* m = dynamic_cast<TMatrixD*>(f.Get(covName));
  if (!m) return false;
  out.ResizeTo(m->GetNrows(), m->GetNcols());
  out = *m;
  return true;
}

static bool ReadBestCovMatrixFromFile(const char* unfoldFile, const char* covBaseName, TMatrixD& out, std::string& usedName)
{
  usedName.clear();
  if (!unfoldFile || !covBaseName || covBaseName[0] == '\0') return false;

  // Prefer Total (stat+sys) if available, then legacy stat-only, then SysResp-only.
  const std::vector<std::string> candidates = {
    std::string(covBaseName) + "_Total",
    std::string(covBaseName),
    std::string(covBaseName) + "_SysResp"
  };

  for (const auto& name : candidates) {
    if (ReadCovMatrixFromFile(unfoldFile, name.c_str(), out)) {
      usedName = name;
      return true;
    }
  }
  return false;
}

// ----------------------------------------------------------------------------
// Full covariance propagation utilities on a per-bin yield vector N_i.
// N_i are histogram bin contents (e.g. #/fission per bin, NOT per MeV).
// C is covariance of N (same bin ordering).
// ----------------------------------------------------------------------------
static void IntegralWithSigma_FullCov(const TH1D* h, const TMatrixD& C,
                                      double& I, double& sigI,
                                      int b1=1, int b2=-1)
{
  I = 0.0; sigI = 0.0;
  if (!h) return;
  if (b2 < 0) b2 = h->GetNbinsX();
  b1 = std::max(1, b1);
  b2 = std::min(h->GetNbinsX(), b2);

  const int n = h->GetNbinsX();
  if (C.GetNrows() != n || C.GetNcols() != n) return;

  double var = 0.0;
  for (int i=b1; i<=b2; ++i) I += h->GetBinContent(i);
  for (int i=b1; i<=b2; ++i) {
    for (int j=b1; j<=b2; ++j) {
      var += C(i-1,j-1);
    }
  }
  sigI = (var > 0.0) ? std::sqrt(var) : 0.0;
}

static void MeanEnergyAndEtot_FullCov(const TH1D* h, const TMatrixD& C,
                                      double& Ebar_keV, double& sigEbar_keV,
                                      double& Etot_MeV, double& sigEtot_MeV,
                                      int b1=1, int b2=-1)
{
  Ebar_keV = 0.0; sigEbar_keV = 0.0;
  Etot_MeV = 0.0; sigEtot_MeV = 0.0;
  if (!h) return;
  if (b2 < 0) b2 = h->GetNbinsX();
  b1 = std::max(1, b1);
  b2 = std::min(h->GetNbinsX(), b2);

  const int n = h->GetNbinsX();
  if (C.GetNrows() != n || C.GetNcols() != n) return;

  double A = 0.0; // sum N_i E_i  [keV]
  double B = 0.0; // sum N_i
  for (int i=b1; i<=b2; ++i) {
    const double Ni = h->GetBinContent(i);
    const double Ei = h->GetBinCenter(i);
    A += Ni * Ei;
    B += Ni;
  }
  if (B <= 0.0) return;
  Ebar_keV = A / B;

  // Etot (MeV/fission) is simply A/1000 if N_i are yields per bin.
  Etot_MeV = A / 1000.0;

  // var(A) = e^T C e where e_i = E_i
  double varA = 0.0;
  for (int i=b1; i<=b2; ++i) {
    const double Ei = h->GetBinCenter(i);
    for (int j=b1; j<=b2; ++j) {
      const double Ej = h->GetBinCenter(j);
      varA += Ei * C(i-1,j-1) * Ej;
    }
  }
  sigEtot_MeV = (varA > 0.0) ? std::sqrt(varA) / 1000.0 : 0.0;

  // For Ebar = A/B, gradient g_i = (E_i - Ebar)/B  => var(Ebar) = g^T C g
  double varE = 0.0;
  for (int i=b1; i<=b2; ++i) {
    const double gi = (h->GetBinCenter(i) - Ebar_keV) / B;
    for (int j=b1; j<=b2; ++j) {
      const double gj = (h->GetBinCenter(j) - Ebar_keV) / B;
      varE += gi * C(i-1,j-1) * gj;
    }
  }
  sigEbar_keV = (varE > 0.0) ? std::sqrt(varE) : 0.0;
}

// ============================================================================
// Analyze ONE method histogram inside ONE unfold file.
// Produces:
//   - "final_spectrum_[...]" (maybe per-fission, maybe /MeV)
//   - integrals & mean energies in TParameter
//   - optional ratios Refold/Meas and Meas/Refold
// ----------------------------------------------------------------------------
// Key switches:
//   - alreadyPerFission:
//       true  => input histogram is already normalized /fission, don't divide.
//       false => input is raw counts (or per-run), divide by nfissions.
//   - nfissions:
//       used only if alreadyPerFission=false.
//   - doPerMeV:
//       true => convert to density /MeV for final output and for density integral.
//   - useEminCutForIntegral / useEmaxCutForIntegral:
//       defines integration range without altering histogram content.
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_One(
    const char* unfoldFile,
    const char* histName,             // e.g. "hUnfold_Gold_perFission"
    const char* outFile,              // output ROOT
    // --- normalization control ---
    bool   alreadyPerFission = true,
    double nfissions = 1.0,
    // --- integrals range control ---
    bool   useEminCutForIntegral = true,
    double Emin_keV = 120.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // --- density conversion ---
    bool   doPerMeV = true,
    // --- ratios ---
    const char* dataFileForRatios = nullptr,
    const char* hMeasUsedName     = "hMeas_used",
    const char* hRefoldName       = "hRefold_Gold",
    // --- drawing ---
    bool doDrawFinalSpectrum      = false,
    // --- covariance (optional, recommended if present) ---
    bool useFullCovariance        = false,
    const char* covNameOverride   = nullptr
)
{
  gStyle->SetOptStat(0);

  // ------------------- Load input histogram (unfolded) -------------------
  TFile* f = TFile::Open(unfoldFile, "READ");
  if (!f || f->IsZombie()) {
    std::cerr << "[ERROR] Cannot open " << unfoldFile << "\n";
    return;
  }

  TH1* h_in = dynamic_cast<TH1*>(f->Get(histName));
  if (!h_in) {
    std::cerr << "[ERROR] Cannot find hist '" << histName << "' in " << unfoldFile << "\n";
    f->Close();
    return;
  }

  // Force TH1D clone for uniform treatment
  TH1D* h = dynamic_cast<TH1D*>(h_in->Clone("h_work"));
  if (!h) {
    // If it is TH1F, Clone returns TH1F; convert manually:
    TH1D* tmp = new TH1D("h_work", h_in->GetTitle(),
                        h_in->GetNbinsX(),
                        h_in->GetXaxis()->GetXbins()->GetSize() ? h_in->GetXaxis()->GetXbins()->GetArray()
                                                               : nullptr);
    // NOTE: above "nullptr" only works for variable bins; for uniform bins,
    // better to rebuild with xmin/xmax.
    // To keep this script robust, do uniform fallback:
    delete tmp;
    const int nb = h_in->GetNbinsX();
    const TArrayD* xb = h_in->GetXaxis()->GetXbins();
    if (xb && xb->GetSize()==nb+1) {
      h = new TH1D("h_work", h_in->GetTitle(), nb, xb->GetArray());
    } else {
      h = new TH1D("h_work", h_in->GetTitle(), nb, h_in->GetXaxis()->GetXmin(), h_in->GetXaxis()->GetXmax());
    }
    h->SetDirectory(nullptr);
    for (int i=0; i<=nb+1; ++i) {
      h->SetBinContent(i, h_in->GetBinContent(i));
      h->SetBinError(i,   h_in->GetBinError(i));
    }
  } else {
    h->SetDirectory(nullptr);
  }

  // ------------------- Optional: normalize /fission -------------------
  // In your current workflow, hUnfold_*_perFission is already /fission,
  // so alreadyPerFission should be true.
  // But we keep the option for future uses (raw unfolded counts).
  if (!alreadyPerFission) {
    if (nfissions <= 0.0) {
      std::cerr << "[ERROR] alreadyPerFission=false but nfissions<=0. Aborting.\n";
      f->Close();
      return;
    }
    NormalizePerFission_StatOnly(h, nfissions);
  }

  // ------------------- Determine integration window (bins) -------------------
  int bMin = 1;
  int bMax = h->GetNbinsX();

  if (useEminCutForIntegral) {
    bMin = std::max(1, h->GetXaxis()->FindBin(Emin_keV));
  }
  if (useEmaxCutForIntegral && (Emax_keV > 0.0)) {
    int b = h->GetXaxis()->FindBin(Emax_keV);
    // if Emax falls exactly on a bin edge, keep strictly below:
    if (h->GetXaxis()->GetBinLowEdge(b) >= Emax_keV) b -= 1;
    b = std::min(b, h->GetNbinsX());
    bMax = std::max(1, b);
  }
  if (bMax < bMin) {
    std::cout << "[WARN] Empty integration range after cuts. bMin=" << bMin << " bMax=" << bMax << "\n";
  }

  // ------------------- Compute properties BEFORE /MeV -------------------
  // Ngamma/fission as sum of bins (this is the physically meaningful integral
  // when histogram stores yield per bin; /MeV conversion is only for plotting).
  double Ng_bins = 0.0, sNg_bins = 0.0;

  double Ebar_keV = 0.0, sEbar_keV = 0.0;
  double Etot_MeV = 0.0, sEtot_MeV = 0.0;

  bool usedCov = false;
  TMatrixD C_used;
  if (useFullCovariance) {
    const std::string covName = (covNameOverride && covNameOverride[0] != '\0')
                                  ? std::string(covNameOverride)
                                  : GuessCovNameFromHistName(histName);
    TMatrixD C;
    std::string covUsed;
    if (!covName.empty() && ReadBestCovMatrixFromFile(unfoldFile, covName.c_str(), C, covUsed)) {
      IntegralWithSigma_FullCov(h, C, Ng_bins, sNg_bins, bMin, bMax);
      MeanEnergyAndEtot_FullCov(h, C, Ebar_keV, sEbar_keV, Etot_MeV, sEtot_MeV, bMin, bMax);
      usedCov = true;
      C_used.ResizeTo(C.GetNrows(), C.GetNcols());
      C_used = C;
      std::cout << "[INFO] Using full covariance: " << covUsed << "\n";
    } else {
      std::cout << "[WARN] Full covariance requested but not found. Falling back to diag-only BinError().\n";
    }
  }

  if (!usedCov) {
    IntegralWithSigma_DiagOnly(h, Ng_bins, sNg_bins, bMin, bMax);
    MeanEnergyWithSigma_DiagOnly(h, Ebar_keV, sEbar_keV, bMin, bMax);
    // Etot is A/1000 where A=sum N_i E_i
    double A = 0.0;
    double varA = 0.0;
    for (int i=bMin; i<=bMax; ++i) {
      const double Ni = h->GetBinContent(i);
      const double Ei = h->GetBinCenter(i);
      const double si = h->GetBinError(i);
      A += Ni * Ei;
      varA += (Ei*Ei) * (si*si);
    }
    Etot_MeV = A / 1000.0;
    sEtot_MeV = (varA > 0.0) ? std::sqrt(varA) / 1000.0 : 0.0;
  }

  // ------------------- Convert to /MeV and recompute integral properly -------------------
  double Ng_fromDensity = Ng_bins;
  double sNg_fromDensity = sNg_bins;

  TH1D* hFinal = (TH1D*)h->Clone("final_spectrum");
  hFinal->SetDirectory(nullptr);

  if (doPerMeV) {
    NormalizePerMeV(hFinal);
    hFinal->GetYaxis()->SetTitle("#gamma / (fission.MeV)");

    // Consistency note:
    // - Cov matrices from RunUnfolding are for per-bin yields N_i (not for the /MeV density).
    // - The density integral Σ (N_i/ΔE_i)*ΔE_i is exactly Σ N_i.
    // So if we already computed Ng_bins with the full covariance, keep that uncertainty here.
    // Otherwise, fall back to diag-only propagation on the density histogram.
    if (!usedCov) {
      IntegralWithSigmaWidthMeV_DiagOnly(hFinal, Ng_fromDensity, sNg_fromDensity, bMin, bMax);
    } else {
      Ng_fromDensity = Ng_bins;
      sNg_fromDensity = sNg_bins;
    }
  } else {
    hFinal->GetYaxis()->SetTitle("#gamma / fission");
  }
  hFinal->GetXaxis()->SetTitle("Energy (keV)");

  // ------------------- Optional draw: final spectrum -------------------
  if (doDrawFinalSpectrum) {
    const std::string paris = ExtractPARISNameFromUnfoldFilename(unfoldFile);
    TString cName;
    if (!paris.empty()) cName = Form("cFinal_%s_%s", paris.c_str(), histName);
    else                cName = Form("cFinal_%s", histName);
    cName.ReplaceAll("/", "_");

    TString cTitle;
    if (!paris.empty()) cTitle = Form("Final spectrum (%s) - %s", paris.c_str(), histName);
    else                cTitle = Form("Final spectrum - %s", histName);

    TCanvas* cFinal = new TCanvas(cName.Data(), cTitle.Data(), 900, 700);
    cFinal->SetGrid();

    // Draw a dedicated clone that we keep alive after this function returns.
    // (Otherwise the canvas would be empty once hFinal is deleted.)
    TString hDrawName = cName;
    hDrawName.ReplaceAll("cFinal_", "hFinalDraw_");
    TH1D* hDraw = (TH1D*)hFinal->Clone(hDrawName.Data());
    hDraw->SetDirectory(nullptr);
    hDraw->SetLineWidth(2);
    hDraw->SetMarkerStyle(20);
    hDraw->SetMarkerSize(0.7);

    hDraw->Draw("E1");
    cFinal->Modified();
    cFinal->Update();

    gFinalSpectrumCanvases.push_back(cFinal);
    gFinalSpectrumHists.push_back(hDraw);
  }

  // Etot already computed above as A/1000 (more robust, avoids assuming independence).

  // ------------------- Ratios: Refold/Meas and Meas/Refold (diagnostic) -------------------
  TH1D* hRatio_RoverM = nullptr;
  TH1D* hRatio_MoverR = nullptr;
  double mean_RoverM  = 0.0;
  double mean_MoverR  = 0.0;

  TFile* fRat = nullptr;
  if (dataFileForRatios && dataFileForRatios[0] != '\0') {
    fRat = TFile::Open(dataFileForRatios, "READ");
    if (fRat && !fRat->IsZombie()) {
      TH1* hM_in = dynamic_cast<TH1*>(fRat->Get(hMeasUsedName));
      TH1* hR_in = dynamic_cast<TH1*>(fRat->Get(hRefoldName));
      if (hM_in && hR_in) {
        TH1D* hM = dynamic_cast<TH1D*>(hM_in->Clone("hMeas_forRatio"));
        TH1D* hR = dynamic_cast<TH1D*>(hR_in->Clone("hRefold_forRatio"));
        if (hM) hM->SetDirectory(nullptr);
        if (hR) hR->SetDirectory(nullptr);

        if (hM && hR && (hM->GetNbinsX() == hR->GetNbinsX())) {
          hRatio_RoverM = MakeSafeRatio_NoErr(hR, hM, "hRatio_RefoldOverMeas", mean_RoverM, bMin, bMax);
          hRatio_MoverR = MakeSafeRatio_NoErr(hM, hR, "hRatio_MeasOverRefold", mean_MoverR, bMin, bMax);
        }
        delete hM;
        delete hR;
      }
    }
  }

  // ------------------- Console summary -------------------
  std::cout << "========================================\n";
  std::cout << "Input file:    " << unfoldFile << "\n";
  std::cout << "Histogram:     " << histName << "\n";
  std::cout << "already/fiss?: " << (alreadyPerFission ? "YES" : "NO") << "\n";
  if (!alreadyPerFission) std::cout << "nfissions:     " << nfissions << "\n";
  std::cout << "Integration bins: [" << bMin << "," << bMax << "]\n";
  if (useEminCutForIntegral) std::cout << "Emin_keV:      " << Emin_keV << "\n";
  if (useEmaxCutForIntegral) std::cout << "Emax_keV:      " << Emax_keV << "\n";
  std::cout << "Ngamma (bin sum, pre-/MeV) = " << Ng_bins << " +/- " << sNg_bins << "\n";
  if (doPerMeV) {
    std::cout << "Ngamma (density integral)  = " << Ng_fromDensity << " +/- " << sNg_fromDensity << "\n";
  }
  std::cout << "Ebar = " << Ebar_keV << " +/- " << sEbar_keV << " keV\n";
  std::cout << "Etot = " << Etot_MeV << " +/- " << sEtot_MeV << " MeV\n";
  if (hRatio_RoverM) std::cout << "Mean(Refold/Meas) = " << mean_RoverM << "\n";
  if (hRatio_MoverR) std::cout << "Mean(Meas/Refold) = " << mean_MoverR << "\n";
  std::cout << "========================================\n";

  // ------------------- Save outputs -------------------
  EnsureParentDirForPath(outFile);
  TFile* fout = TFile::Open(outFile, "RECREATE");
  if (!fout || fout->IsZombie()) {
    std::cerr << "[ERROR] Cannot create output file: " << outFile << "\n";
  } else {
    fout->cd();
    h->Write("final_spectrum_per_fission");             // (misnomer if not /fission, but convenient)
    hFinal->Write("final_spectrum_per_fission_per_MeV"); // if doPerMeV, this is /MeV; else equals above

    // Store scalars
    TParameter<double>("Ngamma_per_fission_fromBinSum",        Ng_bins).Write();
    TParameter<double>("Sigma_Ngamma_per_fission_fromBinSum",  sNg_bins).Write();
    TParameter<double>("Ngamma_per_fission_fromDensity",       Ng_fromDensity).Write();
    TParameter<double>("Sigma_Ngamma_per_fission_fromDensity", sNg_fromDensity).Write();
    TParameter<double>("MeanEnergy_keV",                       Ebar_keV).Write();
    TParameter<double>("Sigma_MeanEnergy_keV",                 sEbar_keV).Write();
    TParameter<double>("TotalEnergy_MeV",                      Etot_MeV).Write();
    TParameter<double>("Sigma_TotalEnergy_MeV",                sEtot_MeV).Write();

    TParameter<int>("UsedFullCovariance", (usedCov ? 1 : 0)).Write();
    if (useFullCovariance) {
      const std::string covName = (covNameOverride && covNameOverride[0] != '\0')
                                    ? std::string(covNameOverride)
                                    : GuessCovNameFromHistName(histName);
      TObjString covObj(covName.c_str());
      covObj.Write("CovarianceObjectName");
    }

    TParameter<int>("IntegralBinMin_used", bMin).Write();
    TParameter<int>("IntegralBinMax_used", bMax).Write();
    TParameter<int>("UseEminCutForIntegral", (useEminCutForIntegral ? 1 : 0)).Write();
    TParameter<double>("Emin_keV_forIntegral", Emin_keV).Write();
    TParameter<int>("UseEmaxCutForIntegral", (useEmaxCutForIntegral ? 1 : 0)).Write();
    TParameter<double>("Emax_keV_forIntegral", Emax_keV).Write();

    TParameter<int>("AlreadyPerFission", (alreadyPerFission ? 1 : 0)).Write();
    TParameter<double>("Nfissions_used_if_notPerFission", nfissions).Write();

    // Ratios
    if (hRatio_RoverM) hRatio_RoverM->Write();
    if (hRatio_MoverR) hRatio_MoverR->Write();
    TParameter<double>("MeanRatio_RefoldOverMeas", mean_RoverM).Write();
    TParameter<double>("MeanRatio_MeasOverRefold", mean_MoverR).Write();

    fout->Close();
    std::cout << "[INFO] Wrote properties to: " << outFile << "\n";
  }

  if (hRatio_RoverM) delete hRatio_RoverM;
  if (hRatio_MoverR) delete hRatio_MoverR;

  if (fRat) fRat->Close();
  f->Close();

  delete h;
  delete hFinal;
}

// ----------------------------------------------------------------------------
// Helpers to build output filenames for each method and a summary text file.
// ----------------------------------------------------------------------------
static std::string SuffixOutFile(const char* outFileBase, const char* suffix)
{
  std::string base = (outFileBase ? outFileBase : "SpectrumProperties.root");
  if (base.empty()) base = "SpectrumProperties.root";

  const std::string ext = ".root";
  if (base.size() >= ext.size() &&
      base.compare(base.size() - ext.size(), ext.size(), ext) == 0) {
    return base.substr(0, base.size() - ext.size()) + "_" + suffix + ext;
  }
  return base + "_" + suffix + ext;
}

static std::string SummaryOutFileFromOutFileBase(const char* outFileBase)
{
  std::string base = (outFileBase ? outFileBase : "SpectrumProperties.root");
  if (base.empty()) base = "SpectrumProperties.root";

  const std::string ext = ".root";
  if (base.size() >= ext.size() &&
      base.compare(base.size() - ext.size(), ext.size(), ext) == 0) {
    return base.substr(0, base.size() - ext.size()) + "_properties_summary.txt";
  }
  return base + "_properties_summary.txt";
}

// Read back a scalar from the produced properties file (for summary)
static bool ReadParamD(TFile* f, const char* name, double& out)
{
  out = 0.0;
  if (!f) return false;
  auto* p = dynamic_cast<TParameter<double>*>(f->Get(name));
  if (!p) return false;
  out = p->GetVal();
  return true;
}

static bool ReadParamI(TFile* f, const char* name, int& out)
{
  out = 0;
  if (!f) return false;
  auto* p = dynamic_cast<TParameter<int>*>(f->Get(name));
  if (!p) return false;
  out = p->GetVal();
  return true;
}

static void AppendOneMethodToSummary(std::ofstream& os,
                                     const char* method,
                                     const char* outRootFile,
                                     const char* histName,
                                     const char* refoldName)
{
  if (!os.good()) return;
  if (!outRootFile || outRootFile[0] == '\0') return;

  TFile f(outRootFile, "READ");
  if (f.IsZombie()) {
    os << method << "\t" << "ERROR_open" << "\t" << outRootFile << "\n";
    return;
  }

  double Ng=0, sNg=0, Ebar=0, sEbar=0, Etot=0, sEtot=0;
  double meanRoverM=0, meanMoverR=0;
  int bmin=0, bmax=0, useEmin=0, useEmax=0, alreadyPF=0;
  double Emin=0, Emax=0, nf=0;

  ReadParamD(&f, "Ngamma_per_fission_fromDensity",       Ng);
  ReadParamD(&f, "Sigma_Ngamma_per_fission_fromDensity", sNg);
  ReadParamD(&f, "MeanEnergy_keV",                       Ebar);
  ReadParamD(&f, "Sigma_MeanEnergy_keV",                 sEbar);
  ReadParamD(&f, "TotalEnergy_MeV",                      Etot);
  ReadParamD(&f, "Sigma_TotalEnergy_MeV",                sEtot);
  ReadParamI(&f, "IntegralBinMin_used",                  bmin);
  ReadParamI(&f, "IntegralBinMax_used",                  bmax);
  ReadParamI(&f, "UseEminCutForIntegral",                useEmin);
  ReadParamD(&f, "Emin_keV_forIntegral",                 Emin);
  ReadParamI(&f, "UseEmaxCutForIntegral",                useEmax);
  ReadParamD(&f, "Emax_keV_forIntegral",                 Emax);
  ReadParamD(&f, "MeanRatio_RefoldOverMeas",             meanRoverM);
  ReadParamD(&f, "MeanRatio_MeasOverRefold",             meanMoverR);
  ReadParamI(&f, "AlreadyPerFission",                    alreadyPF);
  ReadParamD(&f, "Nfissions_used_if_notPerFission",      nf);

  os << std::left
     << std::setw(14) << method
     << "\t" << std::setw(36) << (histName ? histName : "")
     << "\t" << std::setw(28) << (refoldName ? refoldName : "")
     << "\t" << std::setw(6)  << bmin
     << "\t" << std::setw(6)  << bmax
     << "\t" << std::setw(6)  << useEmin
     << "\t" << std::setw(10) << Emin
     << "\t" << std::setw(6)  << useEmax
     << "\t" << std::setw(10) << Emax
     << "\t" << std::setw(14) << Ng
     << "\t" << std::setw(14) << sNg
     << "\t" << std::setw(14) << Ebar
     << "\t" << std::setw(14) << sEbar
     << "\t" << std::setw(14) << Etot
     << "\t" << std::setw(14) << sEtot
     << "\t" << std::setw(12) << meanRoverM
     << "\t" << std::setw(12) << meanMoverR
     << "\t" << std::setw(6)  << alreadyPF
     << "\t" << std::setw(14) << nf
     << "\t" << outRootFile
     << "\n";
}

// ============================================================================
// Run properties analysis for up to 4 methods for ONE detector file.
// ----------------------------------------------------------------------------
// You can switch on/off each method easily.
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_all(
    const char* unfoldFile,
    const char* outFileBase,
    // normalization
    bool   alreadyPerFission = true,
    double nfissions = 1.0,
    // integrals
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density
    bool   doPerMeV = true,
    // ratios
    const char* dataFileForRatios = nullptr,
    const char* hMeasUsedName = "hMeas_used",
    // methods toggles
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = false
)
{
  const char* ratiosFile = (dataFileForRatios && dataFileForRatios[0] != '\0')
                            ? dataFileForRatios
                            : unfoldFile;

  const std::string summaryPath = SummaryOutFileFromOutFileBase(outFileBase);
  EnsureParentDirForPath(summaryPath.c_str());
  std::ofstream os(summaryPath.c_str(), std::ios::out | std::ios::trunc);
  if (os.good()) {
    os << "# Parent file: " << (unfoldFile ? unfoldFile : "") << "\n";
    os << "# Columns:\tMethod\tHist\tRefold\tbMin\tbMax\tUseEmin\tEmin_keV\tUseEmax\tEmax_keV\t"
          "Ngamma\tSigNgamma\tEbar_keV\tSigEbar\tEtot_MeV\tSigEtot\tMean(R/M)\tMean(M/R)\tAlreadyPerFission\tNfissions\tOutROOT\n";
  } else {
    std::cerr << "[WARN] Cannot write summary file: " << summaryPath << "\n";
  }

  if (doBayes) {
    const std::string out = SuffixOutFile(outFileBase, "Bayes");
    AnalyzeUnfoldedSpectrumProperties_One(
      unfoldFile,
      "hUnfold_Bayes_perFission",
      out.c_str(),
      alreadyPerFission, nfissions,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      ratiosFile, hMeasUsedName, "hRefold_Bayes",
      doDrawFinalSpectra,
      useFullCovariance
    );
    if (os.good()) AppendOneMethodToSummary(os, "Bayes", out.c_str(), "hUnfold_Bayes_perFission", "hRefold_Bayes");
  }

  if (doGold) {
    const std::string out = SuffixOutFile(outFileBase, "Gold");
    AnalyzeUnfoldedSpectrumProperties_One(
      unfoldFile,
      "hUnfold_Gold_perFission",
      out.c_str(),
      alreadyPerFission, nfissions,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      ratiosFile, hMeasUsedName, "hRefold_Gold",
      doDrawFinalSpectra,
      useFullCovariance
    );
    if (os.good()) AppendOneMethodToSummary(os, "Gold", out.c_str(), "hUnfold_Gold_perFission", "hRefold_Gold");
  }

  if (doDirect) {
    const std::string out = SuffixOutFile(outFileBase, "Direct");
    AnalyzeUnfoldedSpectrumProperties_One(
      unfoldFile,
      "hUnfold_Direct_perFission",
      out.c_str(),
      alreadyPerFission, nfissions,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      ratiosFile, hMeasUsedName, "hRefold_Direct",
      doDrawFinalSpectra,
      useFullCovariance
    );
    if (os.good()) AppendOneMethodToSummary(os, "Direct", out.c_str(), "hUnfold_Direct_perFission", "hRefold_Direct");
  }

  if (doDirectThesis) {
    const std::string out = SuffixOutFile(outFileBase, "Direct_THESIS");
    AnalyzeUnfoldedSpectrumProperties_One(
      unfoldFile,
      "hUnfold_Direct_THESIS_perFission",
      out.c_str(),
      alreadyPerFission, nfissions,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      ratiosFile, hMeasUsedName, "hRefold_Direct_THESIS",
      doDrawFinalSpectra,
      useFullCovariance
    );
    if (os.good()) AppendOneMethodToSummary(os, "Direct_THESIS", out.c_str(),
                                           "hUnfold_Direct_THESIS_perFission",
                                           "hRefold_Direct_THESIS");
  }

  if (os.good()) {
    os.close();
    std::cout << "[INFO] Wrote summary to: " << summaryPath << "\n";
  }
}

// ============================================================================
// MAIN: scan directory for all "plus_UnfoldCompare_PARIS*.root"
// and run AnalyzeUnfoldedSpectrumProperties_all for each file.
// ----------------------------------------------------------------------------
// This is what you asked for: "AnalyzeUnfoldedSpectrumProperties_scanall"
// cleaned and focused on stat-only error handling.
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_scanAllNormalized(
    const char* inputDir  = ".",
    const char* outPrefix = "plus_statOnly",
    // normalization
    bool   alreadyPerFission = true,
    double nfissions = 1.0,          // kept as argument for future non-/fission spectra
    // integrals range
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density conversion
    bool   doPerMeV = true,
    // methods
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = true,
    // outputs
    const char* outParentDir = "outputs",
    bool makeUniqueOutputDir = true
)
{
  TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] inputDir not found: " << dirPath << "\n";
    return;
  }

  TString runOutDir = ".";
  if (makeUniqueOutputDir) {
    runOutDir = MakeAndCreateRunOutputDir(outParentDir, outPrefix);
  } else {
    runOutDir = (outParentDir && outParentDir[0] != '\0') ? outParentDir : ".";
    gSystem->mkdir(runOutDir.Data(), /*recursive*/true);
  }
  std::cout << "[INFO] Output directory: " << runOutDir << "\n";

  const TString prefix = "plus_UnfoldCompare_PARIS";
  const TString suffix = ".root";

  std::vector<TString> files;
  {
    TSystemDirectory dir("scan", dirPath.Data());
    TList* lst = dir.GetListOfFiles();
    if (!lst) {
      std::cerr << "[ERROR] Cannot list directory: " << dirPath << "\n";
      return;
    }
    TIter it(lst);
    while (TObject* obj = it()) {
      TSystemFile* f = dynamic_cast<TSystemFile*>(obj);
      if (!f) continue;
      if (f->IsDirectory()) continue;
      const TString name = f->GetName();
      if (!name.BeginsWith(prefix)) continue;
      if (!name.EndsWith(suffix)) continue;
      files.push_back(dirPath + "/" + name);
    }
  }

  if (files.empty()) {
    std::cerr << "[ERROR] No files matching " << prefix << "*" << suffix
              << " in " << dirPath << "\n";
    return;
  }

  std::sort(files.begin(), files.end(),
            [](const TString& a, const TString& b){ return std::string(a.Data()) < std::string(b.Data()); });

  std::cout << "[INFO] Found " << files.size() << " unfold files in " << dirPath << "\n";

  for (const auto& full : files) {
    const std::string paris = ExtractPARISNameFromUnfoldFilename(full.Data());
    if (paris.empty()) {
      std::cerr << "[WARN] Cannot parse PARIS name from: " << full << " -> skip\n";
      continue;
    }

    // Out base per detector (one summary txt per detector will be written)
    const std::string outBase =
      std::string(runOutDir.Data()) + "/"
      + std::string(outPrefix ? outPrefix : "statOnly")
      + "_" + paris + "_SpectrumProperties.root";

    std::cout << "\n========================================\n";
    std::cout << "[INFO] Processing " << paris << "\n";
    std::cout << "       input:  " << full << "\n";
    std::cout << "       output: " << outBase << "\n";
    std::cout << "========================================\n";

    AnalyzeUnfoldedSpectrumProperties_all(
      full.Data(),
      outBase.c_str(),
      alreadyPerFission,
      nfissions,
      useEminCutForIntegral,
      Emin_keV,
      useEmaxCutForIntegral,
      Emax_keV,
      doPerMeV,
      /*dataFileForRatios*/ full.Data(),
      /*hMeasUsedName*/ "hMeas_used",
      doBayes, doGold, doDirect, doDirectThesis,
      doDrawFinalSpectra,
      useFullCovariance
    );
  }

  std::cout << "\n[OK] Scan completed." << std::endl;
}

// ============================================================================
// Scan all multiplicity files: "{N}N_plus_UnfoldCompare_PARIS*.root"
// For each file, run AnalyzeUnfoldedSpectrumProperties_all() to generate
// per-method SpectrumProperties outputs with final_spectrum_per_fission_per_MeV.
//
// This is the clean way to put spectra in /MeV before comparing to the reference.
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_scanAllMultiplicityPlus(
    const char* inputDir  = ".",
    const char* outPrefix = "multPlus_statOnly",
    int    maxMultN = 10,
    // integrals range
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density conversion
    bool   doPerMeV = true,
    // methods
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = true,
    // outputs
    const char* outParentDir = "outputs",
    bool makeUniqueOutputDir = true
)
{
  TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] inputDir not found: " << dirPath << "\n";
    return;
  }

  TString runOutDir = ".";
  if (makeUniqueOutputDir) {
    runOutDir = MakeAndCreateRunOutputDir(outParentDir, outPrefix);
  } else {
    runOutDir = (outParentDir && outParentDir[0] != '\0') ? outParentDir : ".";
    gSystem->mkdir(runOutDir.Data(), /*recursive*/true);
  }
  std::cout << "[INFO] Output directory: " << runOutDir << "\n";

  TSystemDirectory dir("scan", dirPath.Data());
  TList* lst = dir.GetListOfFiles();
  if (!lst) {
    std::cerr << "[ERROR] Cannot list directory: " << dirPath << "\n";
    return;
  }

  // Collect files per (N, PARIS)
  struct Entry { int N; TString paris; TString file; };
  std::vector<Entry> entries;

  TIter it(lst);
  while (TObject* obj = it()) {
    TSystemFile* f = dynamic_cast<TSystemFile*>(obj);
    if (!f) continue;
    if (f->IsDirectory()) continue;

    const TString name = f->GetName();
    if (!name.EndsWith(".root")) continue;
    if (!name.Contains("N_plus_UnfoldCompare_PARIS")) continue;

    const TString full = dirPath + "/" + name;
    const std::string paris = ExtractPARISNameFromUnfoldFilename(full.Data());
    if (paris.empty()) continue;

    const int N = ExtractMultNFromUnfoldFilename(full.Data());
    if (N < 0 || N > maxMultN) continue;

    entries.push_back({N, paris.c_str(), full});
  }

  if (entries.empty()) {
    std::cerr << "[ERROR] No files matching {N}N_plus_UnfoldCompare_PARIS*.root in " << dirPath << "\n";
    return;
  }

  std::sort(entries.begin(), entries.end(),
            [](const Entry& a, const Entry& b){
              if (a.N != b.N) return a.N < b.N;
              return std::string(a.paris.Data()) < std::string(b.paris.Data());
            });

  std::cout << "[INFO] Found " << entries.size() << " multiplicity unfold files in " << dirPath << "\n";

  for (const auto& e : entries) {
    const std::string outBase =
      std::string(runOutDir.Data()) + "/"
      + std::string(outPrefix ? outPrefix : "multPlus")
      + "_" + std::to_string(e.N) + "N_" + e.paris.Data()
      + "_SpectrumProperties.root";

    std::cout << "\n========================================\n";
    std::cout << "[INFO] Processing " << e.paris << "  (" << e.N << "N)\n";
    std::cout << "       input:  " << e.file << "\n";
    std::cout << "       output: " << outBase << "\n";
    std::cout << "========================================\n";

    AnalyzeUnfoldedSpectrumProperties_all(
      e.file.Data(),
      outBase.c_str(),
      /*alreadyPerFission*/true,
      /*nfissions*/1.0,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      /*dataFileForRatios*/ e.file.Data(),
      /*hMeasUsedName*/ "hMeas_used",
      doBayes, doGold, doDirect, doDirectThesis,
      doDrawFinalSpectra,
      useFullCovariance
    );
  }

  std::cout << "\n[OK] Multiplicity scan completed." << std::endl;
}

// ============================================================================
// MAIN (RespSys3): scan directory for "plus_*_RespSys3_UnfoldCompare_PARIS*.root"
// Excludes multiplicity files and trace files (_resp0/_resp1/_resp2).
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_scanAllRespSys3Normalized(
    const char* inputDir  = ".",
    const char* outPrefix = "cathodefilter",
    // integrals range
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density conversion
    bool   doPerMeV = true,
    // methods
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = true,
    // outputs
    const char* outParentDir = "perMeVperFission_10itcathodefilter",
    bool makeUniqueOutputDir = true
)
{
  TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] inputDir not found: " << dirPath << "\n";
    return;
  }

  TString runOutDir = ".";
  if (makeUniqueOutputDir) {
    runOutDir = MakeAndCreateRunOutputDir(outParentDir, outPrefix);
  } else {
    runOutDir = (outParentDir && outParentDir[0] != '\0') ? outParentDir : ".";
    gSystem->mkdir(runOutDir.Data(), /*recursive*/true);
  }
  std::cout << "[INFO] Output directory: " << runOutDir << "\n";

  std::vector<TString> files;
  {
    TSystemDirectory dir("scan", dirPath.Data());
    TList* lst = dir.GetListOfFiles();
    if (!lst) {
      std::cerr << "[ERROR] Cannot list directory: " << dirPath << "\n";
      return;
    }
    TIter it(lst);
    while (TObject* obj = it()) {
      TSystemFile* f = dynamic_cast<TSystemFile*>(obj);
      if (!f) continue;
      if (f->IsDirectory()) continue;

      const TString name = f->GetName();
      if (!name.EndsWith(".root")) continue;
      if (IsRespSys3TraceFileName(name)) continue;

      // Want detector-level RespSys3 outputs, not multiplicity outputs.
      if (!name.Contains("10itcathodefilter_UnfoldCompare_PARIS")) continue;
      if (name.Contains("N_plus_RespSys3_UnfoldCompare_PARIS")) continue;

      files.push_back(dirPath + "/" + name);
    }
  }

  if (files.empty()) {
    std::cerr << "[ERROR] No files matching *RespSys3_UnfoldCompare_PARIS*.root in " << dirPath << "\n";
    return;
  }

  std::sort(files.begin(), files.end(),
            [](const TString& a, const TString& b){ return std::string(a.Data()) < std::string(b.Data()); });

  std::cout << "[INFO] Found " << files.size() << " RespSys3 unfold files in " << dirPath << "\n";

  for (const auto& full : files) {
    const std::string paris = ExtractPARISNameFromUnfoldFilename(full.Data());
    if (paris.empty()) {
      std::cerr << "[WARN] Cannot parse PARIS name from: " << full << " -> skip\n";
      continue;
    }

    const std::string outBase =
      std::string(runOutDir.Data()) + "/"
      + std::string(outPrefix ? outPrefix : "plus_RespSys3")
      + "_" + paris + "_SpectrumProperties.root";

    std::cout << "\n========================================\n";
    std::cout << "[INFO] Processing " << paris << "\n";
    std::cout << "       input:  " << full << "\n";
    std::cout << "       output: " << outBase << "\n";
    std::cout << "========================================\n";

    AnalyzeUnfoldedSpectrumProperties_all(
      full.Data(),
      outBase.c_str(),
      /*alreadyPerFission*/true,
      /*nfissions*/1.0,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      /*dataFileForRatios*/ full.Data(),
      /*hMeasUsedName*/ "hMeas_used",
      doBayes, doGold, doDirect, doDirectThesis,
      doDrawFinalSpectra,
      useFullCovariance
    );
  }

  std::cout << "\n[OK] RespSys3 scan completed." << std::endl;
}

// ============================================================================
// Scan all multiplicity RespSys3 files: "{N}N_plus_RespSys3_UnfoldCompare_PARIS*.root"
// Excludes trace files (_resp0/_resp1/_resp2).
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_scanAllMultiplicityPlusRespSys3(
    const char* inputDir  = ".",
    const char* outPrefix = "10itcathodefilter_mult_RespSys3",
    int    maxMultN = 10,
    // integrals range
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density conversion
    bool   doPerMeV = true,
    // methods
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = true,
    // outputs
    const char* outParentDir = "mult_perMeVperFission_10itcathodefilter",
    bool makeUniqueOutputDir = true
)
{
  TString dirPath = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  if (gSystem->AccessPathName(dirPath.Data())) {
    std::cerr << "[ERROR] inputDir not found: " << dirPath << "\n";
    return;
  }

  TString runOutDir = ".";
  if (makeUniqueOutputDir) {
    runOutDir = MakeAndCreateRunOutputDir(outParentDir, outPrefix);
  } else {
    runOutDir = (outParentDir && outParentDir[0] != '\0') ? outParentDir : ".";
    gSystem->mkdir(runOutDir.Data(), /*recursive*/true);
  }
  std::cout << "[INFO] Output directory: " << runOutDir << "\n";

  TSystemDirectory dir("scan", dirPath.Data());
  TList* lst = dir.GetListOfFiles();
  if (!lst) {
    std::cerr << "[ERROR] Cannot list directory: " << dirPath << "\n";
    return;
  }

  struct Entry { int N; TString paris; TString file; };
  std::vector<Entry> entries;

  TIter it(lst);
  while (TObject* obj = it()) {
    TSystemFile* f = dynamic_cast<TSystemFile*>(obj);
    if (!f) continue;
    if (f->IsDirectory()) continue;

    const TString name = f->GetName();
    if (!name.EndsWith(".root")) continue;
    if (IsRespSys3TraceFileName(name)) continue;
    if (!name.Contains("10itcathodefilter")) continue;
    if (!name.Contains("N_plus_RespSys3_UnfoldCompare_PARIS")) continue;

    const TString full = dirPath + "/" + name;
    const std::string paris = ExtractPARISNameFromUnfoldFilename(full.Data());
    if (paris.empty()) continue;

    const int N = ExtractMultNFromUnfoldFilename(full.Data());
    if (N < 0 || N > maxMultN) continue;

    entries.push_back({N, paris.c_str(), full});
  }

  if (entries.empty()) {
    std::cerr << "[ERROR] No files matching {N}N_plus_RespSys3_UnfoldCompare_PARIS*.root in " << dirPath << "\n";
    return;
  }

  std::sort(entries.begin(), entries.end(),
            [](const Entry& a, const Entry& b){
              if (a.N != b.N) return a.N < b.N;
              return std::string(a.paris.Data()) < std::string(b.paris.Data());
            });

  std::cout << "[INFO] Found " << entries.size() << " multiplicity RespSys3 unfold files in " << dirPath << "\n";

  for (const auto& e : entries) {
    const std::string outBase =
      std::string(runOutDir.Data()) + "/"
      + std::string(outPrefix ? outPrefix : "multPlus_RespSys3")
      + "_" + std::to_string(e.N) + "N_" + e.paris.Data()
      + "_SpectrumProperties.root";

    std::cout << "\n========================================\n";
    std::cout << "[INFO] Processing " << e.paris << "  (" << e.N << "N)\n";
    std::cout << "       input:  " << e.file << "\n";
    std::cout << "       output: " << outBase << "\n";
    std::cout << "========================================\n";

    AnalyzeUnfoldedSpectrumProperties_all(
      e.file.Data(),
      outBase.c_str(),
      /*alreadyPerFission*/true,
      /*nfissions*/1.0,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      /*dataFileForRatios*/ e.file.Data(),
      /*hMeasUsedName*/ "hMeas_used",
      doBayes, doGold, doDirect, doDirectThesis,
      doDrawFinalSpectra,
      useFullCovariance
    );
  }

  std::cout << "\n[OK] Multiplicity RespSys3 scan completed." << std::endl;
}

// ============================================================================
// MAIN (RespSys3 true multiplicity nu): recursively scan a base directory
// for files like:
//   RespSys3_true_UnfoldCompare_PARIS*_nu*.root
// typically located under:
//   mult_true_rawspectra/PARIS*/.../Triangular/unfolded/
// Excludes trace files (_resp0/_resp1/_resp2).
// ============================================================================
void AnalyzeUnfoldedSpectrumProperties_scanAllRespSys3TrueNu(
    const char* inputBaseDir = "mult_true_rawspectra",
    const char* outPrefix = "RespSys3_true",
    int onlyPARIS = -1,
    int onlyNu = -1,
    // integrals range
    bool   useEminCutForIntegral = true,
    double Emin_keV = 100.0,
    bool   useEmaxCutForIntegral = false,
    double Emax_keV = 0.0,
    // density conversion
    bool   doPerMeV = true,
    // methods
    bool doBayes = true,
    bool doGold  = true,
    bool doDirect = true,
    bool doDirectThesis = true,
    // drawing
    bool doDrawFinalSpectra = false,
    // covariance
    bool useFullCovariance = true,
    // outputs
    const char* outParentDir = "perMeVperFission_rawtrue_nu",
    bool makeUniqueOutputDir = true
)
{
  TString baseDir = (inputBaseDir && inputBaseDir[0] != '\0') ? inputBaseDir : ".";
  if (gSystem->AccessPathName(baseDir.Data())) {
    std::cerr << "[ERROR] inputBaseDir not found: " << baseDir << "\n";
    return;
  }

  TString runOutDir = ".";
  if (makeUniqueOutputDir) {
    runOutDir = MakeAndCreateRunOutputDir(outParentDir, outPrefix);
  } else {
    runOutDir = (outParentDir && outParentDir[0] != '\0') ? outParentDir : ".";
    gSystem->mkdir(runOutDir.Data(), /*recursive*/true);
  }
  std::cout << "[INFO] Output directory: " << runOutDir << "\n";

  std::vector<TString> allFiles;
  CollectFilesRecursive_(baseDir, allFiles);
  if (allFiles.empty()) {
    std::cerr << "[ERROR] No files found under: " << baseDir << "\n";
    return;
  }

  struct Entry { int nu; TString paris; TString file; };
  std::vector<Entry> entries;
  entries.reserve(allFiles.size());

  for (const auto& full : allFiles) {
    const TString name = gSystem->BaseName(full.Data());
    if (!name.EndsWith(".root")) continue;
    if (IsRespSys3TraceFileName(name)) continue;
    if (!name.Contains("RespSys3_true_UnfoldCompare_PARIS")) continue;
    if (!name.Contains("_nu")) continue;

    const std::string paris = ExtractPARISNameFromUnfoldFilename(full.Data());
    if (paris.empty()) continue;

    if (onlyPARIS >= 0) {
      const std::string want = std::string("PARIS") + std::to_string(onlyPARIS);
      if (paris != want) continue;
    }

    const int nu = ExtractTrueNuFromUnfoldFilename(full.Data());
    if (nu < 0) continue;
    if (onlyNu >= 0 && nu != onlyNu) continue;

    entries.push_back({nu, paris.c_str(), full});
  }

  if (entries.empty()) {
    std::cerr << "[ERROR] No files matching RespSys3_true_UnfoldCompare_PARIS*_nu*.root under " << baseDir << "\n";
    return;
  }

  std::sort(entries.begin(), entries.end(),
            [](const Entry& a, const Entry& b){
              if (a.nu != b.nu) return a.nu < b.nu;
              return std::string(a.paris.Data()) < std::string(b.paris.Data());
            });

  std::cout << "[INFO] Found " << entries.size() << " RespSys3 true-nu unfold files under " << baseDir << "\n";

  for (const auto& e : entries) {
    const std::string outBase =
      std::string(runOutDir.Data()) + "/"
      + std::string(outPrefix ? outPrefix : "RespSys3_true")
      + "_" + e.paris.Data() + "_nu" + std::to_string(e.nu)
      + "_SpectrumProperties.root";

    std::cout << "\n========================================\n";
    std::cout << "[INFO] Processing " << e.paris << "  (nu=" << e.nu << ")\n";
    std::cout << "       input:  " << e.file << "\n";
    std::cout << "       output: " << outBase << "\n";
    std::cout << "========================================\n";

    AnalyzeUnfoldedSpectrumProperties_all(
      e.file.Data(),
      outBase.c_str(),
      /*alreadyPerFission*/true,
      /*nfissions*/1.0,
      useEminCutForIntegral, Emin_keV,
      useEmaxCutForIntegral, Emax_keV,
      doPerMeV,
      /*dataFileForRatios*/ e.file.Data(),
      /*hMeasUsedName*/ "hMeas_used",
      doBayes, doGold, doDirect, doDirectThesis,
      doDrawFinalSpectra,
      useFullCovariance
    );
  }

  std::cout << "\n[OK] RespSys3 true-nu scan completed." << std::endl;
}

// ============================================================================
// Comparison helper: raw true-nu perMeV-per-fission vs mult_pythonlike_subtract
//
// Inputs:
//   - raw true-nu properties file (produced by AnalyzeUnfoldedSpectrumProperties_scanAllRespSys3TrueNu):
//       perMeVperFission_rawtrue_nu/<runDir>/RespSys3_true_PARIS%d_nu%d_SpectrumProperties_<METHOD>.root
//       contains TH1D "final_spectrum_per_fission_per_MeV"
//
//   - mult_pythonlike_subtract spectra file:
//       mult_pythonlike_subtract/PARIS%d/<METHOD>/Triangular/multPlus_RespSys3_true_PARIS%d_<METHOD>_Triangular.root
//       contains TH1D "final_trueSpectrum_nu%d"
// ============================================================================
static TString FindNewestSubdirByPrefix_(const char* parentDir, const char* prefix)
{
  TString parent = (parentDir && parentDir[0] != '\0') ? parentDir : ".";
  if (gSystem->AccessPathName(parent.Data())) return "";

  TString pref = (prefix && prefix[0] != '\0') ? prefix : "";

  TSystemDirectory d("_parent", parent);
  TList* list = d.GetListOfFiles();
  if (!list) return "";

  std::vector<TString> subdirs;
  TIter next(list);
  while (TSystemFile* f = (TSystemFile*)next()) {
    if (!f) continue;
    if (!f->IsDirectory()) continue;
    const TString name = f->GetName();
    if (name == "." || name == "..") continue;
    if (!pref.IsNull() && !name.BeginsWith(pref)) continue;
    subdirs.push_back(name);
  }

  if (subdirs.empty()) return "";
  std::sort(subdirs.begin(), subdirs.end());
  return parent + "/" + subdirs.back();
}

static TH1D* GetTH1DCloneOrNull_(TFile& f, const char* objName, const char* cloneName)
{
  if (!objName || objName[0] == '\0') return nullptr;
  TH1D* h = dynamic_cast<TH1D*>(f.Get(objName));
  if (!h) return nullptr;
  TH1D* c = dynamic_cast<TH1D*>(h->Clone(cloneName ? cloneName : Form("%s_clone", objName)));
  if (!c) return nullptr;
  c->SetDirectory(nullptr);
  return c;
}

void ComparePerFissionPerMeV_rawtrueNu_vs_mult_pythonlike_subtract(
    int paris = 235,
    int nu = 0,
  const char* method = "Bayes",
    const char* rawParentDir = "perMeVperFission_rawtrue_nu",
    const char* rawRunDir = "", // if empty => auto-pick newest RespSys3_true_* under rawParentDir
  const char* multParentDir = "mult_pythonlike_subtract",
  const char* multShape = "Triangular",
    const char* outDir = "compare_rawtrueNu_vs_multSubtract",
    bool logY = true
)
{
  if (paris <= 0) {
    std::cerr << "[ERROR] Invalid PARIS: " << paris << "\n";
    return;
  }
  if (nu < 0) {
    std::cerr << "[ERROR] Invalid nu: " << nu << "\n";
    return;
  }

  const TString meth = (method && method[0] != '\0') ? method : "Bayes";

  TString rawDir;
  if (rawRunDir && rawRunDir[0] != '\0') {
    rawDir = rawRunDir;
  } else {
    rawDir = FindNewestSubdirByPrefix_(rawParentDir, "RespSys3_true_");
  }
  if (rawDir.IsNull()) {
    std::cerr << "[ERROR] Could not find raw true-nu run directory under: "
              << (rawParentDir ? rawParentDir : "(null)") << "\n";
    return;
  }

  const TString rawFile = Form("%s/RespSys3_true_PARIS%d_nu%d_SpectrumProperties_%s.root",
                               rawDir.Data(), paris, nu, meth.Data());
  const TString multFile = Form("%s/PARIS%d/%s/%s/multPlus_RespSys3_true_PARIS%d_%s_%s.root",
                                (multParentDir && multParentDir[0] != '\0') ? multParentDir : ".",
                                paris,
                                meth.Data(),
                                (multShape && multShape[0] != '\0') ? multShape : "Triangular",
                                paris,
                                meth.Data(),
                                (multShape && multShape[0] != '\0') ? multShape : "Triangular");

  if (gSystem->AccessPathName(rawFile.Data())) {
    std::cerr << "[ERROR] Raw file not found: " << rawFile << "\n";
    return;
  }
  if (gSystem->AccessPathName(multFile.Data())) {
    std::cerr << "[ERROR] Mult file not found: " << multFile << "\n";
    return;
  }

  TFile fRaw(rawFile.Data(), "READ");
  if (fRaw.IsZombie()) {
    std::cerr << "[ERROR] Could not open raw file: " << rawFile << "\n";
    return;
  }
  TFile fMult(multFile.Data(), "READ");
  if (fMult.IsZombie()) {
    std::cerr << "[ERROR] Could not open mult file: " << multFile << "\n";
    return;
  }

  const char* kRawHistName = "final_spectrum_per_fission_per_MeV";
  const TString kMultHistName = Form("final_trueSpectrum_nu%d", nu);

  TH1D* hRaw = GetTH1DCloneOrNull_(fRaw, kRawHistName, "hRaw_perFission_perMeV");
  TH1D* hMult = GetTH1DCloneOrNull_(fMult, kMultHistName.Data(), "hMult_perFission_perMeV");
  if (!hRaw) {
    std::cerr << "[ERROR] Histogram '" << kRawHistName << "' not found in " << rawFile << "\n";
    return;
  }
  if (!hMult) {
    std::cerr << "[ERROR] Histogram '" << kMultHistName << "' not found in " << multFile << "\n";
    return;
  }

  // Sanity check: binning
  if (hRaw->GetNbinsX() != hMult->GetNbinsX() ||
      std::abs(hRaw->GetXaxis()->GetXmin() - hMult->GetXaxis()->GetXmin()) > 1e-6 ||
      std::abs(hRaw->GetXaxis()->GetXmax() - hMult->GetXaxis()->GetXmax()) > 1e-6) {
    std::cerr << "[WARN] Binning mismatch between raw and mult histograms. Ratio may be meaningless.\n";
  }

  // Style
  hRaw->SetLineColor(kBlue + 1);
  hRaw->SetMarkerColor(kBlue + 1);
  hRaw->SetMarkerStyle(20);
  hRaw->SetMarkerSize(0.9);
  hRaw->SetLineWidth(2);

  hMult->SetLineColor(kRed + 1);
  hMult->SetMarkerColor(kRed + 1);
  hMult->SetMarkerStyle(24);
  hMult->SetMarkerSize(0.9);
  hMult->SetLineWidth(2);

  // Build ratio and diff
  TH1D* hRatio = dynamic_cast<TH1D*>(hMult->Clone("hRatio_mult_over_raw"));
  hRatio->SetDirectory(nullptr);
  hRatio->SetTitle("mult / rawtrue");
  hRatio->Divide(hRaw);

  TH1D* hDiff = dynamic_cast<TH1D*>(hMult->Clone("hDiff_mult_minus_raw"));
  hDiff->SetDirectory(nullptr);
  hDiff->SetTitle("mult - rawtrue");
  hDiff->Add(hRaw, -1.0);

  // Prepare output directory
  TString out = (outDir && outDir[0] != '\0') ? outDir : ".";
  gSystem->mkdir(out.Data(), /*recursive*/true);

  const TString tag = Form("PARIS%d_nu%d_%s", paris, nu, meth.Data());
  const TString baseOut = out + "/ComparePerFissionPerMeV_rawtrueNu_vs_multSubtract_" + tag;

  // Canvas with overlay + ratio
  TCanvas* c = new TCanvas("cCompare_rawtrue_vs_mult", "rawtrue vs mult", 900, 900);
  TPad* p1 = new TPad("p1", "overlay", 0.0, 0.30, 1.0, 1.0);
  TPad* p2 = new TPad("p2", "ratio",   0.0, 0.00, 1.0, 0.30);
  p1->SetBottomMargin(0.02);
  p2->SetTopMargin(0.02);
  p2->SetBottomMargin(0.32);
  p1->Draw();
  p2->Draw();

  p1->cd();
  if (logY) p1->SetLogy();

  // Y range
  const double maxY = std::max(hRaw->GetMaximum(), hMult->GetMaximum());
  double minPos = 0.0;
  for (int i = 1; i <= hRaw->GetNbinsX(); ++i) {
    const double y1 = hRaw->GetBinContent(i);
    const double y2 = hMult->GetBinContent(i);
    if (y1 > 0 && (minPos == 0.0 || y1 < minPos)) minPos = y1;
    if (y2 > 0 && (minPos == 0.0 || y2 < minPos)) minPos = y2;
  }
  if (minPos <= 0.0) minPos = maxY * 1e-6;

  hRaw->SetTitle("");
  hRaw->GetYaxis()->SetTitleOffset(1.15);
  hRaw->SetMaximum(maxY * (logY ? 20.0 : 1.25));
  hRaw->SetMinimum(logY ? minPos * 0.5 : 0.0);
  hRaw->Draw("E1");
  hMult->Draw("E1 SAME");

  TLegend* leg = new TLegend(0.55, 0.73, 0.88, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);
  leg->AddEntry(hRaw, Form("rawtrue (nu=%d) : %s", nu, rawDir.Data()), "lep");
  leg->AddEntry(hMult, Form("mult_pythonlike_subtract : final_trueSpectrum_nu%d", nu), "lep");
  leg->Draw();

  TLatex lat;
  lat.SetNDC(true);
  lat.SetTextSize(0.035);
  lat.DrawLatex(0.12, 0.92, Form("PARIS%d  nu=%d  method=%s", paris, nu, meth.Data()));

  p2->cd();
  hRatio->SetLineColor(kBlack);
  hRatio->SetMarkerColor(kBlack);
  hRatio->SetMarkerStyle(20);
  hRatio->SetMarkerSize(0.7);
  hRatio->SetLineWidth(1);
  hRatio->SetTitle("");
  hRatio->GetYaxis()->SetTitle("mult/rawtrue");
  hRatio->GetYaxis()->SetTitleSize(0.10);
  hRatio->GetYaxis()->SetTitleOffset(0.55);
  hRatio->GetYaxis()->SetLabelSize(0.09);
  hRatio->GetXaxis()->SetTitle(hRaw->GetXaxis()->GetTitle());
  hRatio->GetXaxis()->SetTitleSize(0.12);
  hRatio->GetXaxis()->SetLabelSize(0.10);
  hRatio->GetXaxis()->SetTitleOffset(1.05);
  hRatio->SetMinimum(0.5);
  hRatio->SetMaximum(1.5);
  hRatio->Draw("E1");
  TLine* l1 = new TLine(hRatio->GetXaxis()->GetXmin(), 1.0, hRatio->GetXaxis()->GetXmax(), 1.0);
  l1->SetLineStyle(2);
  l1->SetLineColor(kGray + 2);
  l1->Draw("SAME");

  c->SaveAs((baseOut + ".pdf").Data());
  c->SaveAs((baseOut + ".png").Data());

  // Save ROOT outputs
  {
    TFile fout((baseOut + ".root").Data(), "RECREATE");
    hRaw->Write("rawtrue_final_spectrum_per_fission_per_MeV");
    hMult->Write("mult_pythonlike_subtract_final_trueSpectrum_nu");
    hRatio->Write();
    hDiff->Write();
    fout.Close();
  }

  std::cout << "[OK] Wrote: " << baseOut << ".{pdf,png,root}" << std::endl;
}

/*
USAGE EXAMPLES (dans ROOT):

// 1) Cas standard (tes fichiers plus_UnfoldCompare_PARIS*.root contiennent déjà
//    hUnfold_*_perFission avec erreurs issues des toys):
.L AnalyzeUnfoldedSpectrumProperties_scanall.C+
AnalyzeUnfoldedSpectrumProperties_scanAllNormalized(
  ".",                 // inputDir
  "plus_statOnly",      // outPrefix
  true,                // alreadyPerFission
  1.0,                 // nfissions (inutile ici, conservé)
  true, 120.0,         // Emin cut
  false, 0.0,          // Emax cut off
  true,                // doPerMeV
  true, true, true, true, // doBayes/doGold/doDirect/doDirectThesis
  false,               // doDrawFinalSpectra
  true,                // useFullCovariance
  "outputs",           // outParentDir
  true                 // makeUniqueOutputDir (=> outputs/plus_statOnly_YYYYMMDD_HHMMSS/)
);

// 2) Si un jour tu analyses un spectre pas /fission (raw):
AnalyzeUnfoldedSpectrumProperties_scanAllNormalized(
  ".", "raw_statOnly",
  false, 1.926593664e9,  // alreadyPerFission=false, nfissions=valeur réelle
  true, 120.0,
  false, 0.0,
  true,
  true, true, true, true,
  false,
  true,
  "outputs",
  true
);

*/

/*
// Comparison example:
// (auto-picks newest rawtrue run dir under perMeVperFission_rawtrue_nu)
ComparePerFissionPerMeV_rawtrueNu_vs_mult_pythonlike_subtract(
  235, 0, "Gold",
  "perMeVperFission_rawtrue_nu", "",
  "mult_perMev_perFission",
  "compare_rawtrueNu_vs_multSubtract",
  true
);
*/