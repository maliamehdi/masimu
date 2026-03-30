#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:05:50 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2701039,-260.526,2.430934,2347.933);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1072[11] = { 1.398025, 1.956642, 0.6114355, 0.1116943, 0.01545906, 0.001979231, 0.0002459478, 3.893498e-05, 1.077148e-05, 6.322946e-07, 5.039326e-07 };
   Double_t Graph0_fy1072[11] = { 978.1691, 948.5909, 936.4147, 929.7272, 934.6057, 991.3594, 940.6758, 1003.146, 1528.283, 333.1931, 174.2172 };
   Double_t Graph0_fex1072[11] = { 0.01354037, 0.007749032, 0.002691594, 0.0007929377, 0.0002536796, 8.157737e-05, 2.29204e-05, 7.477129e-06, 4.0361e-06, 5.619936e-07, 4.537374e-07 };
   Double_t Graph0_fey1072[11] = { 10.71702, 5.07355, 6.567179, 11.11243, 24.03651, 60.71368, 116.6222, 158.0671, 384.9065, 5.268356e-06, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1072,Graph0_fy1072,Graph0_fex1072,Graph0_fey1072);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01072 = new TH1F("Graph_Graph01072","PARIS235 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.160831);
   Graph_Graph01072->SetMinimum(0.319941);
   Graph_Graph01072->SetMaximum(2087.087);
   Graph_Graph01072->SetDirectory(nullptr);
   Graph_Graph01072->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01072->SetLineColor(ci);
   Graph_Graph01072->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01072->GetXaxis()->SetLabelFont(42);
   Graph_Graph01072->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01072->GetXaxis()->SetTitleFont(42);
   Graph_Graph01072->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01072->GetYaxis()->SetLabelFont(42);
   Graph_Graph01072->GetYaxis()->SetTitleFont(42);
   Graph_Graph01072->GetZaxis()->SetLabelFont(42);
   Graph_Graph01072->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01072->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01072);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
