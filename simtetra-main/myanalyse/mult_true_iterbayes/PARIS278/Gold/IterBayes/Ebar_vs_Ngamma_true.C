#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:34 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.3531155,4048.542,3.178039,17304.5);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1177[11] = { 1.128792, 1.607407, 2.170178, 2.528098, 2.43629, 1.936096, 1.3205, 0.8233372, 0.4939059, 0.2968632, 0.1883731 };
   Double_t Graph0_fy1177[11] = { 10061.37, 8019.725, 6822.579, 6528.075, 6744.639, 7146.719, 7677.882, 8415.237, 9354.858, 10409.1, 11435.13 };
   Double_t Graph0_fex1177[11] = { 0.1376074, 0.08634713, 0.05441578, 0.05347212, 0.06694473, 0.0670587, 0.05145807, 0.04604958, 0.04491519, 0.04052844, 0.04033286 };
   Double_t Graph0_fey1177[11] = { 1934.908, 771.7038, 324.962, 270.2065, 369.3999, 477.8207, 541.9925, 803.2557, 1376.03, 2188.003, 3660.041 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1177,Graph0_fy1177,Graph0_fex1177,Graph0_fey1177);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01177 = new TH1F("Graph_Graph01177","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.824924);
   Graph_Graph01177->SetMinimum(5374.138);
   Graph_Graph01177->SetMaximum(15978.91);
   Graph_Graph01177->SetDirectory(nullptr);
   Graph_Graph01177->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01177->SetLineColor(ci);
   Graph_Graph01177->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01177->GetXaxis()->SetLabelFont(42);
   Graph_Graph01177->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01177->GetXaxis()->SetTitleFont(42);
   Graph_Graph01177->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01177->GetYaxis()->SetLabelFont(42);
   Graph_Graph01177->GetYaxis()->SetTitleFont(42);
   Graph_Graph01177->GetZaxis()->SetLabelFont(42);
   Graph_Graph01177->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01177->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01177);
   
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
