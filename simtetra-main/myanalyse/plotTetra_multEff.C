// plotTetra_multEff.C
// Compute multiplicity-dependent detection efficiency and mean emitted neutron energy.
// Definition:
//   eff(m) = N_events( nDetected_inGate == m AND nEmitted == m ) / N_events( nEmitted == m )
// nDetected_inGate is computed from NeutronPrimaries with:
//   - de-doubling by (eventID, trackID)
//   - keep the latest detection time per neutron (max detectTime_ns) with ring>0
//   - apply per-ring deadtime inside the gate
// Mean emitted energy for multiplicity m:
//   <E_emit>(m) = (sum of Eemit over all emitted neutrons in events with nEmitted=m) / (total emitted neutrons in those events)
//
// Usage:
//   root -l
//   .L plotTetra_multEff.C+
//   plotTetraMultiplicityEfficiency("FTFP_cf252_neutron_primarygenerator_1M_run0GATED.root", 150000, 480, 20);

#include <TFile.h>
#include <TTree.h>
#include <TCanvas.h>
#include <TH1.h>
#include <TSystem.h>

#include <map>
#include <vector>
#include <array>
#include <algorithm>
#include <iostream>
#include <memory>
#include <cmath>
#include <string>
#include <fstream>
#include <sstream>

static inline std::string TrimStr(const std::string& s) {
  const char* ws = " \t\r\n";
  size_t b = s.find_first_not_of(ws);
  if (b == std::string::npos) return "";
  size_t e = s.find_last_not_of(ws);
  return s.substr(b, e - b + 1);
}

static std::vector<std::string> ReadFileList(const char* listfile) {
  std::vector<std::string> files;
  std::ifstream fin(listfile);
  if (!fin.is_open()) {
    std::cerr << "Cannot open list file: " << listfile << "\n";
    return files;
  }
  std::string line;
  while (std::getline(fin, line)) {
    std::string s = TrimStr(line);
    if (s.empty()) continue;
    if (s[0] == '#') continue;
    if (s.size() > 1 && s[0] == '/' && s[1] == '/') continue;
    std::istringstream iss(s);
    std::string path;
    if (!(iss >> path)) continue;
    files.push_back(path);
  }
  return files;
}

