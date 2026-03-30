#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:37 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.02005043,3487.274,2.501192,15535.25);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1183[11] = { 1.525823, 1.612703, 1.779633, 1.973647, 2.004347, 1.759235, 1.378161, 1.04467, 0.7925526, 0.5986814, 0.4603891 };
   Double_t Graph0_fy1183[11] = { 9298.665, 7726.394, 6279.276, 5841.052, 6225.202, 6868.126, 7645.365, 8620.009, 9664.113, 10638.42, 11461.79 };
   Double_t Graph0_fex1183[11] = { 0.1601174, 0.09643172, 0.05944586, 0.05888855, 0.07663838, 0.0801185, 0.0620184, 0.05620803, 0.05747803, 0.05495695, 0.06023235 };
   Double_t Graph0_fey1183[11] = { 1541.26, 814.4466, 402.0729, 345.7813, 477.2567, 591.3853, 592.107, 733.1909, 1047.418, 1393.561, 2065.46 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1183,Graph0_fy1183,Graph0_fex1183,Graph0_fey1183);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01183 = new TH1F("Graph_Graph01183","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2320739,2.249068);
   Graph_Graph01183->SetMinimum(4692.072);
   Graph_Graph01183->SetMaximum(14330.45);
   Graph_Graph01183->SetDirectory(nullptr);
   Graph_Graph01183->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01183->SetLineColor(ci);
   Graph_Graph01183->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01183->GetXaxis()->SetLabelFont(42);
   Graph_Graph01183->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01183->GetXaxis()->SetTitleFont(42);
   Graph_Graph01183->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01183->GetYaxis()->SetLabelFont(42);
   Graph_Graph01183->GetYaxis()->SetTitleFont(42);
   Graph_Graph01183->GetZaxis()->SetLabelFont(42);
   Graph_Graph01183->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01183->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01183);
   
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
