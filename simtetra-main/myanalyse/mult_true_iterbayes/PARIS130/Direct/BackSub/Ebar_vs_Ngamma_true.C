#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:08 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-21.72847,-10311.24,108.3294,22599.55);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1114[11] = { 0.2740749, 0.649238, 0.3005798, 0.05309212, 0.3864241, 1.624246, 5.947021, 6.872289, 16.18818, 54.3352, 0 };
   Double_t Graph0_fy1114[11] = { 592.2907, 659.029, 410.3703, 6144.156, 3989.624, 2394.689, 1556.261, 1492.702, 806.4847, 177.5628, 0 };
   Double_t Graph0_fex1114[11] = { 0.2198948, 0.6397969, 0.3527454, 0.09005734, 0.1978334, 0.5538283, 1.601509, 2.586752, 5.75186, 32.31785, 0 };
   Double_t Graph0_fey1114[11] = { 537.9059, 696.3076, 702.8988, 10970.26, 2478.256, 1072.504, 576.8752, 862.6953, 457.3606, 139.8112, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1114,Graph0_fy1114,Graph0_fex1114,Graph0_fey1114);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01114 = new TH1F("Graph_Graph01114","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-8.722687,95.32357);
   Graph_Graph01114->SetMinimum(-7020.159);
   Graph_Graph01114->SetMaximum(19308.47);
   Graph_Graph01114->SetDirectory(nullptr);
   Graph_Graph01114->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01114->SetLineColor(ci);
   Graph_Graph01114->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01114->GetXaxis()->SetLabelFont(42);
   Graph_Graph01114->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01114->GetXaxis()->SetTitleFont(42);
   Graph_Graph01114->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01114->GetYaxis()->SetLabelFont(42);
   Graph_Graph01114->GetYaxis()->SetTitleFont(42);
   Graph_Graph01114->GetZaxis()->SetLabelFont(42);
   Graph_Graph01114->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01114->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01114);
   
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
