#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:30 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-69.75448,-149847.1,341.3263,161800.2);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1168[11] = { 1.167319, 0.7372801, 0.06390813, 0.3347863, 1.142013, 3.478609, 8.838121, 20.47012, 51.28216, 21.73812, 162.115 };
   Double_t Graph0_fy1168[11] = { 301.436, 808.0007, 5976.571, 4694.834, 3653.477, 2304.033, 1453.539, 1993.794, 422.7459, 375.7436, 504.9263 };
   Double_t Graph0_fex1168[11] = { 1.085225, 1.9783, 1.110223, 0.1391591, 0.3312362, 1.030883, 2.107904, 8.522372, 18.11839, 18.45274, 110.6978 };
   Double_t Graph0_fey1168[11] = { 305.8124, 2200.907, 103882.4, 2368.749, 1363.408, 872.0074, 546.7531, 1101.574, 225.6722, 512.3251, 524.3904 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1168,Graph0_fy1168,Graph0_fex1168,Graph0_fey1168);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01168 = new TH1F("Graph_Graph01168","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-28.6464,300.2182);
   Graph_Graph01168->SetMinimum(-118682.3);
   Graph_Graph01168->SetMaximum(130635.5);
   Graph_Graph01168->SetDirectory(nullptr);
   Graph_Graph01168->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01168->SetLineColor(ci);
   Graph_Graph01168->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01168->GetXaxis()->SetLabelFont(42);
   Graph_Graph01168->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01168->GetXaxis()->SetTitleFont(42);
   Graph_Graph01168->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01168->GetYaxis()->SetLabelFont(42);
   Graph_Graph01168->GetYaxis()->SetTitleFont(42);
   Graph_Graph01168->GetZaxis()->SetLabelFont(42);
   Graph_Graph01168->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01168->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01168);
   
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
