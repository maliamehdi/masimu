#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:21:03 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-66.82407,-95139.99,332.5692,109201.2);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1078[11] = { 0.5811121, 0.6854398, 0.02821418, 0.2393652, 1.054919, 3.448852, 9.648851, 19.68229, 27.0036, 20.34687, 162.115 };
   Double_t Graph0_fy1078[11] = { 477.7091, 254.0243, 7030.605, 4973.034, 3671.569, 2339.14, 1379.503, 2030.611, 686.473, 374.5918, 504.9262 };
   Double_t Graph0_fex1078[11] = { 0.1710867, 0.4683839, 0.2867341, 0.1421069, 0.3202904, 1.018224, 2.141761, 5.251833, 9.132015, 16.08064, 103.8887 };
   Double_t Graph0_fey1078[11] = { 80.93658, 172.1174, 68113.73, 2147.541, 439.7371, 431.7046, 254.2387, 384.3514, 136.3094, 103.474, 112.6029 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1078,Graph0_fy1078,Graph0_fex1078,Graph0_fey1078);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01078 = new TH1F("Graph_Graph01078","PARIS262 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-26.88474,292.6299);
   Graph_Graph01078->SetMinimum(-74705.87);
   Graph_Graph01078->SetMaximum(88767.08);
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
