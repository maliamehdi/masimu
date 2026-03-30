#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:05 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,0.1620018,12.375,2.523266);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1109[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1109[11] = { 1.415674, 1.59211, 1.852017, 2.052992, 2.043543, 1.746285, 1.316923, 0.9666406, 0.7577654, 0.66158, 0.6245404 };
   Double_t Graph0_fex1109[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1109[11] = { 0.1801174, 0.1102103, 0.06696905, 0.06334805, 0.08617926, 0.0912504, 0.06812303, 0.05653679, 0.05685871, 0.05738138, 0.06899454 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1109,Graph0_fy1109,Graph0_fex1109,Graph0_fey1109);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01109 = new TH1F("Graph_Graph01109","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01109->SetMinimum(0.3981283);
   Graph_Graph01109->SetMaximum(2.287139);
   Graph_Graph01109->SetDirectory(nullptr);
   Graph_Graph01109->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01109->SetLineColor(ci);
   Graph_Graph01109->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01109->GetXaxis()->SetLabelFont(42);
   Graph_Graph01109->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01109->GetXaxis()->SetTitleFont(42);
   Graph_Graph01109->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01109->GetYaxis()->SetLabelFont(42);
   Graph_Graph01109->GetYaxis()->SetTitleFont(42);
   Graph_Graph01109->GetZaxis()->SetLabelFont(42);
   Graph_Graph01109->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01109->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01109);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2806459,0.9221566,0.7193541,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cN->Modified();
   cN->SetSelected(cN);
}
