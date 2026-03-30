#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:29 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.06632912,3888.781,2.590699,14288.91);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1021[11] = { 1.267855, 1.48133, 1.751347, 2.005064, 2.077415, 1.832812, 1.419786, 1.067557, 0.8266254, 0.6591213, 0.5466483 };
   Double_t Graph0_fy1021[11] = { 9373.547, 7643.768, 6306.325, 5954.264, 6337.127, 6940.105, 7678.089, 8627.253, 9606.515, 10403.27, 10977.2 };
   Double_t Graph0_fex1021[11] = { 0.1653001, 0.1044393, 0.06636812, 0.0620476, 0.09255572, 0.100124, 0.07143229, 0.06476196, 0.07124399, 0.06408124, 0.05959094 };
   Double_t Graph0_fey1021[11] = { 1781.926, 879.6965, 430.4433, 332.129, 532.3683, 681.3963, 627.2775, 780.7318, 1188.677, 1396.747, 1578.347 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1021,Graph0_fy1021,Graph0_fex1021,Graph0_fey1021);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01021 = new TH1F("Graph_Graph01021","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3187661,2.338262);
   Graph_Graph01021->SetMinimum(4928.793);
   Graph_Graph01021->SetMaximum(13248.89);
   Graph_Graph01021->SetDirectory(nullptr);
   Graph_Graph01021->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01021->SetLineColor(ci);
   Graph_Graph01021->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01021->GetXaxis()->SetLabelFont(42);
   Graph_Graph01021->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01021->GetXaxis()->SetTitleFont(42);
   Graph_Graph01021->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01021->GetYaxis()->SetLabelFont(42);
   Graph_Graph01021->GetYaxis()->SetTitleFont(42);
   Graph_Graph01021->GetZaxis()->SetLabelFont(42);
   Graph_Graph01021->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01021->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01021);
   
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
