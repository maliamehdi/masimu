#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:23 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,-3464.175,12.375,7065.648);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1149[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1149[11] = { 628.9166, 1485.014, 645.6641, 2991.728, 3669.118, 2130.329, 1243.317, 1363.584, 261.4219, 374.1112, 435.4864 };
   Double_t Graph0_fex1149[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1149[11] = { 215.5792, 3194.218, 287.8087, 1956.62, 1641.56, 941.8975, 395.4329, 437.8755, 153.0429, 399.2798, 406.492 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1149,Graph0_fy1149,Graph0_fex1149,Graph0_fey1149);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01149 = new TH1F("Graph_Graph01149","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01149->SetMinimum(-2411.192);
   Graph_Graph01149->SetMaximum(6012.666);
   Graph_Graph01149->SetDirectory(nullptr);
   Graph_Graph01149->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01149->SetLineColor(ci);
   Graph_Graph01149->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01149->GetXaxis()->SetLabelFont(42);
   Graph_Graph01149->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01149->GetXaxis()->SetTitleFont(42);
   Graph_Graph01149->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01149->GetYaxis()->SetLabelFont(42);
   Graph_Graph01149->GetYaxis()->SetTitleFont(42);
   Graph_Graph01149->GetZaxis()->SetLabelFont(42);
   Graph_Graph01149->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01149->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01149);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2700668,0.9183227,0.7299332,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cE->Modified();
   cE->SetSelected(cE);
}
