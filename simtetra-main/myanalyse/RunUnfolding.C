// RunUnfolding.C  (UPDATED for: hResp already normalized by Ngen(eventID count) per file/bin-true)
// --------------------------------------------------------
// Key assumption NOW:
//   - hResp(i,j) already stores A_ij = N_ij / Ngen(j)
//     => sum_i A_ij = eff(j)   (efficiency kept)
// Therefore:
//   - NO division by ngenPerEtrue anywhere in unfolding/refold
//   - efficiency sanity checks use colSum directly
//   - IterativeUnfoldBayes / IterativeUnfoldGold must also be the UPDATED versions
//     that DO NOT divide by ngenPerEtrue internally.
//
// NOTE: This file keeps Emax cut on measured BIN CENTER (no rebin).

#include <TFile.h>
#include <TH1.h>
#include <TH1D.h>
#include <TH2D.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TGraph.h>
#include <TAxis.h>
#include <TArrayD.h>
#include <TString.h>
#include <TMath.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

#include <TPad.h>
#include <TLine.h>
#include <TStyle.h>
#include <TROOT.h>
#include <fstream>
#include <TRandom3.h>
#include <TMatrixD.h>
#include <TVectorD.h>
#include <TObjString.h>
#include <memory>
#include <cctype>
#include <string>
#include <sstream>
#include <limits>

// for directory scanning / file system utilities (wrappers)
#include <TSystem.h>
#include <TSystemDirectory.h>
#include <TSystemFile.h>
#include <TList.h>
#include <TKey.h>
#include <TClass.h>

// --- prototypes ---
// Bayes: UPDATED signature (no ngenPerEtrue)
TH1D* IterativeUnfoldBayes(const TH1*  hMeas,
                           const TH2D* hResp,
                           int   maxIter,
                           double tolRelChi2,
                           bool  enforcePos,
                           bool  verbose,
                           TGraph** gChi2,
                           TGraph** gChi2NDF,
                           const TH1*  hPrior /*= nullptr*/);

// Direct (expects hResp already normalized)
TH1D* DirectSpectralUnfold(const TH1*  hMeas,
                           const TH2D* hResp,
                           const char* nameOut,
                           bool        enforcePos,
                           bool        verbose,
                           TH1D**      hResidualOut,
                           TH1D**      hRefoldOut,
                           // --- NEW options ---
                           // if true, do recursive diagonal scaling of A
                           bool        RecursiveDiagScale);

// Direct (THESIS stripping) (expects hResp already normalized)
// NOTE: to use it, load DirectSpectralUnfold_THESIS.C in your ROOT session.
TH1D* DirectSpectralUnfold_THESIS(const TH1*  hMeas,
                                 const TH2D* hResp,
                                 const char* nameOut,
                                 bool enforcePos,
                                 bool verbose,
                                 bool regularize3bins,
                                 TH1D** hBkgOut,
                                 TH1D** hResidualOut,
                                 TH1D** hRefoldOut);

// Gold: UPDATED signature (no ngenPerEtrue)
TH1D* IterativeUnfoldGold(const TH1*  hMeas,
                          const TH2D* hResp,
                          const TH1*  hPrior /*= nullptr*/,
                          int   maxIter,
                          double tolRelChi2,
                          bool  enforcePos,
                          bool  verbose,
                          TGraph** gChi2,
                          TGraph** gChi2NDF);

// Forward declaration (needed because wrappers call it before its definition)
void RunUnfolding_RespSys3(
  const char* responseFile0,
  const char* hRespName0,
  const char* responseFile1,
  const char* hRespName1,
  const char* responseFile2,
  const char* hRespName2,
  const char* dataFile,
  const char* hMeasName,
  const char* outFile,
  const char* priorFile,
  const char* hPriorName,
  double EmaxMeas_keV,
  int   maxIterBay,
  double tolRelChi2Bay,
  bool  enforcePosBay,
  bool  verboseBay,
  int   maxIterGold,
  double tolRelChi2Gold,
  bool  enforcePosGold,
  bool  verboseGold,
  bool  enforcePosDirect,
  bool  verboseDirect,
  double nFission,
  double nfissionsForStat,
  bool   measIsPerFission,
  int    nToys,
  int    seedBase,
  bool   correct_response_matrix = false,
  const char* ratioByDetectorDat = "compare_rows_matrix0_deg3_ratio_by_detector.dat"
);

// Forward declaration: main driver
void RunUnfolding(const char* responseFile,
                  const char* hRespName,
                  const char* dataFile,
                  const char* hMeasName,
                  const char* outFile,
                  const char* priorFile,
                  const char* hPriorName,
                  double EmaxMeas_keV,
                  int   maxIterBay,
                  double tolRelChi2Bay,
                  bool  enforcePosBay,
                  bool  verboseBay,
                  int   maxIterGold,
                  double tolRelChi2Gold,
                  bool  enforcePosGold,
                  bool  verboseGold,
                  bool  enforcePosDirect,
                  bool  verboseDirect,
                  double nFission,
                  double nfissionsForStat,
                  bool   measIsPerFission,
                  int    nToys,
                  int    seedBase);

// Forward declaration (used by wrappers; defined later in this file)
static double NFissionsForPARISAngleOrDefault(int ang);

// ------------------------------------------------------------
// Wrapper: unfold true multiplicity-resolved spectra
// ------------------------------------------------------------
static bool MultTrue_IsAllDigits(const TString& s)
{
  if (s.Length() <= 0) return false;
  for (int i = 0; i < s.Length(); ++i) {
    const unsigned char c = (unsigned char)s[i];
    if (!std::isdigit(c)) return false;
  }
  return true;
}

static bool MultTrue_ParseIntAfterPrefix(const TString& name, const char* prefix, int& out)
{
  if (!prefix) return false;
  TString pre(prefix);
  if (!name.BeginsWith(pre)) return false;
  TString rest = name(pre.Length(), name.Length() - pre.Length());
  if (!MultTrue_IsAllDigits(rest)) return false;
  out = rest.Atoi();
  return true;
}

static std::vector<int> MultTrue_ListPARISAngles(const char* baseDir)
{
  std::vector<int> angles;
  if (!baseDir || !baseDir[0]) return angles;

  TSystemDirectory dir("mult_true_rawspectra", baseDir);
  TList* lst = dir.GetListOfFiles();
  if (!lst) return angles;

  TIter it(lst);
  while (TSystemFile* f = (TSystemFile*)it()) {
    TString n = f->GetName();
    if (n == "." || n == "..") continue;
    if (!f->IsDirectory()) continue;

    int ang = -1;
    if (MultTrue_ParseIntAfterPrefix(n, "PARIS", ang) && ang > 0) angles.push_back(ang);
  }

  std::sort(angles.begin(), angles.end());
  angles.erase(std::unique(angles.begin(), angles.end()), angles.end());
  return angles;
}

static std::vector<int> MultTrue_ListNuInInputFile(const char* rootPath)
{
  std::vector<int> nus;
  if (!rootPath || !rootPath[0]) return nus;

  TFile* f = TFile::Open(rootPath, "READ");
  if (!f || f->IsZombie()) {
    if (f) f->Close();
    return nus;
  }

  TIter nextKey(f->GetListOfKeys());
  while (TKey* key = (TKey*)nextKey()) {
    if (!key) continue;

    TString kname = key->GetName();
    int nu = -1;
    if (!MultTrue_ParseIntAfterPrefix(kname, "final_trueSpectrum_nu", nu)) continue;

    TClass* cl = TClass::GetClass(key->GetClassName());
    if (!cl) continue;
    if (!cl->InheritsFrom(TH1::Class())) continue;

    if (nu >= 0) nus.push_back(nu);
  }

  f->Close();

  std::sort(nus.begin(), nus.end());
  nus.erase(std::unique(nus.begin(), nus.end()), nus.end());
  return nus;
}

// Unfold all TH1 named final_trueSpectrum_nu%d in the mult_true_rawspectra tree.
// Input files:
//   <baseDir>/PARIS%d/NeutronMultiplicityRes11keV/Triangular/
//     bckgnd_true_PARIS%d_NeutronMultiplicityRes11keV_Triangular.root
// Output files:
//   .../Triangular/unfolded/UnfoldCompare_true_PARIS%d_nu%d.root
void RunUnfolding_UnfoldMultTrueRawSpectra(
                                          // --- responses (3 variants) ---
                                          const char* responseFile0 = "response_matrices_lessdeadtime.root", // c'est la plus la bonne
                                          const char* responseFile1 = "response_matrices_seuil80kev_centre.root",
                                          const char* responseFile2 = "response_matricies_minus318.root",
                                          bool useSmearedResp        = true,
                                          // --- inputs ---
                                          const char* baseDir        = "mult_true_rawspectra",
                                          // --- outputs ---
                                          const char* outNameFmt     = "RespSys3_true_UnfoldCompare_PARIS%d_nu%d.root",
                                          // --- unfolding params ---
                                          double EmaxMeas_keV        = 15000.0,
                                          int   maxIterBay           = 50,
                                          double tolRelChi2Bay       = 1e-6,
                                          bool  enforcePosBay        = true,
                                          bool  verboseBay           = false,
                                          int   maxIterGold          = 50,
                                          double tolRelChi2Gold      = 1e-6,
                                          bool  enforcePosGold       = true,
                                          bool  verboseGold          = false,
                                          bool  enforcePosDirect     = true,
                                          bool  verboseDirect        = false,
                                          // --- normalization/statistics ---
                                          bool  measIsPerFission     = false,
                                          double nFission            = 0.0,
                                          int   nToys                = 1000,
                                          int   seedBase             = 123456,
                                          // --- filters ---
                                          int   onlyPARIS            = -1,
                                          int   onlyNu               = -1)
{
  if (!gSystem) {
    std::cerr << "[ERROR] RunUnfolding_UnfoldMultTrueRawSpectra: gSystem is null\n";
    return;
  }

  std::vector<int> angles = MultTrue_ListPARISAngles(baseDir);
  if (angles.empty()) {
    std::cerr << "[ERROR] RunUnfolding_UnfoldMultTrueRawSpectra: no PARIS* directories under '" << baseDir << "'\n";
    return;
  }

  std::cout << "[INFO] RunUnfolding_UnfoldMultTrueRawSpectra: found " << angles.size() << " PARIS angles under " << baseDir << "\n";

  for (int ang : angles) {
    if (onlyPARIS > 0 && ang != onlyPARIS) continue;

    const double nfStat = NFissionsForPARISAngleOrDefault(ang);

    TString triDir = TString::Format("%s/PARIS%d/NeutronMultiplicityRes11keV/Triangular", baseDir, ang);
    TString inFile = TString::Format("%s/bckgnd_true_PARIS%d_NeutronMultiplicityRes11keV_Triangular.root",
                                     triDir.Data(), ang);

    if (gSystem->AccessPathName(inFile.Data())) {
      std::cerr << "[WARN] RunUnfolding_UnfoldMultTrueRawSpectra: missing input file " << inFile
                << " (skip PARIS" << ang << ")\n";
      continue;
    }

    std::vector<int> nus = MultTrue_ListNuInInputFile(inFile.Data());
    if (nus.empty()) {
      std::cerr << "[WARN] RunUnfolding_UnfoldMultTrueRawSpectra: no 'final_trueSpectrum_nu*' in " << inFile
                << " (skip PARIS" << ang << ")\n";
      continue;
    }

    TString hRespName = TString::Format("hResp_PARIS%d_%s", ang, (useSmearedResp ? "smeared" : "raw"));
    TString outDir = triDir + "/unfolded";
    gSystem->mkdir(outDir.Data(), /*recursive=*/true);

    std::cout << "[INFO] PARIS" << ang << ": will unfold nu in [" << nus.front() << "," << nus.back() << "]"
              << " (n=" << nus.size() << ")\n";

    for (int nu : nus) {
      if (onlyNu >= 0 && nu != onlyNu) continue;

      TString hMeasName = TString::Format("final_trueSpectrum_nu%d", nu);
      TString outFile = TString::Format("%s/%s", outDir.Data(), TString::Format(outNameFmt, ang, nu).Data());

      std::cout << "[INFO] Unfold: PARIS" << ang << " nu=" << nu
                << " -> " << outFile << "\n";

      // Prior: use the same spectrum by default (simple, consistent binning).
      // Full workflow (like RunUnfolding_RespSys3_ScanPARIS_AllMult):
      //   - runs 3 unfoldings (resp0/1/2) into *_resp0/1/2 files
      //   - builds CovSys envelope across responses
      //   - combines with CovStat from resp0 toys
      //   - writes consolidated output to outFile
      RunUnfolding_RespSys3(
        responseFile0, hRespName.Data(),
        responseFile1, hRespName.Data(),
        responseFile2, hRespName.Data(),
        inFile.Data(), hMeasName.Data(), outFile.Data(),
        inFile.Data(), hMeasName.Data(),
        EmaxMeas_keV,
        maxIterBay,  tolRelChi2Bay,  enforcePosBay,  verboseBay,
        maxIterGold, tolRelChi2Gold, enforcePosGold, verboseGold,
        enforcePosDirect, verboseDirect,
        nFission,
        /*nfissionsForStat*/ nfStat,
        /*measIsPerFission*/ measIsPerFission,
        nToys,
        seedBase + 1000*ang + nu
      );
    }
  }

  std::cout << "[INFO] RunUnfolding_UnfoldMultTrueRawSpectra: done\n";
}

