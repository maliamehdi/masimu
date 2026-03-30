#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:45 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-52.25169,-72294.38,260.5859,85908);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1060[11] = { 0.3144238, 0.08521336, 0.01666295, 0.1418928, 0.4992621, 1.331222, 6.109024, 6.144418, 22.82341, 23.98718, 132.1967 };
   Double_t Graph0_fy1060[11] = { 594.7367, 640.1616, 6806.81, 4861.149, 3289.026, 2873.154, 1542.648, 1108.303, 2520.563, 376.5916, 549.8145 };
   Double_t Graph0_fex1060[11] = { 0.07930525, 0.1467579, 0.1287427, 0.0572045, 0.1870142, 0.4877631, 1.104085, 1.83068, 10.43297, 11.19786, 76.24967 };
   Double_t Graph0_fey1060[11] = { 188.883, 1396.39, 52734.13, 2332.575, 1544.429, 1283.405, 453.578, 520.6012, 2077.808, 258.5498, 483.9721 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1060,Graph0_fy1060,Graph0_fex1060,Graph0_fey1060);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01060 = new TH1F("Graph_Graph01060","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-20.96792,229.3022);
   Graph_Graph01060->SetMinimum(-56474.14);
   Graph_Graph01060->SetMaximum(70087.76);
   Graph_Graph01060->SetDirectory(nullptr);
   Graph_Graph01060->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01060->SetLineColor(ci);
   Graph_Graph01060->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01060->GetXaxis()->SetLabelFont(42);
   Graph_Graph01060->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetXaxis()->SetTitleFont(42);
   Graph_Graph01060->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01060->GetYaxis()->SetLabelFont(42);
   Graph_Graph01060->GetYaxis()->SetTitleFont(42);
   Graph_Graph01060->GetZaxis()->SetLabelFont(42);
   Graph_Graph01060->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01060);
   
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
