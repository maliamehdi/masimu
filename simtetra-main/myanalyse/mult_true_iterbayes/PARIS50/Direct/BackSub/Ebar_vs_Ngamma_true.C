#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:28 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-33.67697,-24910.99,167.8361,30896.53);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1018[11] = { 0.08882898, 0.01783809, 0.05654658, 0.03627241, 0.4496363, 1.355124, 4.342342, 8.359407, 12.34898, 27.07915, 85.65866 };
   Double_t Graph0_fy1018[11] = { 1063.803, 2992.768, 5078.957, 6050.156, 3565.418, 2263.472, 1657.183, 1498.47, 903.0973, 535.029, 170.4811 };
   Double_t Graph0_fex1018[11] = { 0.05229861, 0.1092925, 0.1017789, 0.05930901, 0.1825756, 0.4338852, 0.9284038, 2.162022, 4.765357, 13.62685, 48.59194 };
   Double_t Graph0_fey1018[11] = { 705.7324, 18602.51, 9261.669, 11235.19, 1784.075, 955.4161, 581.9405, 754.2448, 575.5976, 394.2574, 137.8087 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1018,Graph0_fy1018,Graph0_fex1018,Graph0_fey1018);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01018 = new TH1F("Graph_Graph01018","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-13.52566,147.6848);
   Graph_Graph01018->SetMinimum(-19330.24);
   Graph_Graph01018->SetMaximum(25315.78);
   Graph_Graph01018->SetDirectory(nullptr);
   Graph_Graph01018->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01018->SetLineColor(ci);
   Graph_Graph01018->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01018->GetXaxis()->SetLabelFont(42);
   Graph_Graph01018->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetXaxis()->SetTitleFont(42);
   Graph_Graph01018->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01018->GetYaxis()->SetLabelFont(42);
   Graph_Graph01018->GetYaxis()->SetTitleFont(42);
   Graph_Graph01018->GetZaxis()->SetLabelFont(42);
   Graph_Graph01018->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01018);
   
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