// ----------------- small helpers -----------------
static double SafeIntegral(const TH1* h, int b1=1, int b2=-1) {
  if (!h) return 0.0;
  if (b2 < 0) b2 = h->GetNbinsX();
  double s = 0.0;
  for (int i=b1;i<=b2;++i) s += h->GetBinContent(i);
  return s;
}

static void ReportNegativeBins(const TH1* h, const char* tag, double Emin_keV=0.0, double Emax_keV=-1.0)
{
  if (!h) return;
  int nNeg = 0;
  double sumNeg = 0.0;
  double sumAll = 0.0;
  for (int i=1; i<=h->GetNbinsX(); ++i) {
    const double c = h->GetBinCenter(i);
    if (c < Emin_keV) continue;
    if (Emax_keV > 0.0 && c >= Emax_keV) continue;
    const double v = h->GetBinContent(i);
    sumAll += v;
    if (v < 0.0) {
      ++nNeg;
      sumNeg += v;
    }
  }
  if (nNeg > 0) {
    std::cout << "[WARN] " << (tag ? tag : "(hist)")
              << ": has " << nNeg << " negative bins"
              << " ; sumNeg=" << sumNeg
              << " ; sumAll=" << sumAll
              << " (window: center in [" << Emin_keV << "," << (Emax_keV>0.0?Emax_keV:1e99) << ") keV)"
              << "\n";
  }
}

// Crop hResp in X to match nXuse bins (keep ALL Y bins).
// Works for variable or uniform binning.
// Copies bin contents + errors.
static TH2D* CropResponseMatrixX(const TH2D* hResp, int nXuse, const char* newName="hResp_Xcropped")
{
  if (!hResp) return nullptr;
  const int nX = hResp->GetNbinsX();
  const int nY = hResp->GetNbinsY();
  if (nXuse <= 0) return nullptr;
  if (nXuse > nX) nXuse = nX;

  const TAxis* axX = hResp->GetXaxis();
  const TAxis* axY = hResp->GetYaxis();

  // --- build X edges (first nXuse bins) ---
  std::vector<double> xedges;
  xedges.reserve(nXuse + 1);
  xedges.push_back(axX->GetBinLowEdge(1));
  for (int i = 1; i <= nXuse; ++i) xedges.push_back(axX->GetBinUpEdge(i));

  // --- build Y edges (keep full Y) ---
  std::vector<double> yedges;
  yedges.reserve(nY + 1);
  yedges.push_back(axY->GetBinLowEdge(1));
  for (int j = 1; j <= nY; ++j) yedges.push_back(axY->GetBinUpEdge(j));

  TH2D* h = new TH2D(newName,
                     hResp->GetTitle(),
                     nXuse, xedges.data(),
                     nY,    yedges.data());
  h->SetDirectory(nullptr);

  // copy content/errors for i<=nXuse, all j
  for (int i = 1; i <= nXuse; ++i) {
    for (int j = 1; j <= nY; ++j) {
      h->SetBinContent(i, j, hResp->GetBinContent(i, j));
      h->SetBinError  (i, j, hResp->GetBinError(i, j));
    }
  }
  return h;
}

// Apply an Emax cut on BIN CENTER: keep only bins with center < Emax_keV (content+error kept), others set to 0.
static void ApplyBinCenterCut(TH1* h, double Emax_keV) {
  if (!h) return;
  if (!(Emax_keV > 0.0)) return; // if Emax<=0 => do nothing
  const int nb = h->GetNbinsX();
  for (int ib=1; ib<=nb; ++ib) {
    const double c = h->GetBinCenter(ib);
    if (c >= Emax_keV) {
      h->SetBinContent(ib, 0.0);
      h->SetBinError  (ib, 0.0);
    }
  }
}


// Count how many bins on an axis satisfy center < Emax_keV.
// If Emax_keV <= 0 => keep all.
static int NbinsWithCenterBelow(const TAxis* ax, double Emax_keV) {
  if (!ax) return 0;
  const int nb = ax->GetNbins();
  if (!(Emax_keV > 0.0)) return nb;
  int n = 0;
  for (int j=1; j<=nb; ++j) {
    if (ax->GetBinCenter(j) < Emax_keV) ++n;
    else break; // assumes increasing centers
  }
  return n;
}

// Compare ONLY bins with axis bin center < Emax_keV, by checking low/up edges bin-by-bin.
// Robust for variable/uniform. Requires SAME nbins overall (for safety, no rebin).
static bool SameBinningAsAxisUpToEmaxCenter_Edges(const TH1* h,
                                                  const TAxis* ax,
                                                  double Emax_keV,
                                                  double tol=1e-6)
{
  if (!h || !ax) return false;
  const int nbAx = ax->GetNbins();
  const int nbH  = h->GetNbinsX();
  if (nbH != nbAx) return false;

  const TAxis* ah = h->GetXaxis();

  const int Nkeep = NbinsWithCenterBelow(ax, Emax_keV);
  if (Nkeep <= 0) return false;

  for (int ib = 1; ib <= Nkeep; ++ib) {
    const double lowH = ah->GetBinLowEdge(ib);
    const double upH  = ah->GetBinUpEdge(ib);
    const double lowA = ax->GetBinLowEdge(ib);
    const double upA  = ax->GetBinUpEdge(ib);

    if (std::fabs(lowH - lowA) > tol) return false;
    if (std::fabs(upH  - upA) > tol) return false;
  }
  return true;
}

// Make a cleaned prior clone (NO rebin), binning check ONLY up-to-Emax on TRUE bin centers.
// Output is FULL-size TRUE-axis histogram; copy bins with center < Emax_keV, rest=0.
static TH1D* MakePriorCloneNoRebin_UpToEmaxCenterOnly(const TH1* hPriorIn,
                                                      const TH2D* hResp,
                                                      double Emax_keV,
                                                      const char* name="hPrior_trueAxis")
{
  if (!hPriorIn || !hResp) return nullptr;

  const TAxis* ay = hResp->GetYaxis();
  const int nbY   = ay->GetNbins();

  const double Ecut = (Emax_keV > 0.0 ? Emax_keV : -1.0);
  const int Nkeep = NbinsWithCenterBelow(ay, Ecut);
  if (Nkeep <= 0) return nullptr;

  if (!SameBinningAsAxisUpToEmaxCenter_Edges(hPriorIn, ay, Ecut)) return nullptr;

  TH1D* h = nullptr;
  const TArrayD* yb = ay->GetXbins();
  if (yb && yb->GetSize() == nbY+1) h = new TH1D(name, name, nbY, yb->GetArray());
  else                             h = new TH1D(name, name, nbY, ay->GetXmin(), ay->GetXmax());
  h->SetDirectory(nullptr);
  h->Reset();

  for (int j=1; j<=Nkeep; ++j) {
    double v = hPriorIn->GetBinContent(j);
    if (v < 0) v = 0.0;
    h->SetBinContent(j, v);
  }
  for (int j=0; j<=h->GetNbinsX()+1; ++j) {
    if (h->GetBinContent(j) < 0) h->SetBinContent(j, 0.0);
  }
  return h;
}

static void DebugCompareBinningUpToEmax(const TH1* hPriorIn, const TH2D* hResp, double Emax_keV)
{
  if (!hPriorIn || !hResp) return;

  const TAxis* ay = hResp->GetYaxis();
  const int nbY   = ay->GetNbins();

  int Nkeep = nbY;
  if (Emax_keV > 0.0) {
    Nkeep = 0;
    for (int j=1; j<=nbY; ++j) {
      if (ay->GetBinCenter(j) < Emax_keV) ++Nkeep;
      else break;
    }
  }

  std::cout << "----- DEBUG BINNING (up-to-Emax-center) -----\n";
  std::cout << "Emax_keV=" << Emax_keV << " ; Nkeep(TRUE)=" << Nkeep << "\n";
  std::cout << "prior nbins=" << hPriorIn->GetNbinsX() << "\n";
  std::cout << "resp  Y nbins=" << nbY << "\n";

  const TArrayD* yb = ay->GetXbins();
  const TArrayD* pb = hPriorIn->GetXaxis()->GetXbins();

  std::cout << "resp Y has variable bins? " << (yb && yb->GetSize()>0 ? "YES":"NO") << "\n";
  std::cout << "prior has variable bins?  " << (pb && pb->GetSize()>0 ? "YES":"NO") << "\n";

  const int Nedge = Nkeep + 1;
  const double tol = 1e-9;

  for (int i=1; i<=Nedge; ++i) {
    double eResp = (i==1) ? ay->GetBinLowEdge(1) : ay->GetBinUpEdge(i-1);
    double ePrior;
    if (hPriorIn->GetNbinsX() >= Nkeep) {
      ePrior = (i==1) ? hPriorIn->GetXaxis()->GetBinLowEdge(1) : hPriorIn->GetXaxis()->GetBinUpEdge(i-1);
    } else {
      std::cout << "[DEBUG] prior truncated: nbinsPrior=" << hPriorIn->GetNbinsX()
                << " < Nkeep=" << Nkeep << "\n";
      break;
    }

    if (std::fabs(eResp - ePrior) > tol) {
      std::cout << "[MISMATCH] edge i=" << i
                << "  respY=" << eResp
                << "  prior =" << ePrior
                << "  diff=" << (eResp - ePrior) << "\n";
      if (i>=2) {
        int b = i-1;
        std::cout << "          bin=" << b
                  << " respCenter=" << ay->GetBinCenter(b)
                  << " priorCenter=" << hPriorIn->GetXaxis()->GetBinCenter(b) << "\n";
      }
      std::cout << "--------------------------------------------\n";
      return;
    }
  }

  std::cout << "[DEBUG] OK: edges match up-to-Emax-center (tol=" << tol << ")\n";
  std::cout << "--------------------------------------------\n";
}

// Refold with ALREADY-normalized response: g'_i = Σ_j hResp(i,j) * u_j
static TH1D* BuildRefoldedFromUnfold(const TH1D* hUnfold,
                                     const TH2D* hResp,
                                     const char* name = "hRefold_fromUnfold")
{
  if (!hUnfold || !hResp) return nullptr;

  int nbinsX = hResp->GetNbinsX();
  int nbinsY = hResp->GetNbinsY();

  const TAxis* axX = hResp->GetXaxis();
  TH1D* hRef = nullptr;
  const TArrayD* xb = axX->GetXbins();
  if (xb && xb->GetSize() == nbinsX+1) {
    hRef = new TH1D(name, "Refolded spectrum;E_{meas};Counts", nbinsX, xb->GetArray());
  } else {
    hRef = new TH1D(name, "Refolded spectrum;E_{meas};Counts", nbinsX, axX->GetXmin(), axX->GetXmax());
  }
  hRef->SetDirectory(nullptr);
  hRef->Reset();

  for (int i=1; i<=nbinsX; ++i) {
    double ti = 0.0;
    for (int j=1; j<=nbinsY; ++j) {
      double u = hUnfold->GetBinContent(j);
      if (u <= 0) continue;
      double Rij = hResp->GetBinContent(i,j); // already N_ij/Ngen(j)
      if (Rij < 0) Rij = 0.0;
      ti += Rij * u;
    }
    hRef->SetBinContent(i, ti);
  }
  return hRef;
}

void PrintBinCenters(const TH1* hMeas, const TH2* hResp)
{
  int nMeas = hMeas->GetNbinsX();
  int nResp = hResp->GetNbinsX();
  int n = std::max(nMeas, nResp);

  std::cout << "====================================================\n";
  std::cout << " Bin   hMeas center [keV]    hResp center [keV]\n";
  std::cout << "====================================================\n";

  for (int i = 1; i <= n; ++i) {
    double cMeas = (i <= nMeas) ? hMeas->GetBinCenter(i) : -1;
    double cResp = (i <= nResp) ? hResp->GetXaxis()->GetBinCenter(i) : -1;

    std::cout << Form("%4d   %12.3f            %12.3f", i, cMeas, cResp) << std::endl;
  }

  std::cout << "====================================================\n";
  std::cout << "nBins hMeas = " << nMeas << std::endl;
  std::cout << "nBins hResp = " << nResp << std::endl;
}

