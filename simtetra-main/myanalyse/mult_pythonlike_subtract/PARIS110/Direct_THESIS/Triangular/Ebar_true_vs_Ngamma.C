#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:04:02 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3159077,3.713239,2.843169,1214.736);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1048[11] = { 1.628789, 2.291392, 0.7151541, 0.1304483, 0.01798847, 0.002281535, 0.0003016501, 4.398514e-05, 8.671964e-06, 2.712282e-06, 1.453414e-06 };
   Double_t Graph0_fy1048[11] = { 851.4257, 833.4956, 825.2017, 818.7635, 827.4736, 859.2015, 896.5564, 889.1515, 598.2251, 481.4194, 247.6182 };
   Double_t Graph0_fex1048[11] = { 0.01098704, 0.006118084, 0.002118144, 0.000661483, 0.0002101481, 6.887042e-05, 2.173122e-05, 6.940169e-06, 2.337959e-06, 1.169528e-06, 6.646199e-07 };
   Double_t Graph0_fey1048[11] = { 5.920877, 2.588515, 3.508926, 6.969447, 15.88335, 41.63797, 87.36435, 123.7475, 105.0837, 114.7647, 42.06776 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1048,Graph0_fy1048,Graph0_fex1048,Graph0_fey1048);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01048 = new TH1F("Graph_Graph01048","PARIS110 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.527262);
   Graph_Graph01048->SetMinimum(124.8155);
   Graph_Graph01048->SetMaximum(1093.634);
   Graph_Graph01048->SetDirectory(nullptr);
   Graph_Graph01048->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01048->SetLineColor(ci);
   Graph_Graph01048->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01048->GetXaxis()->SetLabelFont(42);
   Graph_Graph01048->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01048->GetXaxis()->SetTitleFont(42);
   Graph_Graph01048->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01048->GetYaxis()->SetLabelFont(42);
   Graph_Graph01048->GetYaxis()->SetTitleFont(42);
   Graph_Graph01048->GetZaxis()->SetLabelFont(42);
   Graph_Graph01048->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01048->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01048);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
