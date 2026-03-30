#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:53 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-25.01448,-2629.71,124.8835,10564.31);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1078[11] = { 0.1312443, 0.1284443, 0.1789868, 0.0653014, 0.5209627, 2.096191, 3.39942, 6.971319, 5.99921, 16.68777, 69.69212 };
   Double_t Graph0_fy1078[11] = { 795.7376, 925.0556, 551.5859, 4243.18, 3199.904, 2088.521, 1473.11, 943.1282, 751.3737, 434.1498, 232.4857 };
   Double_t Graph0_fex1078[11] = { 0.06757724, 0.1599228, 0.1357904, 0.05780614, 0.1626014, 0.4139348, 0.8400052, 1.323891, 2.427976, 6.102197, 30.20838 };
   Double_t Graph0_fey1078[11] = { 512.0168, 1355.762, 602.6968, 4122.126, 1223.952, 519.5505, 462.5901, 259.1627, 410.7673, 246.9477, 152.0702 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1078,Graph0_fy1078,Graph0_fex1078,Graph0_fey1078);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01078 = new TH1F("Graph_Graph01078","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-10.02468,109.8937);
   Graph_Graph01078->SetMinimum(-1310.307);
   Graph_Graph01078->SetMaximum(9244.908);
   Graph_Graph01078->SetDirectory(nullptr);
   Graph_Graph01078->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01078->SetLineColor(ci);
   Graph_Graph01078->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01078->GetXaxis()->SetLabelFont(42);
   Graph_Graph01078->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01078->GetXaxis()->SetTitleFont(42);
   Graph_Graph01078->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01078->GetYaxis()->SetLabelFont(42);
   Graph_Graph01078->GetYaxis()->SetTitleFont(42);
   Graph_Graph01078->GetZaxis()->SetLabelFont(42);
   Graph_Graph01078->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01078->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01078);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2583742,0.9183227,0.7416258,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEN->Modified();
   cEN->SetSelected(cEN);
}
