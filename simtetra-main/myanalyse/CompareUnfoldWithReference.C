// CompareUnfoldWithReference.C
//
// Macro ROOT pour comparer :
//   - hUnfold_Bayes_perFission       (depuis UnfoldCompare_*.root)
//   - hUnfold_Direct                 (rescalé "per fission" ici)
//   - spectre de référence importé depuis un fichier texte/CSV
//     contenant 3 colonnes : Energy(MeV), Value, Uncertainty.
//
// Usage typique dans ROOT :
//   .L CompareUnfoldWithReference.C+
//   CompareUnfoldWithReference("UnfoldCompare_PARIS50.root",
//                              "hUnfold_Bayes_perFission",
//                              "hUnfold_Direct",
//                              2.882315e9,
//                              "Cf252_LaCl3_ref.csv",
//                              true,   // refInMeV
//                              "Cf252_Compare_PARIS50");
//
// ----------------------------------------------------------------------

#include <TFile.h>
#include <TH1.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TGraphErrors.h>
#include <TString.h>
#include <TStyle.h>
#include <TSystem.h>

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <cmath>

static TString EscapeForCString_(const char* s)
{
  TString out = (s ? s : "");
  out.ReplaceAll("\\", "\\\\");
  out.ReplaceAll("\"", "\\\"");
  return out;
}

static TString MakeSafeRootName(const char* s, const char* fallback)
{
  TString out = (s && s[0] != '\0') ? gSystem->BaseName(s) : (fallback ? fallback : "obj");
  if (out.IsNull()) out = (fallback ? fallback : "obj");

  for (int i = 0; i < out.Length(); ++i) {
    const unsigned char c = (unsigned char)out[i];
    if (!(std::isalnum(c) || c == '_')) out[i] = '_';
  }
  return out;
}

