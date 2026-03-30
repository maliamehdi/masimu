#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 17:16:03 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-30133.05,-21.72574,271197.4,1735.804);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1009[11] = { 155817.7, 219066.2, 68230.6, 12403.6, 1705.237, 211.6364, 27.83012, 3.330234, 0.5915631, 0.1132499, 0.07951755 };
   Double_t Graph0_fy1009[11] = { 608.9761, 594.927, 586.7465, 581.1346, 576.3066, 589.8074, 558.9909, 489.7566, 1000.094, 327.616, 489.3939 };
   Double_t Graph0_fex1009[11] = { 130.0629, 83.19708, 43.77497, 18.50656, 6.844534, 2.419757, 0.868434, 0.2961406, 0.1380936, 0.05149026, 0.04700927 };
   Double_t Graph0_fey1009[11] = { 0.816788, 0.3707941, 0.6175876, 1.420736, 3.752858, 10.99331, 28.88618, 50.27988, 442.788, 56.42021, 120.1926 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1009,Graph0_fy1009,Graph0_fex1009,Graph0_fey1009);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01009 = new TH1F("Graph_Graph01009","PARIS90 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,241064.4);
   Graph_Graph01009->SetMinimum(154.0272);
   Graph_Graph01009->SetMaximum(1560.051);
   Graph_Graph01009->SetDirectory(nullptr);
   Graph_Graph01009->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01009->SetLineColor(ci);
   Graph_Graph01009->GetXaxis()->SetTitle("N_{#gamma,true} (arb.)");
   Graph_Graph01009->GetXaxis()->SetLabelFont(42);
   Graph_Graph01009->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetXaxis()->SetTitleFont(42);
   Graph_Graph01009->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01009->GetYaxis()->SetLabelFont(42);
   Graph_Graph01009->GetYaxis()->SetTitleFont(42);
   Graph_Graph01009->GetZaxis()->SetLabelFont(42);
   Graph_Graph01009->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01009);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
