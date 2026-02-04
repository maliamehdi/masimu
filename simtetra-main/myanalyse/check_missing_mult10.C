// check_missing_mult10.C
//
// But : Dans un fichier mult=10, trouver les evenements ou 9 neutrons / 10 sont detectes
// dans une fenetre temporelle (gate), et diagnostiquer le 10e neutron :
//   - detecte, mais tard (hors gate)
//   - pas detecte (et regarder si l'evenement indique des neutrons "escaped")
//
// Hypotheses basees sur le ntuple observe dans FTFP_fixed_mult_10_run0ultime.root :
//   - Tree "NeutronPrimaries" contient 1 ligne par neutron primaire (trackID unique) :
//       eventID, trackID, Eemit_MeV, ring, detectTime_ns
//     ring==0 et detectTime_ns<0 indiquent typiquement "non detecte".
//   - Tree "Events" contient des infos par event :
//       EventID, NNeutronsEmitted, nDetected, HitsRing1..4, NNeutronsEscaped, ...
//
// Usage ROOT:
//   .L check_missing_mult10.C+
//   checkMissingInMult10("FTFP_fixed_mult_10_run0ultime.root", 150000.0);
//
#include <TFile.h>
#include <TTree.h>
#include <TTreeIndex.h>
#include <TH1.h>
#include <TH2.h>
#include <TString.h>
#include <TSystem.h>

#include <vector>
#include <array>
#include <iostream>
#include <memory>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

namespace {

struct PrimLine {
  int    eventID = -1;
  int    trackID = -1;
  double Eemit   = 0.0;
  int    ring    = 0;
  double tDet    = -1.0;
};

struct EventInfo {
  int    EventID = -1;
  int    NNeutronsEmitted = 0;
  double nDetected = 0.0;
  int    HitsRing1 = 0, HitsRing2 = 0, HitsRing3 = 0, HitsRing4 = 0;
  int    NNeutronsEscaped = 0;
  double lastNeutronTime_ns = -1.0;
  bool   hasLast = false;
};

static bool LoadEventByID(TTree* tEvents, int eventID, EventInfo& out) {
  // Uses index built on EventID. Returns false if not found.
  const Long64_t entry = tEvents->GetEntryNumberWithIndex(eventID);
  if (entry < 0) return false;
  tEvents->GetEntry(entry);
  return true;
}

static int SumHits(const EventInfo& e) {
  return e.HitsRing1 + e.HitsRing2 + e.HitsRing3 + e.HitsRing4;
}

} // namespace

