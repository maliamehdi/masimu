#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:16:43 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-3.217972,-4504.844,15.85097,16186.48);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1015[11] = { 0.2007874, 0.3250591, 0.1289412, 0.03336036, 0.3932638, 1.696893, 4.969126, 5.893538, 9.171081, 7.439422, 0 };
   Double_t Graph0_fy1015[11] = { 682.9129, 454.4813, 804.4442, 5840.818, 3327.695, 2165.402, 1172.639, 849.8529, 533.4485, 188.3208, 0 };
   Double_t Graph0_fex1015[11] = { 0.08329093, 0.1989676, 0.1687555, 0.04978264, 0.1467182, 0.4528305, 0.9681051, 1.374767, 2.310304, 5.233395, 0 };
   Double_t Graph0_fey1015[11] = { 147.853, 153.301, 550.9504, 6897.108, 552.3404, 328.0651, 151.235, 136.6701, 130.2874, 74.65693, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1015,Graph0_fy1015,Graph0_fex1015,Graph0_fey1015);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01015 = new TH1F("Graph_Graph01015","PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-1.311077,13.94408);
   Graph_Graph01015->SetMinimum(-2435.712);
   Graph_Graph01015->SetMaximum(14117.35);
   Graph_Graph01015->SetDirectory(nullptr);
   Graph_Graph01015->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01015->SetLineColor(ci);
   Graph_Graph01015->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01015->GetXaxis()->SetLabelFont(42);
   Graph_Graph01015->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetXaxis()->SetTitleFont(42);
   Graph_Graph01015->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01015->GetYaxis()->SetLabelFont(42);
   Graph_Graph01015->GetYaxis()->SetTitleFont(42);
   Graph_Graph01015->GetZaxis()->SetLabelFont(42);
   Graph_Graph01015->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01015);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
