#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:04 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.04223831,3763.13,2.729604,15638.04);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1105[11] = { 1.548809, 1.743223, 1.992219, 2.209284, 2.148095, 1.73706, 1.217797, 0.8286444, 0.6108354, 0.5149215, 0.4791829 };
   Double_t Graph0_fy1105[11] = { 9533.597, 7915.64, 6507.896, 6040.005, 6273.704, 6774.814, 7561.32, 8839.41, 10307.03, 11306, 11699.89 };
   Double_t Graph0_fex1105[11] = { 0.1634453, 0.09823764, 0.05997826, 0.05834604, 0.07777212, 0.08125931, 0.06109565, 0.05059566, 0.04919403, 0.05004813, 0.05944754 };
   Double_t Graph0_fey1105[11] = { 1484.191, 725.9565, 349.2928, 297.7227, 431.0187, 574.6854, 627.2182, 831.2781, 1207.097, 1510.791, 1959 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1105,Graph0_fy1105,Graph0_fex1105,Graph0_fey1105);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01105 = new TH1F("Graph_Graph01105","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2349459,2.452419);
   Graph_Graph01105->SetMinimum(4950.621);
   Graph_Graph01105->SetMaximum(14450.55);
   Graph_Graph01105->SetDirectory(nullptr);
   Graph_Graph01105->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01105->SetLineColor(ci);
   Graph_Graph01105->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01105->GetXaxis()->SetLabelFont(42);
   Graph_Graph01105->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetXaxis()->SetTitleFont(42);
   Graph_Graph01105->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01105->GetYaxis()->SetLabelFont(42);
   Graph_Graph01105->GetYaxis()->SetTitleFont(42);
   Graph_Graph01105->GetZaxis()->SetLabelFont(42);
   Graph_Graph01105->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01105);
   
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