void plotTetraMultiplicityEfficiency(const char* infile = "output_neutron_run01_smeared.root",
                                    double tGate_ns = 150000.0,
                                    double deadtime_ns = 480.0,
                                    int    maxMultToShow = 20,
                                    const char* outTag = "multEff")
{
  std::unique_ptr<TFile> f(TFile::Open(infile, "READ"));
  if (!f || f->IsZombie()) {
    std::cerr << "Cannot open file: " << infile << "\n";
    return;
  }

  auto* tEvents = dynamic_cast<TTree*>(f->Get("Events"));
  auto* tPrim   = dynamic_cast<TTree*>(f->Get("NeutronPrimaries"));

  if (!tEvents) {
    std::cerr << "Missing tree 'Events' in file\n";
    return;
  }
  if (!tPrim) {
    std::cerr << "Missing tree 'NeutronPrimaries' in file (needed for gate multiplicity)\n";
    return;
  }

  // Events branches
  Int_t    EventID = 0;
  Int_t    NNeutronsEmitted = 0;
  tEvents->SetBranchAddress("EventID", &EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &NNeutronsEmitted);

  const Long64_t totEvents = tEvents->GetEntries();

  std::map<int,int> emittedByEvt;
  int maxMultInFile = 0;
  for (Long64_t i=0; i<totEvents; ++i) {
    tEvents->GetEntry(i);
    emittedByEvt[EventID] = (int)NNeutronsEmitted;
    if (NNeutronsEmitted > maxMultInFile) maxMultInFile = (int)NNeutronsEmitted;
  }

  // NeutronPrimaries branches
  Int_t    np_eventID       = 0;
  Int_t    np_trackID       = 0;
  Double_t np_Eemit_MeV     = 0.0;
  Int_t    np_ring          = 0;
  Double_t np_detectTime_ns = -1.0;

  tPrim->SetBranchAddress("eventID",       &np_eventID);
  tPrim->SetBranchAddress("trackID",       &np_trackID);
  tPrim->SetBranchAddress("Eemit_MeV",     &np_Eemit_MeV);
  tPrim->SetBranchAddress("ring",          &np_ring);
  tPrim->SetBranchAddress("detectTime_ns", &np_detectTime_ns);

  struct NeutronRec {
    bool   hasEmit = false;
    double Eemit   = 0.0;
    bool   hasDet  = false;
    int    ringDet = 0;
    double tDet    = -1.0; // keep latest detection time (max)
  };

  std::map<int, std::map<int, NeutronRec>> recByEvt;

  const Long64_t nPrim = tPrim->GetEntries();
  for (Long64_t i=0; i<nPrim; ++i) {
    tPrim->GetEntry(i);

    auto &byTrack = recByEvt[np_eventID];
    auto &rec = byTrack[np_trackID];

    if (!rec.hasEmit) {
      rec.hasEmit = true;
      rec.Eemit   = np_Eemit_MeV;
    }

    if (np_ring > 0 && np_ring <= 4 && np_detectTime_ns >= 0.0) {
      if (!rec.hasDet || np_detectTime_ns > rec.tDet) {
        rec.hasDet  = true;
        rec.ringDet = np_ring;
        rec.tDet    = np_detectTime_ns;
      }
    }
  }

  const int maxM = std::max(1, std::min(maxMultToShow, maxMultInFile));
  std::vector<long long> denEvt(maxM+1, 0);
  std::vector<long long> numEvt(maxM+1, 0);
  std::vector<double>    sumEemit(maxM+1, 0.0);
  std::vector<long long> sumNemit(maxM+1, 0);

  for (const auto& kv : emittedByEvt) {
    const int evtID = kv.first;
    const int mEm   = kv.second;
    if (mEm < 0 || mEm > maxM) continue;

    denEvt[mEm]++;

    int nDetGateAfterDT = 0;
    std::array<std::vector<double>,4> ringTimes;

    auto itEvt = recByEvt.find(evtID);
    if (itEvt != recByEvt.end()) {
      const auto& byTrack = itEvt->second;
      for (const auto& kt : byTrack) {
        const NeutronRec& r = kt.second;
        if (r.hasEmit) {
          sumEemit[mEm] += r.Eemit;
          sumNemit[mEm] += 1;
        }
        if (r.hasDet && r.tDet >= 0.0 && r.tDet <= tGate_ns && r.ringDet>=1 && r.ringDet<=4) {
          ringTimes[r.ringDet-1].push_back(r.tDet);
        }
      }
    }

    for (int ir=0; ir<4; ++ir) {
      auto& v = ringTimes[ir];
      if (v.empty()) continue;
      std::sort(v.begin(), v.end());
      double lastAccepted = -1e99;
      for (double t : v) {
        if (lastAccepted < -1e90 || (t - lastAccepted) >= deadtime_ns) {
          nDetGateAfterDT++;
          lastAccepted = t;
        }
      }
    }

    if (nDetGateAfterDT == mEm) numEvt[mEm]++;
  }

  auto* hEff = new TH1D("hEff_mult", "Efficiency vs emitted multiplicity;Emitted multiplicity m;Efficiency", maxM, 0.5, maxM+0.5);
  auto* hMeanE = new TH1D("hMeanEemit_mult", "Mean emitted neutron energy vs multiplicity;Emitted multiplicity m;<E_{emit}> [MeV]", maxM, 0.5, maxM+0.5);

  for (int m=0; m<=maxM; ++m) {
    if (denEvt[m] <= 0) continue;
    const double eff = (double)numEvt[m] / (double)denEvt[m];
    const double err = std::sqrt(eff*(1.0-eff)/(double)denEvt[m]);
    hEff->SetBinContent(m, eff);
    hEff->SetBinError(m, err);
    if (sumNemit[m] > 0) hMeanE->SetBinContent(m, sumEemit[m]/(double)sumNemit[m]);
  }

  std::cout << "\n=== Multiplicity-dependent efficiency (gate=" << tGate_ns << " ns, deadtime=" << deadtime_ns << " ns) ===\n";
  std::cout << "m\tDen(events)\tNum(events)\tEff\tErr\t<Eemit>[MeV]\n";
  for (int m=0; m<=maxM; ++m) {
    if (denEvt[m] <= 0) continue;
    const double eff = (double)numEvt[m] / (double)denEvt[m];
    const double err = std::sqrt(eff*(1.0-eff)/(double)denEvt[m]);
    const double meanE = (sumNemit[m]>0) ? (sumEemit[m]/(double)sumNemit[m]) : 0.0;
    std::cout << m << "\t" << denEvt[m] << "\t\t" << numEvt[m] << "\t\t" << eff << "\t" << err << "\t" << meanE << "\n";
  }

  TString base = TString(gSystem->BaseName(infile));
  base.ReplaceAll(".root", "");
  const TString outRoot = Form("%s_%s.root", base.Data(), outTag);

  std::unique_ptr<TFile> fout(TFile::Open(outRoot, "RECREATE"));
  if (fout && !fout->IsZombie()) {
    hEff->Write();
    hMeanE->Write();
    fout->Close();
  }

  auto* c1 = new TCanvas("cEffMult", "Efficiency vs multiplicity", 900, 600);
  hEff->SetMinimum(0.0);
  hEff->SetMaximum(1.05);
  hEff->Draw("E1");
  c1->SaveAs(Form("%s_%s_eff.png", base.Data(), outTag));

  auto* c2 = new TCanvas("cMeanEMult", "Mean emitted energy vs multiplicity", 900, 600);
  hMeanE->Draw("HIST");
  c2->SaveAs(Form("%s_%s_meanE.png", base.Data(), outTag));

  std::cout << "\nSaved ROOT: " << outRoot << "\n";
}

void plotTetraMultiplicityEfficiencyFromList(const char* listfile,
                                            double default_tGate_ns = 150000.0,
                                            double default_deadtime_ns = 480.0,
                                            int    maxMultToShow = 20,
                                            const char* outTag = "multEff")
{
  std::vector<std::string> files = ReadFileList(listfile);
  if (files.empty()) return;
  for (size_t i=0; i<files.size(); ++i) {
    const std::string& path = files[i];
    std::cout << "--------------------------------------------------\n";
    std::cout << "File " << (i+1) << "/" << files.size() << " : " << path << "\n";
    plotTetraMultiplicityEfficiency(path.c_str(), default_tGate_ns, default_deadtime_ns, maxMultToShow, outTag);
  }
}
