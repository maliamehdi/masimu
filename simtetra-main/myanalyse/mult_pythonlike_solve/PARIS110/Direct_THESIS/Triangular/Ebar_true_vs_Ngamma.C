#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:18:58 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-40.42199,-8531.755,201.6372,15418.81);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1048[11] = { 0.1187788, 0.211423, 0.04598313, 0.1041939, 0.842793, 2.796681, 4.72908, 9.422795, 10.83613, 31.2522, 110.7249 };
   Double_t Graph0_fy1048[11] = { 858.481, 950.9542, 3443.527, 4664.452, 3193.601, 2306.572, 1665.946, 1164.634, 808.528, 502.3548, 247.6182 };
   Double_t Graph0_fex1048[11] = { 0.07291706, 0.1684365, 0.1247717, 0.06569622, 0.2038973, 0.463715, 1.065762, 2.096193, 4.491032, 14.65668, 50.56914 };
   Double_t Graph0_fey1048[11] = { 246.8016, 384.7707, 7983.521, 1861.882, 341.2709, 258.3549, 269.1303, 159.9457, 144.8768, 121.8239, 41.33877 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1048,Graph0_fy1048,Graph0_fex1048,Graph0_fey1048);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01048 = new TH1F("Graph_Graph01048","PARIS110 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-16.21607,177.4313);
   Graph_Graph01048->SetMinimum(-6136.699);
   Graph_Graph01048->SetMaximum(13023.75);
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
