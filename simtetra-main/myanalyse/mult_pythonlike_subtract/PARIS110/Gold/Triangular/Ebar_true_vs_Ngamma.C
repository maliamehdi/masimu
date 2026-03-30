#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:03:31 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3319353,0.2561561,2.987417,1217.629);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1042[11] = { 1.719394, 2.409789, 0.7165049, 0.1279648, 0.01729616, 0.002179277, 0.0002869573, 4.290504e-05, 8.460519e-06, 2.679552e-06, 1.424249e-06 };
   Double_t Graph0_fy1042[11] = { 772.4464, 759.1571, 778.3597, 784.4596, 806.7457, 845.6454, 895.2526, 894.8652, 597.3357, 482.6539, 247.3381 };
   Double_t Graph0_fex1042[11] = { 0.007800526, 0.00428601, 0.001685199, 0.000542903, 0.0001964028, 6.832053e-05, 2.20271e-05, 6.73477e-06, 2.245341e-06, 1.120778e-06, 6.695281e-07 };
   Double_t Graph0_fey1042[11] = { 2.613906, 1.107138, 2.079996, 5.073436, 15.20445, 43.42096, 90.09217, 119.8679, 103.3068, 110.3215, 44.18657 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1042,Graph0_fy1042,Graph0_fex1042,Graph0_fey1042);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01042 = new TH1F("Graph_Graph01042","PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.655482);
   Graph_Graph01042->SetMinimum(121.9934);
   Graph_Graph01042->SetMaximum(1095.891);
   Graph_Graph01042->SetDirectory(nullptr);
   Graph_Graph01042->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01042->SetLineColor(ci);
   Graph_Graph01042->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01042->GetXaxis()->SetLabelFont(42);
   Graph_Graph01042->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetXaxis()->SetTitleFont(42);
   Graph_Graph01042->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01042->GetYaxis()->SetLabelFont(42);
   Graph_Graph01042->GetYaxis()->SetTitleFont(42);
   Graph_Graph01042->GetZaxis()->SetLabelFont(42);
   Graph_Graph01042->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01042);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
