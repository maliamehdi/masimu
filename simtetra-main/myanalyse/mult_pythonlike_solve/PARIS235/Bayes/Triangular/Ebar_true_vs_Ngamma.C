#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:19:53 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-8.250372,-1187.279,41.22998,12253.46);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1063[11] = { 0.2853189, 0.1762943, 0.3199053, 0.06411157, 0.2794472, 1.266007, 2.582191, 7.58412, 7.44708, 2.535298, 17.32729 };
   Double_t Graph0_fy1063[11] = { 914.898, 1205.045, 997.4492, 5295.445, 4056.79, 2900.456, 1348.933, 873.8406, 1035.055, 333.1931, 174.2172 };
   Double_t Graph0_fex1063[11] = { 0.0658477, 0.1563525, 0.1418077, 0.06775842, 0.1718551, 0.5153058, 0.9202717, 1.469654, 2.372507, 2.249649, 15.65596 };
   Double_t Graph0_fey1063[11] = { 103.4003, 598.2312, 236.9219, 4638.021, 1492.432, 791.3998, 267.974, 124.1336, 290.3592, 0, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1063,Graph0_fy1063,Graph0_fex1063,Graph0_fey1063);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01063 = new TH1F("Graph_Graph01063","PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-3.302337,36.28194);
   Graph_Graph01063->SetMinimum(156.7955);
   Graph_Graph01063->SetMaximum(10909.39);
   Graph_Graph01063->SetDirectory(nullptr);
   Graph_Graph01063->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01063->SetLineColor(ci);
   Graph_Graph01063->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01063->GetXaxis()->SetLabelFont(42);
   Graph_Graph01063->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetXaxis()->SetTitleFont(42);
   Graph_Graph01063->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01063->GetYaxis()->SetLabelFont(42);
   Graph_Graph01063->GetYaxis()->SetTitleFont(42);
   Graph_Graph01063->GetZaxis()->SetLabelFont(42);
   Graph_Graph01063->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01063);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
