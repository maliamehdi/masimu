#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 17:16:39 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-57799.25,-88.96878,288996.2,1490.147);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1018[11] = { 165615.5, 231100, 71985.45, 13117.64, 1809.425, 229.2877, 27.36586, 3.667956, 0.6284466, 0.02663564, 0.01883402 };
   Double_t Graph0_fy1018[11] = { 754.4767, 734.2658, 723.4485, 713.9125, 707.7925, 717.239, 604.6803, 652.4962, 926.1236, 333.1931, 174.2172 };
   Double_t Graph0_fex1018[11] = { 151.9028, 97.02429, 51.0018, 21.56302, 7.987522, 2.85004, 0.9501275, 0.3555333, 0.1588639, 0.02663564, 0.01883402 };
   Double_t Graph0_fey1018[11] = { 1.25239, 0.5729961, 0.95725, 2.176994, 5.646984, 16.39936, 33.27989, 75.24534, 300.8375, 7.579844e-05, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1018,Graph0_fy1018,Graph0_fex1018,Graph0_fey1018);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01018 = new TH1F("Graph_Graph01018","PARIS235 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-23119.7,254316.7);
   Graph_Graph01018->SetMinimum(68.94282);
   Graph_Graph01018->SetMaximum(1332.235);
   Graph_Graph01018->SetDirectory(nullptr);
   Graph_Graph01018->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01018->SetLineColor(ci);
   Graph_Graph01018->GetXaxis()->SetTitle("N_{#gamma,true} (arb.)");
   Graph_Graph01018->GetXaxis()->SetLabelFont(42);
   Graph_Graph01018->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetXaxis()->SetTitleFont(42);
   Graph_Graph01018->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01018->GetYaxis()->SetLabelFont(42);
   Graph_Graph01018->GetYaxis()->SetTitleFont(42);
   Graph_Graph01018->GetZaxis()->SetLabelFont(42);
   Graph_Graph01018->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01018);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
