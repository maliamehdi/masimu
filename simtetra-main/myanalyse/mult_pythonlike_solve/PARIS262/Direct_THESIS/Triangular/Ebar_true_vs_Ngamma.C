#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:21:23 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-71.29977,-132434.2,347.384,144387.3);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1084[11] = { 1.167319, 0.7372801, 0.06390813, 0.3347863, 1.142013, 3.478609, 8.838121, 20.47012, 51.28216, 21.73812, 162.115 };
   Double_t Graph0_fy1084[11] = { 301.436, 808.0007, 5976.571, 4694.834, 3653.477, 2304.033, 1453.539, 1993.794, 422.7459, 375.7436, 504.9263 };
   Double_t Graph0_fex1084[11] = { 1.168277, 2.256415, 1.007766, 0.1401349, 0.3420385, 0.9922327, 2.158305, 8.359914, 17.92378, 18.04374, 115.4884 };
   Double_t Graph0_fey1084[11] = { 203.8356, 2141.812, 92273.85, 1095.318, 447.7914, 402.7226, 282.5174, 705.9709, 140.3436, 118.4761, 116.9872 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1084,Graph0_fy1084,Graph0_fex1084,Graph0_fey1084);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01084 = new TH1F("Graph_Graph01084","PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-29.43139,305.5157);
   Graph_Graph01084->SetMinimum(-104752);
   Graph_Graph01084->SetMaximum(116705.2);
   Graph_Graph01084->SetDirectory(nullptr);
   Graph_Graph01084->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01084->SetLineColor(ci);
   Graph_Graph01084->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01084->GetXaxis()->SetLabelFont(42);
   Graph_Graph01084->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetXaxis()->SetTitleFont(42);
   Graph_Graph01084->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01084->GetYaxis()->SetLabelFont(42);
   Graph_Graph01084->GetYaxis()->SetTitleFont(42);
   Graph_Graph01084->GetZaxis()->SetLabelFont(42);
   Graph_Graph01084->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01084);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
