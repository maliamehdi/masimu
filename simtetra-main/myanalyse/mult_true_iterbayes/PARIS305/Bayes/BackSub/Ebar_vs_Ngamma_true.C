#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:43 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-7.373157,-15337.17,36.1366,18771.52);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1198[11] = { 0.2997211, 0.05270665, 0.02199103, 0.1186652, 0.2641631, 1.191959, 4.323553, 6.596846, 4.205329, 5.30721, 15.47607 };
   Double_t Graph0_fy1198[11] = { 458.5441, 739.0548, 1717.173, 2623.601, 4056.299, 2368.873, 1261.671, 715.9153, 786.0098, 346.0421, 423.0661 };
   Double_t Graph0_fex1198[11] = { 0.06675456, 0.1584819, 0.1435226, 0.06686782, 0.1514714, 0.457431, 0.9072818, 1.177208, 1.683269, 3.351742, 13.4089 };
   Double_t Graph0_fey1198[11] = { 142.088, 2511.256, 11369.56, 1737.839, 2644.678, 1048.242, 340.1855, 204.4004, 444.5642, 318.4722, 518.3892 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1198,Graph0_fy1198,Graph0_fex1198,Graph0_fey1198);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01198 = new TH1F("Graph_Graph01198","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-3.022182,31.78562);
   Graph_Graph01198->SetMinimum(-11926.3);
   Graph_Graph01198->SetMaximum(15360.65);
   Graph_Graph01198->SetDirectory(nullptr);
   Graph_Graph01198->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01198->SetLineColor(ci);
   Graph_Graph01198->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01198->GetXaxis()->SetLabelFont(42);
   Graph_Graph01198->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01198->GetXaxis()->SetTitleFont(42);
   Graph_Graph01198->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01198->GetYaxis()->SetLabelFont(42);
   Graph_Graph01198->GetYaxis()->SetTitleFont(42);
   Graph_Graph01198->GetZaxis()->SetLabelFont(42);
   Graph_Graph01198->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01198->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01198);
   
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
