#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:19 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.05635824,3461.154,2.685528,16379.31);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1141[11] = { 1.324487, 1.496345, 1.83993, 2.14323, 2.133845, 1.777591, 1.333679, 1.010247, 0.7893423, 0.6168148, 0.4942986 };
   Double_t Graph0_fy1141[11] = { 9536.846, 7737.101, 6425.971, 6039.093, 6189.797, 6647.843, 7544.948, 8855.009, 10038.79, 10821.37, 11306.61 };
   Double_t Graph0_fex1141[11] = { 0.1784965, 0.1149181, 0.07953768, 0.0734305, 0.09470176, 0.1020207, 0.080185, 0.07413876, 0.07853282, 0.07821127, 0.09367578 };
   Double_t Graph0_fey1141[11] = { 2012.661, 1049.422, 536.7276, 413.666, 575.6164, 762.7517, 804.1711, 1037.515, 1500.535, 1960.664, 2919.677 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1141,Graph0_fy1141,Graph0_fex1141,Graph0_fey1141);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01141 = new TH1F("Graph_Graph01141","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2178304,2.41134);
   Graph_Graph01141->SetMinimum(4752.97);
   Graph_Graph01141->SetMaximum(15087.5);
   Graph_Graph01141->SetDirectory(nullptr);
   Graph_Graph01141->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01141->SetLineColor(ci);
   Graph_Graph01141->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01141->GetXaxis()->SetLabelFont(42);
   Graph_Graph01141->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01141->GetXaxis()->SetTitleFont(42);
   Graph_Graph01141->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01141->GetYaxis()->SetLabelFont(42);
   Graph_Graph01141->GetYaxis()->SetTitleFont(42);
   Graph_Graph01141->GetZaxis()->SetLabelFont(42);
   Graph_Graph01141->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01141->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01141);
   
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
