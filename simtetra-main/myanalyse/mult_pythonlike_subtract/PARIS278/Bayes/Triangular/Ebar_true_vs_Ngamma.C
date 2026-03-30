#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:06:51 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3497068,-142.2635,3.147361,1280.372);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1087[11] = { 1.800384, 2.535622, 0.7920886, 0.1441436, 0.01984083, 0.002496354, 0.0003098017, 4.020033e-05, 5.269169e-06, 1.339076e-06, 0 };
   Double_t Graph0_fy1087[11] = { 850.4314, 832.0928, 822.0982, 812.0225, 813.1322, 787.4619, 842.3887, 872.1005, 847.0975, 420.6787, 0 };
   Double_t Graph0_fex1087[11] = { 0.01410937, 0.007699511, 0.002530395, 0.0007013843, 0.0002219954, 7.17234e-05, 2.244002e-05, 5.398239e-06, 1.254206e-06, 5.980802e-07, 0 };
   Double_t Graph0_fey1087[11] = { 5.47856, 2.153259, 2.522893, 4.592601, 11.17942, 25.30487, 51.76621, 98.43064, 187.5464, 194.3356, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1087,Graph0_fy1087,Graph0_fex1087,Graph0_fey1087);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01087 = new TH1F("Graph_Graph01087","PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.797654);
   Graph_Graph01087->SetMinimum(0);
   Graph_Graph01087->SetMaximum(1138.108);
   Graph_Graph01087->SetDirectory(nullptr);
   Graph_Graph01087->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01087->SetLineColor(ci);
   Graph_Graph01087->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01087->GetXaxis()->SetLabelFont(42);
   Graph_Graph01087->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetXaxis()->SetTitleFont(42);
   Graph_Graph01087->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01087->GetYaxis()->SetLabelFont(42);
   Graph_Graph01087->GetYaxis()->SetTitleFont(42);
   Graph_Graph01087->GetZaxis()->SetLabelFont(42);
   Graph_Graph01087->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01087);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
