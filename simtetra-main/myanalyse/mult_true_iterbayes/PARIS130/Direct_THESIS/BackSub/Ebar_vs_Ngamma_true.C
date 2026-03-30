#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:10 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-5893.368,-337146.5,23286.18,340131.9);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1120[11] = { 0.2740749, 0.649238, 0.3005798, 0.05309212, 0.3864241, 1.624246, 5.947021, 6.872289, 16.18818, 9756.393, 0 };
   Double_t Graph0_fy1120[11] = { 592.2907, 659.029, 410.3703, 6144.156, 3989.624, 2394.689, 1556.261, 1492.702, 806.4847, 101.9105, 0 };
   Double_t Graph0_fex1120[11] = { 40.37252, 30.85683, 115.2091, 0.09452256, 0.1984938, 0.5850153, 1.780945, 1036.981, 5.838631, 8666.533, 0 };
   Double_t Graph0_fey1120[11] = { 88519, 31692.22, 162029.8, 11574.78, 2491.051, 1126.901, 620.0422, 225759.5, 470.7114, 127.7583, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1120,Graph0_fy1120,Graph0_fex1120,Graph0_fey1120);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01120 = new TH1F("Graph_Graph01120","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-2975.413,20368.23);
   Graph_Graph01120->SetMinimum(-269418.6);
   Graph_Graph01120->SetMaximum(272404.1);
   Graph_Graph01120->SetDirectory(nullptr);
   Graph_Graph01120->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01120->SetLineColor(ci);
   Graph_Graph01120->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01120->GetXaxis()->SetLabelFont(42);
   Graph_Graph01120->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01120->GetXaxis()->SetTitleFont(42);
   Graph_Graph01120->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01120->GetYaxis()->SetLabelFont(42);
   Graph_Graph01120->GetYaxis()->SetTitleFont(42);
   Graph_Graph01120->GetZaxis()->SetLabelFont(42);
   Graph_Graph01120->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01120->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01120);
   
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
