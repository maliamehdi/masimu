#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:22 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.3485408,4237.407,3.136867,16117);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1003[11] = { 1.232323, 1.674626, 2.158799, 2.495468, 2.446089, 1.944786, 1.275414, 0.7516938, 0.4462412, 0.2912564, 0.218866 };
   Double_t Graph0_fy1003[11] = { 9677.45, 7964.121, 6798.454, 6488.304, 6775.071, 7204.017, 7669.438, 8402.234, 9599.555, 11045.63, 12215.64 };
   Double_t Graph0_fex1003[11] = { 0.1342035, 0.08476193, 0.06081751, 0.05705292, 0.06961177, 0.07287686, 0.05462582, 0.04324454, 0.03973737, 0.03196474, 0.02439758 };
   Double_t Graph0_fey1003[11] = { 1577.111, 667.1846, 340.7335, 270.9648, 360.6197, 488.8653, 554.7787, 772.4817, 1310.602, 1763.053, 1921.428 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1003,Graph0_fy1003,Graph0_fex1003,Graph0_fey1003);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01003 = new TH1F("Graph_Graph01003","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.788326);
   Graph_Graph01003->SetMinimum(5425.367);
   Graph_Graph01003->SetMaximum(14929.04);
   Graph_Graph01003->SetDirectory(nullptr);
   Graph_Graph01003->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01003->SetLineColor(ci);
   Graph_Graph01003->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01003->GetXaxis()->SetLabelFont(42);
   Graph_Graph01003->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetXaxis()->SetTitleFont(42);
   Graph_Graph01003->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01003->GetYaxis()->SetLabelFont(42);
   Graph_Graph01003->GetYaxis()->SetTitleFont(42);
   Graph_Graph01003->GetZaxis()->SetLabelFont(42);
   Graph_Graph01003->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01003->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01003);
   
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
