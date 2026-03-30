#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:03:47 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.315914,3.041123,2.843225,1212.903);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1045[11] = { 1.628789, 2.291392, 0.7151541, 0.1304483, 0.01798847, 0.002281535, 0.0003016501, 4.398514e-05, 8.671964e-06, 2.712282e-06, 1.453414e-06 };
   Double_t Graph0_fy1045[11] = { 851.4257, 833.4956, 825.2017, 818.7635, 827.4736, 859.2015, 896.5564, 889.1515, 598.2251, 481.4194, 247.6182 };
   Double_t Graph0_fex1045[11] = { 0.01105016, 0.006163522, 0.002113586, 0.000652929, 0.0002114957, 6.818976e-05, 2.198544e-05, 6.81508e-06, 2.343561e-06, 1.126517e-06, 6.765287e-07 };
   Double_t Graph0_fey1045[11] = { 5.941165, 2.593827, 3.515694, 6.896954, 15.81327, 40.36709, 85.68986, 122.1074, 107.6413, 111.7777, 42.93346 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1045,Graph0_fy1045,Graph0_fex1045,Graph0_fey1045);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01045 = new TH1F("Graph_Graph01045","PARIS110 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.527312);
   Graph_Graph01045->SetMinimum(124.0273);
   Graph_Graph01045->SetMaximum(1091.916);
   Graph_Graph01045->SetDirectory(nullptr);
   Graph_Graph01045->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01045->SetLineColor(ci);
   Graph_Graph01045->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01045->GetXaxis()->SetLabelFont(42);
   Graph_Graph01045->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01045->GetXaxis()->SetTitleFont(42);
   Graph_Graph01045->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01045->GetYaxis()->SetLabelFont(42);
   Graph_Graph01045->GetYaxis()->SetTitleFont(42);
   Graph_Graph01045->GetZaxis()->SetLabelFont(42);
   Graph_Graph01045->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01045->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01045);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
