#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:02:14 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3132514,-163.9273,2.819262,1475.346);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1024[11] = { 1.611085, 2.272517, 0.7090369, 0.1292893, 0.01801828, 0.002256531, 0.0002981235, 3.782291e-05, 7.492592e-06, 1.00391e-06, 0 };
   Double_t Graph0_fy1024[11] = { 837.2861, 816.4591, 806.2569, 803.1731, 797.3794, 803.4249, 1028.51, 931.3705, 837.0811, 242.1153, 0 };
   Double_t Graph0_fex1024[11] = { 0.01016687, 0.005674459, 0.00201372, 0.0006406978, 0.0002106244, 6.6897e-05, 2.235404e-05, 6.384941e-06, 2.409343e-06, 6.297922e-07, 0 };
   Double_t Graph0_fey1024[11] = { 5.716505, 2.50618, 3.571311, 7.031003, 14.31895, 34.2388, 163.6879, 170.9476, 279.74, 87.69179, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1024,Graph0_fy1024,Graph0_fex1024,Graph0_fey1024);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01024 = new TH1F("Graph_Graph01024","PARIS70 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.506011);
   Graph_Graph01024->SetMinimum(0);
   Graph_Graph01024->SetMaximum(1311.418);
   Graph_Graph01024->SetDirectory(nullptr);
   Graph_Graph01024->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01024->SetLineColor(ci);
   Graph_Graph01024->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01024->GetXaxis()->SetLabelFont(42);
   Graph_Graph01024->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01024->GetXaxis()->SetTitleFont(42);
   Graph_Graph01024->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01024->GetYaxis()->SetLabelFont(42);
   Graph_Graph01024->GetYaxis()->SetTitleFont(42);
   Graph_Graph01024->GetZaxis()->SetLabelFont(42);
   Graph_Graph01024->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01024->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01024);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