void checkMissingInMult10(const char* infile = "FTFP_fixed_mult_10_run0ultime.root",
                          double tGate_ns = 150000.0,
                          Long64_t maxEventsToScan = -1,
                          Long64_t maxSelectedToPrint = 50,
                          Long64_t maxSelectedToStore = -1)
{
  std::unique_ptr<TFile> f(TFile::Open(infile, "READ"));
  if (!f || f->IsZombie()) {
    std::cerr << "[ERROR] Cannot open file: " << infile << "\n";
    return;
  }

  auto* tEvents = dynamic_cast<TTree*>(f->Get("Events"));
  auto* tPrim   = dynamic_cast<TTree*>(f->Get("NeutronPrimaries"));
  if (!tEvents || !tPrim) {
    std::cerr << "[ERROR] Missing required trees: Events and/or NeutronPrimaries\n";
    return;
  }

  // --- Events branches (read via GetEntry after index lookup) ---
  EventInfo ev;
  tEvents->SetBranchAddress("EventID", &ev.EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &ev.NNeutronsEmitted);
  tEvents->SetBranchAddress("nDetected", &ev.nDetected);
  tEvents->SetBranchAddress("HitsRing1", &ev.HitsRing1);
  tEvents->SetBranchAddress("HitsRing2", &ev.HitsRing2);
  tEvents->SetBranchAddress("HitsRing3", &ev.HitsRing3);
  tEvents->SetBranchAddress("HitsRing4", &ev.HitsRing4);
  tEvents->SetBranchAddress("NNeutronsEscaped", &ev.NNeutronsEscaped);
  ev.hasLast = (tEvents->GetBranch("lastNeutronTime_ns") != nullptr);
  if (ev.hasLast) tEvents->SetBranchAddress("lastNeutronTime_ns", &ev.lastNeutronTime_ns);

  // Build index for fast EventID -> entry mapping
  std::cout << "Building index on Events.EventID...\n";
  tEvents->BuildIndex("EventID");

  // --- Primaries branches ---
  PrimLine p;
  tPrim->SetBranchAddress("eventID", &p.eventID);
  tPrim->SetBranchAddress("trackID", &p.trackID);
  tPrim->SetBranchAddress("Eemit_MeV", &p.Eemit);
  tPrim->SetBranchAddress("ring", &p.ring);
  tPrim->SetBranchAddress("detectTime_ns", &p.tDet);

  // --- Output / summary histos ---
  auto hLateTime = new TH1D("hLateTime",
                           Form("Missing neutron detected time (late-only);t_{det} [ns] (t>%.0f);Counts", tGate_ns),
                           200, tGate_ns, tGate_ns * 3.0);

  auto hEscForSelected = new TH1I("hNescaped_selected",
                                 "NNeutronsEscaped for selected events (Ndet_in_gate=9/10);N escaped;Events",
                                 11, -0.5, 10.5);

  auto hCompare_nDet = new TH2I("hCompare_nDet",
                               "Compare (NeutronPrimaries counts) vs Events.nDetected;Primaries count;Events::nDetected (rounded)",
                               21, -0.5, 20.5, 21, -0.5, 20.5);

  // --- Counters ---
  Long64_t nEventsSeen = 0;
  Long64_t nSelected = 0;
  Long64_t nLate = 0;
  Long64_t nNoDet = 0;
  Long64_t nNoDetEscPos = 0;
  Long64_t nNoDetNoEsc = 0;
  Long64_t nWeirdMultiMissing = 0;

  Long64_t nMatch_nDetected_vs_inGate = 0;
  Long64_t nMatch_nDetected_vs_any = 0;
  Long64_t nMismatch_nDetected = 0;

  // Streaming by eventID (NeutronPrimaries is sorted by eventID in this file)
  const Long64_t nPrim = tPrim->GetEntries();
  if (nPrim <= 0) {
    std::cerr << "[ERROR] NeutronPrimaries has no entries\n";
    return;
  }

  std::array<PrimLine, 64> buffer;
  int bufN = 0;
  int currentEvent = -1;

  auto processEvent = [&](int eventID, const PrimLine* lines, int nLines) {
    ++nEventsSeen;

    // Counts in gate / any from primaries
    int nEmitted = nLines; // 1 line per primary neutron
    int nDetAny = 0;
    int nDetInGate = 0;

    std::vector<int> missingTracksInGate;
    missingTracksInGate.reserve(4);

    for (int i = 0; i < nLines; ++i) {
      const bool hasDet = (lines[i].ring > 0 && lines[i].tDet >= 0.0);
      if (hasDet) {
        ++nDetAny;
        if (lines[i].tDet <= tGate_ns) ++nDetInGate;
      }
    }

    // We focus on 10 emitted (as the file name suggests), but keep it flexible.
    if (nEmitted != 10) return;

    if (nDetInGate != 9) return;

    // Identify the neutron(s) not counted in gate
    for (int i = 0; i < nLines; ++i) {
      const bool hasDet = (lines[i].ring > 0 && lines[i].tDet >= 0.0);
      const bool inGate = (hasDet && lines[i].tDet <= tGate_ns);
      if (!inGate) missingTracksInGate.push_back(i);
    }

    ++nSelected;

    // Load event-level info (escaped, nDetected, per-ring hits) only for selected events.
    EventInfo evLocal;
    if (!LoadEventByID(tEvents, eventID, evLocal)) {
      std::cerr << "[WARN] EventID " << eventID << " not found in Events tree (index lookup failed)\n";
      return;
    }

    // Compare how Events::nDetected relates to our primaries counts (hint about gate applied in sim)
    const int nDetEventsRounded = (int)std::llround(evLocal.nDetected);
    hCompare_nDet->Fill(nDetAny, nDetEventsRounded);
    if (nDetEventsRounded == nDetInGate) ++nMatch_nDetected_vs_inGate;
    else if (nDetEventsRounded == nDetAny) ++nMatch_nDetected_vs_any;
    else ++nMismatch_nDetected;

    hEscForSelected->Fill(evLocal.NNeutronsEscaped);

    // Classification of missing neutron
    if ((int)missingTracksInGate.size() != 1) {
      ++nWeirdMultiMissing;
      if (nSelected <= maxSelectedToPrint) {
        std::cout << "[WEIRD] EventID=" << eventID
                  << " emitted=" << nEmitted
                  << " detInGate=" << nDetInGate
                  << " detAny=" << nDetAny
                  << " missingCount=" << missingTracksInGate.size() << "\n";
      }
      return;
    }

    const PrimLine& miss = lines[missingTracksInGate[0]];
    const bool missHasDet = (miss.ring > 0 && miss.tDet >= 0.0);

    if (missHasDet && miss.tDet > tGate_ns) {
      ++nLate;
      hLateTime->Fill(miss.tDet);
      if (nLate <= maxSelectedToPrint) {
        std::cout << "[LATE] EventID=" << eventID
                  << " missingTrackID=" << miss.trackID
                  << " tDet=" << miss.tDet << " ns ring=" << miss.ring
                  << " | Events: nDetected=" << nDetEventsRounded
                  << " sumHits=" << SumHits(evLocal)
                  << " escaped=" << evLocal.NNeutronsEscaped
                  << " lastNeutronTime=" << (evLocal.hasLast ? evLocal.lastNeutronTime_ns : -1.0)
                  << "\n";
      }
    } else {
      ++nNoDet;
      const bool escPos = (evLocal.NNeutronsEscaped > 0);
      if (escPos) ++nNoDetEscPos;
      else ++nNoDetNoEsc;

      if (nNoDet <= maxSelectedToPrint) {
        std::cout << "[NO-DET] EventID=" << eventID
                  << " missingTrackID=" << miss.trackID
                  << " (ring=" << miss.ring << ", tDet=" << miss.tDet << ")"
                  << " | Events: nDetected=" << nDetEventsRounded
                  << " sumHits=" << SumHits(evLocal)
                  << " escaped=" << evLocal.NNeutronsEscaped
                  << (escPos ? " (ESCAPE-POSSIBLE)" : "")
                  << "\n";
      }
    }

    if (maxSelectedToStore > 0 && nSelected >= maxSelectedToStore) {
      // Early stop requested
      throw std::runtime_error("STOP_EARLY");
    }
  };

  std::cout << "Scanning NeutronPrimaries... entries=" << nPrim << "\n";

  try {
    for (Long64_t i = 0; i < nPrim; ++i) {
      tPrim->GetEntry(i);

      if (currentEvent < 0) {
        currentEvent = p.eventID;
        bufN = 0;
      }

      if (p.eventID != currentEvent) {
        processEvent(currentEvent, buffer.data(), bufN);

        if (maxEventsToScan > 0 && nEventsSeen >= maxEventsToScan) break;

        currentEvent = p.eventID;
        bufN = 0;
      }

      if (bufN < (int)buffer.size()) buffer[bufN++] = p;
      else {
        // Should not happen in this dataset (10 primaries per event), but keep safe.
        std::cerr << "[WARN] Buffer overflow for EventID=" << currentEvent << " (too many primaries)\n";
      }

      if (i > 0 && (i % 5000000LL) == 0) {
        std::cout << "  progress: entry " << i << "/" << nPrim
                  << " | eventsSeen=" << nEventsSeen
                  << " | selected=" << nSelected << "\n";
      }
    }

    if (bufN > 0) {
      processEvent(currentEvent, buffer.data(), bufN);
    }
  } catch (const std::runtime_error& e) {
    if (std::string(e.what()) != "STOP_EARLY") throw;
    std::cout << "Early stop after collecting " << nSelected << " selected events\n";
  }

  std::cout << "\n===== checkMissingInMult10 SUMMARY =====\n";
  std::cout << "File: " << infile << "\n";
  std::cout << "Gate: t_det <= " << tGate_ns << " ns\n";
  std::cout << "Events processed (from NeutronPrimaries grouping): " << nEventsSeen << "\n";
  std::cout << "Selected events (10 emitted, 9 in gate): " << nSelected << "\n";
  std::cout << "  missing = detected late (t>gate): " << nLate << "\n";
  std::cout << "  missing = no detection at all    : " << nNoDet << "\n";
  std::cout << "    with NNeutronsEscaped>0 (escape possible): " << nNoDetEscPos << "\n";
  std::cout << "    with NNeutronsEscaped==0             : " << nNoDetNoEsc << "\n";
  std::cout << "  weird cases (missingCount!=1)   : " << nWeirdMultiMissing << "\n";

  const Long64_t nSelForCompare = nSelected;
  if (nSelForCompare > 0) {
    std::cout << "\n[Gate in sim? quick hint from selected events]\n";
    std::cout << "Events::nDetected == primaries detInGate : " << nMatch_nDetected_vs_inGate
              << " (" << 100.0 * (double)nMatch_nDetected_vs_inGate / (double)nSelForCompare << " %)\n";
    std::cout << "Events::nDetected == primaries detAny    : " << nMatch_nDetected_vs_any
              << " (" << 100.0 * (double)nMatch_nDetected_vs_any / (double)nSelForCompare << " %)\n";
    std::cout << "Other mismatch                          : " << nMismatch_nDetected
              << " (" << 100.0 * (double)nMismatch_nDetected / (double)nSelForCompare << " %)\n";
  }

  // --- Save output ROOT file next to input ---
  TString tin(infile);
  TString dir  = gSystem->DirName(tin);
  TString base = gSystem->BaseName(tin);
  if (base.EndsWith(".root")) base.ReplaceAll(".root", "");
  TString outPath = Form("%s/check_missing_%s_gate%.0f.root", dir.Data(), base.Data(), tGate_ns);

  std::unique_ptr<TFile> fout(TFile::Open(outPath, "RECREATE"));
  if (!fout || fout->IsZombie()) {
    std::cerr << "[ERROR] Cannot create output ROOT file: " << outPath << "\n";
    return;
  }
  hLateTime->Write();
  hEscForSelected->Write();
  hCompare_nDet->Write();
  fout->Close();

  std::cout << "\nSaved ROOT summary: " << outPath << "\n";
}

