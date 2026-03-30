#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:16:09 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-33.20202,-9002.599,165.5165,19733.69);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1006[11] = { 0.1126446, 0.03257409, 0.04612057, 0.03859076, 0.4264012, 1.297603, 4.135244, 7.95692, 12.09307, 25.83057, 85.65673 };
   Double_t Graph0_fy1006[11] = { 889.7517, 1972.112, 5365.548, 5869.433, 3488.028, 2285.905, 1653.694, 1553.877, 911.4387, 525.313, 170.4794 };
   Double_t Graph0_fex1006[11] = { 0.04938944, 0.1148367, 0.09019478, 0.06936928, 0.1845716, 0.4254182, 0.9245102, 2.188634, 4.927444, 14.41929, 46.74004 };
   Double_t Graph0_fey1006[11] = { 245.3562, 5673.811, 9578.764, 7117.695, 686.9085, 426.5912, 319.9208, 436.6133, 218.8908, 90.87236, 24.92292 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1006,Graph0_fy1006,Graph0_fex1006,Graph0_fey1006);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01006 = new TH1F("Graph_Graph01006","PARIS50 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-13.33017,145.6447);
   Graph_Graph01006->SetMinimum(-6128.97);
   Graph_Graph01006->SetMaximum(16860.06);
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
