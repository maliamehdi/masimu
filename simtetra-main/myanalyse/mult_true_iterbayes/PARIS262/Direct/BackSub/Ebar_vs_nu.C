#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:27 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,-28281.19,12.375,40234.33);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1161[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1161[11] = { 586.3654, 808.0007, 5976.571, 4694.834, 3653.477, 2304.033, 1453.539, 1993.794, 694.4921, 375.7436, 504.9263 };
   Double_t Graph0_fex1161[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1161[11] = { 267.7312, 455.3154, 22838.51, 2283.126, 1418.385, 850.5446, 551.9562, 878.0181, 355.3338, 426.2584, 565.8481 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1161,Graph0_fy1161,Graph0_fex1161,Graph0_fey1161);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01161 = new TH1F("Graph_Graph01161","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01161->SetMinimum(-21429.64);
   Graph_Graph01161->SetMaximum(33382.78);
   Graph_Graph01161->SetDirectory(nullptr);
   Graph_Graph01161->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01161->SetLineColor(ci);
   Graph_Graph01161->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01161->GetXaxis()->SetLabelFont(42);
   Graph_Graph01161->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01161->GetXaxis()->SetTitleFont(42);
   Graph_Graph01161->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01161->GetYaxis()->SetLabelFont(42);
   Graph_Graph01161->GetYaxis()->SetTitleFont(42);
   Graph_Graph01161->GetZaxis()->SetLabelFont(42);
   Graph_Graph01161->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01161->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01161);
   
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
