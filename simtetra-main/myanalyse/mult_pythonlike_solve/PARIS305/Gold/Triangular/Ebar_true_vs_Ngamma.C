#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:22:35 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-24.5293,-151891.5,121.8764,166376.2);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1102[11] = { 0.2198563, 0.3170852, 0.009021319, 0.1723119, 0.3370423, 1.465098, 5.248758, 9.49099, 12.78378, 19.94653, 52.07297 };
   Double_t Graph0_fy1102[11] = { 460.8152, 445.5128, 7242.338, 4726.083, 3956.42, 2409.021, 1343.002, 1559.879, 942.2773, 288.0598, 423.0661 };
   Double_t Graph0_fex1102[11] = { 0.07114593, 0.1395307, 0.1373658, 0.06026354, 0.184806, 0.5107796, 1.09245, 2.277068, 5.405916, 10.84978, 45.40252 };
   Double_t Graph0_fey1102[11] = { 88.31013, 109.963, 106089.2, 955.0631, 1151.135, 547.6263, 219.3523, 622.2191, 133.7778, 83.87871, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1102,Graph0_fy1102,Graph0_fex1102,Graph0_fey1102);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01102 = new TH1F("Graph_Graph01102","PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.888728,107.2359);
   Graph_Graph01102->SetMinimum(-120064.7);
   Graph_Graph01102->SetMaximum(134549.4);
   Graph_Graph01102->SetDirectory(nullptr);
   Graph_Graph01102->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01102->SetLineColor(ci);
   Graph_Graph01102->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01102->GetXaxis()->SetLabelFont(42);
   Graph_Graph01102->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetXaxis()->SetTitleFont(42);
   Graph_Graph01102->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01102->GetYaxis()->SetLabelFont(42);
   Graph_Graph01102->GetYaxis()->SetTitleFont(42);
   Graph_Graph01102->GetZaxis()->SetLabelFont(42);
   Graph_Graph01102->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01102);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
