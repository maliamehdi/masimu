#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:20:20 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-9.596936,-792.4469,86.37241,8699.976);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1069[11] = { 0.221082, 0.298388, 0.154269, 0.2265761, 0.6179803, 1.933144, 3.734746, 10.27812, 19.04923, 7.844939, 38.39089 };
   Double_t Graph0_fy1069[11] = { 968.0887, 1278.655, 2859.778, 5637.723, 4012.75, 2954.575, 1661.646, 964.321, 1707.405, 333.1931, 174.2172 };
   Double_t Graph0_fex1069[11] = { 0.06554749, 0.1494683, 0.1498621, 0.09454298, 0.2387827, 0.5835646, 1.118776, 2.296379, 7.899304, 6.615038, 31.4054 };
   Double_t Graph0_fey1069[11] = { 139.7009, 370.3256, 2257.8, 1424.237, 914.3199, 608.8892, 375.4419, 175.642, 387.7637, 5.268356e-06, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1069,Graph0_fy1069,Graph0_fex1069,Graph0_fey1069);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01069 = new TH1F("Graph_Graph01069","PARIS235 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,76.77548);
   Graph_Graph01069->SetMinimum(156.7955);
   Graph_Graph01069->SetMaximum(7750.734);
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