// ---------------------------------------------------------
// Toy-based covariance helpers (must be defined before RunUnfolding() if you compile with ACLiC)
// ---------------------------------------------------------

// Fluctue un histo gaussiennement (valeurs >=0 si tu veux)
static TH1D* FluctuateGaussianNonNegative(const TH1D* h, TRandom3& rng, const char* name)
{
  if (!h) return nullptr;
  TH1D* ht = (TH1D*)h->Clone(name);
  ht->SetDirectory(nullptr);

  for (int i=1; i<=h->GetNbinsX(); ++i) {
    const double m  = h->GetBinContent(i);
    const double s  = h->GetBinError(i);
    double v = (s > 0.0) ? rng.Gaus(m, s) : m;

    // option: empêcher des bins négatifs (souvent souhaité pour un spectre mesuré)
    if (v < 0.0) v = 0.0;

    ht->SetBinContent(i, v);
    ht->SetBinError(i, s); // on garde l'erreur d'entrée, utilisée seulement pour générer les toys
  }
  return ht;
}

// Fluctuation Poisson correcte quand h est un SPECTRE /FISSION (yield)
// On reconstruit des pseudo-counts: N = y * F, puis on tire Poisson(N), puis on revient /F.
static TH1D* FluctuatePoissonFromPerFissionYield(const TH1D* hYieldPerFission,
                                                 TRandom3& rng,
                                                 double nfissionsForStat,
                                                 const char* name,
                                                 bool enforceNonNegative=true)
{
  if (!hYieldPerFission) return nullptr;
  if (nfissionsForStat <= 0.0) return nullptr;

  TH1D* ht = (TH1D*)hYieldPerFission->Clone(name);
  ht->SetDirectory(nullptr);

  for (int i=1; i<=hYieldPerFission->GetNbinsX(); ++i) {
    const double y = hYieldPerFission->GetBinContent(i);
    double Nexp = y * nfissionsForStat;
    if (Nexp < 0.0) Nexp = 0.0;

    // Poisson sur les counts attendus
    const double Ntoy = rng.PoissonD(Nexp);

    // Retour en /fission
    double ytoy = Ntoy / nfissionsForStat;
    if (enforceNonNegative && ytoy < 0.0) ytoy = 0.0;

    ht->SetBinContent(i, ytoy);

    // IMPORTANT: le bin error du toy n'est pas utilisé par l'unfolding,
    // uniquement la fluctuation du contenu. On met 0 pour éviter toute confusion.
    ht->SetBinError(i, 0.0);
  }
  return ht;
}
// Correlation matrix helper: build a correlation matrix from a covariance matrix, for plotting.
static TH2D* MakeCorrelationTH2(const TMatrixD& C, const TH1D* /*hAxis*/, const char* name)
{
  const int n = C.GetNrows();
  TH2D* h = new TH2D(name, name, n, 0.5, n+0.5, n, 0.5, n+0.5);
  h->SetDirectory(nullptr);

  std::vector<double> sig(n, 0.0);
  for (int i=0;i<n;++i) sig[i] = (C(i,i) > 0.0) ? std::sqrt(C(i,i)) : 0.0;

  for (int i=0;i<n;++i){
    for (int j=0;j<n;++j){
      double rho = 0.0;
      if (sig[i] > 0.0 && sig[j] > 0.0) rho = C(i,j)/(sig[i]*sig[j]);
      h->SetBinContent(i+1, j+1, rho);
    }
  }
  h->GetXaxis()->SetTitle("True bin index");
  h->GetYaxis()->SetTitle("True bin index");
  return h;
}

// ----------------------------------------------------------------------------
// Systematics from response variations: build a conservative envelope uncertainty.
//
// For each bin i, define:
//   sigma_sys(i) = max_k |u_k(i) - u0(i)|
// where u0 is the nominal spectrum and k spans the response variations.
//
// Minimum covariance model (easy to justify): diagonal-only
//   Csys(i,i) = sigma_sys(i)^2 ;  Csys(i,j!=i) = 0
// ----------------------------------------------------------------------------
static bool BuildCovFromResponseVariations(
  const char* tag,
  const std::vector<const TH1D*>& hVars,
  TMatrixD*& outCov,
  TH2D*& outCorr,
  const TH1D* hAxisForCorr
)
{
  outCov = nullptr;
  outCorr = nullptr;
  const int nVar = (int)hVars.size();
  if (nVar < 2) {
    std::cerr << "[WARN] " << tag << ": need >=2 variations, got " << nVar << "\n";
    return false;
  }
  if (!hAxisForCorr) {
    std::cerr << "[WARN] " << tag << ": null axis histogram\n";
    return false;
  }
  const int n = hAxisForCorr->GetNbinsX();
  for (int k=0; k<nVar; ++k) {
    if (!hVars[k]) {
      std::cerr << "[WARN] " << tag << ": null variation hist at k=" << k << "\n";
      return false;
    }
    if (hVars[k]->GetNbinsX() != n) {
      std::cerr << "[WARN] " << tag << ": nbins mismatch at k=" << k
                << " (" << hVars[k]->GetNbinsX() << " vs " << n << ")\n";
      return false;
    }
  }

  // Convention: the first histogram is the nominal u0.
  const TH1D* u0 = hVars[0];
  if (!u0) {
    std::cerr << "[WARN] " << tag << ": nominal (hVars[0]) is null\n";
    return false;
  }

  outCov = new TMatrixD(n, n);
  outCov->Zero();

  for (int i=0; i<n; ++i) {
    const double u0i = u0->GetBinContent(i+1);
    double s = 0.0;
    for (int k=0; k<nVar; ++k) {
      const double uki = hVars[k]->GetBinContent(i+1);
      const double d = std::fabs(uki - u0i);
      if (d > s) s = d;
    }
    (*outCov)(i,i) = s*s;
  }

  outCorr = MakeCorrelationTH2(*outCov, hAxisForCorr, Form("Corr_%s", tag));
  return true;
}

static void SetHistErrorsFromCovDiag(TH1D* h, const TMatrixD& C)
{
  if (!h) return;
  const int n = h->GetNbinsX();
  if (C.GetNrows() != n || C.GetNcols() != n) return;
  for (int i=1; i<=n; ++i) {
    const double v = C(i-1, i-1);
    h->SetBinError(i, (v > 0.0) ? std::sqrt(v) : 0.0);
  }
}

static std::string AddSuffixBeforeRootExt(const char* path, const char* suffix)
{
  if (!path) return std::string();
  std::string s(path);
  const std::string suf = (suffix ? std::string(suffix) : std::string());
  const std::size_t pos = s.rfind(".root");
  if (pos != std::string::npos && pos == s.size() - 5) {
    return s.substr(0, pos) + suf + ".root";
  }
  return s + suf;
}

static std::string PrefixBasename(const char* path, const char* prefix)
{
  if (!path) return std::string();
  const std::string s(path);
  const std::string pre = (prefix ? std::string(prefix) : std::string());
  if (pre.empty()) return s;

  // Split directory / basename
  const std::size_t slash = s.find_last_of('/');
  const std::string dir = (slash == std::string::npos) ? std::string() : s.substr(0, slash + 1);
  const std::string base = (slash == std::string::npos) ? s : s.substr(slash + 1);

  if (base.rfind(pre, 0) == 0) return s; // already prefixed
  return dir + pre + base;
}

static bool LoadRatioCurveForDetector(
  const char* ratioFile,
  const char* detLabel,
  std::vector<double>& outEtrue,
  std::vector<double>& outRatio
)
{
  outEtrue.clear();
  outRatio.clear();
  if (!ratioFile || !ratioFile[0] || !detLabel || !detLabel[0]) return false;

  std::ifstream in(ratioFile);
  if (!in) {
    std::cerr << "[ERROR] Cannot open ratio file: " << ratioFile << "\n";
    return false;
  }

  std::string line;
  std::vector<std::string> cols;
  int idxDet = -1;
  const std::string target = std::string("ratio_") + detLabel;

  auto splitWS = [](const std::string& s){
    std::istringstream iss(s);
    std::vector<std::string> v;
    std::string tok;
    while (iss >> tok) v.push_back(tok);
    return v;
  };

  while (std::getline(in, line)) {
    if (line.rfind("# Columns:", 0) == 0) {
      // Example: "# Columns: Etrue_keV ratio_PARIS50 ..."
      const std::string payload = line.substr(std::string("# Columns:").size());
      cols = splitWS(payload);
      for (int i = 0; i < (int)cols.size(); ++i) {
        if (cols[i] == target) idxDet = i;
      }
    }
  }
  if (cols.empty() || idxDet < 0) {
    std::cerr << "[ERROR] Ratio file missing Columns header or detector column: " << target << " in " << ratioFile << "\n";
    return false;
  }
  if (cols[0] != "Etrue_keV") {
    std::cerr << "[WARN] Ratio file first column is '" << cols[0] << "' (expected Etrue_keV). Will still parse assuming first column is Etrue.\n";
  }

  // Rewind and parse data lines
  in.clear();
  in.seekg(0);

  while (std::getline(in, line)) {
    if (line.empty() || line[0] == '#') continue;
    std::istringstream iss(line);
    std::vector<double> vals;
    double x = 0.0;
    while (iss >> x) vals.push_back(x);
    if ((int)vals.size() <= idxDet) continue;

    const double Etrue = vals[0];
    const double r = vals[idxDet];
    if (!(Etrue > 0.0)) continue;
    outEtrue.push_back(Etrue);
    outRatio.push_back(r);
  }

  if (outEtrue.empty()) {
    std::cerr << "[ERROR] Ratio file had no data rows: " << ratioFile << "\n";
    return false;
  }
  return true;
}

static double LookupNearestRatio(
  const std::vector<double>& E,
  const std::vector<double>& R,
  double Etrue,
  double tol
)
{
  if (E.empty() || E.size() != R.size()) return std::numeric_limits<double>::quiet_NaN();
  if (!(Etrue > 0.0)) return std::numeric_limits<double>::quiet_NaN();

  auto it = std::lower_bound(E.begin(), E.end(), Etrue);
  size_t k = 0;
  if (it == E.begin()) {
    k = 0;
  } else if (it == E.end()) {
    k = E.size() - 1;
  } else {
    const size_t kHi = (size_t)(it - E.begin());
    const size_t kLo = kHi - 1;
    const double dLo = std::fabs(Etrue - E[kLo]);
    const double dHi = std::fabs(Etrue - E[kHi]);
    k = (dHi < dLo) ? kHi : kLo;
  }

  const double d = std::fabs(Etrue - E[k]);
  if (tol > 0.0 && d > tol) return std::numeric_limits<double>::quiet_NaN();
  return R[k];
}

// Covariance matrix helper: compute Cov(unfolded) from toys of measured spectrum.
template <typename UnfoldFunc>
static bool BuildCovFromToys(
  const char* tag,
  const TH1D* hMeasNominal,
  const TH2D* hResp,
  const TH1D* hPriorY,
  int nToys,
  int seed,
  UnfoldFunc doUnfold,
  TH1D* hUnfoldNominalToFillErrors,
  TMatrixD*& outCov,
  TH2D*& outCorr,
  // ---- NEW ----
  bool measIsPerFission,
  double nfissionsForStat
){
  if (!hMeasNominal || !hResp || !hUnfoldNominalToFillErrors) return false;

  const int nTrue = hResp->GetNbinsY();
  TRandom3 rng(seed);

  // Online covariance (Welford) : on évite de stocker 500 vecteurs
  TVectorD mean(nTrue); mean.Zero();
  TMatrixD M2(nTrue, nTrue); M2.Zero();
  int m = 0;

  for (int t=0; t<nToys; ++t) {
    std::unique_ptr<TH1D> hToy;
    if (measIsPerFission) {
      if (nfissionsForStat <= 0.0) {
        std::cerr << "[WARN] " << tag << ": measIsPerFission=true but nfissionsForStat<=0 -> fallback to Gaussian toys using BinError()\n";
        hToy.reset( FluctuateGaussianNonNegative(hMeasNominal, rng, Form("hMeasToy_%s_%d", tag, t)) );
      } else {
        hToy.reset( FluctuatePoissonFromPerFissionYield(hMeasNominal, rng, nfissionsForStat,
                                                        Form("hMeasToy_%s_%d", tag, t),
                                                        /*enforceNonNegative*/true) );
      }
    } else {
      // Cas counts bruts: Poisson directement sur N=content
      TH1D* ht = (TH1D*)hMeasNominal->Clone(Form("hMeasToy_%s_%d", tag, t));
      ht->SetDirectory(nullptr);
      for (int i=1; i<=ht->GetNbinsX(); ++i) {
        double Nexp = ht->GetBinContent(i);
        if (Nexp < 0.0) Nexp = 0.0;
        double Ntoy = rng.PoissonD(Nexp);
        ht->SetBinContent(i, Ntoy);
        ht->SetBinError(i, 0.0);
      }
      hToy.reset(ht);
    }

    if (!hToy) continue;

    std::unique_ptr<TH1D> u( doUnfold(hToy.get(), hResp, hPriorY) );
    if (!u) continue;

    // vecteur x = unfolded bins (1..nTrue)
    TVectorD x(nTrue);
    for (int j=0; j<nTrue; ++j) x[j] = u->GetBinContent(j+1);

    ++m;
    TVectorD delta = x; delta -= mean;
    mean += (1.0/m) * delta;

    TVectorD delta2 = x; delta2 -= mean;
    for (int i=0;i<nTrue;++i){
      for (int j=0;j<nTrue;++j){
        M2(i,j) += delta[i]*delta2[j];
      }
    }
  }

  if (m < 2) {
    std::cerr << "[WARN] " << tag << ": not enough valid toys (" << m << ")\n";
    return false;
  }

  outCov = new TMatrixD(nTrue, nTrue);
  for (int i=0;i<nTrue;++i){
    for (int j=0;j<nTrue;++j){
      (*outCov)(i,j) = M2(i,j) / (m - 1.0);
    }
  }

  // Remplir les erreurs de l'histogramme nominal : sigma_j = sqrt(Cjj)
  for (int j=1; j<=nTrue; ++j) {
    const double v = (*outCov)(j-1, j-1);
    hUnfoldNominalToFillErrors->SetBinError(j, (v>0.0)? std::sqrt(v) : 0.0);
  }

  outCorr = MakeCorrelationTH2(*outCov, hUnfoldNominalToFillErrors, Form("Corr_%s", tag));
  return true;
}
// Nombre de fissions considérées pour normaliser les spectres par détecteur. A ajuster selon les fichiers utilisés (fission_per_run.txt)
// std::map<int, double> Nvalid = {
//   {130, 1826872506.0},
//   {262, 1826872506.0},
//   {278, 1826872506.0},
//   {305, 1662874083.0}
// };
// const double Ndefault = 1926594396.0;

