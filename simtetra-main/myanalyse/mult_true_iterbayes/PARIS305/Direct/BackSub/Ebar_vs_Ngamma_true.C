#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:48 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-24.43181,-4515.646,121.6083,9084.998);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1210[11] = { 0.1764003, 0.0478009, 0.06800799, 0.1804562, 0.4306385, 1.493854, 5.43018, 9.712142, 12.78544, 19.94692, 52.07297 };
   Double_t Graph0_fy1210[11] = { 661.0874, 1006.194, 2856.477, 4699.142, 3806.518, 2329.391, 1361.64, 1551.631, 942.2774, 288.0562, 423.0661 };
   Double_t Graph0_fex1210[11] = { 0.06157023, 0.1395995, 0.07424777, 0.06864778, 0.1894443, 0.5067437, 1.083127, 2.301344, 4.937708, 10.67458, 45.19527 };
   Double_t Graph0_fey1210[11] = { 288.8226, 3255.066, 3278.144, 2119.082, 1996.077, 984.5826, 411.8783, 947.5562, 531.3035, 235.9869, 519.2827 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1210,Graph0_fy1210,Graph0_fex1210,Graph0_fey1210);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01210 = new TH1F("Graph_Graph01210","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.827803,107.0042);
   Graph_Graph01210->SetMinimum(-3155.582);
   Graph_Graph01210->SetMaximum(7724.934);
   Graph_Graph01210->SetDirectory(nullptr);
   Graph_Graph01210->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01210->SetLineColor(ci);
   Graph_Graph01210->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01210->GetXaxis()->SetLabelFont(42);
   Graph_Graph01210->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01210->GetXaxis()->SetTitleFont(42);
   Graph_Graph01210->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01210->GetYaxis()->SetLabelFont(42);
   Graph_Graph01210->GetYaxis()->SetTitleFont(42);
   Graph_Graph01210->GetZaxis()->SetLabelFont(42);
   Graph_Graph01210->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01210->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01210);
   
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
