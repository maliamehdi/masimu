#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:20 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-56.16322,-45498.56,239.0615,48055.87);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1144[11] = { 0.221082, 0.298388, 0.154269, 0.2265761, 0.6179803, 1.933144, 3.734746, 144.0476, 19.04923, 7.844939, 38.39089 };
   Double_t Graph0_fy1144[11] = { 968.0887, 1278.655, 2859.778, 5637.723, 4012.75, 2954.575, 1661.646, 155.6684, 1707.405, 333.1931, 174.2172 };
   Double_t Graph0_fex1144[11] = { 4.714268, 7.257491, 0.1314497, 0.09496328, 0.2411166, 0.6212778, 1.117235, 45.80973, 7.588276, 7.439264, 33.25847 };
   Double_t Graph0_fey1144[11] = { 20740.25, 31184.81, 2565.85, 2752.594, 1894.738, 1193.944, 721.6244, 62.43623, 1131.878, 446.8393, 213.4421 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1144,Graph0_fy1144,Graph0_fex1144,Graph0_fey1144);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01144 = new TH1F("Graph_Graph01144","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-26.64075,209.539);
   Graph_Graph01144->SetMinimum(-36143.12);
   Graph_Graph01144->SetMaximum(38700.43);
   Graph_Graph01144->SetDirectory(nullptr);
   Graph_Graph01144->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01144->SetLineColor(ci);
   Graph_Graph01144->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01144->GetXaxis()->SetLabelFont(42);
   Graph_Graph01144->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01144->GetXaxis()->SetTitleFont(42);
   Graph_Graph01144->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01144->GetYaxis()->SetLabelFont(42);
   Graph_Graph01144->GetYaxis()->SetTitleFont(42);
   Graph_Graph01144->GetZaxis()->SetLabelFont(42);
   Graph_Graph01144->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01144->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01144);
   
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