// High amplitude cathode filer 
// # VALID_DEFAULT_FOR_NONVETO_DETS	1350445833
// # VALID_PARIS130	1281861666
// # VALID_PARIS262	1281861666
// # VALID_PARIS278	1281861666
// # VALID_PARIS305	1166059111
// Arbitrary high amplitude cathode filer 
std::map<int, double> Nvalid = {
  {130, 1281861666.0},
  {262, 1281861666.0},
  {278, 1281861666.0},
  {305, 1166059111.0}
};
const double Ndefault = 1350445833.0;


static int ExtractPARISAngleFromAny(const char* s1, const char* s2=nullptr, const char* s3=nullptr)
{
  auto extractOne = [](const char* s)->int {
    if (!s) return -1;
    const std::string str(s);
    const std::string key = "PARIS";
    std::size_t pos = str.find(key);
    if (pos == std::string::npos) return -1;
    pos += key.size();
    if (pos >= str.size()) return -1;
    int val = 0;
    int nDigits = 0;
    while (pos < str.size() && std::isdigit((unsigned char)str[pos])) {
      val = 10*val + (str[pos] - '0');
      ++pos;
      ++nDigits;
      if (nDigits > 6) break;
    }
    return (nDigits > 0) ? val : -1;
  };

  int a = extractOne(s1);
  if (a > 0) return a;
  a = extractOne(s2);
  if (a > 0) return a;
  a = extractOne(s3);
  if (a > 0) return a;
  return -1;
}

static double NFissionsForPARISAngleOrDefault(int ang)
{
  if (ang <= 0) return Ndefault;
  const auto it = Nvalid.find(ang);
  if (it != Nvalid.end()) return it->second;
  return Ndefault;
}

