#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:26 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,3920.218,12.375,14268.79);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1158[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1158[11] = { 9252.831, 7664.19, 6314.931, 5947.028, 6244.578, 6789.382, 7571.873, 8639.01, 9697.251, 10472.04, 10948.09 };
   Double_t Graph0_fex1158[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1158[11] = { 1601.922, 826.6489, 378.5336, 302.0488, 452.2835, 593.3532, 586.1414, 666.9369, 922.4197, 1195.854, 1595.936 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1158,Graph0_fy1158,Graph0_fex1158,Graph0_fey1158);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01158 = new TH1F("Graph_Graph01158","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01158->SetMinimum(4955.075);
   Graph_Graph01158->SetMaximum(13233.93);
   Graph_Graph01158->SetDirectory(nullptr);
   Graph_Graph01158->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01158->SetLineColor(ci);
   Graph_Graph01158->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01158->GetXaxis()->SetLabelFont(42);
   Graph_Graph01158->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01158->GetXaxis()->SetTitleFont(42);
   Graph_Graph01158->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01158->GetYaxis()->SetLabelFont(42);
   Graph_Graph01158->GetYaxis()->SetTitleFont(42);
   Graph_Graph01158->GetZaxis()->SetLabelFont(42);
   Graph_Graph01158->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01158->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01158);
   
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
