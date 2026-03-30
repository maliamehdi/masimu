#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:39 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1703606,3806.943,2.449223,14448.51);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1045[11] = { 1.526302, 1.578936, 1.761517, 1.983801, 2.004398, 1.715946, 1.308466, 0.9896142, 0.7858445, 0.6632342, 0.5955694 };
   Double_t Graph0_fy1045[11] = { 9305.06, 7775.061, 6343.72, 5852.734, 6083.102, 6622.612, 7437.924, 8545.831, 9717.251, 10749.29, 11484.26 };
   Double_t Graph0_fex1045[11] = { 0.1354103, 0.08241144, 0.05122793, 0.04962692, 0.06501456, 0.06864008, 0.05227746, 0.04609842, 0.04704429, 0.0436654, 0.04539845 };
   Double_t Graph0_fey1045[11] = { 1218.179, 654.3358, 322.6646, 272.1963, 367.2282, 467.1357, 479.7649, 584.5092, 801.8162, 954.689, 1190.658 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1045,Graph0_fy1045,Graph0_fex1045,Graph0_fey1045);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01045 = new TH1F("Graph_Graph01045","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3982468,2.221336);
   Graph_Graph01045->SetMinimum(4871.1);
   Graph_Graph01045->SetMaximum(13384.36);
   Graph_Graph01045->SetDirectory(nullptr);
   Graph_Graph01045->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01045->SetLineColor(ci);
   Graph_Graph01045->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01045->GetXaxis()->SetLabelFont(42);
   Graph_Graph01045->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01045->GetXaxis()->SetTitleFont(42);
   Graph_Graph01045->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01045->GetYaxis()->SetLabelFont(42);
   Graph_Graph01045->GetYaxis()->SetTitleFont(42);
   Graph_Graph01045->GetZaxis()->SetLabelFont(42);
   Graph_Graph01045->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01045->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01045);
   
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
