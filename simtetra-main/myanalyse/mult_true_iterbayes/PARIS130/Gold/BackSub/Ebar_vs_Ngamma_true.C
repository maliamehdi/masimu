#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:05 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-22.09925,-3157.083,109.4995,8972.202);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1108[11] = { 0.3045046, 0.9271946, 0.1655952, 0.1258974, 0.3377177, 1.628972, 5.782353, 6.836941, 15.45561, 54.12943, 0 };
   Double_t Graph0_fy1108[11] = { 573.3862, 347.0061, 995.4362, 2758.554, 3922.04, 2444.372, 1518.399, 1453.946, 820.7214, 177.303, 0 };
   Double_t Graph0_fex1108[11] = { 0.1336719, 0.2999098, 0.331714, 0.1097311, 0.2226279, 0.5978443, 1.780521, 2.695379, 5.587081, 33.43696, 0 };
   Double_t Graph0_fey1108[11] = { 321.6562, 188.8719, 2130.972, 2755.868, 3028.614, 1141.589, 622.9957, 863.7009, 459.1233, 140.3153, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1108,Graph0_fy1108,Graph0_fex1108,Graph0_fey1108);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01108 = new TH1F("Graph_Graph01108","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-8.93937,96.33965);
   Graph_Graph01108->SetMinimum(-1944.155);
   Graph_Graph01108->SetMaximum(7759.273);
   Graph_Graph01108->SetDirectory(nullptr);
   Graph_Graph01108->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01108->SetLineColor(ci);
   Graph_Graph01108->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01108->GetXaxis()->SetLabelFont(42);
   Graph_Graph01108->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01108->GetXaxis()->SetTitleFont(42);
   Graph_Graph01108->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01108->GetYaxis()->SetLabelFont(42);
   Graph_Graph01108->GetYaxis()->SetTitleFont(42);
   Graph_Graph01108->GetZaxis()->SetLabelFont(42);
   Graph_Graph01108->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01108->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01108);
   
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
