#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:04:42 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.4740318,-152.5962,4.266286,1373.365);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1057[11] = { 2.44173, 3.443508, 1.072596, 0.1954243, 0.02694094, 0.003385295, 0.0004132963, 5.01447e-05, 8.973444e-06, 4.379365e-06, 0 };
   Double_t Graph0_fy1057[11] = { 661.8079, 646.868, 641.6178, 635.5633, 635.3669, 647.1805, 724.8952, 921.1474, 761.6863, 177.5628, 0 };
   Double_t Graph0_fex1057[11] = { 0.007166019, 0.003995601, 0.002068066, 0.0008322704, 0.0003051341, 0.0001006904, 3.348289e-05, 9.257407e-06, 2.923856e-06, 2.551285e-06, 0 };
   Double_t Graph0_fey1057[11] = { 3.863531, 1.791663, 2.790488, 5.748364, 12.70845, 32.62177, 87.68087, 188.6428, 135.4486, 44.87203, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1057,Graph0_fy1057,Graph0_fex1057,Graph0_fey1057);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01057 = new TH1F("Graph_Graph01057","PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.792254);
   Graph_Graph01057->SetMinimum(0);
   Graph_Graph01057->SetMaximum(1220.769);
   Graph_Graph01057->SetDirectory(nullptr);
   Graph_Graph01057->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01057->SetLineColor(ci);
   Graph_Graph01057->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01057->GetXaxis()->SetLabelFont(42);
   Graph_Graph01057->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetXaxis()->SetTitleFont(42);
   Graph_Graph01057->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01057->GetYaxis()->SetLabelFont(42);
   Graph_Graph01057->GetYaxis()->SetTitleFont(42);
   Graph_Graph01057->GetZaxis()->SetLabelFont(42);
   Graph_Graph01057->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01057->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01057);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
