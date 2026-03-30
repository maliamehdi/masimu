#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:19:22 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-22.32933,-1497.942,110.9371,6677.756);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1054[11] = { 0.3045046, 0.9271946, 0.1655952, 0.1258974, 0.3377177, 1.628972, 5.782353, 6.836941, 15.45561, 54.12943, 0 };
   Double_t Graph0_fy1054[11] = { 573.3862, 347.0061, 995.4362, 2758.554, 3922.04, 2444.372, 1518.399, 1453.946, 820.7214, 177.303, 0 };
   Double_t Graph0_fex1054[11] = { 0.1322058, 0.3033282, 0.2838599, 0.1141292, 0.2174454, 0.6303676, 1.850271, 2.662286, 5.828451, 34.59658, 0 };
   Double_t Graph0_fey1054[11] = { 132.3599, 77.04248, 1130.762, 2098.627, 1393.099, 634.0413, 418.5067, 423.1001, 158.2781, 47.46759, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1054,Graph0_fy1054,Graph0_fex1054,Graph0_fey1054);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01054 = new TH1F("Graph_Graph01054","PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.002692,97.61044);
   Graph_Graph01054->SetMinimum(-680.3719);
   Graph_Graph01054->SetMaximum(5860.186);
   Graph_Graph01054->SetDirectory(nullptr);
   Graph_Graph01054->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01054->SetLineColor(ci);
   Graph_Graph01054->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01054->GetXaxis()->SetLabelFont(42);
   Graph_Graph01054->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetXaxis()->SetTitleFont(42);
   Graph_Graph01054->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01054->GetYaxis()->SetLabelFont(42);
   Graph_Graph01054->GetYaxis()->SetTitleFont(42);
   Graph_Graph01054->GetZaxis()->SetLabelFont(42);
   Graph_Graph01054->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01054);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS130 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
