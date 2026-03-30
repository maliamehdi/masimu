#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:07:04 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3785945,-262.2941,3.40735,2360.646);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1090[11] = { 1.957957, 2.74948, 0.8274577, 0.1486393, 0.02055911, 0.002570443, 0.0003425707, 4.895803e-05, 1.096547e-05, 2.816258e-06, 0 };
   Double_t Graph0_fy1090[11] = { 804.9831, 788.7149, 799.0433, 798.0277, 803.1377, 814.7952, 993.8783, 1203.001, 1493.858, 748.7191, 0 };
   Double_t Graph0_fex1090[11] = { 0.00714784, 0.003934444, 0.001641345, 0.001056231, 0.0002319231, 7.732651e-05, 2.635636e-05, 8.21726e-06, 3.800844e-06, 1.425997e-06, 0 };
   Double_t Graph0_fey1090[11] = { 2.650211, 1.132133, 2.179845, 7.30828, 16.4812, 41.92168, 114.542, 194.3956, 413.7351, 269.6262, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1090,Graph0_fy1090,Graph0_fex1090,Graph0_fey1090);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01090 = new TH1F("Graph_Graph01090","PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.028756);
   Graph_Graph01090->SetMinimum(0);
   Graph_Graph01090->SetMaximum(2098.352);
   Graph_Graph01090->SetDirectory(nullptr);
   Graph_Graph01090->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01090->SetLineColor(ci);
   Graph_Graph01090->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01090->GetXaxis()->SetLabelFont(42);
   Graph_Graph01090->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetXaxis()->SetTitleFont(42);
   Graph_Graph01090->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01090->GetYaxis()->SetLabelFont(42);
   Graph_Graph01090->GetYaxis()->SetTitleFont(42);
   Graph_Graph01090->GetZaxis()->SetLabelFont(42);
   Graph_Graph01090->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01090);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
