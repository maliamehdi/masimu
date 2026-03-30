#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:22:23 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-7.650037,-12904.68,37.52778,16339.02);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1099[11] = { 0.2997211, 0.05270665, 0.02199103, 0.1186652, 0.2641631, 1.191959, 4.323553, 6.596846, 4.205329, 5.30721, 15.47607 };
   Double_t Graph0_fy1099[11] = { 458.5441, 739.0548, 1717.173, 2623.601, 4056.299, 2368.873, 1261.671, 715.9153, 786.0098, 346.0421, 423.0661 };
   Double_t Graph0_fex1099[11] = { 0.06764692, 0.1731069, 0.1412023, 0.07585355, 0.1479629, 0.4491719, 0.9248275, 1.195175, 1.747761, 3.361313, 14.52208 };
   Double_t Graph0_fey1099[11] = { 70.51001, 1778.279, 9747.9, 1477.848, 1296.111, 592.6586, 175.1152, 121.1428, 184.6151, 72.59896, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1099,Graph0_fy1099,Graph0_fex1099,Graph0_fey1099);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01099 = new TH1F("Graph_Graph01099","PARIS305 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-3.132255,33.01);
   Graph_Graph01099->SetMinimum(-9980.308);
   Graph_Graph01099->SetMaximum(13414.65);
   Graph_Graph01099->SetDirectory(nullptr);
   Graph_Graph01099->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01099->SetLineColor(ci);
   Graph_Graph01099->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01099->GetXaxis()->SetLabelFont(42);
   Graph_Graph01099->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01099->GetXaxis()->SetTitleFont(42);
   Graph_Graph01099->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01099->GetYaxis()->SetLabelFont(42);
   Graph_Graph01099->GetYaxis()->SetTitleFont(42);
   Graph_Graph01099->GetZaxis()->SetLabelFont(42);
   Graph_Graph01099->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01099->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01099);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
