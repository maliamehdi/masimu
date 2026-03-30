#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:20:45 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-25.34284,-1939.042,125.5912,5425.74);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1075[11] = { 0.6321124, 0.1745785, 0.752148, 0.2273199, 0.6892283, 2.62598, 7.371052, 12.9131, 45.99553, 9.007576, 61.49095 };
   Double_t Graph0_fy1075[11] = { 628.9166, 1485.014, 645.6641, 2991.728, 3669.118, 2130.329, 1243.317, 1363.584, 261.4219, 374.1112, 435.4864 };
   Double_t Graph0_fex1075[11] = { 0.162787, 0.3617478, 0.2806244, 0.1121248, 0.2450768, 0.9353104, 1.796282, 2.766061, 21.87145, 6.659285, 38.94457 };
   Double_t Graph0_fey1075[11] = { 79.04593, 2196.592, 149.1754, 1127.589, 529.1579, 464.1405, 189.298, 227.7064, 89.34818, 81.43075, 136.5818 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1075,Graph0_fy1075,Graph0_fex1075,Graph0_fey1075);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01075 = new TH1F("Graph_Graph01075","PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-10.24944,110.4978);
   Graph_Graph01075->SetMinimum(-1202.564);
   Graph_Graph01075->SetMaximum(4689.261);
   Graph_Graph01075->SetDirectory(nullptr);
   Graph_Graph01075->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01075->SetLineColor(ci);
   Graph_Graph01075->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01075->GetXaxis()->SetLabelFont(42);
   Graph_Graph01075->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetXaxis()->SetTitleFont(42);
   Graph_Graph01075->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01075->GetYaxis()->SetLabelFont(42);
   Graph_Graph01075->GetYaxis()->SetTitleFont(42);
   Graph_Graph01075->GetZaxis()->SetLabelFont(42);
   Graph_Graph01075->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01075);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
