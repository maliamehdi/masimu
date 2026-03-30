#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:20:07 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-17.67769,-9983.799,87.82436,17901.61);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1066[11] = { 0.268762, 0.1273532, 0.05627259, 0.1567739, 0.638818, 1.71405, 3.802753, 10.10287, 19.04849, 7.844939, 38.39089 };
   Double_t Graph0_fy1066[11] = { 693.9525, 1530.02, 3958.908, 5917.396, 3750.798, 3080.627, 1622.319, 955.9633, 1707.44, 333.1931, 174.2172 };
   Double_t Graph0_fex1066[11] = { 0.07767266, 0.152136, 0.1502858, 0.0888515, 0.2350011, 0.6424421, 1.113396, 2.306585, 8.089877, 6.550505, 31.8498 };
   Double_t Graph0_fey1066[11] = { 118.5536, 1243.534, 9295.138, 2308.083, 792.1506, 821.2267, 374.4725, 179.4416, 395.7947, 0, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1066,Graph0_fy1066,Graph0_fex1066,Graph0_fey1066);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01066 = new TH1F("Graph_Graph01066","PARIS235 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-7.127483,77.27416);
   Graph_Graph01066->SetMinimum(-7195.257);
   Graph_Graph01066->SetMaximum(15113.07);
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
