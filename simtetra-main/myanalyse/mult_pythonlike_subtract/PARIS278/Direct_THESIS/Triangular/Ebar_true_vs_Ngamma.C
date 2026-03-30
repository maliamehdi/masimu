#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:07:30 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3760613,-257.9512,3.384551,2321.561);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1096[11] = { 1.93856, 2.72834, 0.852623, 0.1551957, 0.02143477, 0.002691018, 0.0003563342, 4.998728e-05, 1.124687e-05, 2.816313e-06, 0 };
   Double_t Graph0_fy1096[11] = { 855.3407, 830.3686, 821.314, 814.5117, 820.2895, 828.0718, 996.3739, 1196.51, 1473.178, 748.7078, 0 };
   Double_t Graph0_fex1096[11] = { 0.01179184, 0.00665121, 0.002371815, 0.0007432165, 0.0002429176, 7.840318e-05, 2.5894e-05, 8.525192e-06, 3.776813e-06, 1.493342e-06, 0 };
   Double_t Graph0_fey1096[11] = { 6.600271, 3.017384, 4.089275, 7.871734, 17.09108, 40.93665, 110.9682, 204.6521, 402.8309, 282.913, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1096,Graph0_fy1096,Graph0_fex1096,Graph0_fey1096);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01096 = new TH1F("Graph_Graph01096","PARIS278 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.00849);
   Graph_Graph01096->SetMinimum(0);
   Graph_Graph01096->SetMaximum(2063.609);
   Graph_Graph01096->SetDirectory(nullptr);
   Graph_Graph01096->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01096->SetLineColor(ci);
   Graph_Graph01096->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01096->GetXaxis()->SetLabelFont(42);
   Graph_Graph01096->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01096->GetXaxis()->SetTitleFont(42);
   Graph_Graph01096->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01096->GetYaxis()->SetLabelFont(42);
   Graph_Graph01096->GetYaxis()->SetTitleFont(42);
   Graph_Graph01096->GetZaxis()->SetLabelFont(42);
   Graph_Graph01096->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01096->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01096);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
