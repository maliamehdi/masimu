#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:16:21 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-33.22232,-22632.48,165.5115,28618.02);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1009[11] = { 0.08882898, 0.01783809, 0.05654658, 0.03627241, 0.4496363, 1.355124, 4.342342, 8.359407, 12.34898, 27.07915, 85.65866 };
   Double_t Graph0_fy1009[11] = { 1063.803, 2992.768, 5078.957, 6050.156, 3565.418, 2263.472, 1657.183, 1498.47, 903.0973, 535.029, 170.4811 };
   Double_t Graph0_fex1009[11] = { 0.05250842, 0.1178545, 0.09649928, 0.05678021, 0.1840596, 0.4341317, 0.9303304, 2.207014, 4.914943, 14.33656, 46.73053 };
   Double_t Graph0_fey1009[11] = { 410.5223, 17083.5, 7851.715, 5327.743, 639.6286, 405.9267, 303.4238, 400.8006, 220.2686, 91.45566, 23.55023 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1009,Graph0_fy1009,Graph0_fex1009,Graph0_fey1009);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01009 = new TH1F("Graph_Graph01009","PARIS50 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-13.34894,145.6381);
   Graph_Graph01009->SetMinimum(-17507.43);
   Graph_Graph01009->SetMaximum(23492.97);
   Graph_Graph01009->SetDirectory(nullptr);
   Graph_Graph01009->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01009->SetLineColor(ci);
   Graph_Graph01009->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01009->GetXaxis()->SetLabelFont(42);
   Graph_Graph01009->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetXaxis()->SetTitleFont(42);
   Graph_Graph01009->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01009->GetYaxis()->SetLabelFont(42);
   Graph_Graph01009->GetYaxis()->SetTitleFont(42);
   Graph_Graph01009->GetZaxis()->SetLabelFont(42);
   Graph_Graph01009->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01009);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
