#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:18:19 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-25.09216,-692.0021,125.2968,7964.487);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1039[11] = { 0.1312443, 0.1284443, 0.1789868, 0.0653014, 0.5209627, 2.096191, 3.39942, 6.971319, 5.99921, 16.68777, 69.69212 };
   Double_t Graph0_fy1039[11] = { 795.7376, 925.0556, 551.5859, 4243.18, 3199.904, 2088.521, 1473.11, 943.1282, 751.3737, 434.1498, 232.4857 };
   Double_t Graph0_fex1039[11] = { 0.06929233, 0.1557775, 0.1272107, 0.04893337, 0.1610333, 0.4072578, 0.8603999, 1.342316, 2.408988, 6.330962, 30.53983 };
   Double_t Graph0_fey1039[11] = { 205.1775, 582.3897, 206.8376, 2227.849, 420.8793, 244.586, 219.4967, 111.3765, 151.1976, 94.63623, 39.54475 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1039,Graph0_fy1039,Graph0_fex1039,Graph0_fey1039);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01039 = new TH1F("Graph_Graph01039","PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-10.05326,110.2579);
   Graph_Graph01039->SetMinimum(173.6469);
   Graph_Graph01039->SetMaximum(7098.838);
   Graph_Graph01039->SetDirectory(nullptr);
   Graph_Graph01039->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01039->SetLineColor(ci);
   Graph_Graph01039->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01039->GetXaxis()->SetLabelFont(42);
   Graph_Graph01039->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetXaxis()->SetTitleFont(42);
   Graph_Graph01039->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01039->GetYaxis()->SetLabelFont(42);
   Graph_Graph01039->GetYaxis()->SetTitleFont(42);
   Graph_Graph01039->GetZaxis()->SetLabelFont(42);
   Graph_Graph01039->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01039);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
