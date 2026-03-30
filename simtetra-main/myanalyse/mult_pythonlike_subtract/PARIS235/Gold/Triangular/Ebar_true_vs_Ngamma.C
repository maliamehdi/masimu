#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:05:24 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2725944,-85.70023,2.45335,2339.257);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1066[11] = { 1.507481, 1.976215, 0.616841, 0.1097658, 0.01495807, 0.001903543, 0.0002363884, 3.754599e-05, 1.077116e-05, 6.322946e-07, 5.039326e-07 };
   Double_t Graph0_fy1066[11] = { 871.3143, 893.7308, 883.5975, 896.5163, 912.8313, 977.7528, 929.5862, 990.7296, 1528.302, 333.1931, 174.2172 };
   Double_t Graph0_fex1066[11] = { 0.05693532, 0.006290241, 0.002093604, 0.001180665, 0.0002448574, 8.256345e-05, 2.361569e-05, 7.416235e-06, 4.120443e-06, 5.075079e-07, 4.20545e-07 };
   Double_t Graph0_fey1066[11] = { 25.87367, 2.442223, 3.483621, 10.92091, 23.81675, 61.45831, 119.7599, 161.6324, 393.6825, 0, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1066,Graph0_fy1066,Graph0_fex1066,Graph0_fey1066);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01066 = new TH1F("Graph_Graph01066","PARIS235 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.180755);
   Graph_Graph01066->SetMinimum(156.7955);
   Graph_Graph01066->SetMaximum(2096.761);
   Graph_Graph01066->SetDirectory(nullptr);
   Graph_Graph01066->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01066->SetLineColor(ci);
   Graph_Graph01066->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01066->GetXaxis()->SetLabelFont(42);
   Graph_Graph01066->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01066->GetXaxis()->SetTitleFont(42);
   Graph_Graph01066->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01066->GetYaxis()->SetLabelFont(42);
   Graph_Graph01066->GetYaxis()->SetTitleFont(42);
   Graph_Graph01066->GetZaxis()->SetLabelFont(42);
   Graph_Graph01066->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01066->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01066);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
