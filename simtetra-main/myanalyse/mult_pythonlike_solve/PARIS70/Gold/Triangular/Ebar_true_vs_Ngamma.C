#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:16:54 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-5.107537,-2639.553,25.14092,12068.93);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1018[11] = { 0.2194316, 0.311501, 0.1108769, 0.08176671, 0.5327814, 2.128198, 6.587289, 7.801164, 14.69316, 12.45562, 0 };
   Double_t Graph0_fy1018[11] = { 714.3485, 422.5996, 1381.514, 5769.866, 3323.93, 2216.074, 1693.075, 1211.681, 852.2751, 242.1152, 0 };
   Double_t Graph0_fex1018[11] = { 0.09330074, 0.1977549, 0.1770046, 0.07306684, 0.1811075, 0.5113333, 1.192099, 2.072844, 4.890057, 7.64389, 0 };
   Double_t Graph0_fey1018[11] = { 171.8939, 144.0655, 1569.654, 3847.646, 488.4658, 315.5457, 358.4974, 267.8199, 279.5984, 85.81424, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1018,Graph0_fy1018,Graph0_fex1018,Graph0_fey1018);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01018 = new TH1F("Graph_Graph01018","PARIS70 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.082691,22.11607);
   Graph_Graph01018->SetMinimum(-1168.705);
   Graph_Graph01018->SetMaximum(10598.08);
   Graph_Graph01018->SetDirectory(nullptr);
   Graph_Graph01018->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01018->SetLineColor(ci);
   Graph_Graph01018->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01018->GetXaxis()->SetLabelFont(42);
   Graph_Graph01018->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetXaxis()->SetTitleFont(42);
   Graph_Graph01018->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01018->GetYaxis()->SetLabelFont(42);
   Graph_Graph01018->GetYaxis()->SetTitleFont(42);
   Graph_Graph01018->GetZaxis()->SetLabelFont(42);
   Graph_Graph01018->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01018->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01018);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