void CompareUnfoldWithReference(const char* unfoldFile   = "seuil80keV_PARIS110_properties_Bayes.root",
                                const char* hBayesName   = "final_spectrum_per_fission_per_MeV",
                                const char* hDirectName  = "final_spectrum_per_fission_per_MeV",
                                double nFissionsDirect   = 1.,
                                const char* refFile      = "252Cf_PFG_ref.txt",
                                bool refEnergyInMeV      = true,
                                const char* outPrefix    = "Cf252_Compare_seuil80_PARIS110")
{
  const TString tag = MakeSafeRootName(outPrefix, "CompareUnfold");

  // ------------------ 1) Ouvrir le fichier ROOT d’unfolding ------------------
  TFile* fUnfold = TFile::Open(unfoldFile, "READ");
  if (!fUnfold || fUnfold->IsZombie()) {
    std::cerr << "[ERROR] Cannot open unfolding file: " << unfoldFile << std::endl;
    return;
  }

  // Histogramme Bayes (déjà "per fission" dans RunUnfolding)
  TH1D* hBayes = dynamic_cast<TH1D*>(fUnfold->Get(hBayesName));
  if (!hBayes) {
    std::cerr << "[WARN] '" << hBayesName
              << "' not found in " << unfoldFile
              << ". Trying fallback 'hUnfold_Bayes'..." << std::endl;
    hBayes = dynamic_cast<TH1D*>(fUnfold->Get("hUnfold_Bayes"));
  }
  if (!hBayes) {
    std::cerr << "[ERROR] No Bayesian unfolded histogram found." << std::endl;
    fUnfold->Close();
    return;
  }

  // Histogramme Direct (optionnel) :
  // - si hDirectName est vide/null, on ne trace que le 1er spectre + référence.
  // - sinon, on le charge et on peut éventuellement le rescaler /fission.
  const bool doDirect = (hDirectName && hDirectName[0] != '\0' && std::string(hDirectName) != "NONE");
  TH1D* hDirect = nullptr;
  if (doDirect) {
    hDirect = dynamic_cast<TH1D*>(fUnfold->Get(hDirectName));
    if (!hDirect) {
      std::cerr << "[ERROR] '" << hDirectName << "' not found in " << unfoldFile << std::endl;
      fUnfold->Close();
      return;
    }
  }

  // Clones détachés du fichier
  TH1D* hBayesClone = (TH1D*)hBayes->Clone(TString::Format("hUnfold_Bayes_perFission_clone_%s", tag.Data()));
  hBayesClone->SetDirectory(nullptr);

  TH1D* hDirectPerFission = nullptr;
  if (doDirect) {
    hDirectPerFission = (TH1D*)hDirect->Clone(TString::Format("hUnfold_Direct_perFission_%s", tag.Data()));
    hDirectPerFission->SetDirectory(nullptr);
    if (nFissionsDirect > 0.0) {
      hDirectPerFission->Scale(1.0 / nFissionsDirect);
    } else {
      std::cerr << "[WARN] nFissionsDirect <= 0, no scaling applied to Direct spectrum." << std::endl;
    }
  }

  std::cout << "[INFO] Loaded unfolded spectra from " << unfoldFile << std::endl;

  // ------------------ 2) Lire le fichier de référence (CSV / texte) ------------------
  std::ifstream fin(refFile);
  if (!fin.is_open()) {
    std::cerr << "[ERROR] Cannot open reference file: " << refFile << std::endl;
    fUnfold->Close();
    return;
  }

  std::vector<double> vx, vy, vex, vey;

  std::string line;
  bool firstLine = true;

  while (std::getline(fin, line)) {
    if (line.empty()) continue;

    // On saute la première ligne si c'est un header
    if (firstLine) {
      // Si tu veux forcer la lecture de la première ligne comme data,
      // commente la ligne suivante
      firstLine = false;
      // On peut inspecter la ligne pour voir si elle contient des lettres
      bool hasAlpha = false;
      for (char c : line) {
        if (std::isalpha((unsigned char)c)) { hasAlpha = true; break; }
      }
      if (hasAlpha) continue; // header textuel -> on le skip
    }

    std::istringstream iss(line);
    double E, val, err;
    if (!(iss >> E >> val >> err)) {
      // Si le séparateur est ';' ou ',', on peut faire un split manuel
      // mais ici on reste simple : lignes mal formées sont ignorées
      continue;
    }

    // Conversion MeV -> keV si nécessaire
    double EkeV = refEnergyInMeV ? (E * 1000.0) : E;

    vx.push_back(EkeV);
    vy.push_back(val);
    vex.push_back(0.0);   // pas d'incertitude en X
    vey.push_back(err);
  }
  fin.close();

  if (vx.empty()) {
    std::cerr << "[ERROR] No valid reference points read from " << refFile << std::endl;
    fUnfold->Close();
    return;
  }

  TGraphErrors* gRef = new TGraphErrors((int)vx.size(),
                                        vx.data(), vy.data(),
                                        vex.data(), vey.data());
  gRef->SetName("gRef_SEB347");
  gRef->SetTitle("Reference  SEB347 LaCl3 spectrum");

  // Reference points: use the smallest practical marker size and a '+' marker
  gRef->SetMarkerStyle(2);   // '+'
  gRef->SetMarkerSize(0.2);  // very small
  // Semi-transparent gray (when supported by ROOT)
  gRef->SetMarkerColorAlpha(kGray+1, 0.35);
  gRef->SetLineColorAlpha(kGray+1, 0.35);

  std::cout << "[INFO] Loaded " << vx.size()
            << " reference points from " << refFile << std::endl;

  // ------------------ 3) Ajuster styles des histos ------------------
  hBayesClone->SetLineColor(kBlue+1);
  hBayesClone->SetLineWidth(2);

  if (hDirectPerFission) {
    hDirectPerFission->SetLineColor(kRed+1);
    hDirectPerFission->SetLineWidth(2);
    hDirectPerFission->SetLineStyle(2);
  }

  // On choisit une échelle Y adaptée (option logY pratique)
  gStyle->SetOptStat(0);

  TCanvas* c = new TCanvas(TString::Format("cCompare_Unfold_Ref_%s", tag.Data()),
                           "Unfolded vs Reference",
                           1000, 800);
  c->SetGrid();
  c->SetLogy(); // souvent utile pour les spectres en énergie

  // On commence par Bayes pour définir le cadre
  hBayesClone->SetTitle("Cf-252 reference PFG  spectrum;E_{true} [keV];(arb. units or per fission)");
  hBayesClone->Draw("HIST");

  // Pour être sûr que le graphe soit visible
  double ymin = hBayesClone->GetMinimum(1e-30); // ignore bins vides
  double ymax = hBayesClone->GetMaximum();
  if (hDirectPerFission && hDirectPerFission->GetMaximum() > ymax) ymax = hDirectPerFission->GetMaximum();
  // On peut aussi regarder la valeur min positive
  if (ymin <= 0) ymin = ymax*1e-6;
  hBayesClone->SetMinimum(ymin*0.5);
  hBayesClone->SetMaximum(ymax*5.0);

  // Draw reference first (under spectra), then redraw spectra on top
  gRef->Draw("P SAME");
  if (hDirectPerFission) hDirectPerFission->Draw("HIST SAME");
  hBayesClone->Draw("HIST SAME");

  // Légende
  TLegend* leg = new TLegend(0.55, 0.68, 0.88, 0.88);
  leg->SetBorderSize(0);
  leg->SetFillStyle(0);
  leg->AddEntry(hBayesClone,       "Bayesian unfolded (per fission)", "l");
  if (hDirectPerFission) leg->AddEntry(hDirectPerFission, "Direct unfolded (per fission)",   "l");
  leg->AddEntry(gRef,              "Reference data (LaCl_{3}:Ce)",    "pe");
  leg->Draw();

  // ------------------ 4) Sauvegarde ------------------
  TString base = outPrefix;
  c->SaveAs(base + ".png");
  c->SaveAs(base + ".pdf");

  // Keep a small .C macro next to outputs for reproducibility
  {
    const TString reproPath = base + "_repro.C";
    std::ofstream frepro(reproPath.Data());
    if (frepro.is_open()) {
      const TString unfoldFileEsc  = EscapeForCString_(unfoldFile);
      const TString hBayesNameEsc  = EscapeForCString_(hBayesName);
      const TString hDirectNameEsc = EscapeForCString_(hDirectName ? hDirectName : "");
      const TString refFileEsc     = EscapeForCString_(refFile);
      const TString outPrefixEsc   = EscapeForCString_(outPrefix);

      frepro << "// Auto-generated reproducibility macro\n";
      frepro << "// Usage in ROOT:\n";
      frepro << "//   .x " << reproPath.Data() << "\n\n";
      frepro << "void rerun_compare()\n{\n";
      frepro << "  gROOT->ProcessLine(\".L CompareUnfoldWithReference.C+\");\n";
      frepro << "  CompareUnfoldWithReference(\"" << unfoldFileEsc.Data() << "\",\n";
      frepro << "                            \"" << hBayesNameEsc.Data() << "\",\n";
      frepro << "                            \"" << hDirectNameEsc.Data() << "\",\n";
      frepro << "                            " << nFissionsDirect << ",\n";
      frepro << "                            \"" << refFileEsc.Data() << "\",\n";
      frepro << "                            " << (refEnergyInMeV ? "true" : "false") << ",\n";
      frepro << "                            \"" << outPrefixEsc.Data() << "\");\n";
      frepro << "}\n";
      frepro.close();
      std::cout << "[INFO] Repro macro written: " << reproPath << std::endl;
    } else {
      std::cerr << "[WARN] Could not write repro macro: " << reproPath << std::endl;
    }
  }

  std::cout << "[INFO] Comparison plot saved as: "
            << base << ".png/.pdf" << std::endl;

  // Optionnel : sauver aussi dans un ROOT
  TFile* fOut = TFile::Open((base + ".root").Data(), "RECREATE");
  if (fOut && !fOut->IsZombie()) {
    fOut->cd();
    hBayesClone->Write("hUnfold_Bayes_perFission");
    if (hDirectPerFission) hDirectPerFission->Write("hUnfold_Direct_perFission");
    gRef->Write("gRef_LaCl3");
    fOut->Close();
    std::cout << "[INFO] ROOT file written: " << base << ".root" << std::endl;
  }

  fUnfold->Close();

  if (hDirectPerFission) delete hDirectPerFission;
}