// -----------------------------------------------------------------------------
// Variante (recommandee pour ta question) : selection via Events::nDetected,
// puis jointure robuste avec NeutronPrimaries en streaming (supporte des events
// ayant un nombre variable de lignes / des doublons par trackID).
//
// Etapes :
//   1) Scan de Events : selection NNeutronsEmitted==10 et round(nDetected)==9,
//      on stocke pour ces events les infos utiles (escaped, sumHits, etc.).
//   2) Scan de NeutronPrimaries (trie par eventID) : pour chaque event selectionne,
//      on dedoublonne par trackID en gardant la detection la plus tardive, puis
//      on compte nDetInGate (= t<=gate) et on classe le neutron manquant.
// -----------------------------------------------------------------------------
void checkMissingInMult10_ByEvents(const char* infile = "FTFP_fixed_mult_10_run0ultime.root",
                                   double tGate_ns = 150000.0,
                                   Long64_t maxEventsToScan = -1,
                                   Long64_t maxSelectedToPrint = 50,
                                   Long64_t maxSelectedToStore = -1)
{
  std::unique_ptr<TFile> f(TFile::Open(infile, "READ"));
  if (!f || f->IsZombie()) {
    std::cerr << "[ERROR] Cannot open file: " << infile << "\n";
    return;
  }

  auto* tEvents = dynamic_cast<TTree*>(f->Get("Events"));
  auto* tPrim   = dynamic_cast<TTree*>(f->Get("NeutronPrimaries"));
  if (!tEvents || !tPrim) {
    std::cerr << "[ERROR] Missing required trees: Events and/or NeutronPrimaries\n";
    return;
  }

  struct SelInfo {
    int    nDetectedRounded = 0;
    int    nEscaped = 0;
    int    sumHits = 0;
    double lastNeutronTime_ns = -1.0;
    bool   hasLast = false;
  };

  // Pass A: scan Events and cache selected EventID -> info
  EventInfo ev;
  tEvents->SetBranchAddress("EventID", &ev.EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &ev.NNeutronsEmitted);
  tEvents->SetBranchAddress("nDetected", &ev.nDetected);
  tEvents->SetBranchAddress("HitsRing1", &ev.HitsRing1);
  tEvents->SetBranchAddress("HitsRing2", &ev.HitsRing2);
  tEvents->SetBranchAddress("HitsRing3", &ev.HitsRing3);
  tEvents->SetBranchAddress("HitsRing4", &ev.HitsRing4);
  tEvents->SetBranchAddress("NNeutronsEscaped", &ev.NNeutronsEscaped);
  const bool hasLast = (tEvents->GetBranch("lastNeutronTime_ns") != nullptr);
  if (hasLast) tEvents->SetBranchAddress("lastNeutronTime_ns", &ev.lastNeutronTime_ns);

  const Long64_t nEventsEntries = tEvents->GetEntries();
  std::unordered_map<int, SelInfo> selected;
  selected.reserve(200000);
  std::vector<int> selectedIDs;
  selectedIDs.reserve(200000);

  std::cout << "Selecting events from Events tree... entries=" << nEventsEntries << "\n";
  for (Long64_t i = 0; i < nEventsEntries; ++i) {
    tEvents->GetEntry(i);
    if (ev.NNeutronsEmitted != 10) continue;
    const int nDetRounded = (int)std::llround(ev.nDetected);
    if (nDetRounded != 9) continue;

    SelInfo info;
    info.nDetectedRounded = nDetRounded;
    info.nEscaped = ev.NNeutronsEscaped;
    info.sumHits = SumHits(ev);
    info.hasLast = hasLast;
    info.lastNeutronTime_ns = hasLast ? ev.lastNeutronTime_ns : -1.0;
    selected[ev.EventID] = info;
    selectedIDs.push_back(ev.EventID);
  }
  std::cout << "Selected events (NEmitted=10, nDetected=9): " << selected.size() << "\n";
  if (!selectedIDs.empty()) {
    std::sort(selectedIDs.begin(), selectedIDs.end());
    std::cout << "Selected EventID range: [" << selectedIDs.front() << ", " << selectedIDs.back() << "]\n";
    std::cout << "Selected EventIDs (" << selectedIDs.size() << ") :";
    for (size_t i = 0; i < selectedIDs.size(); ++i) {
      if ((i % 16) == 0) std::cout << "\n  ";
      std::cout << selectedIDs[i] << " ";
    }
    std::cout << "\n";
  }
  if (selected.empty()) {
    std::cerr << "[WARN] No events selected from Events tree. Are you sure this file has nDetected==9 cases?\n";
    return;
  }

  // Pass B: stream NeutronPrimaries grouped by eventID
  PrimLine p;
  tPrim->SetBranchAddress("eventID", &p.eventID);
  tPrim->SetBranchAddress("trackID", &p.trackID);
  tPrim->SetBranchAddress("Eemit_MeV", &p.Eemit);
  tPrim->SetBranchAddress("ring", &p.ring);
  tPrim->SetBranchAddress("detectTime_ns", &p.tDet);

  const Long64_t nPrim = tPrim->GetEntries();

  // Output histos
  auto hLateTime = new TH1D("hLateTime_byEvents",
                           Form("Missing neutron detected time (late-only, Events selection);t_{det} [ns] (t>%.0f);Counts", tGate_ns),
                           200, tGate_ns, tGate_ns * 3.0);

  auto hEsc = new TH1I("hNescaped_selected_byEvents",
                       "NNeutronsEscaped for Events-selected events (Ndet=9/10);N escaped;Events",
                       11, -0.5, 10.5);

  // Counters
  Long64_t nEventsPrimSeen = 0;
  Long64_t nSelectedFoundInPrim = 0;
  Long64_t nSelectedWith9InGate = 0;
  const Long64_t nSelectedInitially = (Long64_t)selected.size();

  Long64_t nLate = 0;
  Long64_t nNoDet = 0;
  Long64_t nNoDetEscPos = 0;
  Long64_t nWeirdMissing = 0;

  // Hint counters for "gate in sim?"
  Long64_t nMatch_nDetected_vs_inGate = 0;
  Long64_t nMatch_nDetected_vs_any = 0;
  Long64_t nMismatch_nDetected = 0;

  struct TrackRec {
    double Eemit = 0.0;
    bool   hasDet = false;
    int    ringDet = 0;
    double tDet = -1.0; // keep latest detection time
  };

  std::unordered_map<int, TrackRec> trackMap;
  trackMap.reserve(16);

  auto processPrimEvent = [&](int eventID) {
    ++nEventsPrimSeen;
    auto itSel = selected.find(eventID);
    if (itSel == selected.end()) {
      trackMap.clear();
      return;
    }

    ++nSelectedFoundInPrim;
    const SelInfo& si = itSel->second;

    // This eventID has been encountered in Primaries; remove it so we can stop early.
    selected.erase(itSel);

    // Count any vs in-gate (dedup by trackID)
    int nAny = 0;
    int nInGate = 0;
    std::vector<int> missingTrackIDs;
    missingTrackIDs.reserve(4);

    for (const auto& kv : trackMap) {
      const TrackRec& tr = kv.second;
      if (tr.hasDet) {
        ++nAny;
        if (tr.tDet <= tGate_ns) ++nInGate;
      }
    }

    // compare nDetected (Events) with our counts (gate vs any)
    if (si.nDetectedRounded == nInGate) ++nMatch_nDetected_vs_inGate;
    else if (si.nDetectedRounded == nAny) ++nMatch_nDetected_vs_any;
    else ++nMismatch_nDetected;

    if (nInGate != 9) {
      trackMap.clear();

      if (selected.empty()) {
        throw std::runtime_error("STOP_EARLY");
      }
      return;
    }
    ++nSelectedWith9InGate;
    hEsc->Fill(si.nEscaped);

    // Find missing in gate (should be exactly 1 if 10 emitted and 9 in gate)
    for (const auto& kv : trackMap) {
      const int tid = kv.first;
      const TrackRec& tr = kv.second;
      const bool inGate = (tr.hasDet && tr.tDet <= tGate_ns);
      if (!inGate) missingTrackIDs.push_back(tid);
    }

    if ((int)missingTrackIDs.size() != 1) {
      ++nWeirdMissing;
      if (nWeirdMissing <= maxSelectedToPrint) {
        std::cout << "[WEIRD] EventID=" << eventID
                  << " tracks=" << trackMap.size()
                  << " nAny=" << nAny
                  << " nInGate=" << nInGate
                  << " missingCount=" << missingTrackIDs.size()
                  << " escaped=" << si.nEscaped
                  << "\n";
      }
      trackMap.clear();
      return;
    }

    const int missTID = missingTrackIDs[0];
    const TrackRec& miss = trackMap[missTID];

    if (miss.hasDet && miss.tDet > tGate_ns) {
      ++nLate;
      hLateTime->Fill(miss.tDet);
      if (nLate <= maxSelectedToPrint) {
        std::cout << "[LATE] EventID=" << eventID
                  << " missingTrackID=" << missTID
                  << " tDet=" << miss.tDet << " ns ring=" << miss.ringDet
                  << " | Events: escaped=" << si.nEscaped
                  << " sumHits=" << si.sumHits
                  << " lastNeutronTime=" << (si.hasLast ? si.lastNeutronTime_ns : -1.0)
                  << "\n";
      }
    } else {
      ++nNoDet;
      if (si.nEscaped > 0) ++nNoDetEscPos;
      if (nNoDet <= maxSelectedToPrint) {
        std::cout << "[NO-DET] EventID=" << eventID
                  << " missingTrackID=" << missTID
                  << " (ring=" << miss.ringDet << ", tDet=" << miss.tDet << ")"
                  << " | Events: escaped=" << si.nEscaped
                  << " sumHits=" << si.sumHits
                  << "\n";
      }
    }

    if (maxSelectedToStore > 0 && nSelectedWith9InGate >= maxSelectedToStore) {
      throw std::runtime_error("STOP_EARLY");
    }

    if (selected.empty()) {
      throw std::runtime_error("STOP_EARLY");
    }

    trackMap.clear();
  };

  std::cout << "Streaming NeutronPrimaries... entries=" << nPrim << "\n";
  int currentEvent = -1;
  try {
    for (Long64_t i = 0; i < nPrim; ++i) {
      tPrim->GetEntry(i);

      if (currentEvent < 0) currentEvent = p.eventID;
      if (p.eventID != currentEvent) {
        processPrimEvent(currentEvent);
        if (maxEventsToScan > 0 && nEventsPrimSeen >= maxEventsToScan) break;
        currentEvent = p.eventID;
      }

      auto& tr = trackMap[p.trackID];
      if (tr.Eemit == 0.0) tr.Eemit = p.Eemit;
      if (p.ring > 0 && p.tDet >= 0.0) {
        if (!tr.hasDet || p.tDet > tr.tDet) {
          tr.hasDet = true;
          tr.ringDet = p.ring;
          tr.tDet = p.tDet;
        }
      }

      if (i > 0 && (i % 5000000LL) == 0) {
        std::cout << "  progress: primEntry " << i << "/" << nPrim
                  << " | primEventsSeen=" << nEventsPrimSeen
                  << " | selectedFound=" << nSelectedFoundInPrim
                  << " | selectedWith9InGate=" << nSelectedWith9InGate
                  << "\n";
      }
    }
    if (currentEvent >= 0) processPrimEvent(currentEvent);
  } catch (const std::runtime_error& e) {
    if (std::string(e.what()) != "STOP_EARLY") throw;
    std::cout << "Early stop: processed all selected EventIDs found in Events tree.\n";
  }

  std::cout << "\n===== checkMissingInMult10_ByEvents SUMMARY =====\n";
  std::cout << "File: " << infile << "\n";
  std::cout << "Gate: t_det <= " << tGate_ns << " ns\n";
  std::cout << "Selected initially in Events (NEmitted=10, nDetected=9): " << nSelectedInitially << "\n";
  std::cout << "Selected remaining (not encountered in Primaries): " << selected.size() << "\n";
  std::cout << "NeutronPrimaries events processed: " << nEventsPrimSeen << "\n";
  std::cout << "Selected events found in Primaries: " << nSelectedFoundInPrim << "\n";
  std::cout << "Selected events with 9-in-gate (Primaries dedup): " << nSelectedWith9InGate << "\n";
  std::cout << "  missing = detected late (t>gate): " << nLate << "\n";
  std::cout << "  missing = no detection at all    : " << nNoDet << "\n";
  std::cout << "    of which NNeutronsEscaped>0    : " << nNoDetEscPos << "\n";
  std::cout << "  weird cases (missingCount!=1)    : " << nWeirdMissing << "\n";

  if (nSelectedFoundInPrim > 0) {
    std::cout << "\n[Gate in sim? quick hint over selected events]\n";
    std::cout << "Events::nDetected == Primaries detInGate : " << nMatch_nDetected_vs_inGate
              << " (" << 100.0 * (double)nMatch_nDetected_vs_inGate / (double)nSelectedFoundInPrim << " %)\n";
    std::cout << "Events::nDetected == Primaries detAny    : " << nMatch_nDetected_vs_any
              << " (" << 100.0 * (double)nMatch_nDetected_vs_any / (double)nSelectedFoundInPrim << " %)\n";
    std::cout << "Other mismatch                          : " << nMismatch_nDetected
              << " (" << 100.0 * (double)nMismatch_nDetected / (double)nSelectedFoundInPrim << " %)\n";
  }

  // Save output
  TString tin(infile);
  TString dir  = gSystem->DirName(tin);
  TString baseName = gSystem->BaseName(tin);
  if (baseName.EndsWith(".root")) baseName.ReplaceAll(".root", "");
  TString outPath = Form("%s/check_missing_%s_byEvents_gate%.0f.root", dir.Data(), baseName.Data(), tGate_ns);

  std::unique_ptr<TFile> fout(TFile::Open(outPath, "RECREATE"));
  if (!fout || fout->IsZombie()) {
    std::cerr << "[ERROR] Cannot create output ROOT file: " << outPath << "\n";
    return;
  }
  hLateTime->Write();
  hEsc->Write();
  fout->Close();

  std::cout << "Saved ROOT summary: " << outPath << "\n";
}

