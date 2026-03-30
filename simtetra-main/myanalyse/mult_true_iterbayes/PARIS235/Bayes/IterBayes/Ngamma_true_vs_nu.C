#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:11 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-0.3683427,12.375,3.608504);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1121[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1121[11] = { 0.8087709, 1.509276, 2.345317, 2.878114, 2.779597, 2.128832, 1.323296, 0.6921342, 0.3159727, 0.1296242, 0.04887584 };
   Double_t Graph0_fex1121[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1121[11] = { 0.08485251, 0.06129556, 0.04983452, 0.04377672, 0.04979079, 0.0518725, 0.04098876, 0.03202158, 0.02638541, 0.02000953, 0.01627354 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1121,Graph0_fy1121,Graph0_fex1121,Graph0_fey1121);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01121 = new TH1F("Graph_Graph01121","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01121->SetMinimum(0.02934207);
   Graph_Graph01121->SetMaximum(3.21082);
   Graph_Graph01121->SetDirectory(nullptr);
   Graph_Graph01121->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01121->SetLineColor(ci);
   Graph_Graph01121->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01121->GetXaxis()->SetLabelFont(42);
   Graph_Graph01121->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01121->GetXaxis()->SetTitleFont(42);
   Graph_Graph01121->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01121->GetYaxis()->SetLabelFont(42);
   Graph_Graph01121->GetYaxis()->SetTitleFont(42);
   Graph_Graph01121->GetZaxis()->SetLabelFont(42);
   Graph_Graph01121->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01121->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01121);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2806459,0.9221566,0.7193541,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cN->Modified();
   cN->SetSelected(cN);
}
