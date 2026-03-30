#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:32 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.1956385,4260.12,3.048034,15756.55);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1027[11] = { 1.218045, 1.593805, 2.114258, 2.46186, 2.334436, 1.817964, 1.234236, 0.7996763, 0.5451576, 0.4224037, 0.3717848 };
   Double_t Graph0_fy1027[11] = { 9759.495, 7935.24, 6811.752, 6449.651, 6454.553, 6694.699, 7277.162, 8358.916, 9884.386, 11454.87, 12558.39 };
   Double_t Graph0_fex1027[11] = { 0.1067463, 0.06817195, 0.04631171, 0.04556235, 0.05375637, 0.0541942, 0.04172675, 0.03251948, 0.02804801, 0.02476097, 0.02681112 };
   Double_t Graph0_fey1027[11] = { 1264.312, 557.1688, 261.7347, 219.9521, 278.362, 364.6793, 418.3118, 525.7917, 726.9637, 936.802, 1282.087 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1027,Graph0_fy1027,Graph0_fex1027,Graph0_fey1027);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01027 = new TH1F("Graph_Graph01027","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.1287288,2.723667);
   Graph_Graph01027->SetMinimum(5409.763);
   Graph_Graph01027->SetMaximum(14606.91);
   Graph_Graph01027->SetDirectory(nullptr);
   Graph_Graph01027->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01027->SetLineColor(ci);
   Graph_Graph01027->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01027->GetXaxis()->SetLabelFont(42);
   Graph_Graph01027->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetXaxis()->SetTitleFont(42);
   Graph_Graph01027->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01027->GetYaxis()->SetLabelFont(42);
   Graph_Graph01027->GetYaxis()->SetTitleFont(42);
   Graph_Graph01027->GetZaxis()->SetLabelFont(42);
   Graph_Graph01027->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01027->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01027);
   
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
