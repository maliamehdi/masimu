#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:06:04 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.6086648,-44.30497,5.477983,1358.646);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1075[11] = { 3.139149, 4.407156, 1.374297, 0.2501616, 0.03411893, 0.004365541, 0.0005270905, 7.103344e-05, 2.442086e-05, 1.193636e-06, 8.071524e-07 };
   Double_t Graph0_fy1075[11] = { 857.1952, 835.916, 826.7381, 821.1013, 807.9518, 802.843, 793.5735, 996.9347, 274.8047, 472.6468, 435.4864 };
   Double_t Graph0_fex1075[11] = { 0.03524963, 0.01949736, 0.005995971, 0.001483782, 0.000421703, 0.0001361971, 3.998321e-05, 9.914963e-06, 1.045687e-05, 6.286339e-07, 5.089755e-07 };
   Double_t Graph0_fey1075[11] = { 5.850658, 2.319055, 2.68813, 4.888983, 11.61552, 25.8275, 50.11177, 127.8865, 85.28445, 65.87027, 137.4306 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1075,Graph0_fy1075,Graph0_fex1075,Graph0_fey1075);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01075 = new TH1F("Graph_Graph01075","PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,4.869318);
   Graph_Graph01075->SetMinimum(95.99018);
   Graph_Graph01075->SetMaximum(1218.351);
   Graph_Graph01075->SetDirectory(nullptr);
   Graph_Graph01075->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01075->SetLineColor(ci);
   Graph_Graph01075->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01075->GetXaxis()->SetLabelFont(42);
   Graph_Graph01075->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetXaxis()->SetTitleFont(42);
   Graph_Graph01075->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01075->GetYaxis()->SetLabelFont(42);
   Graph_Graph01075->GetYaxis()->SetTitleFont(42);
   Graph_Graph01075->GetZaxis()->SetLabelFont(42);
   Graph_Graph01075->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01075);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
