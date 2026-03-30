#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:55 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-40.22626,-151928.7,200.286,165966.3);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1084[11] = { 0.1416713, 0.2130289, 0.01002155, 0.08959276, 0.7250683, 2.792257, 4.510018, 9.318626, 10.54924, 30.82786, 108.503 };
   Double_t Graph0_fy1084[11] = { 651.1696, 827.2367, 7018.785, 4500.089, 3271.559, 2249.297, 1690.806, 1165.925, 808.7856, 504.1357, 247.3381 };
   Double_t Graph0_fex1084[11] = { 0.07736266, 0.1999263, 0.1509024, 0.07087032, 0.1949364, 0.4770602, 1.02118, 1.982054, 4.123223, 14.28247, 51.69767 };
   Double_t Graph0_fey1084[11] = { 452.8113, 885.5888, 105965, 3972.207, 1108.177, 535.0325, 556.0974, 395.8534, 451.2679, 372.9188, 173.6016 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1084,Graph0_fy1084,Graph0_fex1084,Graph0_fey1084);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01084 = new TH1F("Graph_Graph01084","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-16.17503,176.2348);
   Graph_Graph01084->SetMinimum(-120139.2);
   Graph_Graph01084->SetMaximum(134176.8);
   Graph_Graph01084->SetDirectory(nullptr);
   Graph_Graph01084->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01084->SetLineColor(ci);
   Graph_Graph01084->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01084->GetXaxis()->SetLabelFont(42);
   Graph_Graph01084->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetXaxis()->SetTitleFont(42);
   Graph_Graph01084->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01084->GetYaxis()->SetLabelFont(42);
   Graph_Graph01084->GetYaxis()->SetTitleFont(42);
   Graph_Graph01084->GetZaxis()->SetLabelFont(42);
   Graph_Graph01084->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01084);
   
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