// ----------------------------------------------------------------------
// Scan helper: loop over all standard PARIS detectors and call
// CompareUnfoldWithReference() for each existing file.
//
// Typical usage:
//   .L CompareUnfoldWithReference.C+
//   CompareUnfoldWithReference_ScanPARIS(".",
//                                       "plus_seuil80keV_RespSys3_UnfoldCompare_PARIS%d.root",
//                                       "hUnfold_Bayes_perFission",
//                                       "hUnfold_Direct",
//                                       1.0,
//                                       "252Cf_PFG_ref.txt",
//                                       true,
//                                       "compare_unfold",
//                                       "Cf252_Compare_plus_seuil80_RespSys3");
// ----------------------------------------------------------------------
void CompareUnfoldWithReference_ScanPARIS(const char* inputDir      = ".",
                                         const char* unfoldFileFmt = "plus_RespSys3_PARIS%d_SpectrumProperties_Bayes.root",
                                         const char* hBayesName    = "final_spectrum_per_fission_per_MeV",
                                         const char* hDirectName   = "",
                                         double nFissionsDirect    = 1.0,
                                         const char* refFile       = "252Cf_PFG_ref.txt",
                                         bool refEnergyInMeV       = true,
                                         const char* outDir        = "compare_unfold",
                                         const char* outPrefixBase = "Cf252_Compare")
{
  const int parisAngles[] = {50, 70, 90, 110, 130, 235, 262, 278, 305};
  const int nParis = (int)(sizeof(parisAngles) / sizeof(parisAngles[0]));

  const TString in = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  const TString od = (outDir && outDir[0] != '\0') ? outDir : "compare_unfold";
  gSystem->mkdir(od.Data(), true);

  for (int i = 0; i < nParis; ++i) {
    const int paris = parisAngles[i];

    TString fpath = TString::Format(unfoldFileFmt, paris);
    if (!fpath.BeginsWith("/") && !in.EqualTo(".")) {
      fpath = in + "/" + fpath;
    }

    if (gSystem->AccessPathName(fpath.Data())) {
      std::cerr << "[INFO] Missing file -> skip: " << fpath << std::endl;
      continue;
    }

    TString outPref = TString::Format("%s/%s_PARIS%d", od.Data(), outPrefixBase ? outPrefixBase : "Compare", paris);

    std::cout << "[INFO] PARIS" << paris << " -> " << fpath << std::endl;
    CompareUnfoldWithReference(fpath.Data(),
                              hBayesName,
                              hDirectName,
                              nFissionsDirect,
                              refFile,
                              refEnergyInMeV,
                              outPref.Data());
  }

  std::cout << "[OK] Done. Outputs written to: " << od << std::endl;
}