// ----------------- main driver -----------------
void RunUnfolding(const char* responseFile      = "response_matricies_minus318.root",//"318plus_new_Response_PARIS235.root",//"response_matrices_optionA.root"
                  const char* hRespName         = "hResp_PARIS235_smeared",//"hResp",
                  const char* dataFile          = "Normalized_Res0508_promptsumEvents_PARIS_january.root",
                  const char* hMeasName         = "norm_sum_Res11keVGamma_PARIS235_perFission",
                  const char* outFile           = "minus_UnfoldCompare_PARIS235.root",
                  // --- optional prior inputs ---
                  const char* priorFile         = "Normalized_Res0508_promptsumEvents_PARIS_january.root",
                  const char* hPriorName        = "norm_sum_Res11keVGamma_PARIS235_perFission",
                  // measured-energy cut on BIN CENTER (keV). If <=0, no cut.
                  double EmaxMeas_keV           = 15000.0,
                  // Bayes
                  int   maxIterBay              = 50,
                  double tolRelChi2Bay          = 1e-6,
                  bool  enforcePosBay           = true,
                  bool  verboseBay              = true,
                  // Gold
                  int   maxIterGold             = 50,
                  double tolRelChi2Gold         = 1e-6,
                  bool  enforcePosGold          = true,
                  bool  verboseGold             = true,
                  // Direct
                  bool  enforcePosDirect        = true,
                  bool  verboseDirect           = true,
                  // Physically-motivated scaling
                  double nFission               = 1.0, //Because the spectra I use are already scaled per fission
                  double nfissionsForStat       = -1.0,
                  bool   measIsPerFission       = true,
                  int    nToys                  = 1000,
                  int    seedBase               = 12345)
{
  // Auto-pick nFission from nfissionsForStat (per detector) when user provides raw counts
  // (measIsPerFission=false) and did not explicitly set nFission.
  if (!measIsPerFission && nFission <= 0.0) {
    if (nfissionsForStat > 0.0) {
      nFission = nfissionsForStat;
      std::cout << "[INFO] Auto nFission <- nfissionsForStat = " << nFission << " (measIsPerFission=false)\n";
    } else {
      const int ang = ExtractPARISAngleFromAny(hMeasName, hRespName, outFile);
      if (ang > 0) {
        nFission = NFissionsForPARISAngleOrDefault(ang);
        std::cout << "[INFO] Auto nFission for PARIS" << ang << " = " << nFission << " (measIsPerFission=false)\n";
      } else {
        std::cerr << "[WARN] measIsPerFission=false and nFission<=0 but could not infer PARIS angle from names -> per-fission outputs will be disabled\n";
      }
    }
  }

  TFile* fResp = TFile::Open(responseFile, "READ");
  if (!fResp || fResp->IsZombie()) { std::cerr << "[ERROR] Cannot open " << responseFile << "\n"; return; }

  TH2D* hResp = dynamic_cast<TH2D*>(fResp->Get(hRespName));
  if (!hResp) { std::cerr << "[ERROR] TH2D '" << hRespName << "' not found\n"; fResp->Close(); return; }

  // efficiency sanity: colSum IS the efficiency now
  {
    int jtest = std::min(50, hResp->GetNbinsY());
    double col = 0.0;
    for (int i=1;i<=hResp->GetNbinsX();++i) col += hResp->GetBinContent(i,jtest);
    std::cout << "[INFO] Sanity: eff(colSum) at j=" << jtest << " : " << col << "\n";
  }

  TFile* fData = TFile::Open(dataFile, "READ");
  if (!fData || fData->IsZombie()) { std::cerr << "[ERROR] Cannot open " << dataFile << "\n"; fResp->Close(); return; }

  TH1* hMeasOrig = dynamic_cast<TH1*>(fData->Get(hMeasName));
  if (!hMeasOrig) { std::cerr << "[ERROR] TH1 '" << hMeasName << "' not found\n"; fResp->Close(); fData->Close(); return; }

  TH1* hMeasFull = (TH1*)hMeasOrig->Clone("hMeas_full");
  hMeasFull->SetDirectory(nullptr);

  TH1D* hMeas = (TH1D*)hMeasOrig->Clone("hMeas_used");
  hMeas->SetDirectory(nullptr);

  // If user did not provide nfissionsForStat, keep it negative here and let wrappers pass it.
  // If it stays <=0 and measIsPerFission=true, BuildCovFromToys will fallback to Gaussian toys.

  // measured-energy cut on BIN CENTER
  if (EmaxMeas_keV > 0.0) {
    ApplyBinCenterCut(hMeas, EmaxMeas_keV);
    std::cout << "[INFO] Applied measured cut: keep bins with center < " << EmaxMeas_keV
              << " keV (bins above set to 0, no rebin)\n";
  }

  // Diagnostic: if hMeas already contains negative bins (e.g. background subtraction),
  // unfolding can legitimately produce negatives as it tries to fit inconsistent data.
  ReportNegativeBins(hMeas, "hMeas_used", /*Emin_keV*/0.0, /*Emax_keV*/EmaxMeas_keV);
  // =========================================================
// CROPPING: force hResp X-binning to match hMeas nbinsX
// =========================================================
//TH2D* hRespUse = hResp; // default: use original

const int nMeas = hMeas->GetNbinsX();
const int nRespX = hResp->GetNbinsX();

if (nRespX != nMeas) {
  const int nXuse = std::min(nMeas, nRespX);

  std::cout << "[WARN] nbins mismatch: hMeas X=" << nMeas
            << " vs hResp X=" << nRespX
            << " -> cropping response X to nXuse=" << nXuse << "\n";

  TH2D* hCropped = CropResponseMatrixX(hResp, nXuse, "hResp_Xcropped");
  if (!hCropped) {
    std::cerr << "[ERROR] CropResponseMatrixX failed.\n";
    return;
  }
  hResp = hCropped; // new hResp to use

  // If hMeas has MORE bins than nXuse (rare, opposite case), zero the tail to stay consistent
  if (nMeas > nXuse) {
    for (int ib = nXuse+1; ib <= nMeas; ++ib) {
      hMeas->SetBinContent(ib, 0.0);
      hMeas->SetBinError  (ib, 0.0);
    }
    std::cout << "[WARN] hMeas had more bins than cropped response; tail bins set to 0.\n";
  }
}
  // debug binning
  PrintBinCenters(hMeas, hResp);

  // =========================================================
  // Load optional prior histogram (NO REBIN), compare ONLY UpToEmaxCenter
  // =========================================================
  TH1*   hPriorIn = nullptr;
  TH1D*  hPriorY  = nullptr;
  TFile* fPrior   = nullptr;

  if (priorFile && priorFile[0] != '\0' && hPriorName && hPriorName[0] != '\0') {
    fPrior = TFile::Open(priorFile, "READ");
    if (!fPrior || fPrior->IsZombie()) {
      std::cerr << "[WARN] Cannot open priorFile=" << priorFile << " -> no prior used.\n";
      fPrior = nullptr;
    } else {
      hPriorIn = dynamic_cast<TH1*>(fPrior->Get(hPriorName));
      if (!hPriorIn) {
        std::cerr << "[WARN] Cannot find hPriorName='" << hPriorName << "' in " << priorFile
                  << " -> no prior used.\n";
      } else {
        hPriorY = MakePriorCloneNoRebin_UpToEmaxCenterOnly(hPriorIn, hResp, EmaxMeas_keV, "hPrior_trueAxis");
        if (!hPriorY) {
          std::cerr << "[WARN] Prior found but TRUE-axis binning mismatch (UpToEmaxCenter ONLY). "
                    << "No rebin -> prior disabled.\n";
        } else {
          const int Nkeep = NbinsWithCenterBelow(hResp->GetYaxis(), EmaxMeas_keV);
          std::cout << "[INFO] Prior loaded (NO rebin, UpToEmaxCenter ONLY): " << priorFile << " : " << hPriorName
                    << " -> using as 'hPrior_trueAxis' (copied bins=" << Nkeep
                    << ", remaining TRUE bins set to 0)\n";
        }
        DebugCompareBinningUpToEmax(hPriorIn, hResp, EmaxMeas_keV);
      }
    }
  }

  // -------- BAYES --------
  TGraph* gChi2Bay    = nullptr;
  TGraph* gChi2NDFBay = nullptr;

  std::cout << "[INFO] Running Bayesian unfolding...\n";
  TH1D* hUnfoldBay = IterativeUnfoldBayes(hMeas, hResp,
                                         maxIterBay, tolRelChi2Bay,
                                         enforcePosBay, verboseBay,
                                         &gChi2Bay, &gChi2NDFBay,
                                         hPriorY);
  ReportNegativeBins(hUnfoldBay, "hUnfold_Bayes", /*Emin_keV*/0.0, /*Emax_keV*/EmaxMeas_keV);

  TH1D* hRefoldBay = nullptr;
  if (hUnfoldBay) hRefoldBay = BuildRefoldedFromUnfold(hUnfoldBay, hResp, "hRefold_Bayes");

  // -------- GOLD --------
  TGraph* gChi2Gold    = nullptr;
  TGraph* gChi2NDFGold = nullptr;

  std::cout << "[INFO] Running Gold unfolding...\n";
  TH1D* hUnfoldGold = IterativeUnfoldGold(hMeas, hResp, hPriorY,
                                         maxIterGold, tolRelChi2Gold,
                                         enforcePosGold, verboseGold,
                                         &gChi2Gold, &gChi2NDFGold);
  ReportNegativeBins(hUnfoldGold, "hUnfold_Gold", /*Emin_keV*/0.0, /*Emax_keV*/EmaxMeas_keV);

  TH1D* hRefoldGold = nullptr;
  if (hUnfoldGold) hRefoldGold = BuildRefoldedFromUnfold(hUnfoldGold, hResp, "hRefold_Gold");

  // -------- DIRECT --------
  TH1D* hResDirect    = nullptr;
  TH1D* hRefoldDirect = nullptr;
  bool doRecursiveDiagScale = false;
  std::cout << "[INFO] Running Direct spectral unfolding...\n";
  TH1D* hUnfoldDirect = DirectSpectralUnfold(hMeas, hResp, "hUnfold_Direct",
                                            enforcePosDirect, verboseDirect,
                                            &hResDirect, &hRefoldDirect,  doRecursiveDiagScale);
  ReportNegativeBins(hUnfoldDirect, "hUnfold_Direct", /*Emin_keV*/0.0, /*Emax_keV*/EmaxMeas_keV);


  // -------- DIRECT (THESIS) --------
  TH1D* hBkgDirectThesis = nullptr;
  TH1D* hResDirectThesis = nullptr;
  TH1D* hRefoldDirectThesis = nullptr;
  TH1D* hUnfoldDirectThesis = nullptr;
  {
    // If the function is not loaded in the ROOT session, skip gracefully.
    // (This avoids breaking existing workflows that only load DirectSpectralUnfold.C)
    bool hasThesis = (gROOT && gROOT->GetGlobalFunction("DirectSpectralUnfold_THESIS"));
    if (!hasThesis) {
      std::cout << "[WARN] DirectSpectralUnfold_THESIS not found. "
                << "Load it with: .L DirectSpectralUnfold_THESIS.C+  (or .L ...C)" << "\n";
    } else {
      const bool regularize3bins = true;
      std::cout << "[INFO] Running Direct spectral unfolding (THESIS stripping)...\n";
      hUnfoldDirectThesis = DirectSpectralUnfold_THESIS(hMeas, hResp,
                                                       "hUnfold_Direct_THESIS",
                                                       enforcePosDirect,
                                                       verboseDirect,
                                                       regularize3bins,
                                                       &hBkgDirectThesis,
                                                       &hResDirectThesis,
                                                       &hRefoldDirectThesis);
      ReportNegativeBins(hUnfoldDirectThesis, "hUnfold_Direct_THESIS", /*Emin_keV*/0.0, /*Emax_keV*/EmaxMeas_keV);

      // Avoid name collisions with the standard Direct mode
      if (hBkgDirectThesis) hBkgDirectThesis->SetName("hBkg_Direct_THESIS");
      if (hResDirectThesis) hResDirectThesis->SetName("hResidual_Direct_THESIS");
      if (hRefoldDirectThesis) hRefoldDirectThesis->SetName("hRefold_Direct_THESIS");
    }
  }

  // =====================================================================
  // Toys -> covariance on unfolded spectra (fills bin errors of hUnfold*)
  // =====================================================================
  if (nToys < 0) nToys = 0;

  // conteneurs de sortie
  TMatrixD *CovBay=nullptr, *CovGold=nullptr, *CovDirect=nullptr, *CovDirectTh=nullptr;
  TH2D *CorrBay=nullptr, *CorrGold=nullptr, *CorrDirect=nullptr, *CorrDirectTh=nullptr;

  // BAYES
  if (hUnfoldBay) {
    auto doBayes = [&](const TH1D* hToy, const TH2D* R, const TH1D* prior)->TH1D* {
      TGraph *g1=nullptr, *g2=nullptr;
      TH1D* u = IterativeUnfoldBayes(hToy, R, maxIterBay, tolRelChi2Bay,
                                    enforcePosBay, /*verbose*/false, &g1, &g2, prior);
      delete g1; delete g2;
      return u;
    };
    BuildCovFromToys("Unfold_Bayes", hMeas, hResp, hPriorY, nToys, seedBase+1,
             doBayes, hUnfoldBay, CovBay, CorrBay,
             measIsPerFission, nfissionsForStat);
  }

  // GOLD
  if (hUnfoldGold) {
    auto doGold = [&](const TH1D* hToy, const TH2D* R, const TH1D* prior)->TH1D* {
      TGraph *g1=nullptr, *g2=nullptr;
      TH1D* u = IterativeUnfoldGold(hToy, R, prior, maxIterGold, tolRelChi2Gold,
                                   enforcePosGold, /*verbose*/false, &g1, &g2);
      delete g1; delete g2;
      return u;
    };
    BuildCovFromToys("Unfold_Gold", hMeas, hResp, hPriorY, nToys, seedBase+2,
             doGold, hUnfoldGold, CovGold, CorrGold,
             measIsPerFission, nfissionsForStat);
  }

  // DIRECT
  if (hUnfoldDirect) {
    auto doDirect = [&](const TH1D* hToy, const TH2D* R, const TH1D* /*prior*/)->TH1D* {
      TH1D *hRes=nullptr, *hRef=nullptr;
      TH1D* u = DirectSpectralUnfold(hToy, R, "u_direct_toy",
                                    enforcePosDirect, /*verbose*/false,
                                    &hRes, &hRef, /*RecursiveDiagScale*/false);
      delete hRes; delete hRef;
      return u;
    };
    BuildCovFromToys("Unfold_Direct", hMeas, hResp, hPriorY, nToys, seedBase+3,
             doDirect, hUnfoldDirect, CovDirect, CorrDirect,
             measIsPerFission, nfissionsForStat);
  }

  // DIRECT THESIS
  if (hUnfoldDirectThesis && gROOT && gROOT->GetGlobalFunction("DirectSpectralUnfold_THESIS")) {
    auto doDirectTh = [&](const TH1D* hToy, const TH2D* R, const TH1D* /*prior*/)->TH1D* {
      TH1D *hBkg=nullptr, *hRes=nullptr, *hRef=nullptr;
      TH1D* u = DirectSpectralUnfold_THESIS(hToy, R, "u_directTh_toy",
                                           enforcePosDirect, /*verbose*/false,
                                           /*regularize3bins*/true,
                                           &hBkg, &hRes, &hRef);
      delete hBkg; delete hRes; delete hRef;
      return u;
    };
    BuildCovFromToys("Unfold_Direct_THESIS", hMeas, hResp, hPriorY, nToys, seedBase+4,
             doDirectTh, hUnfoldDirectThesis, CovDirectTh, CorrDirectTh,
             measIsPerFission, nfissionsForStat);
  }
                                            

  // =====================================================================
  // Per-fission outputs
  // =====================================================================
  auto MakePerFission = [&](TH1D* hin, const char* newname) -> TH1D* {
    if (!hin || nFission<=0) return nullptr;
    TH1D* h = (TH1D*)hin->Clone(newname);
    h->SetDirectory(nullptr);
    h->Scale(1.0/nFission);
    return h;
  };

  TH1D* hUnfoldBay_perFission    = MakePerFission(hUnfoldBay,    "hUnfold_Bayes_perFission");
  TH1D* hUnfoldGold_perFission   = MakePerFission(hUnfoldGold,   "hUnfold_Gold_perFission");
  TH1D* hUnfoldDirect_perFission = MakePerFission(hUnfoldDirect, "hUnfold_Direct_perFission");
  TH1D* hUnfoldDirectThesis_perFission = MakePerFission(hUnfoldDirectThesis, "hUnfold_Direct_THESIS_perFission");

  TH1D* hRefoldBay_perFission    = MakePerFission(hRefoldBay,    "hRefold_Bayes_perFission");
  TH1D* hRefoldGold_perFission   = MakePerFission(hRefoldGold,   "hRefold_Gold_perFission");
  TH1D* hRefoldDirect_perFission = MakePerFission(hRefoldDirect, "hRefold_Direct_perFission");
  TH1D* hRefoldDirectThesis_perFission = MakePerFission(hRefoldDirectThesis, "hRefold_Direct_THESIS_perFission");

  // -------- comparison canvas: Meas vs refolds --------
  TCanvas* c1 = new TCanvas("cUnfold_MeasVsRefold",
                            "Measured(child) vs Refolded (Bayes/Gold/Direct)", 900, 700);
  c1->SetGrid();

  TH1D* hMeasClone = (TH1D*)hMeas->Clone("hMeas_used_clone");
  hMeasClone->SetDirectory(nullptr);
  hMeasClone->SetLineColor(kBlack);
  hMeasClone->SetLineWidth(2);
  hMeasClone->SetTitle("Measured vs Refolded;E_{meas};Counts");
  hMeasClone->Draw("E1");

  if (hRefoldBay)    { hRefoldBay->SetLineColor(kBlue+1);  hRefoldBay->SetLineStyle(2);  hRefoldBay->SetLineWidth(2); hRefoldBay->Draw("HIST SAME"); }
  if (hRefoldGold)   { hRefoldGold->SetLineColor(kRed+1);   hRefoldGold->SetLineStyle(9); hRefoldGold->SetLineWidth(2); hRefoldGold->Draw("HIST SAME"); }
  if (hRefoldDirect) { hRefoldDirect->SetLineColor(kGreen+2); hRefoldDirect->SetLineStyle(7); hRefoldDirect->SetLineWidth(2); hRefoldDirect->Draw("HIST SAME"); }
  if (hRefoldDirectThesis) { hRefoldDirectThesis->SetLineColor(kMagenta+1); hRefoldDirectThesis->SetLineStyle(3); hRefoldDirectThesis->SetLineWidth(2); hRefoldDirectThesis->Draw("HIST SAME"); }

  TLegend* leg1 = new TLegend(0.52,0.70,0.88,0.88);
  leg1->AddEntry(hMeasClone, "Measured (cut on bin center)", "l");
  if (hRefoldBay)    leg1->AddEntry(hRefoldBay,    "Refold (Bayes)",  "l");
  if (hRefoldGold)   leg1->AddEntry(hRefoldGold,   "Refold (Gold)",   "l");
  if (hRefoldDirect) leg1->AddEntry(hRefoldDirect, "Refold (Direct)", "l");
  if (hRefoldDirectThesis) leg1->AddEntry(hRefoldDirectThesis, "Refold (Direct THESIS)", "l");
  leg1->Draw();

  // -------- unfolded spectra canvas --------
  TCanvas* c2 = new TCanvas("cUnfold_Spectra", "Unfolded spectra (Bayes/Gold/Direct)", 900, 700);
  c2->SetGrid();

  bool first = true;
  if (hUnfoldBay) {
    hUnfoldBay->SetLineColor(kBlue+1); hUnfoldBay->SetLineStyle(2); hUnfoldBay->SetLineWidth(2);
    hUnfoldBay->SetTitle("Unfolded spectra;E_{true};Counts");
    hUnfoldBay->Draw("E1");
    first = false;
  }
  if (hUnfoldGold) {
    hUnfoldGold->SetLineColor(kRed+1); hUnfoldGold->SetLineStyle(9); hUnfoldGold->SetLineWidth(2);
    if (first) hUnfoldGold->Draw("E1"); else hUnfoldGold->Draw("E1 SAME");
    first = false;
  }
  if (hUnfoldDirect) {
    hUnfoldDirect->SetLineColor(kGreen+2); hUnfoldDirect->SetLineStyle(7); hUnfoldDirect->SetLineWidth(2);
    if (first) hUnfoldDirect->Draw("E1"); else hUnfoldDirect->Draw("E1 SAME");
  }
  if (hUnfoldDirectThesis) {
    hUnfoldDirectThesis->SetLineColor(kMagenta+1); hUnfoldDirectThesis->SetLineStyle(3); hUnfoldDirectThesis->SetLineWidth(2);
    if (first) hUnfoldDirectThesis->Draw("E1"); else hUnfoldDirectThesis->Draw("E1 SAME");
  }

  TLegend* leg2 = new TLegend(0.55,0.70,0.88,0.88);
  if (hUnfoldBay)    leg2->AddEntry(hUnfoldBay,    "Bayes",  "l");
  if (hUnfoldGold)   leg2->AddEntry(hUnfoldGold,   "Gold",   "l");
  if (hUnfoldDirect) leg2->AddEntry(hUnfoldDirect, "Direct", "l");
  if (hUnfoldDirectThesis) leg2->AddEntry(hUnfoldDirectThesis, "Direct THESIS", "l");
  leg2->Draw();

  // -------- save outputs --------
  TFile* fOut = TFile::Open(outFile, "RECREATE");
  if (fOut && !fOut->IsZombie()) {
    fOut->cd();
    hMeasFull->Write("hMeas_full");
    hMeasClone->Write("hMeas_used");

    if (hPriorY) hPriorY->Write("hPrior_trueAxis");

    if (hUnfoldBay)    hUnfoldBay->Write("hUnfold_Bayes");
    if (hUnfoldGold)   hUnfoldGold->Write("hUnfold_Gold");
    if (hUnfoldDirect) hUnfoldDirect->Write("hUnfold_Direct");
    if (hUnfoldDirectThesis) hUnfoldDirectThesis->Write("hUnfold_Direct_THESIS");

    if (hRefoldBay)    hRefoldBay->Write("hRefold_Bayes");
    if (hRefoldGold)   hRefoldGold->Write("hRefold_Gold");
    if (hRefoldDirect) hRefoldDirect->Write("hRefold_Direct");
    if (hRefoldDirectThesis) hRefoldDirectThesis->Write("hRefold_Direct_THESIS");

    if (hUnfoldBay_perFission)    hUnfoldBay_perFission->Write();
    if (hUnfoldGold_perFission)   hUnfoldGold_perFission->Write();
    if (hUnfoldDirect_perFission) hUnfoldDirect_perFission->Write();
    if (hUnfoldDirectThesis_perFission) hUnfoldDirectThesis_perFission->Write();

    if (hRefoldBay_perFission)    hRefoldBay_perFission->Write();
    if (hRefoldGold_perFission)   hRefoldGold_perFission->Write();
    if (hRefoldDirect_perFission) hRefoldDirect_perFission->Write();
    if (hRefoldDirectThesis_perFission) hRefoldDirectThesis_perFission->Write();

    if (hResDirect) hResDirect->Write("hResidual_Direct");
    if (hBkgDirectThesis) hBkgDirectThesis->Write("hBkg_Direct_THESIS");
    if (hResDirectThesis) hResDirectThesis->Write("hResidual_Direct_THESIS");

    if (gChi2Bay)       gChi2Bay->Write("gChi2_Bayes_total");
    if (gChi2NDFBay)    gChi2NDFBay->Write("gChi2PerPoint_Bayes");
    if (gChi2Gold)      gChi2Gold->Write("gChi2_Gold_total");
    if (gChi2NDFGold)   gChi2NDFGold->Write("gChi2PerPoint_Gold");

    if (CovBay)      CovBay->Write("Cov_Unfold_Bayes");
    if (CovGold)     CovGold->Write("Cov_Unfold_Gold");
    if (CovDirect)   CovDirect->Write("Cov_Unfold_Direct");
    if (CovDirectTh) CovDirectTh->Write("Cov_Unfold_Direct_THESIS");

    if (CorrBay)      CorrBay->Write("Corr_Unfold_Bayes");
    if (CorrGold)     CorrGold->Write("Corr_Unfold_Gold");
    if (CorrDirect)   CorrDirect->Write("Corr_Unfold_Direct");
    if (CorrDirectTh) CorrDirectTh->Write("Corr_Unfold_Direct_THESIS");

    fOut->Close();
    std::cout << "[INFO] Results written to " << outFile << "\n";
  }

  delete CovBay; delete CovGold; delete CovDirect; delete CovDirectTh;
  delete CorrBay; delete CorrGold; delete CorrDirect; delete CorrDirectTh;

  if (fPrior) fPrior->Close();
  fResp->Close();
  fData->Close();
}