// -----------------------------------------------------------------------------
// Export complet (toutes branches) pour inspection :
//   - Copie toutes les branches de Events pour les events avec nDetected~9
//   - Copie toutes les branches de NeutronPrimaries pour ces EventID
//   - Ecrit un arbre Summary avec le diagnostic (late vs no-det/escaped)
//
// Usage:
//   .L check_missing_mult10.C+
//   exportSelected9of10("FTFP_fixed_mult_10_run0ultime.root", 150000.0,
//                      "selected_9of10_mult10_gate150000.root");
// -----------------------------------------------------------------------------
void exportSelected9of10(const char* infile = "FTFP_fixed_mult_10_run0ultime.root",
                         double tGate_ns = 150000.0,
                         const char* outfile = "selected_9of10_debug.root")
{
  std::unique_ptr<TFile> f(TFile::Open(infile, "READ"));
  if (!f || f->IsZombie()) {
    std::cerr << "[ERROR] Cannot open file: " << infile << "\n";
    return;
  }

  auto* tEvents = dynamic_cast<TTree*>(f->Get("Events"));
  auto* tPrim   = dynamic_cast<TTree*>(f->Get("NeutronPrimaries"));
  if (!tEvents || !tPrim) {
    std::cerr << "[ERROR] Missing required trees: Events and/or NeutronPrimaries\n";
    return;
  }

  // --- Pass 1: select EventIDs from Events tree ---
  int    EventID = -1;
  int    NEm = 0;
  double nDet = 0.0;
  int    Nesc = 0;
  int    H1=0,H2=0,H3=0,H4=0;
  double lastT = -1.0;
  const bool hasLast = (tEvents->GetBranch("lastNeutronTime_ns") != nullptr);

  tEvents->SetBranchAddress("EventID", &EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &NEm);
  tEvents->SetBranchAddress("nDetected", &nDet);
  tEvents->SetBranchAddress("NNeutronsEscaped", &Nesc);
  tEvents->SetBranchAddress("HitsRing1", &H1);
  tEvents->SetBranchAddress("HitsRing2", &H2);
  tEvents->SetBranchAddress("HitsRing3", &H3);
  tEvents->SetBranchAddress("HitsRing4", &H4);
  if (hasLast) tEvents->SetBranchAddress("lastNeutronTime_ns", &lastT);

  struct EvMini {
    int nEsc = 0;
    int sumHits = 0;
    int nDetectedRounded = 0;
    double lastT = -1.0;
    bool hasLast = false;
  };
  std::unordered_map<int, EvMini> evInfo;
  evInfo.reserve(1024);
  std::unordered_set<int> selectedIDs;
  selectedIDs.reserve(1024);

  const Long64_t nEv = tEvents->GetEntries();
  for (Long64_t i = 0; i < nEv; ++i) {
    tEvents->GetEntry(i);
    if (NEm != 10) continue;
    const int nDetR = (int)std::llround(nDet);
    if (nDetR != 9) continue;

    selectedIDs.insert(EventID);
    EvMini m;
    m.nEsc = Nesc;
    m.sumHits = H1+H2+H3+H4;
    m.nDetectedRounded = nDetR;
    m.hasLast = hasLast;
    m.lastT = hasLast ? lastT : -1.0;
    evInfo[EventID] = m;
  }

  std::cout << "Selected EventIDs (Events: NEmitted=10 & round(nDetected)=9): " << selectedIDs.size() << "\n";
  if (selectedIDs.empty()) return;

  // --- Create output file ---
  std::unique_ptr<TFile> fout(TFile::Open(outfile, "RECREATE"));
  if (!fout || fout->IsZombie()) {
    std::cerr << "[ERROR] Cannot create output ROOT file: " << outfile << "\n";
    return;
  }

  // Copy all branches of Events for those entries.
  // Use a selection compatible with TTreeFormula (avoid llround): nDetected in [8.5,9.5)
  fout->cd();
  TTree* tEventsSel = tEvents->CopyTree("NNeutronsEmitted==10 && nDetected>=8.5 && nDetected<9.5");
  if (tEventsSel) tEventsSel->SetName("Events_sel");

  // Copy all branches of NeutronPrimaries entries for selected EventIDs.
  int    np_eventID = -1;
  int    np_trackID = -1;
  double np_Eemit = 0.0;
  int    np_ring = 0;
  double np_tDet = -1.0;

  tPrim->SetBranchAddress("eventID", &np_eventID);
  tPrim->SetBranchAddress("trackID", &np_trackID);
  tPrim->SetBranchAddress("Eemit_MeV", &np_Eemit);
  tPrim->SetBranchAddress("ring", &np_ring);
  tPrim->SetBranchAddress("detectTime_ns", &np_tDet);

  TTree* tPrimSel = tPrim->CloneTree(0);
  tPrimSel->SetName("NeutronPrimaries_sel");

  // Summary tree
  auto* tSum = new TTree("Summary_sel", "Summary for Events with 9/10 detected (with gate classification)");
  int out_eventID = 0;
  int out_nAny = 0;
  int out_nInGate = 0;
  int out_missingTrackID = -1;
  int out_missingClass = -1; // 0=no-det, 1=late, 2=other
  int out_missingRing = 0;
  double out_missingT = -1.0;
  int out_nEsc = 0;
  int out_sumHits = 0;
  int out_nDetectedRounded = 0;
  double out_lastT = -1.0;

  tSum->Branch("eventID", &out_eventID, "eventID/I");
  tSum->Branch("nDetectedAny", &out_nAny, "nDetectedAny/I");
  tSum->Branch("nDetectedInGate", &out_nInGate, "nDetectedInGate/I");
  tSum->Branch("missingTrackID", &out_missingTrackID, "missingTrackID/I");
  tSum->Branch("missingClass", &out_missingClass, "missingClass/I");
  tSum->Branch("missingRing", &out_missingRing, "missingRing/I");
  tSum->Branch("missingDetectTime_ns", &out_missingT, "missingDetectTime_ns/D");
  tSum->Branch("NNeutronsEscaped", &out_nEsc, "NNeutronsEscaped/I");
  tSum->Branch("sumHitsRings", &out_sumHits, "sumHitsRings/I");
  tSum->Branch("Events_nDetectedRounded", &out_nDetectedRounded, "Events_nDetectedRounded/I");
  tSum->Branch("lastNeutronTime_ns", &out_lastT, "lastNeutronTime_ns/D");

  // Stream NeutronPrimaries grouped by eventID and classify only selected ones
  struct TrackRec {
    bool hasDet = false;
    int ringDet = 0;
    double tDet = -1.0; // keep latest
  };

  std::unordered_map<int, TrackRec> track;
  track.reserve(16);

  auto flushEvent = [&](int eid) {
    if (eid < 0) return;
    if (selectedIDs.find(eid) == selectedIDs.end()) {
      track.clear();
      return;
    }

    int nAny = 0;
    int nInGate = 0;
    std::vector<int> missing;
    missing.reserve(4);
    for (const auto& kv : track) {
      const TrackRec& r = kv.second;
      if (r.hasDet) {
        ++nAny;
        if (r.tDet <= tGate_ns) ++nInGate;
      }
    }
    for (const auto& kv : track) {
      const int tid = kv.first;
      const TrackRec& r = kv.second;
      const bool inGate = (r.hasDet && r.tDet <= tGate_ns);
      if (!inGate) missing.push_back(tid);
    }

    auto it = evInfo.find(eid);
    EvMini mini;
    if (it != evInfo.end()) mini = it->second;

    out_eventID = eid;
    out_nAny = nAny;
    out_nInGate = nInGate;
    out_nEsc = mini.nEsc;
    out_sumHits = mini.sumHits;
    out_nDetectedRounded = mini.nDetectedRounded;
    out_lastT = mini.hasLast ? mini.lastT : -1.0;

    out_missingTrackID = -1;
    out_missingClass = -1;
    out_missingRing = 0;
    out_missingT = -1.0;

    if (nInGate == 9 && (int)missing.size() == 1) {
      const int missT = missing[0];
      const TrackRec& mr = track[missT];
      out_missingTrackID = missT;
      out_missingRing = mr.ringDet;
      out_missingT = mr.tDet;
      if (mr.hasDet && mr.tDet > tGate_ns) out_missingClass = 1;
      else if (!mr.hasDet) out_missingClass = 0;
      else out_missingClass = 2;
    }

    tSum->Fill();
    track.clear();
  };

  const Long64_t nP = tPrim->GetEntries();
  int curE = -1;
  for (Long64_t i = 0; i < nP; ++i) {
    tPrim->GetEntry(i);

    if (selectedIDs.find(np_eventID) != selectedIDs.end()) {
      tPrimSel->Fill();
    }

    if (curE < 0) curE = np_eventID;
    if (np_eventID != curE) {
      flushEvent(curE);
      curE = np_eventID;
    }

    auto& r = track[np_trackID];
    if (np_ring > 0 && np_tDet >= 0.0) {
      if (!r.hasDet || np_tDet > r.tDet) {
        r.hasDet = true;
        r.ringDet = np_ring;
        r.tDet = np_tDet;
      }
    }
  }
  flushEvent(curE);

  fout->cd();
  if (tEventsSel) tEventsSel->Write();
  tPrimSel->Write();
  tSum->Write();
  fout->Close();

  std::cout << "Wrote export file: " << outfile << "\n";
  std::cout << "  Trees: Events_sel, NeutronPrimaries_sel, Summary_sel\n";
}

