#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:14 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,2911.42,12.375,18204.34);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1128[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1128[11] = { 9966.725, 7870.982, 6669.874, 6491.299, 6865.59, 7367.436, 7905.567, 8570.723, 9329.847, 10030.55, 10557.88 };
   Double_t Graph0_fex1128[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1128[11] = { 2235.107, 960.1726, 433.4466, 325.6785, 477.4028, 648.0219, 732.3047, 1056.618, 1829.537, 2914.41, 5097.64 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1128,Graph0_fy1128,Graph0_fex1128,Graph0_fey1128);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01128 = new TH1F("Graph_Graph01128","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01128->SetMinimum(4440.712);
   Graph_Graph01128->SetMaximum(16675.05);
   Graph_Graph01128->SetDirectory(nullptr);
   Graph_Graph01128->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01128->SetLineColor(ci);
   Graph_Graph01128->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01128->GetXaxis()->SetLabelFont(42);
   Graph_Graph01128->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01128->GetXaxis()->SetTitleFont(42);
   Graph_Graph01128->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01128->GetYaxis()->SetLabelFont(42);
   Graph_Graph01128->GetYaxis()->SetTitleFont(42);
   Graph_Graph01128->GetZaxis()->SetLabelFont(42);
   Graph_Graph01128->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01128->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01128);
   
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
