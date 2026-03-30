#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:44 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.1271964,4074.017,2.789062,15476.38);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1057[11] = { 1.395852, 1.615723, 1.963684, 2.256248, 2.196974, 1.777913, 1.272269, 0.881089, 0.6291262, 0.4816842, 0.3993956 };
   Double_t Graph0_fy1057[11] = { 9576.183, 7817.989, 6544.221, 6210.262, 6383.244, 6777.796, 7447.483, 8467.94, 9699.606, 10927.92, 11931.17 };
   Double_t Graph0_fex1057[11] = { 0.1311368, 0.07914984, 0.0463195, 0.04677133, 0.06172351, 0.06287125, 0.04793812, 0.04378874, 0.04411405, 0.04051809, 0.04054888 };
   Double_t Graph0_fey1057[11] = { 1332.12, 629.6459, 269.7627, 235.8515, 336.3832, 433.8764, 467.5189, 642.6152, 974.4569, 1263.152, 1644.814 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1057,Graph0_fy1057,Graph0_fex1057,Graph0_fey1057);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01057 = new TH1F("Graph_Graph01057","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.1644295,2.497436);
   Graph_Graph01057->SetMinimum(5214.253);
   Graph_Graph01057->SetMaximum(14336.14);
   Graph_Graph01057->SetDirectory(nullptr);
   Graph_Graph01057->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01057->SetLineColor(ci);
   Graph_Graph01057->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01057->GetXaxis()->SetLabelFont(42);
   Graph_Graph01057->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetXaxis()->SetTitleFont(42);
   Graph_Graph01057->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01057->GetYaxis()->SetLabelFont(42);
   Graph_Graph01057->GetYaxis()->SetTitleFont(42);
   Graph_Graph01057->GetZaxis()->SetLabelFont(42);
   Graph_Graph01057->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01057);
   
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
