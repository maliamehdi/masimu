#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cNgamma/Ngamma vs nu
//=========  (Fri Mar  6 14:05:15 2026) by ROOT version 6.34.04
   TCanvas *cNgamma = new TCanvas("cNgamma", "Ngamma vs nu",0,23,900,650);
   cNgamma->Range(-1.375,-0.2725943,12.375,2.45335);
   cNgamma->SetFillColor(0);
   cNgamma->SetBorderMode(0);
   cNgamma->SetBorderSize(2);
   cNgamma->SetGridx();
   cNgamma->SetGridy();
   cNgamma->SetFrameBorderMode(0);
   cNgamma->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1064[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1064[11] = { 1.507481, 1.976215, 0.616841, 0.1097658, 0.01495807, 0.001903543, 0.0002363884, 3.754599e-05, 1.077116e-05, 6.322946e-07, 5.039326e-07 };
   Double_t Graph0_fex1064[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1064[11] = { 0.05693532, 0.006290241, 0.002093604, 0.001180665, 0.0002448574, 8.256345e-05, 2.361569e-05, 7.416235e-06, 4.120443e-06, 5.075079e-07, 4.20545e-07 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1064,Graph0_fy1064,Graph0_fex1064,Graph0_fey1064);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS235 Gold : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01064 = new TH1F("Graph_Graph01064","PARIS235 Gold : N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01064->SetMinimum(7.504883e-08);
   Graph_Graph01064->SetMaximum(2.180755);
   Graph_Graph01064->SetDirectory(nullptr);
   Graph_Graph01064->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01064->SetLineColor(ci);
   Graph_Graph01064->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01064->GetXaxis()->SetLabelFont(42);
   Graph_Graph01064->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01064->GetXaxis()->SetTitleFont(42);
   Graph_Graph01064->GetYaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01064->GetYaxis()->SetLabelFont(42);
   Graph_Graph01064->GetYaxis()->SetTitleFont(42);
   Graph_Graph01064->GetZaxis()->SetLabelFont(42);
   Graph_Graph01064->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01064->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01064);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS235 Gold : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cNgamma->Modified();
   cNgamma->SetSelected(cNgamma);
}
