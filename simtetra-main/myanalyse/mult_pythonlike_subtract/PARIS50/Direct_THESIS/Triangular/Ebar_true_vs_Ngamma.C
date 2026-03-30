#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:01:26 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2275167,-184.435,2.04765,1799.249);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1012[11] = { 1.169625, 1.65211, 0.5170065, 0.0940041, 0.01300631, 0.001604815, 0.0002079498, 3.572024e-05, 6.742013e-06, 2.383032e-06, 1.124386e-06 };
   Double_t Graph0_fy1012[11] = { 832.8222, 808.8024, 799.1293, 791.4599, 786.3719, 799.8121, 940.4558, 1147.065, 832.9431, 498.7923, 170.4811 };
   Double_t Graph0_fex1012[11] = { 0.004018171, 0.002556694, 0.0013213, 0.0005377017, 0.0001921858, 6.06606e-05, 1.969799e-05, 7.102965e-06, 2.474241e-06, 1.163536e-06, 5.97823e-07 };
   Double_t Graph0_fey1012[11] = { 6.000726, 2.86608, 4.510446, 8.494732, 19.82991, 44.66178, 136.3402, 321.5703, 214.4367, 90.13241, 24.30201 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1012,Graph0_fy1012,Graph0_fex1012,Graph0_fey1012);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01012 = new TH1F("Graph_Graph01012","PARIS50 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,1.820133);
   Graph_Graph01012->SetMinimum(13.93344);
   Graph_Graph01012->SetMaximum(1600.881);
   Graph_Graph01012->SetDirectory(nullptr);
   Graph_Graph01012->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01012->SetLineColor(ci);
   Graph_Graph01012->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01012->GetXaxis()->SetLabelFont(42);
   Graph_Graph01012->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetXaxis()->SetTitleFont(42);
   Graph_Graph01012->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01012->GetYaxis()->SetLabelFont(42);
   Graph_Graph01012->GetYaxis()->SetTitleFont(42);
   Graph_Graph01012->GetZaxis()->SetLabelFont(42);
   Graph_Graph01012->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01012);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
