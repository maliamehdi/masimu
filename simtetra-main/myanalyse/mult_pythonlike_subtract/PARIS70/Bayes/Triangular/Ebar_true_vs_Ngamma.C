#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:01:39 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.294736,-114.2341,2.652624,1028.107);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1015[11] = { 1.515607, 2.13735, 0.6665423, 0.1214368, 0.01691326, 0.002097784, 0.0002644013, 3.155787e-05, 4.556873e-06, 5.996103e-07, 0 };
   Double_t Graph0_fy1015[11] = { 826.1086, 807.1261, 796.643, 791.3287, 784.4902, 771.8343, 769.7212, 658.4607, 531.7297, 188.3208, 0 };
   Double_t Graph0_fex1015[11] = { 0.01099446, 0.006183914, 0.002045806, 0.0005947659, 0.0001936912, 6.270772e-05, 1.893417e-05, 4.538733e-06, 1.132082e-06, 4.008e-07, 0 };
   Double_t Graph0_fey1015[11] = { 4.684731, 1.917395, 2.323961, 4.501656, 10.91716, 25.01801, 47.42958, 74.43051, 123.4039, 73.37883, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1015,Graph0_fy1015,Graph0_fex1015,Graph0_fey1015);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01015 = new TH1F("Graph_Graph01015","PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.357888);
   Graph_Graph01015->SetMinimum(0);
   Graph_Graph01015->SetMaximum(913.8726);
   Graph_Graph01015->SetDirectory(nullptr);
   Graph_Graph01015->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01015->SetLineColor(ci);
   Graph_Graph01015->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01015->GetXaxis()->SetLabelFont(42);
   Graph_Graph01015->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetXaxis()->SetTitleFont(42);
   Graph_Graph01015->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01015->GetYaxis()->SetLabelFont(42);
   Graph_Graph01015->GetYaxis()->SetTitleFont(42);
   Graph_Graph01015->GetZaxis()->SetLabelFont(42);
   Graph_Graph01015->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01015);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
