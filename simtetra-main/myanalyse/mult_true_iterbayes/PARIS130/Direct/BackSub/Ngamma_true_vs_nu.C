#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:07 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-21.72847,12.375,108.3294);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1112[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1112[11] = { 0.2740749, 0.649238, 0.3005798, 0.05309212, 0.3864241, 1.624246, 5.947021, 6.872289, 16.18818, 54.3352, 0 };
   Double_t Graph0_fex1112[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1112[11] = { 0.2198948, 0.6397969, 0.3527454, 0.09005734, 0.1978334, 0.5538283, 1.601509, 2.586752, 5.75186, 32.31785, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1112,Graph0_fy1112,Graph0_fex1112,Graph0_fey1112);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01112 = new TH1F("Graph_Graph01112","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01112->SetMinimum(-8.722687);
   Graph_Graph01112->SetMaximum(95.32357);
   Graph_Graph01112->SetDirectory(nullptr);
   Graph_Graph01112->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01112->SetLineColor(ci);
   Graph_Graph01112->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01112->GetXaxis()->SetLabelFont(42);
   Graph_Graph01112->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01112->GetXaxis()->SetTitleFont(42);
   Graph_Graph01112->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01112->GetYaxis()->SetLabelFont(42);
   Graph_Graph01112->GetYaxis()->SetTitleFont(42);
   Graph_Graph01112->GetZaxis()->SetLabelFont(42);
   Graph_Graph01112->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01112->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01112);
   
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
