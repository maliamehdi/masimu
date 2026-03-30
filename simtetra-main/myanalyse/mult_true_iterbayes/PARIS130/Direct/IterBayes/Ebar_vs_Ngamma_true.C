#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:06 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1620018,3804.715,2.523266,14789.32);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1111[11] = { 1.415674, 1.59211, 1.852017, 2.052992, 2.043543, 1.746285, 1.316923, 0.9666406, 0.7577654, 0.66158, 0.6245404 };
   Double_t Graph0_fy1111[11] = { 8969.459, 7596.555, 6399.675, 5972.998, 6227.1, 6810.679, 7692.182, 8941.741, 10204.75, 11001.52, 11311.89 };
   Double_t Graph0_fex1111[11] = { 0.1801174, 0.1102103, 0.06696905, 0.06334805, 0.08617926, 0.0912504, 0.06812303, 0.05653679, 0.05685871, 0.05738138, 0.06899454 };
   Double_t Graph0_fey1111[11] = { 1696.191, 851.5015, 404.4873, 337.5144, 486.9902, 624.9291, 631.2644, 767.419, 1071.952, 1283.516, 1646.661 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1111,Graph0_fy1111,Graph0_fex1111,Graph0_fey1111);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01111 = new TH1F("Graph_Graph01111","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3981283,2.287139);
   Graph_Graph01111->SetMinimum(4903.176);
   Graph_Graph01111->SetMaximum(13690.86);
   Graph_Graph01111->SetDirectory(nullptr);
   Graph_Graph01111->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01111->SetLineColor(ci);
   Graph_Graph01111->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01111->GetXaxis()->SetLabelFont(42);
   Graph_Graph01111->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01111->GetXaxis()->SetTitleFont(42);
   Graph_Graph01111->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01111->GetYaxis()->SetLabelFont(42);
   Graph_Graph01111->GetYaxis()->SetTitleFont(42);
   Graph_Graph01111->GetZaxis()->SetLabelFont(42);
   Graph_Graph01111->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01111->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01111);
   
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
