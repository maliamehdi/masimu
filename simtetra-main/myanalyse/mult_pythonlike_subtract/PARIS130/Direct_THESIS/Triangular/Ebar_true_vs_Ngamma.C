#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:04:57 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-40.6535,-123.2033,365.8814,1108.829);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1060[11] = { 211.0678, 295.1199, 92.57459, 16.84983, 2.41133, 0.3122185, 0.05045822, 0.00786985, 8.973444e-06, 0.0007863559, 0 };
   Double_t Graph0_fy1060[11] = { 107.9689, 107.8504, 107.745, 107.6811, 107.4517, 107.4036, 106.5931, 106.7095, 761.6863, 101.9105, 0 };
   Double_t Graph0_fex1060[11] = { 1.400966, 0.5418921, 0.286803, 0.1153644, 0.04367573, 0.0159911, 0.006170384, 0.002524127, 2.813882e-06, 0.0006363886, 0 };
   Double_t Graph0_fey1060[11] = { 0.06722759, 0.02737065, 0.04297058, 0.09106564, 0.2047365, 0.5235824, 1.073555, 2.311471, 134.3375, 0.4087164, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1060,Graph0_fy1060,Graph0_fex1060,Graph0_fey1060);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01060 = new TH1F("Graph_Graph01060","PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,325.2279);
   Graph_Graph01060->SetMinimum(0);
   Graph_Graph01060->SetMaximum(985.6261);
   Graph_Graph01060->SetDirectory(nullptr);
   Graph_Graph01060->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01060->SetLineColor(ci);
   Graph_Graph01060->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01060->GetXaxis()->SetLabelFont(42);
   Graph_Graph01060->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetXaxis()->SetTitleFont(42);
   Graph_Graph01060->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01060->GetYaxis()->SetLabelFont(42);
   Graph_Graph01060->GetYaxis()->SetTitleFont(42);
   Graph_Graph01060->GetZaxis()->SetLabelFont(42);
   Graph_Graph01060->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01060->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01060);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
