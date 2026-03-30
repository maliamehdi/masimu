#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:35 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-13.65027,-60302.2,67.27577,73281.14);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1180[11] = { 0.1999514, 0.452535, 0.02784881, 0.09420379, 0.4126195, 1.895164, 4.847381, 12.78968, 21.60679, 34.94159, 0 };
   Double_t Graph0_fy1180[11] = { 697.297, 795.7159, 6489.47, 6413.081, 4851.684, 2719.687, 2081.027, 1318.184, 1527.095, 748.7191, 0 };
   Double_t Graph0_fex1180[11] = { 0.1008353, 0.2728504, 0.190446, 0.09025713, 0.188197, 0.4651704, 1.343721, 2.573885, 7.74744, 18.84651, 0 };
   Double_t Graph0_fey1180[11] = { 435.2916, 548.5867, 44527.78, 6705.412, 2597.681, 895.0264, 824.3154, 471.52, 998.3462, 720.5159, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1180,Graph0_fy1180,Graph0_fex1180,Graph0_fey1180);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01180 = new TH1F("Graph_Graph01180","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-5.557666,59.18316);
   Graph_Graph01180->SetMinimum(-46943.86);
   Graph_Graph01180->SetMaximum(59922.8);
   Graph_Graph01180->SetDirectory(nullptr);
   Graph_Graph01180->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01180->SetLineColor(ci);
   Graph_Graph01180->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01180->GetXaxis()->SetLabelFont(42);
   Graph_Graph01180->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01180->GetXaxis()->SetTitleFont(42);
   Graph_Graph01180->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01180->GetYaxis()->SetLabelFont(42);
   Graph_Graph01180->GetYaxis()->SetTitleFont(42);
   Graph_Graph01180->GetZaxis()->SetLabelFont(42);
   Graph_Graph01180->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01180->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01180);
   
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
