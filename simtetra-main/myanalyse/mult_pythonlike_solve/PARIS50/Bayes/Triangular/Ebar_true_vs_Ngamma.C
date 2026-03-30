#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:15:58 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-22.99625,-771234,111.2339,784000);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1003[11] = { 0.6892608, 0.03652443, 0.006607162, 0.03120382, 0.1812449, 1.061988, 2.974361, 3.673024, 6.379718, 10.99357, 57.0437 };
   Double_t Graph0_fy1003[11] = { 666.004, 1394.065, 6382.999, 5678.52, 3576.574, 2241.955, 1565.467, 1058.875, 650.9747, 452.556, 157.6719 };
   Double_t Graph0_fex1003[11] = { 0.2357075, 0.6610854, 0.5931934, 0.3080152, 0.1630502, 0.3531743, 0.6039235, 1.580652, 1.988908, 5.56499, 31.81849 };
   Double_t Graph0_fey1003[11] = { 28.28155, 14238.35, 518411.3, 49899.42, 1824.064, 412.0455, 219.9124, 269.0422, 151.6536, 118.1582, 26.59854 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1003,Graph0_fy1003,Graph0_fex1003,Graph0_fey1003);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01003 = new TH1F("Graph_Graph01003","PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.573236,97.81086);
   Graph_Graph01003->SetMinimum(-615710.6);
   Graph_Graph01003->SetMaximum(628476.6);
   Graph_Graph01003->SetDirectory(nullptr);
   Graph_Graph01003->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01003->SetLineColor(ci);
   Graph_Graph01003->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01003->GetXaxis()->SetLabelFont(42);
   Graph_Graph01003->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetXaxis()->SetTitleFont(42);
   Graph_Graph01003->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01003->GetYaxis()->SetLabelFont(42);
   Graph_Graph01003->GetYaxis()->SetTitleFont(42);
   Graph_Graph01003->GetZaxis()->SetLabelFont(42);
   Graph_Graph01003->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01003);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS50 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
