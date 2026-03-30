#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 17:16:52 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-36509.5,178.6809,328585.5,1038.979);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1021[11] = { 189411.3, 265429.6, 82738.61, 15056.12, 2050.328, 260.9245, 31.95774, 4.539798, 0.5952238, 0.08517891, 0.05175902 };
   Double_t Graph0_fy1021[11] = { 630.3049, 613.4979, 605.8005, 602.0855, 592.406, 589.6595, 576.5871, 786.3643, 470.4414, 471.9927, 466.1845 };
   Double_t Graph0_fex1021[11] = { 147.203, 94.09286, 49.52947, 20.95523, 7.700649, 2.74571, 0.9580968, 0.3818338, 0.1267772, 0.04951599, 0.03799046 };
   Double_t Graph0_fey1021[11] = { 0.7841858, 0.3564634, 0.5934749, 1.384935, 3.658522, 9.839418, 26.8171, 109.2318, 85.84431, 73.2465, 144.1206 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1021,Graph0_fy1021,Graph0_fex1021,Graph0_fey1021);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01021 = new TH1F("Graph_Graph01021","PARIS262 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,292076);
   Graph_Graph01021->SetMinimum(264.7108);
   Graph_Graph01021->SetMaximum(952.9494);
   Graph_Graph01021->SetDirectory(nullptr);
   Graph_Graph01021->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01021->SetLineColor(ci);
   Graph_Graph01021->GetXaxis()->SetTitle("N_{#gamma,true} (arb.)");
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
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
