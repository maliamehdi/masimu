#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:39 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-0.02111251,12.375,2.503118);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1187[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1187[11] = { 1.525024, 1.612696, 1.780607, 1.975237, 2.005828, 1.760043, 1.378163, 1.044047, 0.7915569, 0.5975038, 0.4591349 };
   Double_t Graph0_fex1187[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1187[11] = { 0.1591482, 0.09586762, 0.05983655, 0.05921482, 0.07658496, 0.08003506, 0.06186564, 0.05579753, 0.05672401, 0.05424108, 0.05954229 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1187,Graph0_fy1187,Graph0_fex1187,Graph0_fey1187);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01187 = new TH1F("Graph_Graph01187","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01187->SetMinimum(0.2313106);
   Graph_Graph01187->SetMaximum(2.250695);
   Graph_Graph01187->SetDirectory(nullptr);
   Graph_Graph01187->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01187->SetLineColor(ci);
   Graph_Graph01187->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01187->GetXaxis()->SetLabelFont(42);
   Graph_Graph01187->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01187->GetXaxis()->SetTitleFont(42);
   Graph_Graph01187->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01187->GetYaxis()->SetLabelFont(42);
   Graph_Graph01187->GetYaxis()->SetTitleFont(42);
   Graph_Graph01187->GetZaxis()->SetLabelFont(42);
   Graph_Graph01187->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01187->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01187);
   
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