// ---------------------------------------------------------
// Optional convenience wrapper: run unfolding for all PARIS angles.
// (This used to be a bare top-level block, which breaks ACLiC compilation.)
// ---------------------------------------------------------
void RunUnfolding_ScanPARIS(
  const char* responseFile = "response_matrices_seuil80kev_318plus.root",//"response_matricies_minus318.root",//"318plus_new_Response_PARIS235.root",//"response_matrices_optionA.root",
  bool useSmearedResp = true,
  const char* dataFile = "bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",//"Res11keV_Multiplicity.root"
  const char* priorFile = "bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",//"Res11keV_Multiplicity.root",
  double EmaxMeas_keV = 15000.0,
  int   maxIterBay = 50,
  double tolRelChi2Bay = 1e-6,
  bool  enforcePosBay = true,
  bool  verboseBay = true,
  int   maxIterGold = 50,
  double tolRelChi2Gold = 1e-6,
  bool  enforcePosGold = true,
  bool  verboseGold = true,
  bool  enforcePosDirect = true,
  bool  verboseDirect = true,
  bool measIsPerFission = true,  // <--- mets un défaut cohérent avec ton hMeasName actuel
  double nFission = 1.0//1926594396.0//1.0
)
{
  const std::vector<int> parisAngles = {50, 70, 90, 110, 130, 235, 262, 278, 305};

  for (int ang : parisAngles) {
    double nfStat = Ndefault;
    auto it = Nvalid.find(ang);
    if (it != Nvalid.end()) nfStat = it->second;
    TString hRespName = Form("hResp_PARIS%d_%s", ang, (useSmearedResp ? "smeared" : "raw"));
    TString hMeasName = Form("norm_sum10NeutronMultiplicityGammaspectrumRes11keVPARIS%d_perFission", ang); ////"Res11keV_normByNk_sum_1NeutronMultiplicityGammaspectrumPARIS%d" "norm_sum_Res11keVGamma_PARIS%d_perFission"
    TString hPriorName = hMeasName;
    TString outFile = Form("10N_plus_UnfoldCompare_PARIS%d.root", ang);

    std::cout << "\n====================================================\n";
    std::cout << "[SCAN] Running unfolding for PARIS" << ang << "\n";
    std::cout << "  responseFile = " << responseFile << "\n";
    std::cout << "  hRespName    = " << hRespName << "\n";
    std::cout << "  dataFile     = " << dataFile << "\n";
    std::cout << "  hMeasName    = " << hMeasName << "\n";
    std::cout << "  outFile      = " << outFile << "\n";
    std::cout << "====================================================\n";

    RunUnfolding(
      responseFile,
      hRespName.Data(),
      dataFile,
      hMeasName.Data(),
      outFile.Data(),
      priorFile,
      hPriorName.Data(),
      EmaxMeas_keV,
      maxIterBay, tolRelChi2Bay, enforcePosBay, verboseBay,
      maxIterGold, tolRelChi2Gold, enforcePosGold, verboseGold,
      enforcePosDirect, verboseDirect,
      nFission,
      /*nfissionsForStat*/nfStat,
      /*measIsPerFission*/measIsPerFission
    );
  }
}

// ---------------------------------------------------------
// Convenience wrapper: run response-matrix systematics (3 responses)
// for all PARIS angles and write one consolidated output per angle.
//
// Notes:
// - resp0 is treated as NOMINAL for the statistical toys covariance.
// - output files are created as: Form(outFmt, ang)
// - measured/prior hists are read as: Form(measFmt, ang)
// - response hist name is: hResp_PARIS%d_smeared (or _raw)
// ---------------------------------------------------------
void RunUnfolding_RespSys3_ScanPARIS(
  const char* responseFile0 ="response_matrices_0.root", //"response_matrices_lessdeadtime.root",
  const char* responseFile1 = "response_matrices_seuil80kev_318plus.root",
  const char* responseFile2 = "response_matricies_minus318.root",
  bool useSmearedResp = true,
  const char* dataFile  = "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",//"bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
  const char* priorFile = "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",//"bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
  const char* measFmt   = "sum_Res11keVGamma_PARIS%d", //norm_sum_Res11keVGamma_PARIS%d_perFission
  const char* outFmt    = "10itcathodefilter_UnfoldCompare_PARIS%d.root",
  double EmaxMeas_keV = 15000.0,
  int   maxIterBay = 10,
  double tolRelChi2Bay = 1e-6,
  bool  enforcePosBay = true,
  bool  verboseBay = true,
  int   maxIterGold = 10,
  double tolRelChi2Gold = 1e-6,
  bool  enforcePosGold = true,
  bool  verboseGold = true,
  bool  enforcePosDirect = true,
  bool  verboseDirect = true,
  bool  measIsPerFission = false,
  double nFission = 0,
  int    nToys = 1000,
  int    seedBase = 12345
)
{
  const std::vector<int> parisAngles = {50, 70, 90, 110, 130, 235, 262, 278, 305};

  for (int ang : parisAngles) {
    double nfStat = Ndefault;
    auto it = Nvalid.find(ang);
    if (it != Nvalid.end()) nfStat = it->second;

    TString hRespName = Form("hResp_PARIS%d_%s", ang, (useSmearedResp ? "smeared" : "raw"));
    TString hMeasName = Form(measFmt, ang);
    TString hPriorName = hMeasName;
    TString outFile = Form(outFmt, ang);

    std::cout << "\n====================================================\n";
    std::cout << "[SCAN SysResp3] PARIS" << ang << "\n";
    std::cout << "  resp0=" << responseFile0 << " :: " << hRespName << "\n";
    std::cout << "  resp1=" << responseFile1 << " :: " << hRespName << "\n";
    std::cout << "  resp2=" << responseFile2 << " :: " << hRespName << "\n";
    std::cout << "  dataFile=" << dataFile << "\n";
    std::cout << "  hMeasName=" << hMeasName << "\n";
    std::cout << "  outFile=" << outFile << "\n";
    std::cout << "  nfissionsForStat=" << nfStat << " (used for toys if measIsPerFission=true)\n";
    std::cout << "====================================================\n";

    RunUnfolding_RespSys3(
      responseFile0, hRespName.Data(),
      responseFile1, hRespName.Data(),
      responseFile2, hRespName.Data(),
      dataFile, hMeasName.Data(), outFile.Data(),
      priorFile, hPriorName.Data(),
      EmaxMeas_keV,
      maxIterBay, tolRelChi2Bay, enforcePosBay, verboseBay,
      maxIterGold, tolRelChi2Gold, enforcePosGold, verboseGold,
      enforcePosDirect, verboseDirect,
      nFission,
      /*nfissionsForStat*/nfStat,
      /*measIsPerFission*/measIsPerFission,
      nToys, seedBase
    );
  }
}

// ---------------------------------------------------------
// Convenience wrapper: run response-matrix systematics (3 responses)
// for all PARIS angles AND all neutron multiplicities N (per-fission spectra).
//
// Default naming assumes the measured histograms follow the pattern:
//   norm_sum{N}NeutronMultiplicityGammaspectrumRes11keVPARIS{ang}_perFission
// i.e. measFmt must accept TWO integers: (N, ang).
//
// Output naming defaults to:
//   {N}N_plus_RespSys3_UnfoldCompare_PARIS{ang}.root
// i.e. outFmt must accept TWO integers: (N, ang).
// ---------------------------------------------------------
void RunUnfolding_RespSys3_ScanPARIS_AllMult(
  const char* responseFile0 = "response_matrices_0.root",//"response_matrices_seuil80kev_318plus.root",
  const char* responseFile1 = "response_matrices_seuil80kev_centre.root",
  const char* responseFile2 = "response_matricies_minus318.root",
  bool useSmearedResp = true,
  const char* dataFile  = "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
  const char* priorFile = "cathodefilter_bckgnd_Normalized_Res0508_promptsumEvents_PARIS_january.root",
  const char* measFmt   = "sum_%dNeutronMultiplicityGammaspectrumRes11keVPARIS%d", //norm_sum%dNeutronMultiplicityGammaspectrumRes11keVPARIS%d_perFission
  const char* outFmt    = "10itcathodefilter_%dN_plus_RespSys3_UnfoldCompare_PARIS%d.root",
  int multMinN = 0,
  int multMaxN = 10,
  double EmaxMeas_keV = 15000.0,
  int   maxIterBay = 10,
  double tolRelChi2Bay = 1e-6,
  bool  enforcePosBay = true,
  bool  verboseBay = true,
  int   maxIterGold = 10,
  double tolRelChi2Gold = 1e-6,
  bool  enforcePosGold = true,
  bool  verboseGold = true,
  bool  enforcePosDirect = true,
  bool  verboseDirect = true,
  bool  measIsPerFission = false,  // <--- mets un défaut cohérent avec ton measFmt actuel
  double nFission = 0.0,
  int    nToys = 1000,
  int    seedBase = 12345
)
{
  if (multMaxN < multMinN) {
    std::cerr << "[ERROR] RunUnfolding_RespSys3_ScanPARIS_AllMult: multMaxN < multMinN\n";
    return;
  }
  const std::vector<int> parisAngles = {50, 70, 90, 110, 130, 235, 262, 278, 305};

  for (int ang : parisAngles) {
    double nfStat = Ndefault;
    auto it = Nvalid.find(ang);
    if (it != Nvalid.end()) nfStat = it->second;

    TString hRespName = Form("hResp_PARIS%d_%s", ang, (useSmearedResp ? "smeared" : "raw"));

    for (int N = multMinN; N <= multMaxN; ++N) {
      TString hMeasName = Form(measFmt, N, ang);
      TString hPriorName = hMeasName;
      TString outFile = Form(outFmt, N, ang);

      std::cout << "\n====================================================\n";
      std::cout << "[SCAN SysResp3 AllMult] PARIS" << ang << "  N=" << N << "\n";
      std::cout << "  resp0=" << responseFile0 << " :: " << hRespName << "\n";
      std::cout << "  resp1=" << responseFile1 << " :: " << hRespName << "\n";
      std::cout << "  resp2=" << responseFile2 << " :: " << hRespName << "\n";
      std::cout << "  dataFile=" << dataFile << "\n";
      std::cout << "  hMeasName=" << hMeasName << "\n";
      std::cout << "  outFile=" << outFile << "\n";
      std::cout << "  nfissionsForStat=" << nfStat << "\n";
      std::cout << "====================================================\n";

      RunUnfolding_RespSys3(
        responseFile0, hRespName.Data(),
        responseFile1, hRespName.Data(),
        responseFile2, hRespName.Data(),
        dataFile, hMeasName.Data(), outFile.Data(),
        priorFile, hPriorName.Data(),
        EmaxMeas_keV,
        maxIterBay, tolRelChi2Bay, enforcePosBay, verboseBay,
        maxIterGold, tolRelChi2Gold, enforcePosGold, verboseGold,
        enforcePosDirect, verboseDirect,
        nFission,
        /*nfissionsForStat*/nfStat,
        /*measIsPerFission*/measIsPerFission,
        nToys, seedBase
      );
    }
  }
}

