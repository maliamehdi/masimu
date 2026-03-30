#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:19:43 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-5591.878,-8111633,22568.82,8123922);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1060[11] = { 0.2740749, 0.649238, 0.3005798, 0.05309212, 0.3864241, 1.624246, 5.947021, 6.872289, 16.18818, 9756.393, 0 };
   Double_t Graph0_fy1060[11] = { 592.2907, 659.029, 410.3703, 6144.156, 3989.624, 2394.689, 1556.261, 1492.702, 806.4847, 101.9105, 0 };
   Double_t Graph0_fex1060[11] = { 52.96065, 104.9194, 125.4422, 47.54965, 0.2035102, 0.5780459, 1.723685, 905.3009, 5.7004, 8118.976, 0 };
   Double_t Graph0_fey1060[11] = { 94839.9, 90100.72, 128907.6, 5411852, 932.584, 552.5413, 379.1016, 183267.4, 146.4871, 0.42674, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1060,Graph0_fy1060,Graph0_fex1060,Graph0_fey1060);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01060 = new TH1F("Graph_Graph01060","PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-2775.808,19752.75);
   Graph_Graph01060->SetMinimum(-6488078);
   Graph_Graph01060->SetMaximum(6500366);
   Graph_Graph01060->SetDirectory(nullptr);
   Graph_Graph01060->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01060->SetLineColor(ci);
   Graph_Graph01060->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01060->GetXaxis()->SetLabelFont(42);
   Graph_Graph01060->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetXaxis()->SetTitleFont(42);
   Graph_Graph01060->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01060->GetYaxis()->SetLabelFont(42);
   Graph_Graph01060->GetYaxis()->SetTitleFont(42);
   Graph_Graph01060->GetZaxis()->SetLabelFont(42);
   Graph_Graph01060->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01060);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
