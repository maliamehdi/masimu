#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:02:40 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2938512,-368.8902,2.644661,3796.011);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1030[11] = { 1.690886, 2.132252, 0.6648905, 0.1182703, 0.01594996, 0.001981191, 0.0002711284, 3.562203e-05, 1.226128e-05, 1.933343e-06, 1.735261e-06 };
   Double_t Graph0_fy1030[11] = { 746.4576, 789.7027, 780.3397, 789.7839, 799.6721, 844.9876, 900.0329, 824.5443, 2335.319, 376.5916, 549.8145 };
   Double_t Graph0_fex1030[11] = { 0.007729912, 0.004847828, 0.001625249, 0.0005477017, 0.0002055475, 7.003381e-05, 2.224533e-05, 6.117348e-06, 5.177406e-06, 9.248325e-07, 9.590597e-07 };
   Double_t Graph0_fey1030[11] = { 2.848934, 1.605811, 2.309973, 6.208767, 16.0952, 42.32025, 113.4854, 131.5931, 766.5419, 51.33146, 99.07304 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1030,Graph0_fy1030,Graph0_fex1030,Graph0_fey1030);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01030 = new TH1F("Graph_Graph01030","PARIS90 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.350809);
   Graph_Graph01030->SetMinimum(47.59999);
   Graph_Graph01030->SetMaximum(3379.521);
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
