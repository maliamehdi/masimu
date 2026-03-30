#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:49 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,0.0998035,12.375,2.541343);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1211[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1211[11] = { 1.391407, 1.576726, 1.833863, 2.059095, 2.069936, 1.784192, 1.351778, 0.9775779, 0.7386901, 0.6109203, 0.5471387 };
   Double_t Graph0_fex1211[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1211[11] = { 0.1355163, 0.08121274, 0.04913104, 0.04720339, 0.06448376, 0.068871, 0.05156673, 0.04227876, 0.04175022, 0.03991115, 0.04041195 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1211,Graph0_fy1211,Graph0_fex1211,Graph0_fey1211);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01211 = new TH1F("Graph_Graph01211","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01211->SetMinimum(0.3439575);
   Graph_Graph01211->SetMaximum(2.297189);
   Graph_Graph01211->SetDirectory(nullptr);
   Graph_Graph01211->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01211->SetLineColor(ci);
   Graph_Graph01211->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01211->GetXaxis()->SetLabelFont(42);
   Graph_Graph01211->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01211->GetXaxis()->SetTitleFont(42);
   Graph_Graph01211->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01211->GetYaxis()->SetLabelFont(42);
   Graph_Graph01211->GetYaxis()->SetTitleFont(42);
   Graph_Graph01211->GetZaxis()->SetLabelFont(42);
   Graph_Graph01211->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01211->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01211);
   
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
