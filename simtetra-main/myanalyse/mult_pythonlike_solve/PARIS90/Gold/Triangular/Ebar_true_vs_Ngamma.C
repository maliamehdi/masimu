#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:17:38 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-52.25734,-59137.29,260.7003,72750.91);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1030[11] = { 0.3144238, 0.08521336, 0.01666295, 0.1418928, 0.4992621, 1.331222, 6.109024, 6.144418, 22.82341, 23.98718, 132.1967 };
   Double_t Graph0_fy1030[11] = { 594.7367, 640.1616, 6806.81, 4861.149, 3289.026, 2873.154, 1542.648, 1108.303, 2520.563, 376.5916, 549.8145 };
   Double_t Graph0_fex1030[11] = { 0.07980081, 0.1489186, 0.1143987, 0.06460124, 0.1884931, 0.4921016, 1.123604, 1.864693, 10.45429, 11.77223, 76.344 };
   Double_t Graph0_fey1030[11] = { 88.34118, 592.0615, 43962.74, 1418.901, 584.7061, 642.2782, 246.8771, 225.4319, 782.7734, 53.0689, 103.5934 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1030,Graph0_fy1030,Graph0_fex1030,Graph0_fey1030);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01030 = new TH1F("Graph_Graph01030","PARIS90 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-20.96158,229.4045);
   Graph_Graph01030->SetMinimum(-45948.47);
   Graph_Graph01030->SetMaximum(59562.09);
   Graph_Graph01030->SetDirectory(nullptr);
   Graph_Graph01030->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01030->SetLineColor(ci);
   Graph_Graph01030->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01030->GetXaxis()->SetLabelFont(42);
   Graph_Graph01030->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01030->GetXaxis()->SetTitleFont(42);
   Graph_Graph01030->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01030->GetYaxis()->SetLabelFont(42);
   Graph_Graph01030->GetYaxis()->SetTitleFont(42);
   Graph_Graph01030->GetZaxis()->SetLabelFont(42);
   Graph_Graph01030->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01030->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01030);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
