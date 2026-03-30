#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:51 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-24.58741,-4411.525,122.4111,9274.819);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1216[11] = { 0.1764003, 0.0478009, 0.06800799, 0.1804562, 0.4306385, 1.493854, 5.43018, 9.712142, 12.78544, 19.94692, 52.07297 };
   Double_t Graph0_fy1216[11] = { 661.0874, 1006.194, 2856.477, 4699.142, 3806.518, 2329.391, 1361.64, 1551.631, 942.2774, 288.0562, 423.0661 };
   Double_t Graph0_fex1216[11] = { 0.06090699, 0.1354656, 0.09513024, 0.06327788, 0.189738, 0.5162559, 1.090556, 2.28274, 5.065537, 10.69171, 45.83834 };
   Double_t Graph0_fey1216[11] = { 289.0473, 3136.662, 4137.285, 2017.519, 1989.376, 998.7121, 407.5124, 917.8017, 553.0377, 240.7359, 526.6715 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1216,Graph0_fy1216,Graph0_fex1216,Graph0_fey1216);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01216 = new TH1F("Graph_Graph01216","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.887563,107.7112);
   Graph_Graph01216->SetMinimum(-3042.891);
   Graph_Graph01216->SetMaximum(7906.184);
   Graph_Graph01216->SetDirectory(nullptr);
   Graph_Graph01216->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01216->SetLineColor(ci);
   Graph_Graph01216->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01216->GetXaxis()->SetLabelFont(42);
   Graph_Graph01216->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01216->GetXaxis()->SetTitleFont(42);
   Graph_Graph01216->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01216->GetYaxis()->SetLabelFont(42);
   Graph_Graph01216->GetYaxis()->SetTitleFont(42);
   Graph_Graph01216->GetZaxis()->SetLabelFont(42);
   Graph_Graph01216->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01216->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01216);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2583742,0.9183227,0.7416258,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEN->Modified();
   cEN->SetSelected(cEN);
}
