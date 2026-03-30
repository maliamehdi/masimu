#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cNgamma/Ngamma vs nu
//=========  (Fri Mar  6 17:15:42 2026) by ROOT version 6.34.04
   TCanvas *cNgamma = new TCanvas("cNgamma", "Ngamma vs nu",0,23,900,650);
   cNgamma->Range(-1.375,-34500.21,12.375,310501.8);
   cNgamma->SetFillColor(0);
   cNgamma->SetBorderMode(0);
   cNgamma->SetBorderSize(2);
   cNgamma->SetGridx();
   cNgamma->SetGridy();
   cNgamma->SetFrameBorderMode(0);
   cNgamma->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1004[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1004[11] = { 178268.2, 250820.7, 78085.91, 14205.1, 1976.399, 244.0335, 30.97105, 3.562655, 0.546237, 0.0396929, 0 };
   Double_t Graph0_fex1004[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1004[11] = { 140.5653, 89.91587, 47.29754, 20.01298, 7.445853, 2.608184, 0.9294039, 0.3090422, 0.1191069, 0.02927515, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1004,Graph0_fy1004,Graph0_fex1004,Graph0_fey1004);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 NeutronMultiplicityRes11keV : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01004 = new TH1F("Graph_Graph01004","PARIS70 NeutronMultiplicityRes11keV : N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01004->SetMinimum(0);
   Graph_Graph01004->SetMaximum(276001.6);
   Graph_Graph01004->SetDirectory(nullptr);
   Graph_Graph01004->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01004->SetLineColor(ci);
   Graph_Graph01004->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01004->GetXaxis()->SetLabelFont(42);
   Graph_Graph01004->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01004->GetXaxis()->SetTitleFont(42);
   Graph_Graph01004->GetYaxis()->SetTitle("N_{#gamma,true} (arb.)");
   Graph_Graph01004->GetYaxis()->SetLabelFont(42);
   Graph_Graph01004->GetYaxis()->SetTitleFont(42);
   Graph_Graph01004->GetZaxis()->SetLabelFont(42);
   Graph_Graph01004->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01004->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01004);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9068211,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 NeutronMultiplicityRes11keV : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cNgamma->Modified();
   cNgamma->SetSelected(cNgamma);
}
