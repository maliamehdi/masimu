#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:54 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.2500663,4489.065,2.929972,14373.68);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1081[11] = { 1.371354, 1.663148, 2.038983, 2.352938, 2.323136, 1.867999, 1.265062, 0.7980816, 0.5228862, 0.3812307, 0.3203046 };
   Double_t Graph0_fy1081[11] = { 9782.193, 7948.516, 6648.364, 6371.94, 6683.624, 7103.192, 7585.795, 8340.361, 9378.498, 10344.62, 10889.27 };
   Double_t Graph0_fex1081[11] = { 0.1233951, 0.07600383, 0.04839637, 0.04702731, 0.06231139, 0.06476053, 0.04770396, 0.04041871, 0.03944855, 0.03482052, 0.0403645 };
   Double_t Graph0_fey1081[11] = { 1320.859, 606.7422, 282.6798, 235.4382, 337.8993, 449.0654, 485.0213, 659.4362, 1050.836, 1342.735, 1836.98 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1081,Graph0_fy1081,Graph0_fex1081,Graph0_fey1081);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01081 = new TH1F("Graph_Graph01081","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.06793754,2.611968);
   Graph_Graph01081->SetMinimum(5477.527);
   Graph_Graph01081->SetMaximum(13385.22);
   Graph_Graph01081->SetDirectory(nullptr);
   Graph_Graph01081->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01081->SetLineColor(ci);
   Graph_Graph01081->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01081->GetXaxis()->SetLabelFont(42);
   Graph_Graph01081->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01081->GetXaxis()->SetTitleFont(42);
   Graph_Graph01081->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01081->GetYaxis()->SetLabelFont(42);
   Graph_Graph01081->GetYaxis()->SetTitleFont(42);
   Graph_Graph01081->GetZaxis()->SetLabelFont(42);
   Graph_Graph01081->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01081->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01081);
   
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
