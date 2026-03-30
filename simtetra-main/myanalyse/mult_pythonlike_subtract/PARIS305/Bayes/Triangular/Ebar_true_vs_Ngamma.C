#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:07:43 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2450249,134.3414,2.205224,966.0748);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1099[11] = { 1.261665, 1.776822, 0.5547313, 0.1007915, 0.01395006, 0.001767151, 0.0002184214, 2.353988e-05, 2.769184e-06, 4.27756e-07, 2.031444e-07 };
   Double_t Graph0_fy1099[11] = { 815.8683, 797.1669, 788.3311, 780.7493, 781.8519, 790.8326, 775.6615, 659.7091, 644.2288, 346.0421, 423.0661 };
   Double_t Graph0_fex1099[11] = { 0.009121511, 0.005176716, 0.001793768, 0.0005715588, 0.0001937093, 6.407055e-05, 1.813948e-05, 3.738628e-06, 8.797322e-07, 2.719109e-07, 1.757222e-07 };
   Double_t Graph0_fey1099[11] = { 4.433842, 1.842806, 2.482826, 5.263699, 12.8465, 30.04389, 51.79105, 100.9433, 134.753, 73.07844, 7.450581e-06 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1099,Graph0_fy1099,Graph0_fex1099,Graph0_fey1099);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01099 = new TH1F("Graph_Graph01099","PARIS305 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,1.960199);
   Graph_Graph01099->SetMinimum(217.5147);
   Graph_Graph01099->SetMaximum(882.9015);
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
