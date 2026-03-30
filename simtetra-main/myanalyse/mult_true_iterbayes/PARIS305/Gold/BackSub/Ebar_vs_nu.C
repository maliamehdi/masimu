#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:45 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,-161388.1,12.375,175872.8);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1203[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1203[11] = { 460.8152, 445.5128, 7242.338, 4726.083, 3956.42, 2409.021, 1343.002, 1559.879, 942.2773, 288.0598, 423.0661 };
   Double_t Graph0_fex1203[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1203[11] = { 196.4021, 248.8739, 112420.3, 2057.271, 2591.569, 1038.09, 420.782, 913.0267, 553.4373, 229.0799, 503.8932 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1203,Graph0_fy1203,Graph0_fex1203,Graph0_fey1203);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01203 = new TH1F("Graph_Graph01203","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01203->SetMinimum(-127662);
   Graph_Graph01203->SetMaximum(142146.7);
   Graph_Graph01203->SetDirectory(nullptr);
   Graph_Graph01203->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01203->SetLineColor(ci);
   Graph_Graph01203->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01203->GetXaxis()->SetLabelFont(42);
   Graph_Graph01203->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01203->GetXaxis()->SetTitleFont(42);
   Graph_Graph01203->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01203->GetYaxis()->SetLabelFont(42);
   Graph_Graph01203->GetYaxis()->SetTitleFont(42);
   Graph_Graph01203->GetZaxis()->SetLabelFont(42);
   Graph_Graph01203->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01203->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01203);
   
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
