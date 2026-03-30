#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:24 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.137975,3528.426,2.775728,14844.64);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1009[11] = { 1.327436, 1.409098, 1.603717, 1.947894, 2.197153, 2.003825, 1.529015, 1.115954, 0.8171001, 0.5753663, 0.4090009 };
   Double_t Graph0_fy1009[11] = { 9176.207, 7394.92, 5888.034, 5816.307, 6600.136, 7316.058, 7978.006, 8828.558, 9722.9, 10489.92, 10805.48 };
   Double_t Graph0_fex1009[11] = { 0.1660444, 0.1056508, 0.06843329, 0.06225684, 0.09295697, 0.1010034, 0.07276755, 0.0660185, 0.0714196, 0.06433517, 0.06135878 };
   Double_t Graph0_fey1009[11] = { 1690.827, 922.1223, 473.5712, 341.8307, 511.9111, 638.7974, 601.0797, 767.466, 1211.325, 1613.272, 2153.123 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1009,Graph0_fy1009,Graph0_fex1009,Graph0_fey1009);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01009 = new TH1F("Graph_Graph01009","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.1533953,2.484357);
   Graph_Graph01009->SetMinimum(4660.048);
   Graph_Graph01009->SetMaximum(13713.02);
   Graph_Graph01009->SetDirectory(nullptr);
   Graph_Graph01009->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01009->SetLineColor(ci);
   Graph_Graph01009->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01009->GetXaxis()->SetLabelFont(42);
   Graph_Graph01009->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetXaxis()->SetTitleFont(42);
   Graph_Graph01009->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01009->GetYaxis()->SetLabelFont(42);
   Graph_Graph01009->GetYaxis()->SetTitleFont(42);
   Graph_Graph01009->GetZaxis()->SetLabelFont(42);
   Graph_Graph01009->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01009->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01009);
   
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
