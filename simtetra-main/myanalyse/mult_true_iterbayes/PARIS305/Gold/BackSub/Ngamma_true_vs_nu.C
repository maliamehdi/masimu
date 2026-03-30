#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:45 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-24.14567,12.375,119.9437);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1202[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1202[11] = { 0.2198563, 0.3170852, 0.009021319, 0.1723119, 0.3370423, 1.465098, 5.248758, 9.49099, 12.78378, 19.94653, 52.07297 };
   Double_t Graph0_fex1202[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1202[11] = { 0.06982277, 0.1307566, 0.1397927, 0.06409996, 0.1886333, 0.5207726, 1.090664, 2.241021, 5.15236, 10.45457, 43.85585 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1202,Graph0_fy1202,Graph0_fex1202,Graph0_fey1202);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01202 = new TH1F("Graph_Graph01202","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01202->SetMinimum(-9.736731);
   Graph_Graph01202->SetMaximum(105.5348);
   Graph_Graph01202->SetDirectory(nullptr);
   Graph_Graph01202->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01202->SetLineColor(ci);
   Graph_Graph01202->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01202->GetXaxis()->SetLabelFont(42);
   Graph_Graph01202->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01202->GetXaxis()->SetTitleFont(42);
   Graph_Graph01202->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01202->GetYaxis()->SetLabelFont(42);
   Graph_Graph01202->GetYaxis()->SetTitleFont(42);
   Graph_Graph01202->GetZaxis()->SetLabelFont(42);
   Graph_Graph01202->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01202->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01202);
   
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
