#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:17:05 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-5.299793,-42564.03,25.56932,54623.36);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1021[11] = { 0.2137469, 0.4172713, 0.03245758, 0.1063293, 0.5655925, 1.944027, 6.402926, 8.050129, 15.13968, 12.45561, 0 };
   Double_t Graph0_fy1021[11] = { 823.7548, 492.1721, 6029.664, 5353.589, 3268.765, 2291.014, 1747.566, 1205.52, 837.0811, 242.1153, 0 };
   Double_t Graph0_fex1021[11] = { 0.08650875, 0.2221207, 0.1873983, 0.07698413, 0.1828979, 0.4813785, 1.17384, 2.00686, 5.165742, 7.968857, 0 };
   Double_t Graph0_fey1021[11] = { 177.1817, 132.7477, 32395.79, 2587.88, 443.5712, 319.4528, 364.268, 236.6278, 296.7655, 89.4211, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1021,Graph0_fy1021,Graph0_fex1021,Graph0_fey1021);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01021 = new TH1F("Graph_Graph01021","PARIS70 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.212881,22.48241);
   Graph_Graph01021->SetMinimum(-32845.29);
   Graph_Graph01021->SetMaximum(44904.62);
   Graph_Graph01021->SetDirectory(nullptr);
   Graph_Graph01021->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01021->SetLineColor(ci);
   Graph_Graph01021->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01021->GetXaxis()->SetLabelFont(42);
   Graph_Graph01021->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01021->GetXaxis()->SetTitleFont(42);
   Graph_Graph01021->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01021->GetYaxis()->SetLabelFont(42);
   Graph_Graph01021->GetYaxis()->SetTitleFont(42);
   Graph_Graph01021->GetZaxis()->SetLabelFont(42);
   Graph_Graph01021->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01021->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01021);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
