#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:04:31 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.4234379,-152.3599,3.810941,1371.239);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1054[11] = { 2.094557, 3.07667, 0.9945458, 0.1859533, 0.02596917, 0.003264273, 0.0004002309, 4.858905e-05, 8.647424e-06, 4.36278e-06, 0 };
   Double_t Graph0_fy1054[11] = { 724.7392, 672.9218, 645.3398, 624.9014, 618.7153, 632.0879, 711.8416, 911.0344, 770.8217, 177.303, 0 };
   Double_t Graph0_fex1054[11] = { 0.003664338, 0.002878456, 0.001801944, 0.0008057407, 0.0003434377, 0.0001050343, 3.312708e-05, 9.464574e-06, 2.888745e-06, 2.541638e-06, 0 };
   Double_t Graph0_fey1054[11] = { 1.835914, 1.012965, 1.988778, 4.763459, 12.63909, 33.99017, 87.95765, 197.0376, 145.1565, 44.85036, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1054,Graph0_fy1054,Graph0_fex1054,Graph0_fey1054);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01054 = new TH1F("Graph_Graph01054","PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.387503);
   Graph_Graph01054->SetMinimum(0);
   Graph_Graph01054->SetMaximum(1218.879);
   Graph_Graph01054->SetDirectory(nullptr);
   Graph_Graph01054->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01054->SetLineColor(ci);
   Graph_Graph01054->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01054->GetXaxis()->SetLabelFont(42);
   Graph_Graph01054->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetXaxis()->SetTitleFont(42);
   Graph_Graph01054->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01054->GetYaxis()->SetLabelFont(42);
   Graph_Graph01054->GetYaxis()->SetTitleFont(42);
   Graph_Graph01054->GetZaxis()->SetLabelFont(42);
   Graph_Graph01054->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01054);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
