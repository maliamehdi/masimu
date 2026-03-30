#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:19:32 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-21.74232,-9040.41,108.3743,21328.72);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1057[11] = { 0.2740749, 0.649238, 0.3005798, 0.05309212, 0.3864241, 1.624246, 5.947021, 6.872289, 16.18818, 54.3352, 0 };
   Double_t Graph0_fy1057[11] = { 592.2907, 659.029, 410.3703, 6144.156, 3989.624, 2394.689, 1556.261, 1492.702, 806.4847, 177.5628, 0 };
   Double_t Graph0_fex1057[11] = { 0.220691, 0.5703336, 0.356788, 0.1019825, 0.2075283, 0.5608197, 1.602183, 2.608126, 5.784706, 32.35302, 0 };
   Double_t Graph0_fey1057[11] = { 345.7519, 428.1768, 353.6451, 10123.04, 995.1999, 535.7347, 348.8604, 411.2774, 147.5205, 46.21817, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1057,Graph0_fy1057,Graph0_fex1057,Graph0_fey1057);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01057 = new TH1F("Graph_Graph01057","PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-8.730651,95.36266);
   Graph_Graph01057->SetMinimum(-6003.497);
   Graph_Graph01057->SetMaximum(18291.81);
   Graph_Graph01057->SetDirectory(nullptr);
   Graph_Graph01057->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01057->SetLineColor(ci);
   Graph_Graph01057->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01057->GetXaxis()->SetLabelFont(42);
   Graph_Graph01057->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetXaxis()->SetTitleFont(42);
   Graph_Graph01057->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01057->GetYaxis()->SetLabelFont(42);
   Graph_Graph01057->GetYaxis()->SetTitleFont(42);
   Graph_Graph01057->GetZaxis()->SetLabelFont(42);
   Graph_Graph01057->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01057);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
