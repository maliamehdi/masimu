#include <TFile.h>
#include <TH1.h>
#include <TKey.h>
#include <TString.h>
#include <TAxis.h>
#include <iostream>
#include <vector>
#include <regex>
#include <fstream>
#include <map>

using namespace std;

// ---------- Helper : récupérer edges ----------
static vector<double> GetEdgesFromHist(const TH1* h) {
  vector<double> edges;
  if (!h) return edges;

  const TAxis* ax = h->GetXaxis();
  int nb = ax->GetNbins();

  if (ax->GetXbins() && ax->GetXbins()->GetSize() > 0) {
    const double* arr = ax->GetXbins()->GetArray();
    edges.assign(arr, arr + nb + 1);
  } else {
    double xmin = ax->GetXmin();
    double xmax = ax->GetXmax();
    double step = (xmax - xmin) / nb;
    edges.reserve(nb + 1);
    for (int i = 0; i <= nb; i++) edges.push_back(xmin + i * step);
  }
  return edges;
}

// ---------- Macro principale ----------
int BuildRes11keVMultiplicitySpectra(const char* infile,
                                    const char* outfile = "Res11keV_Multiplicity.root")
{
  // ---- Nombre de fissions par détecteur (normalisation "par fission") ----
  std::map<int, double> Nvalid = {
    {130, 1826872506.0},
    {262, 1826872506.0},
    {278, 1826872506.0},
    {305, 1662874083.0}
  };
  const double Ndefault = 1926594396.0;

  TFile *fin = TFile::Open(infile, "READ");
  if (!fin || fin->IsZombie()) {
    cout << "ERROR: cannot open " << infile << endl;
    return 0;
  }

  TH1* hMult = (TH1*)fin->Get("sum_RingMultiplicity");
  if (!hMult) {
    cout << "ERROR: sum_RingMultiplicity not found" << endl;
    fin->Close();
    return 0;
  }

  int kMax = hMult->GetNbinsX() - 1;

  // ====== Sauvegarde Nk ======
  TH1F *hNk = new TH1F("Nk_multiplicity","Multiplicity counts (from sum_RingMultiplicity)",
                      kMax+1, -0.5, kMax+0.5);

  ofstream txtNk("Nk_values.txt");
  txtNk << "# k  Nk (counts)\n";
  for (int k=0; k<=kMax; k++) {
    double Nk = hMult->GetBinContent(hMult->GetXaxis()->FindBin(k));
    hNk->SetBinContent(k+1, Nk);
    txtNk << k << " " << Nk << "\n";
  }
  txtNk.close();

  // ====== récupérer templates Res11keV ======
  vector<int> parisIDs;
  regex re("sum_Res11keVGamma_PARIS(\\d+)");

  TIter next(fin->GetListOfKeys());
  while (TObject* keyObj = next()) {
    TKey* key = dynamic_cast<TKey*>(keyObj);
    if (!key) continue;
    string name = key->GetName();
    smatch m;
    if (regex_match(name, m, re)) parisIDs.push_back(stoi(m[1]));
  }

  if (parisIDs.empty()) {
    cout << "No Res11 templates found" << endl;
    fin->Close();
    return 0;
  }

  TFile *fout = TFile::Open(outfile, "RECREATE");
  if (!fout || fout->IsZombie()) {
    cout << "ERROR: cannot create " << outfile << endl;
    fin->Close();
    return 0;
  }

  fout->cd();
  hNk->Write();

  // écrire aussi un petit texte des Nfiss utilisés
  ofstream txtNf("Nfiss_perDet.txt");
  txtNf << "# PARISid  Nfiss_used\n";

  // ====== boucle détecteurs ======
  for (int id : parisIDs) {

    // Nfiss pour ce détecteur (fallback Ndefault)
    double Nfiss = Ndefault;
    auto itN = Nvalid.find(id);
    if (itN != Nvalid.end()) Nfiss = itN->second;

    txtNf << id << " " << Nfiss << "\n";

    TH1* templ = (TH1*)fin->Get(Form("sum_Res11keVGamma_PARIS%d", id));
    if (!templ) {
      cout << "[WARN] Missing template sum_Res11keVGamma_PARIS" << id << " -> skip det\n";
      continue;
    }

    vector<double> edges = GetEdgesFromHist(templ);
    int nbNew = (int)edges.size() - 1;
    if (nbNew <= 0) {
      cout << "[WARN] Bad edges for PARIS" << id << "\n";
      continue;
    }

    // ====== boucle multiplicité ======
    for (int k=0; k<=kMax; k++) {

      TString name = Form("sum_%dNeutronMultiplicityGammaspectrumPARIS%d", k, id);
      TH1* h = (TH1*)fin->Get(name);
      if (!h) continue;

      h->Sumw2();

      // 1) rebinned raw
      TString rebname = Form("Res11keV_sum_%dNeutronMultiplicityGammaspectrumPARIS%d", k, id);
      TH1* hreb = h->Rebin(nbNew, rebname, edges.data());
      if (!hreb) continue;
      hreb->Sumw2();

      // 2) normalized by Nk (per-event in class k)
      double Nk = hMult->GetBinContent(hMult->GetXaxis()->FindBin(k));
      TString normNkName = Form("Res11keV_normByNk_sum_%dNeutronMultiplicityGammaspectrumPARIS%d", k, id);
      TH1* h_normNk = (TH1*)hreb->Clone(normNkName);
      h_normNk->Sumw2();
      if (Nk > 0) h_normNk->Scale(1.0 / Nk);

      // 3) normalized by fission only (per fission, class k contribution)
      TString normFName = Form("Res11keV_normByFission_sum_%dNeutronMultiplicityGammaspectrumPARIS%d", k, id);
      TH1* h_normF = (TH1*)hreb->Clone(normFName);
      h_normF->Sumw2();
      if (Nfiss > 0) h_normF->Scale(1.0 / Nfiss);

      // 4) normalized by fission AND Nk (as requested)
      // Note: only physically meaningful if Nk is a fraction/probability, not a raw count.
      TString normFNkName = Form("Res11keV_normByFissionAndNk_sum_%dNeutronMultiplicityGammaspectrumPARIS%d", k, id);
      TH1* h_normFNk = (TH1*)hreb->Clone(normFNkName);
      h_normFNk->Sumw2();
      if (Nfiss > 0 && Nk > 0) h_normFNk->Scale(1.0 / (Nfiss * Nk));

      // Debug (optional): check integrals conservation
      // cout << "PARIS" << id << " k=" << k
      //      << " oldInt=" << h->Integral()
      //      << " newInt=" << hreb->Integral() << "\n";

      fout->cd();
      hreb->Write();
      h_normNk->Write();
      h_normF->Write();
      h_normFNk->Write();

      delete h_normNk;
      delete h_normF;
      delete h_normFNk;
      // hreb appartient au fichier (répertoire courant) -> on ne delete pas forcément,
      // mais ici c’est OK car ROOT écrit lors du Write(); pour éviter ambiguïté :
      delete hreb;
    }
  }

  txtNf.close();
  fout->Close();
  fin->Close();

  cout << "DONE ✔ wrote " << outfile << ", Nk_values.txt, Nfiss_perDet.txt" << endl;
  return 1;
}