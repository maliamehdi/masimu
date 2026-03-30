#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:00:54 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2362941,-51.75239,2.126647,1051.359);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1003[11] = { 1.213688, 1.716313, 0.537219, 0.09769926, 0.01350234, 0.001666691, 0.0002079309, 2.946135e-05, 3.783154e-06, 1.145795e-06, 7.487762e-07 };
   Double_t Graph0_fy1003[11] = { 846.7416, 828.5747, 819.4638, 811.5135, 801.3912, 802.4543, 806.7227, 674.1791, 568.8692, 373.6136, 157.6719 };
   Double_t Graph0_fex1003[11] = { 0.004275942, 0.002189702, 0.001099739, 0.0004612331, 0.0001682679, 5.457706e-05, 1.475211e-05, 4.11074e-06, 1.044132e-06, 4.792754e-07, 3.979485e-07 };
   Double_t Graph0_fey1003[11] = { 2.973022, 1.357489, 2.217112, 5.026294, 12.70513, 29.74103, 60.78458, 89.0559, 131.6704, 100.8711, 25.57236 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1003,Graph0_fy1003,Graph0_fex1003,Graph0_fey1003);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01003 = new TH1F("Graph_Graph01003","PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,1.890353);
   Graph_Graph01003->SetMinimum(58.55878);
   Graph_Graph01003->SetMaximum(941.0481);
   Graph_Graph01003->SetDirectory(nullptr);
   Graph_Graph01003->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01003->SetLineColor(ci);
   Graph_Graph01003->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01003->GetXaxis()->SetLabelFont(42);
   Graph_Graph01003->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetXaxis()->SetTitleFont(42);
   Graph_Graph01003->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01003->GetYaxis()->SetLabelFont(42);
   Graph_Graph01003->GetYaxis()->SetTitleFont(42);
   Graph_Graph01003->GetZaxis()->SetLabelFont(42);
   Graph_Graph01003->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01003);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
