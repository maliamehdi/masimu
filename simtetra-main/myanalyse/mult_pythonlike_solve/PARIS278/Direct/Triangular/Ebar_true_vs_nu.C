#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_nu()
{
//=========Macro generated from canvas: cEbar/Ebar vs nu
//=========  (Fri Mar  6 14:21:54 2026) by ROOT version 6.34.04
   TCanvas *cEbar = new TCanvas("cEbar", "Ebar vs nu",0,23,900,650);
   cEbar->Range(-1.375,-1244.528,12.375,11200.76);
   cEbar->SetFillColor(0);
   cEbar->SetBorderMode(0);
   cEbar->SetBorderSize(2);
   cEbar->SetGridx();
   cEbar->SetGridy();
   cEbar->SetFrameBorderMode(0);
   cEbar->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1092[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1092[11] = { 890.6935, 906.8718, 2874.229, 5879.284, 4828.84, 2523.855, 2214.977, 1349.784, 1498.895, 748.7078, 0 };
   Double_t Graph0_fex1092[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1092[11] = { 426.9655, 323.7993, 2858.985, 3171.831, 1335.836, 352.5466, 483.4328, 231.5549, 435.0288, 280.551, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1092,Graph0_fy1092,Graph0_fex1092,Graph0_fey1092);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Direct : <E>_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01092 = new TH1F("Graph_Graph01092","PARIS278 Direct : <E>_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01092->SetMinimum(0);
   Graph_Graph01092->SetMaximum(9956.227);
   Graph_Graph01092->SetDirectory(nullptr);
   Graph_Graph01092->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01092->SetLineColor(ci);
   Graph_Graph01092->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01092->GetXaxis()->SetLabelFont(42);
   Graph_Graph01092->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01092->GetXaxis()->SetTitleFont(42);
   Graph_Graph01092->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01092->GetYaxis()->SetLabelFont(42);
   Graph_Graph01092->GetYaxis()->SetTitleFont(42);
   Graph_Graph01092->GetZaxis()->SetLabelFont(42);
   Graph_Graph01092->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01092->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01092);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9221566,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Direct : <E>_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cEbar->Modified();
   cEbar->SetSelected(cEbar);
}
