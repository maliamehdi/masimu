#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:25 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-68.11493,-100614.7,339.0198,114675.9);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1156[11] = { 0.5811121, 0.6854398, 0.02821418, 0.2393652, 1.054919, 3.448852, 9.648851, 19.68229, 27.0036, 20.34687, 162.115 };
   Double_t Graph0_fy1156[11] = { 477.7091, 254.0243, 7030.605, 4973.034, 3671.569, 2339.14, 1379.503, 2030.611, 686.473, 374.5918, 504.9262 };
   Double_t Graph0_fex1156[11] = { 0.1715534, 0.4512871, 0.2873555, 0.1168959, 0.3231993, 1.0352, 2.147961, 5.337868, 9.390885, 17.50797, 109.049 };
   Double_t Graph0_fey1156[11] = { 205.9008, 316.405, 71763.53, 2886.327, 1440.25, 885.4395, 487.5495, 954.5474, 394.8325, 531.6891, 516.4729 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1156,Graph0_fy1156,Graph0_fex1156,Graph0_fey1156);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01156 = new TH1F("Graph_Graph01156","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-27.40146,298.3063);
   Graph_Graph01156->SetMinimum(-79085.63);
   Graph_Graph01156->SetMaximum(93146.84);
   Graph_Graph01156->SetDirectory(nullptr);
   Graph_Graph01156->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01156->SetLineColor(ci);
   Graph_Graph01156->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01156->GetXaxis()->SetLabelFont(42);
   Graph_Graph01156->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01156->GetXaxis()->SetTitleFont(42);
   Graph_Graph01156->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01156->GetYaxis()->SetLabelFont(42);
   Graph_Graph01156->GetYaxis()->SetTitleFont(42);
   Graph_Graph01156->GetZaxis()->SetLabelFont(42);
   Graph_Graph01156->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01156->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01156);
   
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
