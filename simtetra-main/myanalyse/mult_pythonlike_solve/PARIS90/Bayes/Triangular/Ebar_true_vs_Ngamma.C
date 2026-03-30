#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:17:26 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-18.26692,-98740.47,90.79134,111943.2);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1027[11] = { 0.2132504, 0.342724, 0.008664922, 0.09007094, 0.303188, 1.030215, 4.526679, 4.680035, 8.069815, 12.12886, 46.5839 };
   Double_t Graph0_fy1027[11] = { 723.2396, 765.1919, 6601.387, 4522.374, 3663.428, 2809.446, 1424.321, 859.1405, 1078.691, 355.242, 498.4479 };
   Double_t Graph0_fex1027[11] = { 0.06493444, 0.14058, 0.09920915, 0.04322468, 0.151527, 0.3943063, 0.9087076, 1.295321, 2.600412, 5.167416, 26.03106 };
   Double_t Graph0_fey1027[11] = { 116.0038, 156.9446, 70227.9, 1465.968, 912.8946, 625.9953, 183.8446, 144.0764, 388.178, 49.61664, 112.3486 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1027,Graph0_fy1027,Graph0_fex1027,Graph0_fey1027);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01027 = new TH1F("Graph_Graph01027","PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-7.361095,79.88551);
   Graph_Graph01027->SetMinimum(-77672.09);
   Graph_Graph01027->SetMaximum(90874.87);
   Graph_Graph01027->SetDirectory(nullptr);
   Graph_Graph01027->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01027->SetLineColor(ci);
   Graph_Graph01027->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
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
   TText *pt_LaTex = pt->AddText("PARIS90 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
