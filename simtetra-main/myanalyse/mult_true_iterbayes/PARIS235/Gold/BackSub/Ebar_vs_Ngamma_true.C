#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:16 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-58.10028,-164413.1,236.1195,167473.2);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1132[11] = { 0.268762, 0.1273532, 0.05627259, 0.1567739, 0.638818, 1.71405, 3.802753, 143.923, 19.04849, 7.844939, 38.39089 };
   Double_t Graph0_fy1132[11] = { 693.9525, 1530.02, 3958.908, 5917.396, 3750.798, 3080.627, 1622.319, 154.0752, 1707.44, 333.1931, 174.2172 };
   Double_t Graph0_fex1132[11] = { 5.966065, 9.191007, 0.1492491, 0.08956144, 0.2417979, 0.6115622, 7.642662, 43.15988, 8.006302, 6.464269, 33.87499 };
   Double_t Graph0_fey1132[11] = { 15544.61, 110628.8, 10654.78, 3810.043, 1735.643, 1331.125, 3309.371, 58.63294, 1199.025, 388.2762, 217.3988 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1132,Graph0_fy1132,Graph0_fex1132,Graph0_fey1132);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01132 = new TH1F("Graph_Graph01132","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-28.6783,206.6975);
   Graph_Graph01132->SetMinimum(-131224.5);
   Graph_Graph01132->SetMaximum(134284.5);
   Graph_Graph01132->SetDirectory(nullptr);
   Graph_Graph01132->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01132->SetLineColor(ci);
   Graph_Graph01132->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01132->GetXaxis()->SetLabelFont(42);
   Graph_Graph01132->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01132->GetXaxis()->SetTitleFont(42);
   Graph_Graph01132->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01132->GetYaxis()->SetLabelFont(42);
   Graph_Graph01132->GetYaxis()->SetTitleFont(42);
   Graph_Graph01132->GetZaxis()->SetLabelFont(42);
   Graph_Graph01132->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01132->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01132);
   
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
