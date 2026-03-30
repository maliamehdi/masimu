#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:18:08 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-52.49238,-18805.55,262.0518,30938.71);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1036[11] = { 0.187532, 0.3117265, 0.0346924, 0.1735155, 0.4798995, 1.396635, 6.192766, 6.524827, 22.8882, 24.16467, 132.1966 };
   Double_t Graph0_fy1036[11] = { 726.1996, 566.784, 6066.584, 4771.145, 3455.114, 2853.411, 1541.869, 1094.402, 2514.562, 375.2263, 549.8148 };
   Double_t Graph0_fex1036[11] = { 0.06644435, 0.1447477, 0.1030372, 0.06650222, 0.1999094, 0.464208, 1.13035, 1.909967, 10.72098, 11.68997, 77.43123 };
   Double_t Graph0_fey1036[11] = { 128.7242, 132.7191, 16581.42, 1057.723, 672.8937, 542.3781, 245.3426, 221.8327, 808.1753, 53.81893, 105.5308 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1036,Graph0_fy1036,Graph0_fex1036,Graph0_fey1036);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01036 = new TH1F("Graph_Graph01036","PARIS90 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-21.03796,230.5974);
   Graph_Graph01036->SetMinimum(-13831.12);
   Graph_Graph01036->SetMaximum(25964.29);
   Graph_Graph01036->SetDirectory(nullptr);
   Graph_Graph01036->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01036->SetLineColor(ci);
   Graph_Graph01036->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01036->GetXaxis()->SetLabelFont(42);
   Graph_Graph01036->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01036->GetXaxis()->SetTitleFont(42);
   Graph_Graph01036->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01036->GetYaxis()->SetLabelFont(42);
   Graph_Graph01036->GetYaxis()->SetTitleFont(42);
   Graph_Graph01036->GetZaxis()->SetLabelFont(42);
   Graph_Graph01036->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01036->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01036);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
