#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cNgamma/Ngamma vs nu
//=========  (Tue Mar  3 18:37:34 2026) by ROOT version 6.34.04
   TCanvas *cNgamma = new TCanvas("cNgamma", "Ngamma vs nu",2560,703,900,650);
   cNgamma->Range(-1.375,-6415.016,12.375,6415.016);
   cNgamma->SetFillColor(0);
   cNgamma->SetBorderMode(0);
   cNgamma->SetBorderSize(2);
   cNgamma->SetGridx();
   cNgamma->SetGridy();
   cNgamma->SetFrameBorderMode(0);
   cNgamma->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1035[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1035[11] = { 0.02641564, 63.05486, 12.29412, 1.173739, 0.09186872, 0.007141473, 0.0006901372, 5.926527e-05, 7.402022e-06, 1.017892e-06, 6.11477e-07 };
   Double_t Graph0_fex1035[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1035[11] = { 0.08195874, 0.8608168, 0.0819761, 0.00997758, 0.001583254, 0.000294032, 5.581927e-05, 9.647028e-06, 2.445174e-06, 4276.678, 3.291364e-07 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1035,Graph0_fy1035,Graph0_fex1035,Graph0_fey1035);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Bayes : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01035 = new TH1F("Graph_Graph01035","PARIS90 Bayes : N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01035->SetMinimum(-5132.013);
   Graph_Graph01035->SetMaximum(5132.013);
   Graph_Graph01035->SetDirectory(nullptr);
   Graph_Graph01035->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01035->SetLineColor(ci);
   Graph_Graph01035->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01035->GetXaxis()->SetLabelFont(42);
   Graph_Graph01035->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01035->GetXaxis()->SetTitleFont(42);
   Graph_Graph01035->GetYaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01035->GetYaxis()->SetLabelFont(42);
   Graph_Graph01035->GetYaxis()->SetTitleFont(42);
   Graph_Graph01035->GetZaxis()->SetLabelFont(42);
   Graph_Graph01035->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01035->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01035);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9068211,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Bayes : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cNgamma->Modified();
   cNgamma->SetSelected(cNgamma);
}
