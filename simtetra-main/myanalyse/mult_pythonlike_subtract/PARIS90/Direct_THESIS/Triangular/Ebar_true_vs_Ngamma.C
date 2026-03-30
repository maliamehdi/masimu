#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:03:05 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2937619,-363.2547,2.643857,3742.341);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1036[11] = { 1.513127, 2.130644, 0.6647179, 0.1209401, 0.01667592, 0.002076126, 0.0002842277, 3.716526e-05, 1.240331e-05, 1.94765e-06, 1.73526e-06 };
   Double_t Graph0_fy1036[11] = { 854.8449, 835.6441, 825.2439, 821.1876, 817.0952, 855.2569, 904.2753, 825.2757, 2311.315, 375.2263, 549.8148 };
   Double_t Graph0_fex1036[11] = { 0.01028996, 0.005806607, 0.002063867, 0.0006611709, 0.0002124065, 6.973504e-05, 2.158829e-05, 6.306163e-06, 5.007481e-06, 9.243136e-07, 9.546081e-07 };
   Double_t Graph0_fey1036[11] = { 6.429954, 2.886483, 3.971872, 8.123743, 16.31745, 41.10737, 106.785, 128.0108, 746.76, 54.21495, 99.18895 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1036,Graph0_fy1036,Graph0_fex1036,Graph0_fey1036);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01036 = new TH1F("Graph_Graph01036","PARIS90 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.350095);
   Graph_Graph01036->SetMinimum(47.30492);
   Graph_Graph01036->SetMaximum(3331.782);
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
