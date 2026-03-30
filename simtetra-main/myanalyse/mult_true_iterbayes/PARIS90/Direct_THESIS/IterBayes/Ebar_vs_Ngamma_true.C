#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:49 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.2252182,4042.174,2.487887,13809.37);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1069[11] = { 1.395702, 1.524862, 1.767715, 2.018226, 2.044777, 1.742987, 1.305625, 0.9615, 0.7672653, 0.6858873, 0.6554117 };
   Double_t Graph0_fy1069[11] = { 8943.203, 7496.716, 6266.867, 5929.214, 6248.735, 6825.182, 7631.604, 8724.965, 9836.221, 10600.86, 10986.16 };
   Double_t Graph0_fex1069[11] = { 0.1378505, 0.08419957, 0.05049514, 0.04817044, 0.06599851, 0.07031833, 0.05368548, 0.04860941, 0.05003139, 0.0482788, 0.05308204 };
   Double_t Graph0_fey1069[11] = { 1332.275, 681.4854, 311.9697, 259.1734, 374.1424, 482.2035, 500.0748, 644.2934, 890.3051, 1009.421, 1195.346 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1069,Graph0_fy1069,Graph0_fex1069,Graph0_fey1069);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01069 = new TH1F("Graph_Graph01069","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.4514851,2.26162);
   Graph_Graph01069->SetMinimum(5018.894);
   Graph_Graph01069->SetMaximum(12832.65);
   Graph_Graph01069->SetDirectory(nullptr);
   Graph_Graph01069->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01069->SetLineColor(ci);
   Graph_Graph01069->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01069->GetXaxis()->SetLabelFont(42);
   Graph_Graph01069->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01069->GetXaxis()->SetTitleFont(42);
   Graph_Graph01069->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01069->GetYaxis()->SetLabelFont(42);
   Graph_Graph01069->GetYaxis()->SetTitleFont(42);
   Graph_Graph01069->GetZaxis()->SetLabelFont(42);
   Graph_Graph01069->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01069->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01069);
   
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
