#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:52 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.342888,4502.315,3.085991,15178.8);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1075[11] = { 1.340179, 1.758963, 2.207081, 2.469595, 2.342809, 1.833888, 1.218149, 0.7457687, 0.4608246, 0.3046824, 0.2231837 };
   Double_t Graph0_fy1075[11] = { 9951.037, 8209.088, 6953.042, 6491.141, 6602.185, 6925.598, 7379.86, 8142.909, 9303.657, 10654.55, 11875.68 };
   Double_t Graph0_fex1075[11] = { 0.1048143, 0.06519829, 0.04334483, 0.04254437, 0.05240358, 0.0530483, 0.0381844, 0.02857901, 0.02649425, 0.02295983, 0.02068756 };
   Double_t Graph0_fey1075[11] = { 1168.294, 504.3271, 242.5836, 209.4117, 282.9236, 373.6716, 405.2896, 506.281, 817.5223, 1162.784, 1523.711 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1075,Graph0_fy1075,Graph0_fex1075,Graph0_fey1075);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01075 = new TH1F("Graph_Graph01075","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.743104);
   Graph_Graph01075->SetMinimum(5569.963);
   Graph_Graph01075->SetMaximum(14111.15);
   Graph_Graph01075->SetDirectory(nullptr);
   Graph_Graph01075->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01075->SetLineColor(ci);
   Graph_Graph01075->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01075->GetXaxis()->SetLabelFont(42);
   Graph_Graph01075->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetXaxis()->SetTitleFont(42);
   Graph_Graph01075->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01075->GetYaxis()->SetLabelFont(42);
   Graph_Graph01075->GetYaxis()->SetTitleFont(42);
   Graph_Graph01075->GetZaxis()->SetLabelFont(42);
   Graph_Graph01075->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01075->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01075);
   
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
