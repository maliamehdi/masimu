#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:18:31 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-40.48745,-138928.4,201.6137,152966);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1042[11] = { 0.1416713, 0.2130289, 0.01002155, 0.08959276, 0.7250683, 2.792257, 4.510018, 9.318626, 10.54924, 30.82786, 108.503 };
   Double_t Graph0_fy1042[11] = { 651.1696, 827.2367, 7018.785, 4500.089, 3271.559, 2249.297, 1690.806, 1165.925, 808.7856, 504.1357, 247.3381 };
   Double_t Graph0_fex1042[11] = { 0.07646686, 0.1905023, 0.1472825, 0.06598335, 0.1962683, 0.4777339, 1.047737, 2.026511, 4.347469, 14.62924, 52.76051 };
   Double_t Graph0_fey1042[11] = { 186.0554, 447.235, 97298.15, 2506.131, 410.1764, 272.102, 279.9122, 154.4924, 145.3506, 123.3179, 46.12673 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1042,Graph0_fy1042,Graph0_fex1042,Graph0_fey1042);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01042 = new TH1F("Graph_Graph01042","PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-16.27734,177.4036);
   Graph_Graph01042->SetMinimum(-109739);
   Graph_Graph01042->SetMaximum(123776.6);
   Graph_Graph01042->SetDirectory(nullptr);
   Graph_Graph01042->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01042->SetLineColor(ci);
   Graph_Graph01042->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01042->GetXaxis()->SetLabelFont(42);
   Graph_Graph01042->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetXaxis()->SetTitleFont(42);
   Graph_Graph01042->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01042->GetYaxis()->SetLabelFont(42);
   Graph_Graph01042->GetYaxis()->SetTitleFont(42);
   Graph_Graph01042->GetZaxis()->SetLabelFont(42);
   Graph_Graph01042->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01042);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Gold : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
