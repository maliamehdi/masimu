#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 17:17:18 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-24446.47,64.58162,220018.2,929.1933);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1027[11] = { 126539.5, 177719, 55388.98, 10051.65, 1390.956, 176.6352, 22.23566, 2.45115, 0.3111025, 0.05973712, 0.02579963 };
   Double_t Graph0_fy1027[11] = { 618.2466, 602.9696, 596.2831, 590.3133, 591.126, 599.2145, 571.3171, 573.7349, 655.467, 294.0945, 423.0661 };
   Double_t Graph0_fex1027[11] = { 115.0302, 73.56256, 38.72885, 16.35657, 6.081521, 2.170921, 0.7667687, 0.2506348, 0.09550483, 0.03562798, 0.02579963 };
   Double_t Graph0_fey1027[11] = { 0.9153705, 0.4157999, 0.696148, 1.604972, 4.336727, 12.18748, 29.20538, 151.5804, 129.6244, 85.4109, 7.450581e-06 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1027,Graph0_fy1027,Graph0_fex1027,Graph0_fey1027);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01027 = new TH1F("Graph_Graph01027","PARIS305 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,195571.8);
   Graph_Graph01027->SetMinimum(151.0428);
   Graph_Graph01027->SetMaximum(842.7321);
   Graph_Graph01027->SetDirectory(nullptr);
   Graph_Graph01027->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01027->SetLineColor(ci);
   Graph_Graph01027->GetXaxis()->SetTitle("N_{#gamma,true} (arb.)");
   Graph_Graph01027->GetXaxis()->SetLabelFont(42);
   Graph_Graph01027->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetXaxis()->SetTitleFont(42);
   Graph_Graph01027->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01027->GetYaxis()->SetLabelFont(42);
   Graph_Graph01027->GetYaxis()->SetTitleFont(42);
   Graph_Graph01027->GetZaxis()->SetLabelFont(42);
   Graph_Graph01027->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01027);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
