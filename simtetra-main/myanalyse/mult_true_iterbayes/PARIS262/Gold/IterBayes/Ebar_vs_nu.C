#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:24 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,3891.632,12.375,16455.42);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1152[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1152[11] = { 10108.7, 8283.884, 6768.948, 6253.847, 6459.767, 6869.514, 7345.304, 8043.613, 9038.773, 10165.7, 11142.39 };
   Double_t Graph0_fex1152[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1152[11] = { 1365.018, 664.3025, 304.5552, 268.2502, 406.11, 542.9308, 580.0364, 770.4029, 1312.935, 2108.88, 3219.06 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1152,Graph0_fy1152,Graph0_fex1152,Graph0_fey1152);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01152 = new TH1F("Graph_Graph01152","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01152->SetMinimum(5148.011);
   Graph_Graph01152->SetMaximum(15199.04);
   Graph_Graph01152->SetDirectory(nullptr);
   Graph_Graph01152->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01152->SetLineColor(ci);
   Graph_Graph01152->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01152->GetXaxis()->SetLabelFont(42);
   Graph_Graph01152->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01152->GetXaxis()->SetTitleFont(42);
   Graph_Graph01152->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01152->GetYaxis()->SetLabelFont(42);
   Graph_Graph01152->GetYaxis()->SetTitleFont(42);
   Graph_Graph01152->GetZaxis()->SetLabelFont(42);
   Graph_Graph01152->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01152->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01152);
   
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
