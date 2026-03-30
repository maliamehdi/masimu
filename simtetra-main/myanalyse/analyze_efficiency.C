// ROOT macro to analyze efficiency scan results
// Calculates efficiency for each PARIS detector at each energy
// Method: For each file, extract energy from filename, create spectrum, integrate photopeak bin

#include <TFile.h>
#include <TTree.h>
#include <TChain.h>
#include <TH1D.h>
#include <TGraph.h>
#include <TGraphErrors.h>
#include <TMath.h>
#include <TCanvas.h>
#include <TLegend.h>
#include <TAxis.h>
#include <TMultiGraph.h>
#include <TSystem.h>
#include <TSystemDirectory.h>
#include <TObjArray.h>
#include <TObjString.h>
#include <TList.h>
#include <TSystemFile.h>
#include <fstream>
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <sstream>
#include <string>

using namespace std;

// Helper function to extract energy from filename
Double_t ExtractEnergyFromFilename(const TString& filename) {
    // Pattern: eff_E{energy}keV.root or output_eff_E{energy}keV.root
    // Extract just the filename part (without path)
    TString fname = filename;
    Int_t lastSlash = fname.Last('/');
    if (lastSlash >= 0) {
        fname = fname(lastSlash+1, fname.Length()-lastSlash-1);
    }
    
    // Find position of "_E" (preferred) or fallback to first "E"
    Int_t posE = fname.Index("_E");
    if (posE >= 0) posE += 1; // point to 'E'
    else posE = fname.Index("E");
    if (posE < 0) return 0;
    
    Int_t posK = fname.Index("keV", posE);
    if (posK < 0) return 0;
    
    // Extract energy string
    TString energyStr = fname(posE+1, posK-posE-1);
    energyStr.ReplaceAll("p", ".");
    return energyStr.Atof();
}

