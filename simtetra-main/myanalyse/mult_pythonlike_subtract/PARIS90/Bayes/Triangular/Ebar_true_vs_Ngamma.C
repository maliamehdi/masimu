#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:02:27 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.278538,96.77497,2.506842,1345.906);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1027[11] = { 1.434129, 2.019364, 0.6298394, 0.1145601, 0.01577696, 0.001956551, 0.0002603199, 3.04784e-05, 5.22231e-06, 9.775744e-07, 6.11477e-07 };
   Double_t Graph0_fy1027[11] = { 840.9741, 822.748, 811.9197, 804.5754, 797.3796, 812.7494, 755.1372, 665.7696, 865.0999, 355.242, 498.4479 };
   Double_t Graph0_fex1027[11] = { 0.01129629, 0.006366753, 0.002098284, 0.000611444, 0.0002003316, 6.356424e-05, 1.904491e-05, 4.492704e-06, 1.263458e-06, 4.170412e-07, 3.205282e-07 };
   Double_t Graph0_fey1027[11] = { 4.672795, 1.916436, 2.45352, 4.937625, 12.19003, 28.47959, 48.06149, 65.22436, 272.6175, 50.27853, 106.6077 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1027,Graph0_fy1027,Graph0_fex1027,Graph0_fey1027);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01027 = new TH1F("Graph_Graph01027","PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.228304);
   Graph_Graph01027->SetMinimum(221.6881);
   Graph_Graph01027->SetMaximum(1220.993);
   Graph_Graph01027->SetDirectory(nullptr);
   Graph_Graph01027->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01027->SetLineColor(ci);
   Graph_Graph01027->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01027->GetXaxis()->SetLabelFont(42);
   Graph_Graph01027->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetXaxis()->SetTitleFont(42);
   Graph_Graph01027->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01027->GetYaxis()->SetLabelFont(42);
   Graph_Graph01027->GetYaxis()->SetTitleFont(42);
   Graph_Graph01027->GetZaxis()->SetLabelFont(42);
   Graph_Graph01027->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01027);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
