#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_nu()
{
//=========Macro generated from canvas: cEbar/Ebar vs nu
//=========  (Fri Mar  6 14:16:17 2026) by ROOT version 6.34.04
   TCanvas *cEbar = new TCanvas("cEbar", "Ebar vs nu",0,23,900,650);
   cEbar->Range(-1.375,-22632.48,12.375,28618.02);
   cEbar->SetFillColor(0);
   cEbar->SetBorderMode(0);
   cEbar->SetBorderSize(2);
   cEbar->SetGridx();
   cEbar->SetGridy();
   cEbar->SetFrameBorderMode(0);
   cEbar->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1008[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1008[11] = { 1063.803, 2992.768, 5078.957, 6050.156, 3565.418, 2263.472, 1657.183, 1498.47, 903.0973, 535.029, 170.4811 };
   Double_t Graph0_fex1008[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1008[11] = { 410.5223, 17083.5, 7851.715, 5327.743, 639.6286, 405.9267, 303.4238, 400.8006, 220.2686, 91.45566, 23.55023 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1008,Graph0_fy1008,Graph0_fex1008,Graph0_fey1008);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Direct : <E>_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01008 = new TH1F("Graph_Graph01008","PARIS50 Direct : <E>_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01008->SetMinimum(-17507.43);
   Graph_Graph01008->SetMaximum(23492.97);
   Graph_Graph01008->SetDirectory(nullptr);
   Graph_Graph01008->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01008->SetLineColor(ci);
   Graph_Graph01008->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01008->GetXaxis()->SetLabelFont(42);
   Graph_Graph01008->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01008->GetXaxis()->SetTitleFont(42);
   Graph_Graph01008->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01008->GetYaxis()->SetLabelFont(42);
   Graph_Graph01008->GetYaxis()->SetTitleFont(42);
   Graph_Graph01008->GetZaxis()->SetLabelFont(42);
   Graph_Graph01008->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01008->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01008);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9221566,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Direct : <E>_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cEbar->Modified();
   cEbar->SetSelected(cEbar);
}
