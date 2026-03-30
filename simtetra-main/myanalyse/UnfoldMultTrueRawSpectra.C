// UnfoldMultTrueRawSpectra.C
// ------------------------------------------------------------
// Wrapper to unfold (RunUnfolding) the multiplicity-resolved spectra
// stored as TH1 named: final_trueSpectrum_nu%d
// inside:
//   mult_true_rawspectra/PARIS%d/NeutronMultiplicityRes11keV/Triangular/
//   bckgnd_true_PARIS%d_NeutronMultiplicityRes11keV_Triangular.root
//
// It will create output files in:
//   .../Triangular/unfolded/UnfoldCompare_true_PARIS%d_nu%d.root
//
// Usage (from myanalyse/):
//   root -l -b -q 'UnfoldMultTrueRawSpectra.C()'
//   root -l -b -q 'UnfoldMultTrueRawSpectra.C("mult_true_rawspectra","response_matricies_minus318.root",true,15000,50,1000,false)'
//
// Notes:
// - This macro auto-compiles/loads RunUnfolding prerequisites using LoadRunUnfolding.C
// - Response matrices are expected to be named: hResp_PARIS%d_smeared (or _raw)

#include <TFile.h>
#include <TKey.h>
#include <TClass.h>
#include <TSystem.h>
#include <TSystemDirectory.h>
#include <TSystemFile.h>
#include <TList.h>
#include <TH1.h>
#include <TString.h>

#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>

// Forward declarations from existing macros
void LoadRunUnfolding();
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

static bool IsAllDigits(const TString& s)
{
  if (s.Length() <= 0) return false;
  for (int i = 0; i < s.Length(); ++i) {
    const unsigned char c = (unsigned char)s[i];
    if (!std::isdigit(c)) return false;
  }
  return true;
}

static bool ParseIntAfterPrefix(const TString& name, const char* prefix, int& out)
{
  if (!prefix) return false;
  TString pre(prefix);
  if (!name.BeginsWith(pre)) return false;
  TString rest = name(pre.Length(), name.Length() - pre.Length());
  if (!IsAllDigits(rest)) return false;
  out = rest.Atoi();
  return true;
}

static std::vector<int> ListPARISAngles(const char* baseDir)
{
  std::vector<int> angles;
  if (!baseDir || !baseDir[0]) return angles;

  TSystemDirectory dir("baseDir", baseDir);
  TList* lst = dir.GetListOfFiles();
  if (!lst) return angles;

  TIter it(lst);
  while (TSystemFile* f = (TSystemFile*)it()) {
    TString n = f->GetName();
    if (n == "." || n == "..") continue;
    if (!f->IsDirectory()) continue;

    int ang = -1;
    if (ParseIntAfterPrefix(n, "PARIS", ang) && ang > 0) angles.push_back(ang);
  }

  std::sort(angles.begin(), angles.end());
  angles.erase(std::unique(angles.begin(), angles.end()), angles.end());
  return angles;
}

static std::vector<int> ListNuInInputFile(const char* rootPath)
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
    if (!ParseIntAfterPrefix(kname, "final_trueSpectrum_nu", nu)) continue;

    // Make sure it's a histogram (or at least inherits from TH1)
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

void UnfoldMultTrueRawSpectra(const char* baseDir        = "mult_true_rawspectra",
                             const char* responseFile   = "response_matricies_minus318.root",
                             bool useSmearedResp        = true,
                             double EmaxMeas_keV        = 15000.0,
                             int maxIter                = 50,
                             int nToys                  = 1000,
                             bool verbose               = false,
                             int onlyPARIS              = -1,
                             int onlyNu                 = -1)
{
  if (!gSystem) {
    std::cerr << "[ERROR] gSystem is null.\n";
    return;
  }

  // Compile/load unfolding macros
  {
    int rc = gSystem->CompileMacro("LoadRunUnfolding.C", "kO");
    if (rc < 0) {
      std::cerr << "[ERROR] Failed to compile LoadRunUnfolding.C (rc=" << rc << ")\n";
      return;
    }
    LoadRunUnfolding();
  }

  std::vector<int> angles = ListPARISAngles(baseDir);
  if (angles.empty()) {
    std::cerr << "[ERROR] No PARIS* directories found under baseDir='" << baseDir << "'\n";
    return;
  }

  std::cout << "[INFO] Found " << angles.size() << " PARIS angles under " << baseDir << "\n";

  for (int ang : angles) {
    if (onlyPARIS > 0 && ang != onlyPARIS) continue;

    TString triDir = TString::Format("%s/PARIS%d/NeutronMultiplicityRes11keV/Triangular", baseDir, ang);
    TString inFile = TString::Format("%s/bckgnd_true_PARIS%d_NeutronMultiplicityRes11keV_Triangular.root",
                                     triDir.Data(), ang);

    if (gSystem->AccessPathName(inFile.Data())) {
      std::cerr << "[WARN] Missing input file: " << inFile << " (skip PARIS" << ang << ")\n";
      continue;
    }

    std::vector<int> nus = ListNuInInputFile(inFile.Data());
    if (nus.empty()) {
      std::cerr << "[WARN] No histograms matching final_trueSpectrum_nu* in " << inFile
                << " (skip PARIS" << ang << ")\n";
      continue;
    }

    std::cout << "[INFO] PARIS" << ang << ": found " << nus.size() << " multiplicities (nu) in " << inFile << "\n";

    TString hRespName = TString::Format("hResp_PARIS%d_%s", ang, (useSmearedResp ? "smeared" : "raw"));

    TString outDir = triDir + "/unfolded";
    gSystem->mkdir(outDir.Data(), /*recursive=*/true);

    for (int nu : nus) {
      if (onlyNu >= 0 && nu != onlyNu) continue;

      TString hMeasName = TString::Format("final_trueSpectrum_nu%d", nu);
      TString outFile = TString::Format("%s/UnfoldCompare_true_PARIS%d_nu%d.root", outDir.Data(), ang, nu);

      std::cout << "[INFO] Unfold: PARIS" << ang << " nu=" << nu << "\n"
                << "       resp=" << responseFile << " :: " << hRespName << "\n"
                << "       data=" << inFile << " :: " << hMeasName << "\n"
                << "       out =" << outFile << "\n";

      // Use the measured spectrum itself as prior (simple default)
      const double tol = 1e-6;
      const bool enforcePos = true;

      RunUnfolding(responseFile,
                  hRespName.Data(),
                  inFile.Data(),
                  hMeasName.Data(),
                  outFile.Data(),
                  inFile.Data(),
                  hMeasName.Data(),
                  EmaxMeas_keV,
                  /*Bayes*/ maxIter, tol, enforcePos, verbose,
                  /*Gold */ maxIter, tol, enforcePos, verbose,
                  /*Direct*/ enforcePos, verbose,
                  /*scaling*/ 1.0, -1.0, true,
                  /*toys*/ nToys, 12345 + 1000*ang + nu);
    }
  }

  std::cout << "[INFO] Done.\n";
}
