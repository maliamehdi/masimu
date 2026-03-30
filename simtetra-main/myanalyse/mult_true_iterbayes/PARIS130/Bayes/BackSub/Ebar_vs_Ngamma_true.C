#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:03 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-3980.259,-1.172755e+07,18333.83,1.173833e+07);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1102[11] = { 0.2707857, 0.6837796, 0.1171247, 0.03318612, 0.08453418, 1.219064, 4.641307, 4.556603, 10.05411, 7567.146, 0 };
   Double_t Graph0_fy1102[11] = { 811.8578, 430.5985, 357.2454, 5392.36, 4158.242, 2358.172, 1433.25, 979.2635, 711.2104, 101.763, 0 };
   Double_t Graph0_fex1102[11] = { 48.26057, 75.87692, 24.52052, 48.13005, 30.69114, 0.5331011, 265.8856, 253.9565, 2.849185, 7047.667, 0 };
   Double_t Graph0_fey1102[11] = { 145819, 49091.83, 77757.18, 7821961, 1510154, 1210.949, 82312.36, 54871.31, 293.8142, 133.8534, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1102,Graph0_fy1102,Graph0_fex1102,Graph0_fey1102);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01102 = new TH1F("Graph_Graph01102","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-1748.85,16102.42);
   Graph_Graph01102->SetMinimum(-9380960);
   Graph_Graph01102->SetMaximum(9391745);
   Graph_Graph01102->SetDirectory(nullptr);
   Graph_Graph01102->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01102->SetLineColor(ci);
   Graph_Graph01102->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01102->GetXaxis()->SetLabelFont(42);
   Graph_Graph01102->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetXaxis()->SetTitleFont(42);
   Graph_Graph01102->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01102->GetYaxis()->SetLabelFont(42);
   Graph_Graph01102->GetYaxis()->SetTitleFont(42);
   Graph_Graph01102->GetZaxis()->SetLabelFont(42);
   Graph_Graph01102->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01102->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01102);
   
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
