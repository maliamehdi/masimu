#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:57 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1924972,4331.839,2.553221,13267.74);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1087[11] = { 1.310527, 1.502625, 1.807208, 2.074422, 2.093978, 1.780609, 1.325349, 0.9625376, 0.7532603, 0.6595658, 0.6350428 };
   Double_t Graph0_fy1087[11] = { 9102.583, 7624.861, 6437.957, 6077.606, 6335.465, 6855.902, 7607.087, 8667.357, 9762.637, 10458.21, 10688.95 };
   Double_t Graph0_fex1087[11] = { 0.1331538, 0.08113163, 0.05062098, 0.04750319, 0.06578933, 0.07072588, 0.05257188, 0.04580336, 0.04691936, 0.04241176, 0.04909156 };
   Double_t Graph0_fey1087[11] = { 1414.118, 689.2562, 318.2926, 256.4502, 378.3634, 492.9322, 494.8093, 610.0455, 855.8547, 920.886, 1089.473 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1087,Graph0_fy1087,Graph0_fex1087,Graph0_fey1087);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01087 = new TH1F("Graph_Graph01087","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.4285696,2.317149);
   Graph_Graph01087->SetMinimum(5225.429);
   Graph_Graph01087->SetMaximum(12374.15);
   Graph_Graph01087->SetDirectory(nullptr);
   Graph_Graph01087->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01087->SetLineColor(ci);
   Graph_Graph01087->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01087->GetXaxis()->SetLabelFont(42);
   Graph_Graph01087->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetXaxis()->SetTitleFont(42);
   Graph_Graph01087->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01087->GetYaxis()->SetLabelFont(42);
   Graph_Graph01087->GetYaxis()->SetTitleFont(42);
   Graph_Graph01087->GetZaxis()->SetLabelFont(42);
   Graph_Graph01087->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01087);
   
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
