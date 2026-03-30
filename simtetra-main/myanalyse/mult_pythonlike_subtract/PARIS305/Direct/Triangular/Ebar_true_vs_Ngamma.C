#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:08:11 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2582603,-234.0316,2.324342,2376.336);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1105[11] = { 1.330058, 1.873138, 0.5849447, 0.1063166, 0.0147291, 0.001870196, 0.0002422797, 3.427973e-05, 7.097725e-06, 1.607703e-06, 6.835286e-07 };
   Double_t Graph0_fy1105[11] = { 826.4915, 806.7324, 798.2707, 792.4006, 799.7634, 826.303, 863.8132, 1378.916, 863.8209, 288.0562, 423.0661 };
   Double_t Graph0_fex1105[11] = { 0.009039312, 0.005118555, 0.001916594, 0.0006381208, 0.0002137857, 6.915874e-05, 2.123294e-05, 7.247126e-06, 2.491724e-06, 8.872526e-07, 5.575285e-07 };
   Double_t Graph0_fey1105[11] = { 6.514858, 2.890937, 4.175244, 8.09019, 17.74024, 41.23082, 92.01953, 562.3585, 134.3655, 87.02653, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1105,Graph0_fy1105,Graph0_fex1105,Graph0_fey1105);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01105 = new TH1F("Graph_Graph01105","PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.066082);
   Graph_Graph01105->SetMinimum(27.00516);
   Graph_Graph01105->SetMaximum(2115.299);
   Graph_Graph01105->SetDirectory(nullptr);
   Graph_Graph01105->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01105->SetLineColor(ci);
   Graph_Graph01105->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01105->GetXaxis()->SetLabelFont(42);
   Graph_Graph01105->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetXaxis()->SetTitleFont(42);
   Graph_Graph01105->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01105->GetYaxis()->SetLabelFont(42);
   Graph_Graph01105->GetYaxis()->SetTitleFont(42);
   Graph_Graph01105->GetZaxis()->SetLabelFont(42);
   Graph_Graph01105->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01105);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
