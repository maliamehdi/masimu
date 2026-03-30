#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:14 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.3523599,2911.42,3.171239,18204.34);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1129[11] = { 1.132077, 1.566991, 2.119394, 2.513489, 2.467836, 1.976529, 1.342335, 0.8325263, 0.4997938, 0.3032621, 0.2055775 };
   Double_t Graph0_fy1129[11] = { 9966.725, 7870.982, 6669.874, 6491.299, 6865.59, 7367.436, 7905.567, 8570.723, 9329.847, 10030.55, 10557.88 };
   Double_t Graph0_fex1129[11] = { 0.1585024, 0.1037948, 0.06869688, 0.06185962, 0.08341639, 0.08830911, 0.06781747, 0.05924268, 0.05890389, 0.05541303, 0.0655344 };
   Double_t Graph0_fey1129[11] = { 2235.107, 960.1726, 433.4466, 325.6785, 477.4028, 648.0219, 732.3047, 1056.618, 1829.537, 2914.41, 5097.64 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1129,Graph0_fy1129,Graph0_fex1129,Graph0_fey1129);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01129 = new TH1F("Graph_Graph01129","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.818879);
   Graph_Graph01129->SetMinimum(4440.712);
   Graph_Graph01129->SetMaximum(16675.05);
   Graph_Graph01129->SetDirectory(nullptr);
   Graph_Graph01129->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01129->SetLineColor(ci);
   Graph_Graph01129->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01129->GetXaxis()->SetLabelFont(42);
   Graph_Graph01129->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01129->GetXaxis()->SetTitleFont(42);
   Graph_Graph01129->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01129->GetYaxis()->SetLabelFont(42);
   Graph_Graph01129->GetYaxis()->SetTitleFont(42);
   Graph_Graph01129->GetZaxis()->SetLabelFont(42);
   Graph_Graph01129->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01129->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01129);
   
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
