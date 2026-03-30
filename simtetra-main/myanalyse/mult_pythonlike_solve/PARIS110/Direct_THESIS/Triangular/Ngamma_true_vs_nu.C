#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cNgamma/Ngamma vs nu
//=========  (Fri Mar  6 14:18:49 2026) by ROOT version 6.34.04
   TCanvas *cNgamma = new TCanvas("cNgamma", "Ngamma vs nu",0,23,900,650);
   cNgamma->Range(-1.375,-40.42199,12.375,201.6372);
   cNgamma->SetFillColor(0);
   cNgamma->SetBorderMode(0);
   cNgamma->SetBorderSize(2);
   cNgamma->SetGridx();
   cNgamma->SetGridy();
   cNgamma->SetFrameBorderMode(0);
   cNgamma->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1046[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1046[11] = { 0.1187788, 0.211423, 0.04598313, 0.1041939, 0.842793, 2.796681, 4.72908, 9.422795, 10.83613, 31.2522, 110.7249 };
   Double_t Graph0_fex1046[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1046[11] = { 0.07291706, 0.1684365, 0.1247717, 0.06569622, 0.2038973, 0.463715, 1.065762, 2.096193, 4.491032, 14.65668, 50.56914 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1046,Graph0_fy1046,Graph0_fex1046,Graph0_fey1046);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Direct_THESIS : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01046 = new TH1F("Graph_Graph01046","PARIS110 Direct_THESIS : N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01046->SetMinimum(-16.21607);
   Graph_Graph01046->SetMaximum(177.4313);
   Graph_Graph01046->SetDirectory(nullptr);
   Graph_Graph01046->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01046->SetLineColor(ci);
   Graph_Graph01046->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01046->GetXaxis()->SetLabelFont(42);
   Graph_Graph01046->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01046->GetXaxis()->SetTitleFont(42);
   Graph_Graph01046->GetYaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01046->GetYaxis()->SetLabelFont(42);
   Graph_Graph01046->GetYaxis()->SetTitleFont(42);
   Graph_Graph01046->GetZaxis()->SetLabelFont(42);
   Graph_Graph01046->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01046->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01046);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.908738,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Direct_THESIS : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cNgamma->Modified();
   cNgamma->SetSelected(cNgamma);
}
