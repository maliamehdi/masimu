#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:18 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,-25048.8,12.375,26984.97);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1137[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1137[11] = { 968.0887, 1278.655, 2859.778, 5637.723, 4012.75, 2954.575, 1661.646, 155.6684, 1707.405, 333.1931, 174.2172 };
   Double_t Graph0_fex1137[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1137[11] = { 17344.59, 14217.59, 2397.738, 2774.929, 1887.991, 1163.124, 1776.977, 57.09988, 1232.21, 399.3496, 214.6858 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1137,Graph0_fy1137,Graph0_fex1137,Graph0_fey1137);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01137 = new TH1F("Graph_Graph01137","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01137->SetMinimum(-19845.42);
   Graph_Graph01137->SetMaximum(21781.6);
   Graph_Graph01137->SetDirectory(nullptr);
   Graph_Graph01137->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01137->SetLineColor(ci);
   Graph_Graph01137->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01137->GetXaxis()->SetLabelFont(42);
   Graph_Graph01137->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01137->GetXaxis()->SetTitleFont(42);
   Graph_Graph01137->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01137->GetYaxis()->SetLabelFont(42);
   Graph_Graph01137->GetYaxis()->SetTitleFont(42);
   Graph_Graph01137->GetZaxis()->SetLabelFont(42);
   Graph_Graph01137->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01137->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01137);
   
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
