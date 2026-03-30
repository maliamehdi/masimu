#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:17:31 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,4260.12,12.375,15756.55);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1026[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1026[11] = { 9759.495, 7935.24, 6811.752, 6449.651, 6454.553, 6694.699, 7277.162, 8358.916, 9884.386, 11454.87, 12558.39 };
   Double_t Graph0_fex1026[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1026[11] = { 1264.312, 557.1688, 261.7347, 219.9521, 278.362, 364.6793, 418.3118, 525.7917, 726.9637, 936.802, 1282.087 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1026,Graph0_fy1026,Graph0_fex1026,Graph0_fey1026);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01026 = new TH1F("Graph_Graph01026","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01026->SetMinimum(5409.763);
   Graph_Graph01026->SetMaximum(14606.91);
   Graph_Graph01026->SetDirectory(nullptr);
   Graph_Graph01026->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01026->SetLineColor(ci);
   Graph_Graph01026->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01026->GetXaxis()->SetLabelFont(42);
   Graph_Graph01026->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01026->GetXaxis()->SetTitleFont(42);
   Graph_Graph01026->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01026->GetYaxis()->SetLabelFont(42);
   Graph_Graph01026->GetYaxis()->SetTitleFont(42);
   Graph_Graph01026->GetZaxis()->SetLabelFont(42);
   Graph_Graph01026->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01026->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01026);
   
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
