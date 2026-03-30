#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:04:18 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-27.02052,-105.3851,243.1847,948.4661);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1051[11] = { 141.5491, 195.9637, 61.03386, 11.27538, 1.587078, 0.2040146, 0.0227956, 0.001431804, 5.663516e-06, 0.0006099047, 0 };
   Double_t Graph0_fy1051[11] = { 110.3763, 110.3005, 110.2077, 109.9728, 109.7458, 109.4495, 110.5657, 116.3909, 672.0181, 101.763, 0 };
   Double_t Graph0_fex1051[11] = { 1.089707, 0.5492197, 0.2769218, 0.1108775, 0.03771165, 0.01373965, 0.005136164, 0.001153411, 1.464226e-06, 0.000553802, 0 };
   Double_t Graph0_fey1051[11] = { 0.07965585, 0.0311178, 0.05042388, 0.1089058, 0.2665795, 0.6911635, 2.287093, 12.42889, 94.41917, 0.2877688, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1051,Graph0_fy1051,Graph0_fex1051,Graph0_fey1051);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01051 = new TH1F("Graph_Graph01051","PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,216.1642);
   Graph_Graph01051->SetMinimum(0);
   Graph_Graph01051->SetMaximum(843.0809);
   Graph_Graph01051->SetDirectory(nullptr);
   Graph_Graph01051->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01051->SetLineColor(ci);
   Graph_Graph01051->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01051->GetXaxis()->SetLabelFont(42);
   Graph_Graph01051->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetXaxis()->SetTitleFont(42);
   Graph_Graph01051->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01051->GetYaxis()->SetLabelFont(42);
   Graph_Graph01051->GetYaxis()->SetTitleFont(42);
   Graph_Graph01051->GetZaxis()->SetLabelFont(42);
   Graph_Graph01051->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01051);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