// ----------------------------------------------------------------------
// Scan helper (PARIS x Methods) for SpectrumProperties outputs.
//
// Typical usage:
//   .L CompareUnfoldWithReference.C+
//   CompareUnfoldWithReference_ScanPARIS_AllMethods(".");
//
// Expects files like:
//   plus_RespSys3_PARIS70_SpectrumProperties_Bayes.root
//   plus_RespSys3_PARIS70_SpectrumProperties_Gold.root
//   ...
// ----------------------------------------------------------------------
void CompareUnfoldWithReference_ScanPARIS_AllMethods(const char* inputDir      = "perMeVperFission_cathodefilter/cathodefilter_20260311_114635",
                                                    const char* unfoldFileFmt = "cathodefilter_PARIS%d_SpectrumProperties_%s.root", //plus
                                                    const char* histName      = "final_spectrum_per_fission_per_MeV",
                                                    const char* refFile       = "252Cf_PFG_ref.txt",
                                                    bool refEnergyInMeV       = true,
                                                    const char* outDir        = "compare_cathodefilter",
                                                    const char* outPrefixBase = "Cf252_Compare_cathodefilter")
{
  const int parisAngles[] = {50, 70, 90, 110, 130, 235, 262, 278, 305};
  const int nParis = (int)(sizeof(parisAngles) / sizeof(parisAngles[0]));

  const char* methods[] = {"Bayes", "Gold", "Direct", "Direct_THESIS"};
  const int nMethods = (int)(sizeof(methods) / sizeof(methods[0]));

  const TString in = (inputDir && inputDir[0] != '\0') ? inputDir : ".";
  const TString od = (outDir && outDir[0] != '\0') ? outDir : "compare_unfold";
  gSystem->mkdir(od.Data(), true);

  for (int im = 0; im < nMethods; ++im) {
    const char* method = methods[im];
    for (int i = 0; i < nParis; ++i) {
      const int paris = parisAngles[i];

      TString fpath = TString::Format(unfoldFileFmt, paris, method);
      if (!fpath.BeginsWith("/") && !in.EqualTo(".")) {
        fpath = in + "/" + fpath;
      }

      if (gSystem->AccessPathName(fpath.Data())) {
        std::cerr << "[INFO] Missing file -> skip: " << fpath << std::endl;
        continue;
      }

      TString outPref = TString::Format("%s/%s_PARIS%d_%s",
                                        od.Data(),
                                        outPrefixBase ? outPrefixBase : "Cf252_Compare",
                                        paris,
                                        method);

      std::cout << "[INFO] " << method << " PARIS" << paris << " -> " << fpath << std::endl;
      CompareUnfoldWithReference(fpath.Data(),
                                histName,
                                "",          // no 2nd spectrum
                                1.0,         // irrelevant (no scaling)
                                refFile,
                                refEnergyInMeV,
                                outPref.Data());
    }
  }

  std::cout << "[OK] Done. Outputs written to: " << od << std::endl;
}