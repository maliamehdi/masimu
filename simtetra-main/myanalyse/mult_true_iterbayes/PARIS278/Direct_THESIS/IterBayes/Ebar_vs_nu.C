#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:39 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,3472.782,12.375,15571.39);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1188[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1188[11] = { 9303.484, 7726.429, 6275.892, 5836.425, 6220.674, 6865.016, 7645.351, 8625.1, 9676.15, 10659.2, 11492.84 };
   Double_t Graph0_fex1188[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1188[11] = { 1531.394, 808.1321, 403.6504, 347.2074, 475.553, 589.0395, 589.4101, 727.9809, 1036.644, 1382.751, 2062.112 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1188,Graph0_fy1188,Graph0_fex1188,Graph0_fey1188);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01188 = new TH1F("Graph_Graph01188","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01188->SetMinimum(4682.643);
   Graph_Graph01188->SetMaximum(14361.53);
   Graph_Graph01188->SetDirectory(nullptr);
   Graph_Graph01188->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01188->SetLineColor(ci);
   Graph_Graph01188->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01188->GetXaxis()->SetLabelFont(42);
   Graph_Graph01188->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01188->GetXaxis()->SetTitleFont(42);
   Graph_Graph01188->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01188->GetYaxis()->SetLabelFont(42);
   Graph_Graph01188->GetYaxis()->SetTitleFont(42);
   Graph_Graph01188->GetZaxis()->SetLabelFont(42);
   Graph_Graph01188->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01188->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01188);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2700668,0.9183227,0.7299332,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cE->Modified();
   cE->SetSelected(cE);
}
