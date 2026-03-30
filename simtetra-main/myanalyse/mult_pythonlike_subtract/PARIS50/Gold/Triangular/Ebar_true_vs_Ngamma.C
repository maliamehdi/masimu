#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:01:05 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2092079,-189.0924,1.882871,1822.933);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1006[11] = { 1.075588, 1.518846, 0.4752868, 0.08637461, 0.01191872, 0.001486956, 0.000189267, 3.471179e-05, 6.60899e-06, 2.287747e-06, 1.124361e-06 };
   Double_t Graph0_fy1006[11] = { 840.9078, 816.1649, 805.9622, 798.5376, 795.5385, 802.8444, 976.0715, 1164.953, 839.8082, 487.4341, 170.4794 };
   Double_t Graph0_fex1006[11] = { 0.004151705, 0.002665594, 0.001371803, 0.0005588268, 0.0001974048, 6.282085e-05, 1.942257e-05, 6.960408e-06, 2.425375e-06, 1.15728e-06, 5.991627e-07 };
   Double_t Graph0_fey1006[11] = { 6.586484, 3.139911, 5.003631, 9.473131, 21.71007, 48.73925, 146.8534, 322.6427, 207.4471, 93.89394, 24.23418 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1006,Graph0_fy1006,Graph0_fex1006,Graph0_fey1006);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01006 = new TH1F("Graph_Graph01006","PARIS50 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,1.673663);
   Graph_Graph01006->SetMinimum(12.11017);
   Graph_Graph01006->SetMaximum(1621.731);
   Graph_Graph01006->SetDirectory(nullptr);
   Graph_Graph01006->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01006->SetLineColor(ci);
   Graph_Graph01006->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01006->GetXaxis()->SetLabelFont(42);
   Graph_Graph01006->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01006->GetXaxis()->SetTitleFont(42);
   Graph_Graph01006->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01006->GetYaxis()->SetLabelFont(42);
   Graph_Graph01006->GetYaxis()->SetTitleFont(42);
   Graph_Graph01006->GetZaxis()->SetLabelFont(42);
   Graph_Graph01006->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01006->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01006);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
