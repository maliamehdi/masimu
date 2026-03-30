#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:07:17 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3760662,-260.2745,3.384595,2342.47);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1093[11] = { 1.93856, 2.72834, 0.852623, 0.1551957, 0.02143477, 0.002691018, 0.0003563342, 4.998728e-05, 1.124687e-05, 2.816313e-06, 0 };
   Double_t Graph0_fy1093[11] = { 855.3407, 830.3686, 821.314, 814.5117, 820.2895, 828.0718, 996.3739, 1196.51, 1473.178, 748.7078, 0 };
   Double_t Graph0_fex1093[11] = { 0.0118617, 0.006686651, 0.002357557, 0.0007404618, 0.0002416527, 7.786542e-05, 2.612777e-05, 8.398931e-06, 3.931679e-06, 1.459056e-06, 0 };
   Double_t Graph0_fey1093[11] = { 6.562457, 3.060698, 4.077045, 7.846503, 17.08252, 39.81805, 109.7281, 199.1898, 419.7276, 279.8082, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1093,Graph0_fy1093,Graph0_fex1093,Graph0_fey1093);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01093 = new TH1F("Graph_Graph01093","PARIS278 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.008529);
   Graph_Graph01093->SetMinimum(0);
   Graph_Graph01093->SetMaximum(2082.196);
   Graph_Graph01093->SetDirectory(nullptr);
   Graph_Graph01093->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01093->SetLineColor(ci);
   Graph_Graph01093->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01093->GetXaxis()->SetLabelFont(42);
   Graph_Graph01093->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01093->GetXaxis()->SetTitleFont(42);
   Graph_Graph01093->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01093->GetYaxis()->SetLabelFont(42);
   Graph_Graph01093->GetYaxis()->SetTitleFont(42);
   Graph_Graph01093->GetZaxis()->SetLabelFont(42);
   Graph_Graph01093->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01093->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01093);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
