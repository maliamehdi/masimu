#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:17:54 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-40.22626,12.375,200.286);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1082[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1082[11] = { 0.1416713, 0.2130289, 0.01002155, 0.08959276, 0.7250683, 2.792257, 4.510018, 9.318626, 10.54924, 30.82786, 108.503 };
   Double_t Graph0_fex1082[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1082[11] = { 0.07736266, 0.1999263, 0.1509024, 0.07087032, 0.1949364, 0.4770602, 1.02118, 1.982054, 4.123223, 14.28247, 51.69767 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1082,Graph0_fy1082,Graph0_fex1082,Graph0_fey1082);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01082 = new TH1F("Graph_Graph01082","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01082->SetMinimum(-16.17503);
   Graph_Graph01082->SetMaximum(176.2348);
   Graph_Graph01082->SetDirectory(nullptr);
   Graph_Graph01082->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01082->SetLineColor(ci);
   Graph_Graph01082->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01082->GetXaxis()->SetLabelFont(42);
   Graph_Graph01082->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01082->GetXaxis()->SetTitleFont(42);
   Graph_Graph01082->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01082->GetYaxis()->SetLabelFont(42);
   Graph_Graph01082->GetYaxis()->SetTitleFont(42);
   Graph_Graph01082->GetZaxis()->SetLabelFont(42);
   Graph_Graph01082->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01082->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01082);
   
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