// ---------------------------------------------------------
// Unfolding with response-matrix systematics (3 responses).
// Strategy:
//  - Run the standard RunUnfolding() three times (resp0/1/2) into temporary files
//  - Build a systematic covariance from the spread of unfolded spectra across responses
//  - Combine with the statistical covariance from resp0 toys: CovTotal = CovStat + CovSys
//  - Write a consolidated output file with *_Total covariances and updated BinError
// ---------------------------------------------------------
void RunUnfolding_RespSys3(
  // --- responses (3 variants) ---
  const char* responseFile0,
  const char* hRespName0,
  const char* responseFile1,
  const char* hRespName1,
  const char* responseFile2,
  const char* hRespName2,
  // --- data/prior ---
  const char* dataFile,
  const char* hMeasName,
  const char* outFile,
  const char* priorFile,
  const char* hPriorName,
  // measured-energy cut on BIN CENTER (keV). If <=0, no cut.
  double EmaxMeas_keV,
  // Bayes
  int   maxIterBay,
  double tolRelChi2Bay,
  bool  enforcePosBay,
  bool  verboseBay,
  // Gold
  int   maxIterGold,
  double tolRelChi2Gold,
  bool  enforcePosGold,
  bool  verboseGold,
  // Direct
  bool  enforcePosDirect,
  bool  verboseDirect,
  // normalization/statistics
  double nFission,
  double nfissionsForStat,
  bool   measIsPerFission,
  int    nToys = 1000,
  int    seedBase = 12345
)
{
  if (!outFile || outFile[0] == '\0') {
    std::cerr << "[ERROR] RunUnfolding_RespSys3: outFile is empty\n";
    return;
  }

  // Keep units consistent in the consolidated file: we build Sys/Total on per-fission spectra.
  // Therefore, if the input measurement is raw counts (measIsPerFission=false), we must
  // also express the statistical covariance (coming from RunUnfolding resp0) in per-fission units.
  // If user did not provide nFission, auto-pick it from nfissionsForStat or from the PARIS angle.
  if (measIsPerFission) {
    if (std::fabs(nFission - 1.0) > 0.0) {
      std::cerr << "[WARN] RunUnfolding_RespSys3: measIsPerFission=true -> forcing nFission=1 (ignoring provided nFission="
                << nFission << ")\n";
    }
    nFission = 1.0;
  }
  if (!measIsPerFission && nFission <= 0.0) {
    if (nfissionsForStat > 0.0) {
      nFission = nfissionsForStat;
      std::cout << "[INFO] RunUnfolding_RespSys3: auto nFission <- nfissionsForStat = " << nFission << "\n";
    } else {
      const int ang = ExtractPARISAngleFromAny(hMeasName, hRespName0, outFile);
      if (ang > 0) {
        nFission = NFissionsForPARISAngleOrDefault(ang);
        std::cout << "[INFO] RunUnfolding_RespSys3: auto nFission for PARIS" << ang << " = " << nFission << "\n";
      } else {
        std::cerr << "[WARN] RunUnfolding_RespSys3: measIsPerFission=false and nFission<=0 but could not infer PARIS angle; stat-vs-sys units may be inconsistent\n";
      }
    }
  }

  // Per-response trace files (kept on disk so you can inspect each unfolding).
  const std::string respOut0 = AddSuffixBeforeRootExt(outFile, "_resp0");
  const std::string respOut1 = AddSuffixBeforeRootExt(outFile, "_resp1");
  const std::string respOut2 = AddSuffixBeforeRootExt(outFile, "_resp2");

  std::cout << "[INFO] RunUnfolding_RespSys3: running 3 unfoldings and keeping per-response trace files:\n"
            << "  resp0=" << respOut0 << "\n"
            << "  resp1=" << respOut1 << "\n"
            << "  resp2=" << respOut2 << "\n";

  RunUnfolding(responseFile0, hRespName0, dataFile, hMeasName, respOut0.c_str(),
              priorFile, hPriorName, EmaxMeas_keV,
              maxIterBay, tolRelChi2Bay, enforcePosBay, verboseBay,
              maxIterGold, tolRelChi2Gold, enforcePosGold, verboseGold,
              enforcePosDirect, verboseDirect,
              nFission, nfissionsForStat, measIsPerFission,
              nToys, seedBase);

  // Clear canvases between runs to avoid name-collision warnings.
  if (gROOT && gROOT->GetListOfCanvases()) gROOT->GetListOfCanvases()->Delete();

  RunUnfolding(responseFile1, hRespName1, dataFile, hMeasName, respOut1.c_str(),
              priorFile, hPriorName, EmaxMeas_keV,
              maxIterBay, tolRelChi2Bay, enforcePosBay, /*verbose*/false,
              maxIterGold, tolRelChi2Gold, enforcePosGold, /*verbose*/false,
              enforcePosDirect, /*verbose*/false,
              nFission, nfissionsForStat, measIsPerFission,
              nToys, seedBase);

  if (gROOT && gROOT->GetListOfCanvases()) gROOT->GetListOfCanvases()->Delete();

  RunUnfolding(responseFile2, hRespName2, dataFile, hMeasName, respOut2.c_str(),
              priorFile, hPriorName, EmaxMeas_keV,
              maxIterBay, tolRelChi2Bay, enforcePosBay, /*verbose*/false,
              maxIterGold, tolRelChi2Gold, enforcePosGold, /*verbose*/false,
              enforcePosDirect, /*verbose*/false,
              nFission, nfissionsForStat, measIsPerFission,
              nToys, seedBase);

  // ------------------- Load results from temp files -------------------
  TFile f0(respOut0.c_str(), "READ");
  TFile f1(respOut1.c_str(), "READ");
  TFile f2(respOut2.c_str(), "READ");
  if (f0.IsZombie() || f1.IsZombie() || f2.IsZombie()) {
    std::cerr << "[ERROR] RunUnfolding_RespSys3: cannot open one of per-response files\n";
    return;
  }

  auto GetH = [&](TFile& f, const char* name)->TH1D* {
    auto* h = dynamic_cast<TH1D*>(f.Get(name));
    if (!h) return nullptr;
    TH1D* c = (TH1D*)h->Clone(name);
    c->SetDirectory(nullptr);
    return c;
  };
  auto GetHAny = [&](TFile& f, const char* name)->TH1* {
    auto* h = dynamic_cast<TH1*>(f.Get(name));
    if (!h) return nullptr;
    TH1* c = (TH1*)h->Clone(name);
    c->SetDirectory(nullptr);
    return c;
  };
  auto GetG = [&](TFile& f, const char* name)->TObject* {
    auto* o = f.Get(name);
    if (!o) return nullptr;
    TObject* c = (TObject*)o->Clone(name);
    return c;
  };
  auto GetM = [&](TFile& f, const char* name)->TMatrixD* {
    auto* m = dynamic_cast<TMatrixD*>(f.Get(name));
    if (!m) return nullptr;
    return new TMatrixD(*m);
  };

  // Nominal (resp0) objects to forward
  std::unique_ptr<TH1>  hMeasFull( GetHAny(f0, "hMeas_full") );
  std::unique_ptr<TH1D> hMeasUsed( GetH(f0, "hMeas_used") );
  std::unique_ptr<TH1D> hPriorTrue( GetH(f0, "hPrior_trueAxis") );

  std::unique_ptr<TH1D> uBay0( GetH(f0, "hUnfold_Bayes_perFission") );
  std::unique_ptr<TH1D> uGold0( GetH(f0, "hUnfold_Gold_perFission") );
  std::unique_ptr<TH1D> uDirect0( GetH(f0, "hUnfold_Direct_perFission") );
  std::unique_ptr<TH1D> uDirectTh0( GetH(f0, "hUnfold_Direct_THESIS_perFission") );

  // Variations (resp1/2)
  std::unique_ptr<TH1D> uBay1( GetH(f1, "hUnfold_Bayes_perFission") );
  std::unique_ptr<TH1D> uGold1( GetH(f1, "hUnfold_Gold_perFission") );
  std::unique_ptr<TH1D> uDirect1( GetH(f1, "hUnfold_Direct_perFission") );
  std::unique_ptr<TH1D> uDirectTh1( GetH(f1, "hUnfold_Direct_THESIS_perFission") );

  std::unique_ptr<TH1D> uBay2( GetH(f2, "hUnfold_Bayes_perFission") );
  std::unique_ptr<TH1D> uGold2( GetH(f2, "hUnfold_Gold_perFission") );
  std::unique_ptr<TH1D> uDirect2( GetH(f2, "hUnfold_Direct_perFission") );
  std::unique_ptr<TH1D> uDirectTh2( GetH(f2, "hUnfold_Direct_THESIS_perFission") );

  // Stat covariances from resp0
  std::unique_ptr<TMatrixD> CovBayStat( GetM(f0, "Cov_Unfold_Bayes") );
  std::unique_ptr<TMatrixD> CovGoldStat( GetM(f0, "Cov_Unfold_Gold") );
  std::unique_ptr<TMatrixD> CovDirectStat( GetM(f0, "Cov_Unfold_Direct") );
  std::unique_ptr<TMatrixD> CovDirectThStat( GetM(f0, "Cov_Unfold_Direct_THESIS") );

  // If the measurement was in raw counts, resp0 stat covariance is in "counts" units.
  // Convert it to per-fission units to match uBay0/uGold0/... which are per-fission spectra.
  if (!measIsPerFission && nFission > 0.0 && std::fabs(nFission - 1.0) > 0.0) {
    const double s = 1.0 / (nFission * nFission);
    if (CovBayStat)      (*CovBayStat)      *= s;
    if (CovGoldStat)     (*CovGoldStat)     *= s;
    if (CovDirectStat)   (*CovDirectStat)   *= s;
    if (CovDirectThStat) (*CovDirectThStat) *= s;
  }

  // Forward also the non-perFission versions and refolds (from resp0)
  std::unique_ptr<TH1D> uBay0_raw( GetH(f0, "hUnfold_Bayes") );
  std::unique_ptr<TH1D> uGold0_raw( GetH(f0, "hUnfold_Gold") );
  std::unique_ptr<TH1D> uDirect0_raw( GetH(f0, "hUnfold_Direct") );
  std::unique_ptr<TH1D> uDirectTh0_raw( GetH(f0, "hUnfold_Direct_THESIS") );

  std::unique_ptr<TH1D> rBay0( GetH(f0, "hRefold_Bayes") );
  std::unique_ptr<TH1D> rGold0( GetH(f0, "hRefold_Gold") );
  std::unique_ptr<TH1D> rDirect0( GetH(f0, "hRefold_Direct") );
  std::unique_ptr<TH1D> rDirectTh0( GetH(f0, "hRefold_Direct_THESIS") );

  std::unique_ptr<TH1D> rBay0_pf( GetH(f0, "hRefold_Bayes_perFission") );
  std::unique_ptr<TH1D> rGold0_pf( GetH(f0, "hRefold_Gold_perFission") );
  std::unique_ptr<TH1D> rDirect0_pf( GetH(f0, "hRefold_Direct_perFission") );
  std::unique_ptr<TH1D> rDirectTh0_pf( GetH(f0, "hRefold_Direct_THESIS_perFission") );

  std::unique_ptr<TObject> gChi2Bay( GetG(f0, "gChi2_Bayes_total") );
  std::unique_ptr<TObject> gChi2NDFBay( GetG(f0, "gChi2PerPoint_Bayes") );
  std::unique_ptr<TObject> gChi2Gold( GetG(f0, "gChi2_Gold_total") );
  std::unique_ptr<TObject> gChi2NDFGold( GetG(f0, "gChi2PerPoint_Gold") );

  std::unique_ptr<TH1D> hResidualDirect( GetH(f0, "hResidual_Direct") );
  std::unique_ptr<TH1D> hBkgDirectTh( GetH(f0, "hBkg_Direct_THESIS") );
  std::unique_ptr<TH1D> hResidualDirectTh( GetH(f0, "hResidual_Direct_THESIS") );

  // ------------------- Build systematic covariances -------------------
  auto BuildSysAndTotal = [&](const char* methodTag,
                              TH1D* u0,
                              TH1D* u1,
                              TH1D* u2,
                              const TMatrixD* covStat,
                              std::unique_ptr<TMatrixD>& covSysOut,
                              std::unique_ptr<TH2D>& corrSysOut,
                              std::unique_ptr<TMatrixD>& covTotOut,
                              std::unique_ptr<TH2D>& corrTotOut)
  {
    covSysOut.reset();
    corrSysOut.reset();
    covTotOut.reset();
    corrTotOut.reset();

    if (!u0 || !u1 || !u2) {
      std::cout << "[WARN] SysResp: missing unfolded hists for " << methodTag << " -> skip\n";
      return;
    }
    // quick diagnostic: report max relative deviation of response variations w.r.t nominal
    {
      double maxRel1 = 0.0;
      double maxRel2 = 0.0;
      for (int i=1; i<=u0->GetNbinsX(); ++i) {
        const double a = u0->GetBinContent(i);
        const double d1 = std::fabs(u1->GetBinContent(i) - a);
        const double d2 = std::fabs(u2->GetBinContent(i) - a);
        const double denom = (std::fabs(a) > 0.0) ? std::fabs(a) : 1.0;
        maxRel1 = std::max(maxRel1, d1 / denom);
        maxRel2 = std::max(maxRel2, d2 / denom);
      }
      std::cout << "[INFO] SysResp(" << methodTag << ") envelope inputs: max|u1-u0|/|u0|="
                << maxRel1 << " ; max|u2-u0|/|u0|=" << maxRel2 << "\n";
    }

    std::vector<const TH1D*> vars = {u0, u1, u2};

    TMatrixD* covSys = nullptr;
    TH2D* corrSys = nullptr;
    if (!BuildCovFromResponseVariations(Form("Unfold_%s_SysResp", methodTag), vars, covSys, corrSys, u0)) {
      delete covSys;
      delete corrSys;
      return;
    }

    covSysOut.reset(covSys);
    corrSysOut.reset(corrSys);

    if (covStat) {
      if (covStat->GetNrows() == covSysOut->GetNrows() && covStat->GetNcols() == covSysOut->GetNcols()) {
        covTotOut = std::make_unique<TMatrixD>(*covStat);
        (*covTotOut) += (*covSysOut);
        corrTotOut.reset( MakeCorrelationTH2(*covTotOut, u0, Form("Corr_Unfold_%s_Total", methodTag)) );
        SetHistErrorsFromCovDiag(u0, *covTotOut);
      } else {
        std::cerr << "[WARN] SysResp: covStat dim mismatch for " << methodTag << " -> keep stat-only errors\n";
      }
    } else {
      // No stat covariance => use sys only
      covTotOut = std::make_unique<TMatrixD>(*covSysOut);
      corrTotOut.reset( MakeCorrelationTH2(*covTotOut, u0, Form("Corr_Unfold_%s_Total", methodTag)) );
      SetHistErrorsFromCovDiag(u0, *covTotOut);
    }
  };

  std::unique_ptr<TMatrixD> CovBaySys, CovBayTot;
  std::unique_ptr<TH2D> CorrBaySys, CorrBayTot;
  BuildSysAndTotal("Bayes", uBay0.get(), uBay1.get(), uBay2.get(), CovBayStat.get(),
                   CovBaySys, CorrBaySys, CovBayTot, CorrBayTot);

  std::unique_ptr<TMatrixD> CovGoldSys, CovGoldTot;
  std::unique_ptr<TH2D> CorrGoldSys, CorrGoldTot;
  BuildSysAndTotal("Gold", uGold0.get(), uGold1.get(), uGold2.get(), CovGoldStat.get(),
                   CovGoldSys, CorrGoldSys, CovGoldTot, CorrGoldTot);

  std::unique_ptr<TMatrixD> CovDirectSys, CovDirectTot;
  std::unique_ptr<TH2D> CorrDirectSys, CorrDirectTot;
  BuildSysAndTotal("Direct", uDirect0.get(), uDirect1.get(), uDirect2.get(), CovDirectStat.get(),
                   CovDirectSys, CorrDirectSys, CovDirectTot, CorrDirectTot);

  std::unique_ptr<TMatrixD> CovDirectThSys, CovDirectThTot;
  std::unique_ptr<TH2D> CorrDirectThSys, CorrDirectThTot;
  BuildSysAndTotal("Direct_THESIS", uDirectTh0.get(), uDirectTh1.get(), uDirectTh2.get(), CovDirectThStat.get(),
                   CovDirectThSys, CorrDirectThSys, CovDirectThTot, CorrDirectThTot);

  // Also propagate updated errors to the raw (non-perFission) nominal unfolded if present.
  // (They should scale the same if nFission==1; for nFission!=1 this isn't exact.
  // We keep perFission as the authoritative one for analysis.)

  // ------------------- Write consolidated output -------------------
  TFile fOut(outFile, "RECREATE");
  if (fOut.IsZombie()) {
    std::cerr << "[ERROR] RunUnfolding_RespSys3: cannot create " << outFile << "\n";
    return;
  }
  fOut.cd();

  // Metadata: which responses were used
  {
    TObjString(Form("resp0: %s :: %s", responseFile0?responseFile0:"", hRespName0?hRespName0:"" )).Write("ResponseVariant0");
    TObjString(Form("resp1: %s :: %s", responseFile1?responseFile1:"", hRespName1?hRespName1:"" )).Write("ResponseVariant1");
    TObjString(Form("resp2: %s :: %s", responseFile2?responseFile2:"", hRespName2?hRespName2:"" )).Write("ResponseVariant2");
    // Backward compatible keys (historical naming)
    TObjString(respOut0.c_str()).Write("TempFile_resp0");
    TObjString(respOut1.c_str()).Write("TempFile_resp1");
    TObjString(respOut2.c_str()).Write("TempFile_resp2");
    // Clearer naming
    TObjString(respOut0.c_str()).Write("UnfoldFile_resp0");
    TObjString(respOut1.c_str()).Write("UnfoldFile_resp1");
    TObjString(respOut2.c_str()).Write("UnfoldFile_resp2");
  }

  if (hMeasFull) hMeasFull->Write("hMeas_full");
  if (hMeasUsed) hMeasUsed->Write("hMeas_used");
  if (hPriorTrue) hPriorTrue->Write("hPrior_trueAxis");

  // Write nominal unfolded (raw + perFission) with UPDATED bin errors (perFission)
  if (uBay0_raw) uBay0_raw->Write("hUnfold_Bayes");
  if (uGold0_raw) uGold0_raw->Write("hUnfold_Gold");
  if (uDirect0_raw) uDirect0_raw->Write("hUnfold_Direct");
  if (uDirectTh0_raw) uDirectTh0_raw->Write("hUnfold_Direct_THESIS");

  if (uBay0) uBay0->Write("hUnfold_Bayes_perFission");
  if (uGold0) uGold0->Write("hUnfold_Gold_perFission");
  if (uDirect0) uDirect0->Write("hUnfold_Direct_perFission");
  if (uDirectTh0) uDirectTh0->Write("hUnfold_Direct_THESIS_perFission");

  // Save the two other response-variant unfolded spectra (perFission) for debugging
  if (uBay1)  { uBay1->SetName("hUnfold_Bayes_perFission_resp1");  uBay1->Write(); }
  if (uBay2)  { uBay2->SetName("hUnfold_Bayes_perFission_resp2");  uBay2->Write(); }
  if (uGold1) { uGold1->SetName("hUnfold_Gold_perFission_resp1");  uGold1->Write(); }
  if (uGold2) { uGold2->SetName("hUnfold_Gold_perFission_resp2");  uGold2->Write(); }
  if (uDirect1) { uDirect1->SetName("hUnfold_Direct_perFission_resp1");  uDirect1->Write(); }
  if (uDirect2) { uDirect2->SetName("hUnfold_Direct_perFission_resp2");  uDirect2->Write(); }
  if (uDirectTh1) { uDirectTh1->SetName("hUnfold_Direct_THESIS_perFission_resp1"); uDirectTh1->Write(); }
  if (uDirectTh2) { uDirectTh2->SetName("hUnfold_Direct_THESIS_perFission_resp2"); uDirectTh2->Write(); }

  // Refolds
  if (rBay0) rBay0->Write("hRefold_Bayes");
  if (rGold0) rGold0->Write("hRefold_Gold");
  if (rDirect0) rDirect0->Write("hRefold_Direct");
  if (rDirectTh0) rDirectTh0->Write("hRefold_Direct_THESIS");
  if (rBay0_pf) rBay0_pf->Write("hRefold_Bayes_perFission");
  if (rGold0_pf) rGold0_pf->Write("hRefold_Gold_perFission");
  if (rDirect0_pf) rDirect0_pf->Write("hRefold_Direct_perFission");
  if (rDirectTh0_pf) rDirectTh0_pf->Write("hRefold_Direct_THESIS_perFission");

  // Residuals
  if (hResidualDirect) hResidualDirect->Write("hResidual_Direct");
  if (hBkgDirectTh) hBkgDirectTh->Write("hBkg_Direct_THESIS");
  if (hResidualDirectTh) hResidualDirectTh->Write("hResidual_Direct_THESIS");

  // Chi2 graphs
  if (gChi2Bay) gChi2Bay->Write("gChi2_Bayes_total");
  if (gChi2NDFBay) gChi2NDFBay->Write("gChi2PerPoint_Bayes");
  if (gChi2Gold) gChi2Gold->Write("gChi2_Gold_total");
  if (gChi2NDFGold) gChi2NDFGold->Write("gChi2PerPoint_Gold");

  // Stat covariances (from resp0)
  if (CovBayStat) CovBayStat->Write("Cov_Unfold_Bayes");
  if (CovGoldStat) CovGoldStat->Write("Cov_Unfold_Gold");
  if (CovDirectStat) CovDirectStat->Write("Cov_Unfold_Direct");
  if (CovDirectThStat) CovDirectThStat->Write("Cov_Unfold_Direct_THESIS");

  // Sys covariances
  if (CovBaySys) CovBaySys->Write("Cov_Unfold_Bayes_SysResp");
  if (CovGoldSys) CovGoldSys->Write("Cov_Unfold_Gold_SysResp");
  if (CovDirectSys) CovDirectSys->Write("Cov_Unfold_Direct_SysResp");
  if (CovDirectThSys) CovDirectThSys->Write("Cov_Unfold_Direct_THESIS_SysResp");

  // Total covariances
  if (CovBayTot) CovBayTot->Write("Cov_Unfold_Bayes_Total");
  if (CovGoldTot) CovGoldTot->Write("Cov_Unfold_Gold_Total");
  if (CovDirectTot) CovDirectTot->Write("Cov_Unfold_Direct_Total");
  if (CovDirectThTot) CovDirectThTot->Write("Cov_Unfold_Direct_THESIS_Total");

  // Correlations
  if (CorrBaySys) CorrBaySys->Write("Corr_Unfold_Bayes_SysResp");
  if (CorrGoldSys) CorrGoldSys->Write("Corr_Unfold_Gold_SysResp");
  if (CorrDirectSys) CorrDirectSys->Write("Corr_Unfold_Direct_SysResp");
  if (CorrDirectThSys) CorrDirectThSys->Write("Corr_Unfold_Direct_THESIS_SysResp");

  if (CorrBayTot) CorrBayTot->Write("Corr_Unfold_Bayes_Total");
  if (CorrGoldTot) CorrGoldTot->Write("Corr_Unfold_Gold_Total");
  if (CorrDirectTot) CorrDirectTot->Write("Corr_Unfold_Direct_Total");
  if (CorrDirectThTot) CorrDirectThTot->Write("Corr_Unfold_Direct_THESIS_Total");

  fOut.Close();
  std::cout << "[INFO] RunUnfolding_RespSys3: consolidated results written to " << outFile << "\n";
}