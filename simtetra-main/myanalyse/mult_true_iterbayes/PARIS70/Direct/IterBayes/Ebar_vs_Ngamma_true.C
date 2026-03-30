#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:37 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1696605,3802.53,2.449872,14479.96);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1039[11] = { 1.526302, 1.578936, 1.761517, 1.983801, 2.004398, 1.715946, 1.308466, 0.9896142, 0.7858445, 0.6632342, 0.5955694 };
   Double_t Graph0_fy1039[11] = { 9305.06, 7775.061, 6343.72, 5852.734, 6083.102, 6622.612, 7437.924, 8545.831, 9717.251, 10749.29, 11484.26 };
   Double_t Graph0_fex1039[11] = { 0.1360807, 0.08261409, 0.05106621, 0.04914195, 0.06543916, 0.06938052, 0.05246715, 0.04590165, 0.04674683, 0.04358124, 0.04587359 };
   Double_t Graph0_fey1039[11] = { 1225.586, 656.5407, 322.4537, 270.6323, 370.7662, 473.3091, 483.0586, 583.1612, 797.7866, 958.2084, 1216.126 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1039,Graph0_fy1039,Graph0_fex1039,Graph0_fey1039);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01039 = new TH1F("Graph_Graph01039","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3976817,2.221851);
   Graph_Graph01039->SetMinimum(4870.273);
   Graph_Graph01039->SetMaximum(13412.22);
   Graph_Graph01039->SetDirectory(nullptr);
   Graph_Graph01039->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01039->SetLineColor(ci);
   Graph_Graph01039->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01039->GetXaxis()->SetLabelFont(42);
   Graph_Graph01039->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetXaxis()->SetTitleFont(42);
   Graph_Graph01039->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01039->GetYaxis()->SetLabelFont(42);
   Graph_Graph01039->GetYaxis()->SetTitleFont(42);
   Graph_Graph01039->GetZaxis()->SetLabelFont(42);
   Graph_Graph01039->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01039);
   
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
