#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:06:16 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.664485,24.20846,5.980365,2202.968);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1078[11] = { 3.447441, 4.819011, 1.43351, 0.2554357, 0.03418779, 0.004335432, 0.0005386014, 9.054037e-05, 1.566746e-05, 3.186655e-06, 2.12798e-06 };
   Double_t Graph0_fy1078[11] = { 802.6909, 784.6629, 803.3506, 811.9946, 815.8991, 848.9587, 903.4067, 1540.682, 655.1019, 496.4357, 504.9262 };
   Double_t Graph0_fex1078[11] = { 0.0245768, 0.01360702, 0.004804209, 0.001299939, 0.0004120194, 0.0001402499, 4.436505e-05, 1.682857e-05, 4.677484e-06, 1.768829e-06, 1.446117e-06 };
   Double_t Graph0_fey1078[11] = { 3.819678, 1.549655, 2.477354, 5.866997, 15.33074, 37.50193, 94.63836, 299.16, 119.907, 70.47415, 117.5911 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1078,Graph0_fy1078,Graph0_fex1078,Graph0_fey1078);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01078 = new TH1F("Graph_Graph01078","PARIS262 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,5.31588);
   Graph_Graph01078->SetMinimum(242.0845);
   Graph_Graph01078->SetMaximum(1985.092);
   Graph_Graph01078->SetDirectory(nullptr);
   Graph_Graph01078->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01078->SetLineColor(ci);
   Graph_Graph01078->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01078->GetXaxis()->SetLabelFont(42);
   Graph_Graph01078->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01078->GetXaxis()->SetTitleFont(42);
   Graph_Graph01078->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01078->GetYaxis()->SetLabelFont(42);
   Graph_Graph01078->GetYaxis()->SetTitleFont(42);
   Graph_Graph01078->GetZaxis()->SetLabelFont(42);
   Graph_Graph01078->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01078->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01078);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
