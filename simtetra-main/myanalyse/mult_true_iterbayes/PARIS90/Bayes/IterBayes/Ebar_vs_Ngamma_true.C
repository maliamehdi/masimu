#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:41 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.2400197,4113.218,2.969205,16028.04);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1051[11] = { 1.346392, 1.689456, 2.107309, 2.391327, 2.300536, 1.83079, 1.2413, 0.7743601, 0.4971751, 0.369249, 0.3220626 };
   Double_t Graph0_fy1051[11] = { 9727.237, 7947.915, 6693.762, 6308.052, 6477.042, 6870.169, 7441.15, 8359.593, 9763.367, 11379.68, 12555.5 };
   Double_t Graph0_fex1051[11] = { 0.1070784, 0.06658637, 0.04443944, 0.04300671, 0.05291316, 0.05463858, 0.04178717, 0.03392189, 0.03134016, 0.02749279, 0.02721149 };
   Double_t Graph0_fey1051[11] = { 1141.3, 512.2835, 247.7818, 209.0304, 279.3903, 371.4794, 422.0027, 569.8909, 896.3098, 1183.329, 1486.732 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1051,Graph0_fy1051,Graph0_fex1051,Graph0_fey1051);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01051 = new TH1F("Graph_Graph01051","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.08090279,2.648282);
   Graph_Graph01051->SetMinimum(5304.7);
   Graph_Graph01051->SetMaximum(14836.56);
   Graph_Graph01051->SetDirectory(nullptr);
   Graph_Graph01051->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01051->SetLineColor(ci);
   Graph_Graph01051->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01051->GetXaxis()->SetLabelFont(42);
   Graph_Graph01051->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetXaxis()->SetTitleFont(42);
   Graph_Graph01051->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01051->GetYaxis()->SetLabelFont(42);
   Graph_Graph01051->GetYaxis()->SetTitleFont(42);
   Graph_Graph01051->GetZaxis()->SetLabelFont(42);
   Graph_Graph01051->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01051->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01051);
   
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
