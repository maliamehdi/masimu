#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:34 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.08298618,4138.684,2.863164,15212.78);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1033[11] = { 1.322791, 1.610436, 2.027307, 2.323295, 2.213341, 1.753834, 1.237917, 0.8545663, 0.6219116, 0.501431, 0.4467975 };
   Double_t Graph0_fy1033[11] = { 9698.897, 7919.43, 6678.115, 6272.547, 6322.672, 6647.288, 7329.254, 8434.478, 9793.022, 11080.18, 11953.73 };
   Double_t Graph0_fex1033[11] = { 0.1349896, 0.08114785, 0.04724125, 0.04884366, 0.06390464, 0.06427538, 0.04834538, 0.04144597, 0.03998883, 0.03651225, 0.03875868 };
   Double_t Graph0_fey1033[11] = { 1443.282, 646.0162, 272.1337, 240.7393, 338.3042, 439.7821, 479.2171, 622.0054, 889.3588, 1102.775, 1413.368 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1033,Graph0_fy1033,Graph0_fex1033,Graph0_fey1033);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01033 = new TH1F("Graph_Graph01033","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2116288,2.568549);
   Graph_Graph01033->SetMinimum(5246.094);
   Graph_Graph01033->SetMaximum(14105.37);
   Graph_Graph01033->SetDirectory(nullptr);
   Graph_Graph01033->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01033->SetLineColor(ci);
   Graph_Graph01033->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01033->GetXaxis()->SetLabelFont(42);
   Graph_Graph01033->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetXaxis()->SetTitleFont(42);
   Graph_Graph01033->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01033->GetYaxis()->SetLabelFont(42);
   Graph_Graph01033->GetYaxis()->SetTitleFont(42);
   Graph_Graph01033->GetZaxis()->SetLabelFont(42);
   Graph_Graph01033->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01033);
   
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