// -----------------------------------------------------------------------------
// Rapport console : imprime NEscaped pour les cas 9/10 (Events) et classe le
// neutron manquant avec un gate base sur le temps de PREMIERE detection.
// Le scan NeutronPrimaries s'arrete des que tous les EventID selectionnes ont
// ete rencontres.
//
// Usage:
//   .L check_missing_mult10.C+
//   printEscapedForMissing9of10("FTFP_fixed_mult_10_run0ultime.root",150000.0);
// -----------------------------------------------------------------------------
void printEscapedForMissing9of10(const char* infile = "FTFP_fixed_mult_10_run0ultime.root",
                                 double tGate_ns = 150000.0,
                                 Long64_t maxToPrint = -1)
{
  std::unique_ptr<TFile> f(TFile::Open(infile, "READ"));
  if (!f || f->IsZombie()) {
    std::cerr << "[ERROR] Cannot open file: " << infile << "\n";
    return;
  }
  auto* tEvents = dynamic_cast<TTree*>(f->Get("Events"));
  auto* tPrim   = dynamic_cast<TTree*>(f->Get("NeutronPrimaries"));
  if (!tEvents || !tPrim) {
    std::cerr << "[ERROR] Missing required trees: Events and/or NeutronPrimaries\n";
    return;
  }

  int    EventID = -1;
  int    NEm = 0;
  double nDet = 0.0;
  int    Nesc = 0;
  tEvents->SetBranchAddress("EventID", &EventID);
  tEvents->SetBranchAddress("NNeutronsEmitted", &NEm);
  tEvents->SetBranchAddress("nDetected", &nDet);
  tEvents->SetBranchAddress("NNeutronsEscaped", &Nesc);

  struct EvSel { int nEsc=0; int nDetRounded=0; };
  std::unordered_map<int, EvSel> sel;
  sel.reserve(1024);
  std::unordered_set<int> remaining;
  remaining.reserve(1024);

  const Long64_t nEv = tEvents->GetEntries();
  for (Long64_t i = 0; i < nEv; ++i) {
    tEvents->GetEntry(i);
    if (NEm != 10) continue;
    const int nDetR = (int)std::llround(nDet);
    if (nDetR != 9) continue;
    sel[EventID] = EvSel{Nesc, nDetR};
    remaining.insert(EventID);
  }

  std::cout << "Selected events (Events: NEmitted=10 & round(nDetected)=9): " << sel.size() << "\n";
  if (sel.empty()) return;

  int    np_eventID = -1;
  int    np_trackID = -1;
  double np_Eemit = 0.0;
  int    np_ring = 0;
  double np_tDet = -1.0;
  tPrim->SetBranchAddress("eventID", &np_eventID);
  tPrim->SetBranchAddress("trackID", &np_trackID);
  tPrim->SetBranchAddress("Eemit_MeV", &np_Eemit);
  tPrim->SetBranchAddress("ring", &np_ring);
  tPrim->SetBranchAddress("detectTime_ns", &np_tDet);

  struct TrackT {
    double Eemit = 0.0;
    bool hasDet = false;
    int ringFirst = 0;
    double tFirst = 1e300;
    int ringLast = 0;
    double tLast = -1.0;
  };
  std::unordered_map<int, TrackT> track;
  track.reserve(16);

  Long64_t nFound = 0;
  Long64_t nPrinted = 0;
  Long64_t nMatched = 0;
  Long64_t nNoDet = 0;
  Long64_t nLate = 0;

  auto flush = [&](int eid) {
    if (eid < 0) return;
    auto it = sel.find(eid);
    if (it == sel.end()) { track.clear(); return; }

    ++nFound;

    // Count in-gate using first detection time
    int nInGate = 0;
    std::vector<int> missing;
    missing.reserve(4);
    for (const auto& kv : track) {
      const TrackT& tr = kv.second;
      const bool inGate = (tr.hasDet && tr.tFirst <= tGate_ns);
      if (inGate) ++nInGate;
      else missing.push_back(kv.first);
    }

    if (nInGate == 9 && (int)missing.size() == 1) {
      ++nMatched;
      const int missTID = missing[0];
      const TrackT& miss = track.at(missTID);
      const bool missNoDet = !miss.hasDet;
      const bool missLate = (miss.hasDet && miss.tFirst > tGate_ns);
      if (missNoDet) ++nNoDet;
      if (missLate) ++nLate;

      if (maxToPrint < 0 || nPrinted < maxToPrint) {
        std::cout << "EventID=" << eid
                  << "  NNeutronsEscaped=" << it->second.nEsc
                  << "  missingTrackID=" << missTID
                  << "  missingStatus=" << (missNoDet ? "NO-DET" : (missLate ? "LATE" : "OTHER"))
                  << "  Eemit=" << miss.Eemit << " MeV"
                  << "  tFirst=" << (miss.hasDet ? miss.tFirst : -1.0)
                  << "  tLast=" << (miss.hasDet ? miss.tLast : -1.0)
                  << "  ringFirst=" << miss.ringFirst
                  << "  ringLast=" << miss.ringLast
                  << "\n";
        ++nPrinted;
      }
    }

    remaining.erase(eid);
    track.clear();
    if (remaining.empty()) throw std::runtime_error("STOP_EARLY");
  };

  const Long64_t nP = tPrim->GetEntries();
  int curE = -1;
  try {
    for (Long64_t i = 0; i < nP; ++i) {
      tPrim->GetEntry(i);
      if (curE < 0) curE = np_eventID;
      if (np_eventID != curE) {
        flush(curE);
        curE = np_eventID;
      }

      auto& tr = track[np_trackID];
      if (tr.Eemit == 0.0) tr.Eemit = np_Eemit;
      if (np_ring > 0 && np_tDet >= 0.0) {
        tr.hasDet = true;
        if (np_tDet < tr.tFirst) { tr.tFirst = np_tDet; tr.ringFirst = np_ring; }
        if (np_tDet > tr.tLast)  { tr.tLast = np_tDet;  tr.ringLast  = np_ring; }
      }
    }
    flush(curE);
  } catch (const std::runtime_error& e) {
    if (std::string(e.what()) != "STOP_EARLY") throw;
  }

  std::cout << "\n===== printEscapedForMissing9of10 SUMMARY =====\n";
  std::cout << "Gate (first-hit): t <= " << tGate_ns << " ns\n";
  std::cout << "Selected in Events: " << sel.size() << "\n";
  std::cout << "Encountered in Primaries: " << nFound << "\n";
  std::cout << "Matched as 9-in-gate: " << nMatched << "\n";
  std::cout << "  missing NO-DET: " << nNoDet << "\n";
  std::cout << "  missing LATE  : " << nLate << "\n";
}
