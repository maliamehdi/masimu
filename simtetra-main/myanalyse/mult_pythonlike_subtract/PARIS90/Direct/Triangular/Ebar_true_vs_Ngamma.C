#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:02:52 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2937626,-357.4799,2.643863,3731.979);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1033[11] = { 1.513127, 2.130644, 0.6647179, 0.1209401, 0.01667592, 0.002076126, 0.0002842277, 3.716526e-05, 1.240331e-05, 1.94765e-06, 1.73526e-06 };
   Double_t Graph0_fy1033[11] = { 854.8449, 835.6441, 825.2439, 821.1876, 817.0952, 855.2569, 904.2753, 825.2757, 2311.315, 375.2263, 549.8148 };
   Double_t Graph0_fex1033[11] = { 0.01019377, 0.005811568, 0.002075891, 0.0006610426, 0.0002153174, 6.821158e-05, 2.195043e-05, 6.339653e-06, 5.026846e-06, 9.021642e-07, 9.408694e-07 };
   Double_t Graph0_fey1033[11] = { 6.343154, 2.895335, 3.975436, 7.974926, 16.396, 39.88875, 107.4803, 132.1166, 739.087, 51.12969, 96.12046 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1033,Graph0_fy1033,Graph0_fex1033,Graph0_fey1033);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01033 = new TH1F("Graph_Graph01033","PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.350101);
   Graph_Graph01033->SetMinimum(51.466);
   Graph_Graph01033->SetMaximum(3323.033);
   Graph_Graph01033->SetDirectory(nullptr);
   Graph_Graph01033->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01033->SetLineColor(ci);
   Graph_Graph01033->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01033->GetXaxis()->SetLabelFont(42);
   Graph_Graph01033->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetXaxis()->SetTitleFont(42);
   Graph_Graph01033->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01033->GetYaxis()->SetLabelFont(42);
   Graph_Graph01033->GetYaxis()->SetTitleFont(42);
   Graph_Graph01033->GetZaxis()->SetLabelFont(42);
   Graph_Graph01033->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01033);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
