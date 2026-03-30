#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:05:38 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.270097,-258.6116,2.430873,2338.361);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1069[11] = { 1.398025, 1.956642, 0.6114355, 0.1116943, 0.01545906, 0.001979231, 0.0002459478, 3.893498e-05, 1.077148e-05, 6.322946e-07, 5.039326e-07 };
   Double_t Graph0_fy1069[11] = { 978.1691, 948.5909, 936.4147, 929.7272, 934.6057, 991.3594, 940.6758, 1003.146, 1528.283, 333.1931, 174.2172 };
   Double_t Graph0_fex1069[11] = { 0.01358122, 0.007699022, 0.002646665, 0.0007917521, 0.0002533037, 8.158995e-05, 2.299587e-05, 7.612817e-06, 3.956682e-06, 5.293208e-07, 4.263737e-07 };
   Double_t Graph0_fey1069[11] = { 10.66109, 5.145782, 6.523152, 11.14789, 24.22629, 61.79622, 111.8952, 163.444, 377.2492, 0, 2.634178e-06 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1069,Graph0_fy1069,Graph0_fex1069,Graph0_fey1069);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01069 = new TH1F("Graph_Graph01069","PARIS235 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.160776);
   Graph_Graph01069->SetMinimum(1.085674);
   Graph_Graph01069->SetMaximum(2078.664);
   Graph_Graph01069->SetDirectory(nullptr);
   Graph_Graph01069->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01069->SetLineColor(ci);
   Graph_Graph01069->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01069->GetXaxis()->SetLabelFont(42);
   Graph_Graph01069->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01069->GetXaxis()->SetTitleFont(42);
   Graph_Graph01069->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01069->GetYaxis()->SetLabelFont(42);
   Graph_Graph01069->GetYaxis()->SetTitleFont(42);
   Graph_Graph01069->GetZaxis()->SetLabelFont(42);
   Graph_Graph01069->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01069->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01069);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
