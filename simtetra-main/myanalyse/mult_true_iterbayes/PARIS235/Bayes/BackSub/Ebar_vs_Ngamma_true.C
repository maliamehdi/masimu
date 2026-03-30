#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:13 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-8.445893,-4726.938,40.81778,13634.59);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1126[11] = { 0.2853189, 0.1762943, 0.3199053, 0.06411157, 0.2794472, 1.266007, 2.582191, 22.91958, 7.44708, 2.535298, 17.32729 };
   Double_t Graph0_fy1126[11] = { 914.898, 1205.045, 997.4492, 5295.445, 4056.79, 2900.456, 1348.933, 351.7399, 1035.055, 333.1931, 174.2172 };
   Double_t Graph0_fex1126[11] = { 0.4944272, 0.4115741, 0.134119, 0.0592493, 0.1751464, 0.5212441, 0.9028768, 4.606273, 2.332825, 2.066374, 15.27988 };
   Double_t Graph0_fey1126[11] = { 1601.367, 2871.728, 489.4552, 5278.892, 2884.087, 1336.475, 602.4341, 98.49524, 521.7237, 384.0528, 217.2677 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1126,Graph0_fy1126,Graph0_fex1126,Graph0_fey1126);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01126 = new TH1F("Graph_Graph01126","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-3.519525,35.89141);
   Graph_Graph01126->SetMinimum(-2890.785);
   Graph_Graph01126->SetMaximum(11798.44);
   Graph_Graph01126->SetDirectory(nullptr);
   Graph_Graph01126->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01126->SetLineColor(ci);
   Graph_Graph01126->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01126->GetXaxis()->SetLabelFont(42);
   Graph_Graph01126->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01126->GetXaxis()->SetTitleFont(42);
   Graph_Graph01126->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01126->GetYaxis()->SetLabelFont(42);
   Graph_Graph01126->GetYaxis()->SetTitleFont(42);
   Graph_Graph01126->GetZaxis()->SetLabelFont(42);
   Graph_Graph01126->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01126->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01126);
   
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
