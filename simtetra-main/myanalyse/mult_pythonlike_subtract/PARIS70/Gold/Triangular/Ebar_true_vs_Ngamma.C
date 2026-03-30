#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:01:51 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.3105001,-163.3567,2.794501,1470.21);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1018[11] = { 1.776526, 2.2537, 0.7027003, 0.124312, 0.01720892, 0.002154459, 0.0002847774, 3.664599e-05, 7.271612e-06, 1.003911e-06, 0 };
   Double_t Graph0_fy1018[11] = { 737.7987, 777.0496, 767.7454, 781.5263, 779.353, 788.4329, 1028.24, 936.8381, 852.2751, 242.1152, 0 };
   Double_t Graph0_fex1018[11] = { 0.006995102, 0.004483124, 0.001506795, 0.0005647353, 0.0002042508, 6.723125e-05, 2.264833e-05, 6.547415e-06, 2.413542e-06, 6.204493e-07, 0 };
   Double_t Graph0_fey1018[11] = { 2.717108, 1.511222, 2.068524, 6.017051, 14.23852, 36.49274, 159.8081, 192.717, 285.304, 86.45041, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1018,Graph0_fy1018,Graph0_fex1018,Graph0_fey1018);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01018 = new TH1F("Graph_Graph01018","PARIS70 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.484001);
   Graph_Graph01018->SetMinimum(0);
   Graph_Graph01018->SetMaximum(1306.853);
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
