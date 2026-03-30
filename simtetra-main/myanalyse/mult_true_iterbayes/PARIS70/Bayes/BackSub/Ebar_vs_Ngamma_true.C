#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:33 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-3.249403,-12623.14,16.03846,24304.77);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1030[11] = { 0.2007874, 0.3250591, 0.1289412, 0.03336036, 0.3932638, 1.696893, 4.969126, 5.893538, 9.171081, 7.439422, 0 };
   Double_t Graph0_fy1030[11] = { 682.9129, 454.4813, 804.4442, 5840.818, 3327.695, 2165.402, 1172.639, 849.8529, 533.4485, 188.3208, 0 };
   Double_t Graph0_fex1030[11] = { 0.08490786, 0.1965237, 0.1619662, 0.0681186, 0.1458822, 0.4447868, 0.9689988, 1.376949, 2.252345, 5.384398, 0 };
   Double_t Graph0_fey1030[11] = { 367.6874, 425.3628, 1177.145, 12309.3, 1496.93, 686.9123, 305.2391, 280.3375, 220.8144, 179.7214, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1030,Graph0_fy1030,Graph0_fex1030,Graph0_fey1030);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01030 = new TH1F("Graph_Graph01030","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-1.320616,14.10968);
   Graph_Graph01030->SetMinimum(-8930.345);
   Graph_Graph01030->SetMaximum(20611.98);
   Graph_Graph01030->SetDirectory(nullptr);
   Graph_Graph01030->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01030->SetLineColor(ci);
   Graph_Graph01030->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01030->GetXaxis()->SetLabelFont(42);
   Graph_Graph01030->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01030->GetXaxis()->SetTitleFont(42);
   Graph_Graph01030->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01030->GetYaxis()->SetLabelFont(42);
   Graph_Graph01030->GetYaxis()->SetTitleFont(42);
   Graph_Graph01030->GetZaxis()->SetLabelFont(42);
   Graph_Graph01030->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01030->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01030);
   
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
