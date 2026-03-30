#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:23 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-22.98144,-617937.2,111.3536,630703.2);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1006[11] = { 0.6892608, 0.03652443, 0.006607162, 0.03120382, 0.1812449, 1.061988, 2.974361, 3.673024, 6.379718, 10.99357, 57.0437 };
   Double_t Graph0_fy1006[11] = { 666.004, 1394.065, 6382.999, 5678.52, 3576.574, 2241.955, 1565.467, 1058.875, 650.9747, 452.556, 157.6719 };
   Double_t Graph0_fex1006[11] = { 0.2331427, 0.628782, 0.4288512, 0.3789362, 0.1621768, 0.3405971, 0.6027215, 1.694012, 2.045903, 5.5889, 31.92075 };
   Double_t Graph0_fey1006[11] = { 305.783, 26196.48, 416213.5, 69437.12, 3734.01, 897.5406, 438.8243, 607.3433, 341.9294, 324.0735, 122.284 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1006,Graph0_fy1006,Graph0_fex1006,Graph0_fey1006);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01006 = new TH1F("Graph_Graph01006","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.547929,97.92012);
   Graph_Graph01006->SetMinimum(-493073.1);
   Graph_Graph01006->SetMaximum(505839.1);
   Graph_Graph01006->SetDirectory(nullptr);
   Graph_Graph01006->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01006->SetLineColor(ci);
   Graph_Graph01006->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01006->GetXaxis()->SetLabelFont(42);
   Graph_Graph01006->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01006->GetXaxis()->SetTitleFont(42);
   Graph_Graph01006->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01006->GetYaxis()->SetLabelFont(42);
   Graph_Graph01006->GetYaxis()->SetTitleFont(42);
   Graph_Graph01006->GetZaxis()->SetLabelFont(42);
   Graph_Graph01006->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01006->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01006);
   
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
