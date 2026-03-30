#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:23 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-25.06873,-3464.175,124.2756,7065.648);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1150[11] = { 0.6321124, 0.1745785, 0.752148, 0.2273199, 0.6892283, 2.62598, 7.371052, 12.9131, 45.99553, 9.007576, 61.49095 };
   Double_t Graph0_fy1150[11] = { 628.9166, 1485.014, 645.6641, 2991.728, 3669.118, 2130.329, 1243.317, 1363.584, 261.4219, 374.1112, 435.4864 };
   Double_t Graph0_fex1150[11] = { 0.1613938, 0.3525806, 0.2580736, 0.125056, 0.2488852, 0.9608088, 1.734733, 2.770273, 22.56463, 6.37447, 37.89396 };
   Double_t Graph0_fey1150[11] = { 215.5792, 3194.218, 287.8087, 1956.62, 1641.56, 941.8975, 395.4329, 437.8755, 153.0429, 399.2798, 406.492 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1150,Graph0_fy1150,Graph0_fex1150,Graph0_fey1150);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01150 = new TH1F("Graph_Graph01150","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-10.13429,109.3412);
   Graph_Graph01150->SetMinimum(-2411.192);
   Graph_Graph01150->SetMaximum(6012.666);
   Graph_Graph01150->SetDirectory(nullptr);
   Graph_Graph01150->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01150->SetLineColor(ci);
   Graph_Graph01150->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01150->GetXaxis()->SetLabelFont(42);
   Graph_Graph01150->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01150->GetXaxis()->SetTitleFont(42);
   Graph_Graph01150->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01150->GetYaxis()->SetLabelFont(42);
   Graph_Graph01150->GetYaxis()->SetTitleFont(42);
   Graph_Graph01150->GetZaxis()->SetLabelFont(42);
   Graph_Graph01150->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01150->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01150);
   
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
