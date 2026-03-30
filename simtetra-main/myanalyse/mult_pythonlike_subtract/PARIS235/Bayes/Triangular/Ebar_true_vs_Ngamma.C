#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:05:10 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2519646,-56.87654,2.267681,1329.686);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1063[11] = { 1.298804, 1.819436, 0.5681752, 0.1037354, 0.01432609, 0.001818161, 0.0002227769, 2.871351e-05, 4.73269e-06, 2.043426e-07, 2.274443e-07 };
   Double_t Graph0_fy1063[11] = { 976.2694, 954.4351, 942.0597, 932.673, 927.5967, 932.6842, 809.8434, 841.8543, 865.2943, 333.1931, 174.2172 };
   Double_t Graph0_fex1063[11] = { 0.0238974, 0.01303369, 0.003949153, 0.0008755344, 0.0002275862, 7.160693e-05, 1.985018e-05, 4.672693e-06, 1.254483e-06, 1.779805e-07, 2.015024e-07 };
   Double_t Graph0_fey1063[11] = { 12.11974, 4.638036, 4.655419, 6.562153, 14.32895, 33.64331, 51.48949, 104.3105, 233.2979, 0, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1063,Graph0_fy1063,Graph0_fex1063,Graph0_fey1063);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01063 = new TH1F("Graph_Graph01063","PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.015716);
   Graph_Graph01063->SetMinimum(81.77971);
   Graph_Graph01063->SetMaximum(1191.03);
   Graph_Graph01063->SetDirectory(nullptr);
   Graph_Graph01063->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01063->SetLineColor(ci);
   Graph_Graph01063->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01063->GetXaxis()->SetLabelFont(42);
   Graph_Graph01063->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetXaxis()->SetTitleFont(42);
   Graph_Graph01063->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01063->GetYaxis()->SetLabelFont(42);
   Graph_Graph01063->GetYaxis()->SetTitleFont(42);
   Graph_Graph01063->GetZaxis()->SetLabelFont(42);
   Graph_Graph01063->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01063);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
