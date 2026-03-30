#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:32 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.3824407,4281.297,3.441966,18540.76);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1171[11] = { 1.176432, 1.665187, 2.314747, 2.743511, 2.597323, 1.95711, 1.21082, 0.6497807, 0.3283827, 0.1756333, 0.1109151 };
   Double_t Graph0_fy1171[11] = { 10480.66, 8322.498, 7162.552, 6881.492, 6934.181, 7043.171, 7183.672, 7507.857, 8306.045, 9807.186, 11630.38 };
   Double_t Graph0_fex1171[11] = { 0.1036932, 0.06729621, 0.04694997, 0.04545264, 0.05143524, 0.05100004, 0.03964851, 0.03081037, 0.02632564, 0.02445129, 0.0275716 };
   Double_t Graph0_fey1171[11] = { 1437.916, 591.3074, 273.4425, 223.6172, 272.3254, 360.4058, 449.155, 666.823, 1210.918, 2318.54, 4533.806 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1171,Graph0_fy1171,Graph0_fex1171,Graph0_fey1171);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01171 = new TH1F("Graph_Graph01171","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.059526);
   Graph_Graph01171->SetMinimum(5707.244);
   Graph_Graph01171->SetMaximum(17114.81);
   Graph_Graph01171->SetDirectory(nullptr);
   Graph_Graph01171->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01171->SetLineColor(ci);
   Graph_Graph01171->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01171->GetXaxis()->SetLabelFont(42);
   Graph_Graph01171->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01171->GetXaxis()->SetTitleFont(42);
   Graph_Graph01171->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01171->GetYaxis()->SetLabelFont(42);
   Graph_Graph01171->GetYaxis()->SetTitleFont(42);
   Graph_Graph01171->GetZaxis()->SetLabelFont(42);
   Graph_Graph01171->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01171->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01171);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2583742,0.9183227,0.7416258,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEN->Modified();
   cEN->SetSelected(cEN);
}
