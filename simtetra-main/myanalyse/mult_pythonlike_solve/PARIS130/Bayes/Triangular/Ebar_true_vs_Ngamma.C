#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:19:11 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-4045.458,-6168006,18745.17,6178791);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1051[11] = { 0.2707857, 0.6837796, 0.1171247, 0.03318612, 0.08453418, 1.219064, 4.641307, 4.556603, 10.05411, 7567.146, 0 };
   Double_t Graph0_fy1051[11] = { 811.8578, 430.5985, 357.2454, 5392.36, 4158.242, 2358.172, 1433.25, 979.2635, 711.2104, 101.763, 0 };
   Double_t Graph0_fex1051[11] = { 49.26373, 106.5309, 98.0834, 25.81444, 0.1447018, 14.91638, 220.8778, 251.5762, 2.854651, 7379.586, 0 };
   Double_t Graph0_fey1051[11] = { 129236.7, 51274.57, 214179, 4115599, 3530.953, 27602.38, 63377.54, 48462.94, 101.9097, 0.3078592, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1051,Graph0_fy1051,Graph0_fex1051,Graph0_fey1051);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01051 = new TH1F("Graph_Graph01051","PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-1766.395,16466.11);
   Graph_Graph01051->SetMinimum(-4933326);
   Graph_Graph01051->SetMaximum(4944111);
   Graph_Graph01051->SetDirectory(nullptr);
   Graph_Graph01051->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01051->SetLineColor(ci);
   Graph_Graph01051->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01051->GetXaxis()->SetLabelFont(42);
   Graph_Graph01051->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetXaxis()->SetTitleFont(42);
   Graph_Graph01051->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01051->GetYaxis()->SetLabelFont(42);
   Graph_Graph01051->GetYaxis()->SetTitleFont(42);
   Graph_Graph01051->GetZaxis()->SetLabelFont(42);
   Graph_Graph01051->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01051);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
