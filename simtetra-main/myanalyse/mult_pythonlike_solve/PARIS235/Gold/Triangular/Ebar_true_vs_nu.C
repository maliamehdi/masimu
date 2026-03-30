#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_nu()
{
//=========Macro generated from canvas: cEbar/Ebar vs nu
//=========  (Fri Mar  6 14:20:02 2026) by ROOT version 6.34.04
   TCanvas *cEbar = new TCanvas("cEbar", "Ebar vs nu",0,23,900,650);
   cEbar->Range(-1.375,-9983.799,12.375,17901.61);
   cEbar->SetFillColor(0);
   cEbar->SetBorderMode(0);
   cEbar->SetBorderSize(2);
   cEbar->SetGridx();
   cEbar->SetGridy();
   cEbar->SetFrameBorderMode(0);
   cEbar->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1065[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1065[11] = { 693.9525, 1530.02, 3958.908, 5917.396, 3750.798, 3080.627, 1622.319, 955.9633, 1707.44, 333.1931, 174.2172 };
   Double_t Graph0_fex1065[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1065[11] = { 118.5536, 1243.534, 9295.138, 2308.083, 792.1506, 821.2267, 374.4725, 179.4416, 395.7947, 0, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1065,Graph0_fy1065,Graph0_fex1065,Graph0_fey1065);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Gold : <E>_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01065 = new TH1F("Graph_Graph01065","PARIS235 Gold : <E>_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01065->SetMinimum(-7195.257);
   Graph_Graph01065->SetMaximum(15113.07);
   Graph_Graph01065->SetDirectory(nullptr);
   Graph_Graph01065->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01065->SetLineColor(ci);
   Graph_Graph01065->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01065->GetXaxis()->SetLabelFont(42);
   Graph_Graph01065->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01065->GetXaxis()->SetTitleFont(42);
   Graph_Graph01065->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01065->GetYaxis()->SetLabelFont(42);
   Graph_Graph01065->GetYaxis()->SetTitleFont(42);
   Graph_Graph01065->GetZaxis()->SetLabelFont(42);
   Graph_Graph01065->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01065->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01065);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9221566,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Gold : <E>_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cEbar->Modified();
   cEbar->SetSelected(cEbar);
}