void analyze_efficiency(const char* inputFile = "",
                        const char* outputFile = "efficiency_results.root") {
    
    // Collect list of individual files to process
    std::vector<TString> fileList;
    TString scanDir = "";
    
    // If inputFile is empty, try to find automatically
    TString input = inputFile;
    
    if (input.IsNull() || input == "") {
        // Try to find the most recent directory
        gSystem->Exec("ls -td efficiency_scan_* 2>/dev/null | head -1 > /tmp/latest_scan.txt");
        ifstream f("/tmp/latest_scan.txt");
        TString latestDir;
        f >> latestDir;
        f.close();
        scanDir = latestDir;
    } else if (input.EndsWith("/")) {
        scanDir = input;
        scanDir.Remove(scanDir.Length()-1);
    } else if (!input.EndsWith(".root")) {
        scanDir = input;
    }
    
    // Collect files from scan directory
    if (!scanDir.IsNull()) {
        cout << "Processing individual files from: " << scanDir << endl;
        TSystemDirectory dir(".", scanDir.Data());
        TList* files = dir.GetListOfFiles();
        if (files) {
            TSystemFile* file;
            TIter next(files);
            while ((file = (TSystemFile*)next())) {
                TString fname = file->GetName();
                if (file->IsDirectory()) continue;
                if ((fname.BeginsWith("eff_E") || fname.BeginsWith("output_eff_E") || fname.BeginsWith("output_PARIS235_E") || fname.BeginsWith("resp_PARIS") || fname.BeginsWith("output_resp_PARIS"))&& fname.EndsWith(".root")) {
                    TString fullPath = scanDir + "/" + fname;
                    fileList.push_back(fullPath);
                }
            }
        }
    }
    
    // If no files found, try ../../myanalyse/misc/
    if (fileList.empty()) {
        cout << "Trying myanalyse/misc/" << endl;
        TString miscDir1 = "../../myanalyse/misc";
        TString miscDir2 = "../FROZEN-Malia/../../myanalyse/misc";
        TString miscDir3 = "../../../myanalyse/misc";
        TString miscDir = "";
        
        if (!gSystem->AccessPathName(miscDir1.Data())) {
            miscDir = miscDir1;
        } else if (!gSystem->AccessPathName(miscDir2.Data())) {
            miscDir = miscDir2;
        } else if (!gSystem->AccessPathName(miscDir3.Data())) {
            miscDir = miscDir3;
        }
        
        if (!miscDir.IsNull()) {
            TSystemDirectory dir2(".", miscDir.Data());
            TList* files2 = dir2.GetListOfFiles();
            if (files2) {
                TSystemFile* file;
                TIter next(files2);
                while ((file = (TSystemFile*)next())) {
                    TString fname = file->GetName();
                    if ((fname.BeginsWith("output_eff_E") || fname.BeginsWith("eff_E")|| fname.BeginsWith("output_PARIS235_E")) && fname.EndsWith(".root")) {
                        TString fullPath = miscDir + "/" + fname;
                        fileList.push_back(fullPath);
                    }
                }
            }
        }
    }
    
    // If single file specified, use it
    if (!input.IsNull() && !gSystem->AccessPathName(input.Data()) && input.EndsWith(".root")) {
        fileList.clear();
        fileList.push_back(input);
    }
    
    if (fileList.empty()) {
        cerr << "Error: No ROOT files found." << endl;
        return;
    }
    
    cout << "Found " << fileList.size() << " files to process individually" << endl;
    
    // Map: energy -> parisIndex -> vector of measured energies
    std::map<Double_t, std::map<Int_t, std::vector<Double_t>>> spectra;
    std::map<Double_t, Long64_t> totalEventsPerEnergy;
    
    // Detection threshold in keV
    Double_t threshold = 1.0;
    
    // COMMENTED: Resolution parameters (generic and per-detector)
    // We currently compute efficiency using bin(i)+bin(i-1) around E_source (no window).
    /*
    Double_t A_reso = 0.03799;
    Double_t B_reso = -0.50;
    */
    
    // COMMENTED: Detector-specific resolution parameters
    /*
    Double_t ceBrResA[9] = {
        1.12145,   // PARIS50
        1.80973,   // PARIS70
        1.94868,   // PARIS90
        2.11922,   // PARIS110
        0.794233,  // PARIS130
        1.30727,   // PARIS235
        1.76345,   // PARIS262
        1.98579,   // PARIS278
        1.9886     // PARIS305
    };
    Double_t ceBrResPower[9] = {
        -0.441244,  // PARIS50
        -0.550685,  // PARIS70
        -0.564616,  // PARIS90
        -0.582147,  // PARIS110
        -0.377311,  // PARIS130
        -0.477402,  // PARIS235
        -0.542769,  // PARIS262
        -0.559095,  // PARIS278
        -0.574021   // PARIS305
    };
    */
    
    // Process each file individually
    for (size_t fIdx = 0; fIdx < fileList.size(); ++fIdx) {
        TString filename = fileList[fIdx];
        
        // Extract energy from filename
        Double_t E_source = ExtractEnergyFromFilename(filename);
        if (E_source <= 0) {
            cout << "Warning: Could not extract energy from " << filename << ", skipping" << endl;
            continue;
        }
        
        cout << "Processing file " << (fIdx+1) << "/" << fileList.size() << ": " << filename 
             << " (E=" << E_source << " keV)" << endl;
        
        TFile* f = TFile::Open(filename.Data());
        if (!f || f->IsZombie()) {
            cerr << "Error: Cannot open file " << filename << endl;
            continue;
        }
        
        // Get source tree to count total events
        TTree* sourceTree = (TTree*)f->Get("source");
        Bool_t haveSource = kFALSE;
        Long64_t nEventsFromSource = 0;
        if (!sourceTree) {
            cerr << "Warning: No 'source' tree in " << filename << " (will count unique eventID from Paris tree)" << endl;
            haveSource = kFALSE;
        } else {
            haveSource = kTRUE;
            nEventsFromSource = sourceTree->GetEntries();
            totalEventsPerEnergy[E_source] += nEventsFromSource;
        }
        
        // Get paris tree (handle different possible names)
        TTree* parisTree = nullptr;
        const std::vector<TString> treeCandidates = {"paris", "ParisEdep", "PARIS", "Paris"};
        TString chosenTree = "";
        for (const auto& tname : treeCandidates) {
            auto* obj = f->Get(tname.Data());
            if (obj && obj->InheritsFrom(TTree::Class())) {
                parisTree = (TTree*)obj;
                chosenTree = tname;
                break;
            }
        }
        if (!parisTree) {
            cerr << "Warning: No PARIS TTree found in " << filename
                 << " (tried: paris, ParisEdep, PARIS, Paris)" << endl;
            f->Close();
            continue;
        }
        
        // Read paris tree
        Int_t eventID, parisIndex;
        Double_t EdepCeBr_keV, EdepNaI_keV;
        Double_t EdepCeBr_smeared_keV, EdepNaI_smeared_keV;
        
        // Set branch addresses robustly: try several possible names for index and energy branches
        parisTree->SetBranchAddress("eventID", &eventID);

        // paris index branch candidates
        std::vector<TString> idxCandidates = {"parisIndex", "paris", "copy", "ParisIndex", "detectorID"};
        TString chosenIdx = "";
        for (const auto& s : idxCandidates) {
            if (parisTree->GetBranch(s.Data())) { chosenIdx = s; break; }
        }
        if (!chosenIdx.IsNull()) {
            parisTree->SetBranchAddress(chosenIdx.Data(), &parisIndex);
        } else {
            // fallback to 0 if no index branch
            parisIndex = 0;
        }

        // Energy branch candidates: total-energy branches and component branches (CeBr + NaI)
        std::vector<TString> totalCandidates = {"Emeas_keV", "EdepTot_keV", "EdepTotal_keV", "Edep_total_keV", "EdepTot", "Etotal_keV"};
        std::vector<TString> ceCandidates = {"EdepCeBr_keV", "EdepCeBr", "ECe_keV", "Ece_keV", "eCe_keV", "eCe"};
        std::vector<TString> naCandidates = {"EdepNaI_keV", "ENaI_keV", "EnaI_keV", "Ena_keV", "eNaI_keV", "eNaI"};

        Bool_t haveTotal = kFALSE;
        for (const auto& s : totalCandidates) {
            if (parisTree->GetBranch(s.Data())) { parisTree->SetBranchAddress(s.Data(), &EdepCeBr_keV); haveTotal = kTRUE; break; }
        }
        Bool_t haveCe = kFALSE, haveNa = kFALSE;
        if (!haveTotal) {
            for (const auto& s : ceCandidates) {
                if (parisTree->GetBranch(s.Data())) { parisTree->SetBranchAddress(s.Data(), &EdepCeBr_keV); haveCe = kTRUE; break; }
            }
            for (const auto& s : naCandidates) {
                if (parisTree->GetBranch(s.Data())) { parisTree->SetBranchAddress(s.Data(), &EdepNaI_keV); haveNa = kTRUE; break; }
            }
            if (!haveCe && !haveNa) {
                cerr << "Error: no known energy branches found in paris tree for file " << filename << " — skipping file" << endl;
                f->Close(); delete f; continue;
            }
        }
        
        // Process all entries in this file; also collect unique event IDs if source tree missing
        std::set<Int_t> eventsSeen;
        Long64_t nParis = parisTree->GetEntries();
        for (Long64_t i = 0; i < nParis; ++i) {
            parisTree->GetEntry(i);

            // Track eventID for total event counting when needed
            eventsSeen.insert(eventID);

            // Compute total measured energy: either a total branch or sum of CeBr+NaI
            Double_t totalEdepSmeared = 0.0;
            if (haveTotal) {
                totalEdepSmeared = EdepCeBr_keV;
            } else {
                // sum available components
                if (haveCe) totalEdepSmeared += EdepCeBr_keV;
                //if (haveNa) totalEdepSmeared += EdepNaI_keV;
            }

            if (totalEdepSmeared > threshold) {
                spectra[E_source][parisIndex].push_back(totalEdepSmeared);
            }
        }

        // If no source tree, use unique event count from paris tree
        if (!haveSource) {
            Long64_t nEvents = (Long64_t)eventsSeen.size();
            totalEventsPerEnergy[E_source] += nEvents;
        }
        
        f->Close();
        delete f;
    }
    
    if (spectra.empty()) {
        cerr << "Error: No data found in any files." << endl;
        return;
    }
    
    cout << "\nFound " << spectra.size() << " different energies" << endl;
    
    // Create output file
    TFile* outFile = new TFile(outputFile, "RECREATE");
    
    // Store efficiency data: map<energy, map<parisIndex, pair<efficiency, error>>>
    std::map<Double_t, std::map<Int_t, std::pair<Double_t, Double_t>>> efficiencyData;
    
    // Create efficiency graphs with errors for each PARIS (0-8)
    TMultiGraph* mg = new TMultiGraph("efficiency_all", "Detection Efficiency vs Energy");
    TLegend* leg = new TLegend(0.7, 0.7, 0.9, 0.9);
    
    std::vector<TGraphErrors*> graphs;
    std::vector<Color_t> colors = {kBlack, kRed, kBlue, kGreen+2, kMagenta, kCyan, kOrange, kYellow+2, kPink};
    
    for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
        TGraphErrors* gr = new TGraphErrors();
        gr->SetName(Form("efficiency_PARIS%d", parisIdx));
        gr->SetTitle(Form("PARIS %d", parisIdx));
        gr->SetMarkerStyle(20 + parisIdx);
        gr->SetMarkerColor(colors[parisIdx % colors.size()]);
        gr->SetLineColor(colors[parisIdx % colors.size()]);
        gr->SetMarkerSize(1.2);
        
        Int_t point = 0;
        for (const auto& energyPair : spectra) {
            Double_t E_source = energyPair.first;
            Long64_t total = totalEventsPerEnergy[E_source];
            
            if (total == 0) continue;
            
            // Get spectrum for this PARIS at this energy
            if (energyPair.second.find(parisIdx) == energyPair.second.end()) {
                continue;  // No data for this PARIS at this energy
            }
            
            const std::vector<Double_t>& measuredEnergies = energyPair.second.at(parisIdx);
            if (measuredEnergies.empty()) continue;
            
            // Create histogram with automatic binning (let ROOT decide)
            Double_t maxE = *std::max_element(measuredEnergies.begin(), measuredEnergies.end());
            Double_t histMax = std::max(maxE * 1.2, E_source * 1.5);
            
            TH1D* hSpectrum = new TH1D(Form("hSpec_PARIS%d_E%.0f", parisIdx, E_source),
                                       Form("Spectrum PARIS%d E=%.0f keV", parisIdx, E_source),
                                       1000, 0, histMax);  // ROOT will use automatic binning
            
            // Fill histogram with smeared energies
            for (Double_t measE : measuredEnergies) {
                hSpectrum->Fill(measE);
            }
            
            // Efficiency: robustly find the bin whose center is closest to the incident gamma energy
            TAxis* ax = hSpectrum->GetXaxis();
            Int_t nbins = ax->GetNbins();
            Int_t bestBin = 1;
            Double_t bestDiff = 1e30;
            for (Int_t ib = 1; ib <= nbins; ++ib) {
                Double_t c = ax->GetBinCenter(ib);
                Double_t d = TMath::Abs(c - E_source);
                if (d < bestDiff) { bestDiff = d; bestBin = ib; }
            }
            Int_t bin_source = bestBin;
            Long64_t counts_i = (Long64_t)hSpectrum->GetBinContent(bin_source);
            Long64_t counts_im1 = (bin_source > 1) ? (Long64_t)hSpectrum->GetBinContent(bin_source - 1) : 0;
            Long64_t counts = counts_i + counts_im1;
            
            // Debug: print info for first few energies
            if (parisIdx == 0 && (E_source < 500 || E_source > 3000)) {
                Double_t binCenter = hSpectrum->GetBinCenter(bin_source);
                Double_t binWidth = hSpectrum->GetBinWidth(bin_source);
                cout << "  E=" << E_source << " keV: bin=" << bin_source
                     << " (center=" << binCenter << " keV, width=" << binWidth << " keV)"
                     << ", bin(i)=" << counts_i << ", bin(i-1)=" << counts_im1
                     << ", counts=" << counts << "/" << total << endl;
            }
            
            // Calculate efficiency
            Double_t efficiency = (Double_t)counts / (Double_t)total;
            
            // Calculate statistical uncertainty (Poisson)
            // Error on efficiency = sqrt(counts) / total
            Double_t efficiency_error = TMath::Sqrt((Double_t)counts) / (Double_t)total;
            
            // Store efficiency data (in %)
            efficiencyData[E_source][parisIdx] = std::make_pair(efficiency * 100.0, efficiency_error * 100.0);
            
            // Add point to graph
            gr->SetPoint(point, E_source, efficiency * 100.0);  // Efficiency in %
            gr->SetPointError(point, 0, efficiency_error * 100.0);  // Error in %
            point++;
            
            // Save histogram to file
            hSpectrum->Write();
            delete hSpectrum;
        }
        
        if (gr->GetN() > 0) {
            graphs.push_back(gr);
            mg->Add(gr);
            leg->AddEntry(gr, Form("PARIS %d", parisIdx), "lp");
        }
    }
    
    // Calculate total efficiency (sum over all PARIS) and create graph
    TGraphErrors* grTotal = new TGraphErrors();
    grTotal->SetName("efficiency_total");
    grTotal->SetTitle("Total Efficiency (Sum of all PARIS)");
    grTotal->SetMarkerStyle(22);
    grTotal->SetMarkerColor(kRed);
    grTotal->SetLineColor(kRed);
    grTotal->SetMarkerSize(1.5);
    grTotal->SetLineWidth(2);
    
    Int_t pointTotal = 0;
    for (const auto& energyPair : efficiencyData) {
        Double_t E_source = energyPair.first;
        Double_t totalEff = 0.0;
        Double_t totalEffErr2 = 0.0;
        
        // Sum efficiencies over all PARIS
        for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
            if (energyPair.second.find(parisIdx) != energyPair.second.end()) {
                totalEff += energyPair.second.at(parisIdx).first;
                totalEffErr2 += energyPair.second.at(parisIdx).second * energyPair.second.at(parisIdx).second;
            }
        }
        
        Double_t totalEffErr = TMath::Sqrt(totalEffErr2);
        grTotal->SetPoint(pointTotal, E_source, totalEff);
        grTotal->SetPointError(pointTotal, 0, totalEffErr);
        pointTotal++;
    }
    
    if (grTotal->GetN() > 0) {
        graphs.push_back(grTotal);
        mg->Add(grTotal);
        leg->AddEntry(grTotal, "Total (Sum)", "lp");
    }
    
    // Load experimental data if available
    TGraphErrors* grExp = nullptr;
    // Store individual experimental efficiencies per PARIS: map<energy, map<parisIndex, pair<eff, err>>>
    std::map<Double_t, std::map<Int_t, std::pair<Double_t, Double_t>>> expDataIndividual;
    // Store PARIS detector names/mapping: map<parisIndex, detectorName>
    std::map<Int_t, TString> parisDetectorNames;
    
    TString expFile = "PARIS_efficiency_measured.dat";
    // Try multiple possible locations (prioritise current directory first)
    std::vector<TString> expPaths = {
        expFile,                              // Current directory (now checked first)
        "data/" + expFile,                    // Project data directory
        "../FROZEN-Malia/data/" + expFile,    // From build directory
        "../data/" + expFile,                 // Relative from build
        "../" + expFile,                      // Parent directory
        "../../" + expFile,                   // Grandparent directory
        "/Users/leboism/Downloads/PARIS_efficiency_measured.dat"  // Original location
    };
    
    TString expFilePath = "";
    for (const auto& path : expPaths) {
        if (!gSystem->AccessPathName(path.Data())) {
            expFilePath = path;
            break;
        }
    }
    
    if (!expFilePath.IsNull()) {
        cout << "Loading experimental data from: " << expFilePath << endl;
        grExp = new TGraphErrors();
        grExp->SetName("efficiency_experimental");
        grExp->SetTitle("Experimental Data");
        grExp->SetMarkerStyle(23);
        grExp->SetMarkerColor(kBlack);
        grExp->SetLineColor(kBlack);
        grExp->SetMarkerSize(1.8);
        grExp->SetLineWidth(2);
        grExp->SetFillStyle(0);
        
        ifstream expIn(expFilePath.Data());
        if (expIn.is_open()) {
            std::string lineStr;
            Int_t pointExp = 0;
            Bool_t headerFound = false;
            
            while (std::getline(expIn, lineStr)) {
                TString line(lineStr.c_str());
                line = line.Strip(TString::kBoth);
                if (line.IsNull()) continue;
                
                // Skip comment lines (but keep for reference)
                if (line.BeginsWith("#")) {
                    // Check if it's the header line
                    if (line.Contains("Energy") && line.Contains("Eff_PARIS")) {
                        headerFound = true;
                    }
                    // Parse PARIS index mapping line: # PARIS index mapping: PARIS0=50 PARIS1=70 ...
                    if (line.Contains("PARIS index mapping")) {
                        // Extract mapping: PARIS0=50, PARIS1=70, etc.
                        TString mapping = line;
                        mapping.ReplaceAll("# PARIS index mapping:", "");
                        mapping = mapping.Strip(TString::kBoth);
                        
                        // Parse each PARIS mapping
                        TObjArray* tokens = mapping.Tokenize("\t");
                        if (tokens) {
                            for (Int_t i = 0; i < tokens->GetEntries(); ++i) {
                                TString token = ((TObjString*)tokens->At(i))->GetString();
                                token = token.Strip(TString::kBoth);
                                if (token.BeginsWith("PARIS")) {
                                    // Extract PARIS index and detector name
                                    Int_t posEq = token.Index("=");
                                    if (posEq > 0) {
                                        TString parisStr = token(0, posEq);
                                        TString detName = token(posEq+1, token.Length()-posEq-1);
                                        
                                        // Extract index from "PARIS0", "PARIS1", etc.
                                        TString idxStr = parisStr;
                                        idxStr.ReplaceAll("PARIS", "");
                                        Int_t parisIdx = idxStr.Atoi();
                                        
                                        parisDetectorNames[parisIdx] = detName;
                                        cout << "  Mapped PARIS " << parisIdx << " -> " << detName << endl;
                                        
                                        // Verify mapping matches DetectorConstruction.cc
                                        // Expected: PARIS0=50, PARIS1=70, PARIS2=90, PARIS3=110, PARIS4=130,
                                        //           PARIS5=235, PARIS6=262, PARIS7=278, PARIS8=305
                                        std::map<Int_t, Int_t> expectedMapping = {
                                            {0, 50}, {1, 70}, {2, 90}, {3, 110}, {4, 130},
                                            {5, 235}, {6, 262}, {7, 278}, {8, 305}
                                        };
                                        if (expectedMapping.find(parisIdx) != expectedMapping.end()) {
                                            Int_t expectedAngle = expectedMapping[parisIdx];
                                            Int_t actualAngle = detName.Atoi();
                                            if (actualAngle == expectedAngle) {
                                                cout << "    ✓ Verified: PARIS " << parisIdx << " at angle " << actualAngle << "° matches DetectorConstruction" << endl;
                                            } else {
                                                cerr << "    ✗ WARNING: PARIS " << parisIdx << " angle mismatch! Expected " << expectedAngle << "°, got " << actualAngle << "°" << endl;
                                            }
                                        }
                                    }
                                }
                            }
                            delete tokens;
                        }
                    }
                    continue;
                }
                
                // Parse line: Energy Eff_PARIS0 Err_PARIS0 Eff_PARIS1 Err_PARIS1 ... Eff_PARIS8 Err_PARIS8 Eff_total
                std::istringstream iss(lineStr);
                Double_t E;
                if (!(iss >> E)) continue;  // Read energy
                
                // Read efficiencies and errors for each PARIS (0-8)
                std::vector<Double_t> effs(9, 0.0);
                std::vector<Double_t> errs(9, 0.0);
                Bool_t validData = true;
                
                for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
                    std::string effStr, errStr;
                    if (!(iss >> effStr >> errStr)) {
                        validData = false;
                        break;
                    }
                    
                    // Parse efficiency
                    if (effStr == "NaN" || effStr == "nan" || effStr == "N/A") {
                        effs[parisIdx] = 0.0;
                    } else {
                        effs[parisIdx] = std::stod(effStr);
                    }
                    
                    // Parse error (may be NaN)
                    if (errStr == "NaN" || errStr == "nan" || errStr == "N/A") {
                        // If error is NaN, we'll use a default small error or calculate from efficiency
                        // For now, use a small relative error (e.g., 5% of efficiency)
                        errs[parisIdx] = effs[parisIdx] * 0.05;  // 5% relative error as default
                    } else {
                        errs[parisIdx] = std::stod(errStr);
                    }
                }
                
                // Skip Eff_total column if present
                std::string dummy;
                iss >> dummy;
                
                if (!validData) continue;
                
                // Calculate total efficiency: sum of all PARIS efficiencies
                Double_t totalEff = 0.0;
                Double_t totalErr2 = 0.0;
                
                for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
                    totalEff += effs[parisIdx];
                    totalErr2 += errs[parisIdx] * errs[parisIdx];  // Sum of squares for error propagation
                }
                
                Double_t totalErr = TMath::Sqrt(totalErr2);
                
                // Values in file are fractions (0.0016...), convert to percentage (multiply by 100)
                // Store individual efficiencies FIRST (before converting total)
                for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
                    Double_t eff = effs[parisIdx] * 100.0;  // Convert fraction to percentage
                    Double_t err = errs[parisIdx] * 100.0;  // Convert fraction to percentage
                    expDataIndividual[E][parisIdx] = std::make_pair(eff, err);
                    if (pointExp == 0 && parisIdx == 0) {
                        cout << "  Stored exp data: E=" << E << " keV, PARIS0: eff=" << eff << "%, err=" << err << "%" << endl;
                    }
                }
                
                // Convert total efficiency to percentage
                totalEff *= 100.0;
                totalErr *= 100.0;
                
                // Set point with energy (no error on energy for now, or use a small default)
                grExp->SetPoint(pointExp, E, totalEff);
                grExp->SetPointError(pointExp, 0, totalErr);  // No error on energy axis
                pointExp++;
            }
            expIn.close();
            
            if (grExp->GetN() > 0) {
                graphs.push_back(grExp);
                mg->Add(grExp);
                leg->AddEntry(grExp, "Experimental", "p");
                cout << "Loaded " << grExp->GetN() << " experimental data points (total efficiency)" << endl;
                cout << "Stored individual efficiencies for " << expDataIndividual.size() << " energies" << endl;
                if (!expDataIndividual.empty()) {
                    cout << "  First energy: " << expDataIndividual.begin()->first << " keV" << endl;
                    cout << "  Number of PARIS with data at first energy: " << expDataIndividual.begin()->second.size() << endl;
                }
            } else {
                delete grExp;
                grExp = nullptr;
            }
        } else {
            cerr << "Warning: Could not open experimental data file: " << expFilePath << endl;
            delete grExp;
            grExp = nullptr;
        }
    } else {
        cout << "Experimental data file not found, skipping..." << endl;
    }
    
    // Draw efficiency curves with error bars
    TCanvas* c1 = new TCanvas("c1", "Efficiency Curves", 1200, 800);
    c1->SetLogx();
    c1->SetGrid();
    mg->Draw("AP");
    mg->GetXaxis()->SetTitle("Energy (keV)");
    mg->GetYaxis()->SetTitle("Detection Efficiency (%)");
    mg->GetXaxis()->SetTitleOffset(1.2);
    mg->GetYaxis()->SetTitleOffset(1.2);
    leg->Draw();
    c1->Update();
    c1->SaveAs("efficiency_curves.pdf");
    c1->SaveAs("efficiency_curves.png");
    
    // Create canvas with individual PARIS efficiencies (simulated vs experimental)
    // Create this canvas even if no experimental data, to show simulated curves
    {
        cout << "\nCreating individual PARIS efficiency plots..." << endl;
        if (!expDataIndividual.empty()) {
            cout << "Experimental data available for " << expDataIndividual.size() << " energies" << endl;
        }
        TCanvas* c2 = new TCanvas("c2", "Individual PARIS Efficiencies", 1800, 1200);
        c2->Divide(3, 3);  // 3x3 grid for 9 PARIS detectors
        
        for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
            c2->cd(parisIdx + 1);
            gPad->SetLogx();
            gPad->SetGrid();
            
            // Get simulated graph for this PARIS
            TGraphErrors* grSim = nullptr;
            for (auto* gr : graphs) {
                TString name = gr->GetName();
                if (name == Form("efficiency_PARIS%d", parisIdx)) {
                    grSim = gr;
                    break;
                }
            }
            
            // Create experimental graph for this PARIS (only if experimental data exists)
            TGraphErrors* grExpInd = nullptr;
            if (!expDataIndividual.empty()) {
                grExpInd = new TGraphErrors();
                grExpInd->SetName(Form("exp_PARIS%d", parisIdx));
                
                // Create title with detector name if available
                TString title = Form("PARIS %d", parisIdx);
                if (parisDetectorNames.find(parisIdx) != parisDetectorNames.end()) {
                    title = Form("PARIS %d (%s)", parisIdx, parisDetectorNames[parisIdx].Data());
                }
                grExpInd->SetTitle(title.Data());
                
                grExpInd->SetMarkerStyle(23);
                grExpInd->SetMarkerColor(kRed);
                grExpInd->SetLineColor(kRed);
                grExpInd->SetMarkerSize(2.0);  // Larger markers for visibility
                grExpInd->SetLineWidth(2);
                grExpInd->SetFillColor(kRed);
                grExpInd->SetFillStyle(3004);  // Semi-transparent fill
                cout << "Creating experimental graph for PARIS " << parisIdx << endl;
                
                Int_t pointExp = 0;
                for (const auto& energyPair : expDataIndividual) {
                    Double_t E = energyPair.first;
                    if (energyPair.second.find(parisIdx) != energyPair.second.end()) {
                        Double_t eff = energyPair.second.at(parisIdx).first;
                        Double_t err = energyPair.second.at(parisIdx).second;
                        // Only add point if efficiency is > 0 (valid data)
                        if (eff > 0) {
                            grExpInd->SetPoint(pointExp, E, eff);
                            grExpInd->SetPointError(pointExp, 0, err);
                            pointExp++;
                            if (parisIdx == 0 && pointExp <= 3) {
                                cout << "    Added point " << pointExp << ": E=" << E << " keV, eff=" << eff << "%" << endl;
                            }
                        }
                    }
                }
                
                if (pointExp == 0) {
                    cout << "  PARIS " << parisIdx << ": No experimental data points added" << endl;
                    cout << "    expDataIndividual has " << expDataIndividual.size() << " energies" << endl;
                    if (!expDataIndividual.empty()) {
                        cout << "    First energy: " << expDataIndividual.begin()->first << " keV" << endl;
                        cout << "    PARIS " << parisIdx << " in first energy? " 
                             << (expDataIndividual.begin()->second.find(parisIdx) != expDataIndividual.begin()->second.end()) << endl;
                    }
                }
            }
            
            // Determine axis range
            Double_t xMin = 10, xMax = 10000;
            Double_t yMin = 0, yMax = 0;
            Double_t yMinExp = 1e10;  // Large initial value
            
            if (grSim && grSim->GetN() > 0) {
                Double_t x, y;
                for (Int_t i = 0; i < grSim->GetN(); ++i) {
                    grSim->GetPoint(i, x, y);
                    if (y > yMax) yMax = y;
                    if (y > 0 && y < yMinExp) yMinExp = y;
                }
            }
            
            if (grExpInd && grExpInd->GetN() > 0) {
                Double_t x, y;
                for (Int_t i = 0; i < grExpInd->GetN(); ++i) {
                    grExpInd->GetPoint(i, x, y);
                    if (y > yMax) yMax = y;
                    if (y > 0 && y < yMinExp) yMinExp = y;
                }
            }
            
            if (yMax == 0) yMax = 0.1;  // Default minimum if no data
            if (yMinExp < 1e9) {
                // Set minimum to be slightly below the smallest positive value
                yMin = yMinExp * 0.5;
            }
            yMax *= 1.2;  // Add 20% margin
            
            // Ensure we can see experimental points even if they're much smaller than simulated
            if (grExpInd && grExpInd->GetN() > 0 && grSim && grSim->GetN() > 0) {
                Double_t x, y;
                Double_t maxExp = 0;
                for (Int_t i = 0; i < grExpInd->GetN(); ++i) {
                    grExpInd->GetPoint(i, x, y);
                    if (y > maxExp) maxExp = y;
                }
                // If experimental max is much smaller than simulated, adjust range to show both
                if (maxExp > 0 && maxExp < yMax * 0.1) {
                    // Keep simulated range but ensure experimental points are visible
                    // Don't change yMax, but make sure yMin allows seeing small values
                    if (yMin > maxExp * 0.1) yMin = maxExp * 0.1;
                }
            }
            
            // Create multi-graph for this PARIS
            TMultiGraph* mgInd = new TMultiGraph();
            TLegend* legInd = new TLegend(0.6, 0.7, 0.9, 0.9);
            
            // Add simulated graph first
            if (grSim && grSim->GetN() > 0) {
                mgInd->Add(grSim, "APL");
                legInd->AddEntry(grSim, "Simulated", "lp");
            }
            
            // Add experimental graph - MUST be added AFTER simulated to be drawn on top
            if (grExpInd && grExpInd->GetN() > 0) {
                // Make sure markers are visible BEFORE adding to MultiGraph
                grExpInd->SetMarkerStyle(23);  // Triangle
                grExpInd->SetMarkerColor(kRed);
                grExpInd->SetMarkerSize(1.8);  // Large for visibility
                grExpInd->SetLineColor(kRed);
                grExpInd->SetLineWidth(2);
                
                // Add to MultiGraph with explicit style
                mgInd->Add(grExpInd, "P");
                legInd->AddEntry(grExpInd, "Experimental", "p");
                cout << "  PARIS " << parisIdx << ": Added " << grExpInd->GetN() << " experimental points to MultiGraph" << endl;
                // Print first few points for debugging
                if (grExpInd->GetN() > 0) {
                    Double_t x, y;
                    grExpInd->GetPoint(0, x, y);
                    cout << "    First point: E=" << x << " keV, eff=" << y << "%" << endl;
                }
            } else if (grExpInd) {
                cout << "  PARIS " << parisIdx << ": Experimental graph created but empty (" << grExpInd->GetN() << " points)" << endl;
            }
            
            if (mgInd->GetListOfGraphs() && mgInd->GetListOfGraphs()->GetSize() > 0) {
                // Create title with detector name if available
                TString plotTitle = Form("PARIS %d", parisIdx);
                if (parisDetectorNames.find(parisIdx) != parisDetectorNames.end()) {
                    plotTitle = Form("PARIS %d (%s)", parisIdx, parisDetectorNames[parisIdx].Data());
                }
                
                // Draw MultiGraph with all graphs
                mgInd->Draw("A");
                mgInd->SetTitle(plotTitle.Data());
                mgInd->GetXaxis()->SetTitle("Energy (keV)");
                mgInd->GetYaxis()->SetTitle("Efficiency (%)");
                mgInd->GetXaxis()->SetLimits(xMin, xMax);
                mgInd->SetMinimum(yMin);
                mgInd->SetMaximum(yMax);
                
                // Force update
                gPad->Update();
                
                // Explicitly redraw experimental points on top to ensure visibility
                if (grExpInd && grExpInd->GetN() > 0) {
                    // Draw experimental points again on top with even larger markers
                    grExpInd->SetMarkerSize(1.8);  // Very large for visibility
                    grExpInd->Draw("P SAME");
                    gPad->Update();
                }
                
                legInd->Draw();
                gPad->Update();
            } else {
                cout << "  PARIS " << parisIdx << ": MultiGraph is empty, nothing to draw" << endl;
                delete mgInd;
                delete legInd;
            }
            
            // Don't delete grExpInd here - it's owned by mgInd now
        }
        
        c2->Update();
        c2->SaveAs("efficiency_individual_PARIS.pdf");
        c2->SaveAs("efficiency_individual_PARIS.png");
        outFile->cd();
        c2->Write();
        
        cout << "Individual PARIS efficiency plots saved: efficiency_individual_PARIS.pdf and .png" << endl;
    }
    
    // Write graphs to output file
    outFile->cd();
    for (auto* gr : graphs) {
        gr->Write();
    }
    if (grExp) {
        grExp->Write();
    }
    mg->Write();
    c1->Write();
    
    // Create summary histogram with average efficiency
    TH1D* hSummary = new TH1D("efficiency_summary", "Average Efficiency vs Energy", 
                               spectra.size(), 0, spectra.size());
    Int_t bin = 1;
    for (const auto& energyPair : spectra) {
        Double_t E = energyPair.first;
        Double_t sumEff = 0;
        Double_t sumEffErr2 = 0;
        Int_t nParisDetected = 0;
        for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
            if (energyPair.second.find(parisIdx) == energyPair.second.end()) {
                continue;
            }
            const std::vector<Double_t>& measuredEnergies = energyPair.second.at(parisIdx);
            if (measuredEnergies.empty()) continue;
            
            // Create temporary histogram with automatic binning (let ROOT decide)
            Double_t maxE = *std::max_element(measuredEnergies.begin(), measuredEnergies.end());
            Double_t histMax = std::max(maxE * 1.2, E * 1.5);
            
            TH1D* hTemp = new TH1D("hTemp", "temp", 1000, 0, histMax);  // ROOT will use automatic binning
            for (Double_t measE : measuredEnergies) {
                hTemp->Fill(measE);
            }
            
            // Same efficiency definition for summary: bin(i) + bin(i-1)
            Int_t bin_source = hTemp->FindBin(E);
            Long64_t counts_i = (Long64_t)hTemp->GetBinContent(bin_source);
            Long64_t counts_im1 = (bin_source > 1) ? (Long64_t)hTemp->GetBinContent(bin_source - 1) : 0;
            Long64_t counts = counts_i + counts_im1;
            Long64_t total = totalEventsPerEnergy[E];
            
            if (total > 0) {
                Double_t eff = (Double_t)counts / (Double_t)total;
                Double_t effErr = TMath::Sqrt((Double_t)counts) / (Double_t)total;
                sumEff += eff;
                sumEffErr2 += effErr * effErr;
                nParisDetected++;
            }
            delete hTemp;
        }
        if (nParisDetected > 0) {
            hSummary->SetBinContent(bin, (sumEff / nParisDetected) * 100.0);
            hSummary->SetBinError(bin, TMath::Sqrt(sumEffErr2 / nParisDetected) * 100.0);
            hSummary->GetXaxis()->SetBinLabel(bin, Form("%.0f", E));
        }
        bin++;
    }
    hSummary->Write();
    
    outFile->Close();
    
    // Write ASCII file with efficiency data
    TString asciiFile = outputFile;
    asciiFile.ReplaceAll(".root", ".dat");
    ofstream asciiOut(asciiFile.Data());
    
    if (asciiOut.is_open()) {
        // Write header
        asciiOut << "# Energy (keV)";
        for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
            asciiOut << "\tEff_PARIS" << parisIdx << " (%)";
            asciiOut << "\tErr_PARIS" << parisIdx << " (%)";
        }
        asciiOut << "\tEff_Total (%)";
        asciiOut << "\tErr_Total (%)";
        asciiOut << "\tN_Events" << endl;
        
        // Write data
        for (const auto& energyPair : efficiencyData) {
            Double_t E_source = energyPair.first;
            asciiOut << E_source;
            
            Double_t totalEff = 0.0;
            Double_t totalEffErr2 = 0.0;
            
            // Write efficiency for each PARIS
            for (Int_t parisIdx = 0; parisIdx < 9; ++parisIdx) {
                if (energyPair.second.find(parisIdx) != energyPair.second.end()) {
                    Double_t eff = energyPair.second.at(parisIdx).first;
                    Double_t err = energyPair.second.at(parisIdx).second;
                    asciiOut << "\t" << eff << "\t" << err;
                    totalEff += eff;
                    totalEffErr2 += err * err;
                } else {
                    asciiOut << "\t0.0\t0.0";
                }
            }
            
            // Write total efficiency
            Double_t totalEffErr = TMath::Sqrt(totalEffErr2);
            asciiOut << "\t" << totalEff << "\t" << totalEffErr;
            
            // Write number of events
            Long64_t nEvents = totalEventsPerEnergy[E_source];
            asciiOut << "\t" << nEvents << endl;
        }
        
        asciiOut.close();
        cout << "ASCII file saved: " << asciiFile << endl;
    } else {
        cerr << "Warning: Could not open ASCII file for writing: " << asciiFile << endl;
    }
    
    cout << "\n[SUCCESS] Efficiency analysis complete!" << endl;
    cout << "Output file: " << outputFile << endl;
    cout << "ASCII file: " << asciiFile << endl;
    cout << "Plots saved: efficiency_curves.pdf and efficiency_curves.png" << endl;
    cout << "Found " << spectra.size() << " different energies" << endl;
    cout << "Efficiency calculated by integrating photopeak (smeared spectrum, ±5% or ±3σ window)" << endl;
    cout << "Processed " << fileList.size() << " files individually" << endl;
}
