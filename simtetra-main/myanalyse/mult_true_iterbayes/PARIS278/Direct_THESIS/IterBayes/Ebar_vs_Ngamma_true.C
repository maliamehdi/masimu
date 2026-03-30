#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:39 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.02111251,3472.782,2.503118,15571.39);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1189[11] = { 1.525024, 1.612696, 1.780607, 1.975237, 2.005828, 1.760043, 1.378163, 1.044047, 0.7915569, 0.5975038, 0.4591349 };
   Double_t Graph0_fy1189[11] = { 9303.484, 7726.429, 6275.892, 5836.425, 6220.674, 6865.016, 7645.351, 8625.1, 9676.15, 10659.2, 11492.84 };
   Double_t Graph0_fex1189[11] = { 0.1591482, 0.09586762, 0.05983655, 0.05921482, 0.07658496, 0.08003506, 0.06186564, 0.05579753, 0.05672401, 0.05424108, 0.05954229 };
   Double_t Graph0_fey1189[11] = { 1531.394, 808.1321, 403.6504, 347.2074, 475.553, 589.0395, 589.4101, 727.9809, 1036.644, 1382.751, 2062.112 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1189,Graph0_fy1189,Graph0_fex1189,Graph0_fey1189);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01189 = new TH1F("Graph_Graph01189","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2313106,2.250695);
   Graph_Graph01189->SetMinimum(4682.643);
   Graph_Graph01189->SetMaximum(14361.53);
   Graph_Graph01189->SetDirectory(nullptr);
   Graph_Graph01189->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01189->SetLineColor(ci);
   Graph_Graph01189->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01189->GetXaxis()->SetLabelFont(42);
   Graph_Graph01189->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01189->GetXaxis()->SetTitleFont(42);
   Graph_Graph01189->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01189->GetYaxis()->SetLabelFont(42);
   Graph_Graph01189->GetYaxis()->SetTitleFont(42);
   Graph_Graph01189->GetZaxis()->SetLabelFont(42);
   Graph_Graph01189->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01189->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01189);
   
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
