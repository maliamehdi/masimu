#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:22:11 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-13.61809,-2915.403,67.80507,12252.67);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1096[11] = { 0.1616993, 0.5264594, 0.1506156, 0.140368, 0.396234, 2.152534, 4.413745, 12.54548, 22.28224, 34.94227, 0 };
   Double_t Graph0_fy1096[11] = { 890.6935, 906.8718, 2874.229, 5879.284, 4828.84, 2523.855, 2214.977, 1349.784, 1498.895, 748.7078, 0 };
   Double_t Graph0_fex1096[11] = { 0.1123136, 0.290948, 0.1981744, 0.1155716, 0.201722, 0.4697134, 1.362271, 2.690337, 7.716479, 19.29228, 0 };
   Double_t Graph0_fey1096[11] = { 401.5484, 353.6571, 3261.62, 3845.374, 1324.809, 367.2916, 504.0648, 250.5207, 408.7264, 294.5042, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1096,Graph0_fy1096,Graph0_fex1096,Graph0_fey1096);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01096 = new TH1F("Graph_Graph01096","PARIS278 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-5.475769,59.66276);
   Graph_Graph01096->SetMinimum(-1398.596);
   Graph_Graph01096->SetMaximum(10735.86);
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
