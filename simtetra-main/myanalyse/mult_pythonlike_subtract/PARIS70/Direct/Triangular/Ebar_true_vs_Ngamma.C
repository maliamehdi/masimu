#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:02:03 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3132544,-162.3561,2.81929,1461.204);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1021[11] = { 1.611085, 2.272517, 0.7090369, 0.1292893, 0.01801828, 0.002256531, 0.0002981235, 3.782291e-05, 7.492592e-06, 1.00391e-06, 0 };
   Double_t Graph0_fy1021[11] = { 837.2861, 816.4591, 806.2569, 803.1731, 797.3794, 803.4249, 1028.51, 931.3705, 837.0811, 242.1153, 0 };
   Double_t Graph0_fex1021[11] = { 0.01016462, 0.005696515, 0.002015413, 0.0006322979, 0.0002098486, 6.694429e-05, 2.213581e-05, 6.481778e-06, 2.483173e-06, 6.051295e-07, 0 };
   Double_t Graph0_fey1021[11] = { 5.731116, 2.485164, 3.538481, 6.90068, 14.20728, 34.73132, 152.2608, 173.6482, 288.1788, 84.24003, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1021,Graph0_fy1021,Graph0_fex1021,Graph0_fey1021);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01021 = new TH1F("Graph_Graph01021","PARIS70 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.506035);
   Graph_Graph01021->SetMinimum(0);
   Graph_Graph01021->SetMaximum(1298.848);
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
