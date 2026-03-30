#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:21:46 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-13.44614,-53452.67,66.29553,66431.61);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1090[11] = { 0.1998668, 0.452535, 0.02784881, 0.09420379, 0.4126195, 1.895164, 4.847381, 12.78968, 21.60458, 34.94159, 0 };
   Double_t Graph0_fy1090[11] = { 697.552, 795.7159, 6489.47, 6413.081, 4851.684, 2719.687, 2081.027, 1318.184, 1527.241, 748.7191, 0 };
   Double_t Graph0_fex1090[11] = { 0.1001631, 0.2658921, 0.1837078, 0.09445056, 0.1990491, 0.4785223, 1.351509, 2.618634, 7.779148, 18.06366, 0 };
   Double_t Graph0_fey1090[11] = { 193.6753, 283.8281, 39961.42, 5061.988, 1304.514, 443.3614, 436.0389, 224.8976, 420.1981, 276.3933, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1090,Graph0_fy1090,Graph0_fex1090,Graph0_fey1090);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01090 = new TH1F("Graph_Graph01090","PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-5.47197,58.32136);
   Graph_Graph01090->SetMinimum(-41464.24);
   Graph_Graph01090->SetMaximum(54443.18);
   Graph_Graph01090->SetDirectory(nullptr);
   Graph_Graph01090->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01090->SetLineColor(ci);
   Graph_Graph01090->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01090->GetXaxis()->SetLabelFont(42);
   Graph_Graph01090->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetXaxis()->SetTitleFont(42);
   Graph_Graph01090->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01090->GetYaxis()->SetLabelFont(42);
   Graph_Graph01090->GetYaxis()->SetTitleFont(42);
   Graph_Graph01090->GetZaxis()->SetLabelFont(42);
   Graph_Graph01090->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01090);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
