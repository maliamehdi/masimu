#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:26 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.06842157,3901.923,2.589081,14247.2);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1015[11] = { 1.267855, 1.48133, 1.751347, 2.005064, 2.077415, 1.832812, 1.419786, 1.067557, 0.8266254, 0.6591213, 0.5466483 };
   Double_t Graph0_fy1015[11] = { 9373.547, 7643.768, 6306.325, 5954.264, 6337.127, 6940.105, 7678.089, 8627.253, 9606.515, 10403.27, 10977.2 };
   Double_t Graph0_fex1015[11] = { 0.1647582, 0.1038729, 0.06644257, 0.06138619, 0.09155629, 0.09943792, 0.07164053, 0.06546885, 0.07133532, 0.06363053, 0.05811687 };
   Double_t Graph0_fey1015[11] = { 1783.466, 877.2059, 430.6199, 328.1282, 525.0887, 675.0421, 629.0641, 789.3514, 1188.473, 1386.241, 1545.785 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1015,Graph0_fy1015,Graph0_fex1015,Graph0_fey1015);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01015 = new TH1F("Graph_Graph01015","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3204875,2.337015);
   Graph_Graph01015->SetMinimum(4936.451);
   Graph_Graph01015->SetMaximum(13212.67);
   Graph_Graph01015->SetDirectory(nullptr);
   Graph_Graph01015->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01015->SetLineColor(ci);
   Graph_Graph01015->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01015->GetXaxis()->SetLabelFont(42);
   Graph_Graph01015->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetXaxis()->SetTitleFont(42);
   Graph_Graph01015->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01015->GetYaxis()->SetLabelFont(42);
   Graph_Graph01015->GetYaxis()->SetTitleFont(42);
   Graph_Graph01015->GetZaxis()->SetLabelFont(42);
   Graph_Graph01015->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01015->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01015);
   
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
