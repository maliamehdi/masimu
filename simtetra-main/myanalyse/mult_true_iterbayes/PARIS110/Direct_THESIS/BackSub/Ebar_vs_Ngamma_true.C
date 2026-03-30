#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:00 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-40.65353,-11422.68,202.7673,18309.73);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1096[11] = { 0.1187788, 0.211423, 0.04598313, 0.1041939, 0.842793, 2.796681, 4.72908, 9.422795, 10.83613, 31.2522, 110.7249 };
   Double_t Graph0_fy1096[11] = { 858.481, 950.9542, 3443.527, 4664.452, 3193.601, 2306.572, 1665.946, 1164.634, 808.528, 502.3548, 247.6182 };
   Double_t Graph0_fex1096[11] = { 0.07410998, 0.1698563, 0.1293716, 0.06373229, 0.2043328, 0.4558524, 1.087559, 2.068525, 4.45907, 13.22639, 51.47229 };
   Double_t Graph0_fey1096[11] = { 649.3786, 894.132, 9910.805, 3371.021, 997.9296, 539.4185, 558.9985, 412.7521, 478.9506, 333.7065, 173.919 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1096,Graph0_fy1096,Graph0_fex1096,Graph0_fey1096);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01096 = new TH1F("Graph_Graph01096","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-16.31144,178.4252);
   Graph_Graph01096->SetMinimum(-8449.439);
   Graph_Graph01096->SetMaximum(15336.49);
   Graph_Graph01096->SetDirectory(nullptr);
   Graph_Graph01096->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01096->SetLineColor(ci);
   Graph_Graph01096->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01096->GetXaxis()->SetLabelFont(42);
   Graph_Graph01096->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01096->GetXaxis()->SetTitleFont(42);
   Graph_Graph01096->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01096->GetYaxis()->SetLabelFont(42);
   Graph_Graph01096->GetYaxis()->SetTitleFont(42);
   Graph_Graph01096->GetZaxis()->SetLabelFont(42);
   Graph_Graph01096->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01096->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01096);
   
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
