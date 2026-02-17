// ROOT
#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TCanvas.h"
#include "TString.h"
#include "TSystem.h"   // gSystem
#include "Rtypes.h"    // Int_t, Double_t, Long64_t

// STL
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// ======================================================================
//  Multiplicity-dependent detection efficiency + mean emitted energy
//  Definition (as requested):
//    eff(m) = N_events( nDetected_inGate == m AND nEmitted == m ) / N_events( nEmitted == m )
//  where nDetected_inGate is computed from NeutronPrimaries with:
//   - de-doubling by (eventID, trackID)
//   - keep the latest detection time per neutron (max detectTime_ns) with ring>0
//   - apply per-ring deadtime inside the gate
//  Mean emitted energy for multiplicity m:
//    <E_emit>(m) = (sum of Eemit over all emitted neutrons in events with nEmitted=m) / (total emitted neutrons in those events)
// ======================================================================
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

  // ----------------- Events branches -----------------
  Int_t    EventID = 0;
  Int_t    NNeutronsEmitted = 0;
  Double_t nDetected_evt = 0.0; // stored as double in ntuple (global detected counter)

  tEvents->SetBranchAddress("EventID", &EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &NNeutronsEmitted);
  if (tEvents->GetBranch("nDetected")) {
    tEvents->SetBranchAddress("nDetected", &nDetected_evt);
  }

  const Long64_t totEvents = tEvents->GetEntries();

  // Build a map eventID -> emitted multiplicity (from Events tree)
  std::map<int,int> emittedByEvt;
  int maxMultInFile = 0;
  for (Long64_t i=0; i<totEvents; ++i) {
    tEvents->GetEntry(i);
    emittedByEvt[EventID] = (int)NNeutronsEmitted;
    if (NNeutronsEmitted > maxMultInFile) maxMultInFile = (int)NNeutronsEmitted;
  }

  // ----------------- Primaries branches -----------------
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

  // ----------------- De-doubling structures -----------------
  struct NeutronRec {
    bool   hasEmit = false;
    double Eemit   = 0.0;

    bool   hasDet  = false;
    int    ringDet = 0;
    double tDet    = -1.0; // keep latest detection time (max)
  };

  std::map<int, std::map<int, NeutronRec>> recByEvt; // event -> track -> rec

  const Long64_t nPrim = tPrim->GetEntries();
  for (Long64_t i=0; i<nPrim; ++i) {
    tPrim->GetEntry(i);

    auto &byTrack = recByEvt[np_eventID];
    auto &rec = byTrack[np_trackID];

    // emitted info
    if (!rec.hasEmit) {
      rec.hasEmit = true;
      rec.Eemit   = np_Eemit_MeV;
    }

    // detected info: keep latest detection time
    if (np_ring > 0 && np_ring <= 4 && np_detectTime_ns >= 0.0) {
      if (!rec.hasDet || np_detectTime_ns > rec.tDet) {
        rec.hasDet  = true;
        rec.ringDet = np_ring;
        rec.tDet    = np_detectTime_ns;
      }
    }
  }

  // ----------------- Accumulators per multiplicity -----------------
  const int maxM = std::max(1, std::min(maxMultToShow, maxMultInFile));
  std::vector<long long> denEvt(maxM+1, 0);
  std::vector<long long> numEvt(maxM+1, 0);
  std::vector<double>    sumEemit(maxM+1, 0.0);
  std::vector<long long> sumNemit(maxM+1, 0);

  // Event loop based on emittedByEvt (so we include events even if Primaries is empty)
  for (const auto& kv : emittedByEvt) {
    const int evtID = kv.first;
    const int mEm   = kv.second;
    if (mEm < 0) continue;
    if (mEm > maxM) continue;

    denEvt[mEm]++;

    // Compute detected multiplicity in gate (after per-ring deadtime)
    int nDetGateAfterDT = 0;

    std::array<std::vector<double>,4> ringTimes; // ns

    auto itEvt = recByEvt.find(evtID);
    if (itEvt != recByEvt.end()) {
      const auto& byTrack = itEvt->second;

      // accumulate energies (emitted) for mean energy per neutron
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

    // Apply deadtime independently per ring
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

  // ----------------- Build histos -----------------
  auto* hEff = new TH1D("hEff_mult", "Efficiency vs emitted multiplicity;Emitted multiplicity m;Efficiency", maxM, 0.5, maxM+0.5);
  auto* hMeanE = new TH1D("hMeanEemit_mult", "Mean emitted neutron energy vs multiplicity;Emitted multiplicity m;<E_{emit}> [MeV]", maxM, 0.5, maxM+0.5);

  for (int m=0; m<=maxM; ++m) {
    if (denEvt[m] <= 0) continue;
    const double eff = (double)numEvt[m] / (double)denEvt[m];
    const double err = std::sqrt(eff*(1.0-eff)/(double)denEvt[m]);
    hEff->SetBinContent(m, eff);
    hEff->SetBinError(m, err);

    if (sumNemit[m] > 0) {
      hMeanE->SetBinContent(m, sumEemit[m] / (double)sumNemit[m]);
    }
  }

  // ----------------- Print table -----------------
  std::cout << "\n=== Multiplicity-dependent efficiency (gate=" << tGate_ns << " ns, deadtime=" << deadtime_ns << " ns) ===\n";
  std::cout << "m\tDen(events)\tNum(events)\tEff\tErr\t<Eemit>[MeV]\n";
  for (int m=0; m<=maxM; ++m) {
    if (denEvt[m] <= 0) continue;
    const double eff = (double)numEvt[m] / (double)denEvt[m];
    const double err = std::sqrt(eff*(1.0-eff)/(double)denEvt[m]);
    const double meanE = (sumNemit[m]>0) ? (sumEemit[m]/(double)sumNemit[m]) : 0.0;
    std::cout << m << "\t" << denEvt[m] << "\t\t" << numEvt[m] << "\t\t" << eff << "\t" << err << "\t" << meanE << "\n";
  }

  // ----------------- Save outputs -----------------
  TString base = TString(gSystem->BaseName(infile));
  base.ReplaceAll(".root", "");
  const TString outRoot = Form("%s_%s.root", base.Data(), outTag);

  std::unique_ptr<TFile> fout(TFile::Open(outRoot, "RECREATE"));
  if (fout && !fout->IsZombie()) {
    hEff->Write();
    hMeanE->Write();

    // Also save a small summary tree
    auto* t = new TTree("MultEffSummary", "Multiplicity efficiency summary");
    Int_t out_m = 0;
    Long64_t out_den = 0;
    Long64_t out_num = 0;
    Double_t out_eff = 0.0;
    Double_t out_err = 0.0;
    Double_t out_meanE = 0.0;

    t->Branch("m", &out_m, "m/I");
    t->Branch("denEvents", &out_den, "denEvents/L");
    t->Branch("numEvents", &out_num, "numEvents/L");
    t->Branch("eff", &out_eff, "eff/D");
    t->Branch("err", &out_err, "err/D");
    t->Branch("meanEemit_MeV", &out_meanE, "meanEemit_MeV/D");

    for (int m=0; m<=maxM; ++m) {
      if (denEvt[m] <= 0) continue;
      out_m = m;
      out_den = denEvt[m];
      out_num = numEvt[m];
      out_eff = (double)numEvt[m] / (double)denEvt[m];
      out_err = std::sqrt(out_eff*(1.0-out_eff)/(double)denEvt[m]);
      out_meanE = (sumNemit[m]>0) ? (sumEemit[m]/(double)sumNemit[m]) : 0.0;
      t->Fill();
    }

    t->Write();
    fout->Close();
  }

  // Canvases
  auto* c1 = new TCanvas("cEffMult", "Efficiency vs multiplicity", 900, 600);
  hEff->SetMinimum(0.0);
  hEff->SetMaximum(1.05);
  hEff->Draw("E1");
  c1->SaveAs(Form("%s_%s_eff.png", base.Data(), outTag));

  auto* c2 = new TCanvas("cMeanEMult", "Mean emitted energy vs multiplicity", 900, 600);
  hMeanE->Draw("HIST");
  c2->SaveAs(Form("%s_%s_meanE.png", base.Data(), outTag));

  std::cout << "\nSaved ROOT: " << outRoot << "\n";
  std::cout << "Saved PNG : " << base << "_" << outTag << "_eff.png and _meanE.png\n";
}

// Wrapper list
void plotTetraMultiplicityEfficiencyFromList(const char* listfile,
                                            double default_tGate_ns = 150000.0,
                                            double default_deadtime_ns = 480.0,
                                            int    maxMultToShow = 20,
                                            const char* outTag = "multEff")
{
  auto ReadFileList = [](const char* path) -> std::vector<std::string> {
    std::vector<std::string> out;
    if (!path || !*path) return out;

    std::ifstream in(path);
    if (!in) {
      std::cerr << "Cannot open list file: " << path << "\n";
      return out;
    }

    auto trim = [](std::string s) {
      const auto notSpace = [](unsigned char c) { return !std::isspace(c); };
      s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
      s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
      return s;
    };

    std::string line;
    while (std::getline(in, line)) {
      line = trim(line);
      if (line.empty()) continue;
      if (line[0] == '#') continue;
      out.push_back(line);
    }
    return out;
  };

  std::vector<std::string> files = ReadFileList(listfile);
  if (files.empty()) return;

  for (size_t i=0; i<files.size(); ++i) {
    const std::string& path = files[i];
    std::cout << "--------------------------------------------------\n";
    std::cout << "File " << (i+1) << "/" << files.size() << " : " << path << "\n";
    plotTetraMultiplicityEfficiency(path.c_str(), default_tGate_ns, default_deadtime_ns, maxMultToShow, outTag);
  }
}