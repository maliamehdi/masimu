#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:18 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-51.06519,-25048.8,232.9983,26984.97);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1138[11] = { 0.221082, 0.298388, 0.154269, 0.2265761, 0.6179803, 1.933144, 3.734746, 144.0476, 19.04923, 7.844939, 38.39089 };
   Double_t Graph0_fy1138[11] = { 968.0887, 1278.655, 2859.778, 5637.723, 4012.75, 2954.575, 1661.646, 155.6684, 1707.405, 333.1931, 174.2172 };
   Double_t Graph0_fex1138[11] = { 3.942354, 3.308122, 0.1217539, 0.09614122, 0.2405251, 0.6025424, 3.801256, 41.60675, 8.224801, 6.648626, 33.45227 };
   Double_t Graph0_fey1138[11] = { 17344.59, 14217.59, 2397.738, 2774.929, 1887.991, 1163.124, 1776.977, 57.09988, 1232.21, 399.3496, 214.6858 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1138,Graph0_fy1138,Graph0_fex1138,Graph0_fey1138);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01138 = new TH1F("Graph_Graph01138","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-22.65884,204.5919);
   Graph_Graph01138->SetMinimum(-19845.42);
   Graph_Graph01138->SetMaximum(21781.6);
   Graph_Graph01138->SetDirectory(nullptr);
   Graph_Graph01138->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01138->SetLineColor(ci);
   Graph_Graph01138->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01138->GetXaxis()->SetLabelFont(42);
   Graph_Graph01138->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01138->GetXaxis()->SetTitleFont(42);
   Graph_Graph01138->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01138->GetYaxis()->SetLabelFont(42);
   Graph_Graph01138->GetYaxis()->SetTitleFont(42);
   Graph_Graph01138->GetZaxis()->SetLabelFont(42);
   Graph_Graph01138->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01138->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01138);
   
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
