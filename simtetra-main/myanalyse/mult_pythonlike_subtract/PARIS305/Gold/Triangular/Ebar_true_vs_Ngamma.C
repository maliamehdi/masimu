#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:07:58 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2565234,-229.8986,2.308711,2384.463);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1102[11] = { 1.479724, 1.861751, 0.5811117, 0.1023129, 0.01407829, 0.001789977, 0.0002334488, 3.316225e-05, 7.100567e-06, 1.607671e-06, 6.835286e-07 };
   Double_t Graph0_fy1102[11] = { 729.8693, 771.069, 763.7133, 777.0039, 787.9903, 817.4474, 850.9442, 1394.5, 863.4203, 288.0598, 423.0661 };
   Double_t Graph0_fex1102[11] = { 0.006060011, 0.003873495, 0.001371645, 0.000575908, 0.0002052481, 6.948469e-05, 2.136203e-05, 7.057706e-06, 2.626647e-06, 8.618301e-07, 5.807623e-07 };
   Double_t Graph0_fey1102[11] = { 2.783364, 1.607103, 2.3576, 6.787481, 17.69889, 42.9597, 93.59682, 554.2355, 137.2346, 82.23156, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1102,Graph0_fy1102,Graph0_fex1102,Graph0_fey1102);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01102 = new TH1F("Graph_Graph01102","PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.052187);
   Graph_Graph01102->SetMinimum(31.53753);
   Graph_Graph01102->SetMaximum(2123.027);
   Graph_Graph01102->SetDirectory(nullptr);
   Graph_Graph01102->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01102->SetLineColor(ci);
   Graph_Graph01102->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01102->GetXaxis()->SetLabelFont(42);
   Graph_Graph01102->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetXaxis()->SetTitleFont(42);
   Graph_Graph01102->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01102->GetYaxis()->SetLabelFont(42);
   Graph_Graph01102->GetYaxis()->SetTitleFont(42);
   Graph_Graph01102->GetZaxis()->SetLabelFont(42);
   Graph_Graph01102->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01102);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
