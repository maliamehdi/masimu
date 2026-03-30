#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:42 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,4389.747,12.375,15459.06);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1194[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1194[11] = { 9721.646, 7994.801, 6742.161, 6437.44, 6676.686, 7052.504, 7532.617, 8325.44, 9572.146, 11036.34, 12228.23 };
   Double_t Graph0_fex1194[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1194[11] = { 1099.181, 502.4179, 235.5137, 202.8073, 278.3399, 368.2764, 394.3468, 469.5036, 752.9088, 1108.303, 1385.945 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1194,Graph0_fy1194,Graph0_fex1194,Graph0_fey1194);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01194 = new TH1F("Graph_Graph01194","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01194->SetMinimum(5496.678);
   Graph_Graph01194->SetMaximum(14352.13);
   Graph_Graph01194->SetDirectory(nullptr);
   Graph_Graph01194->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01194->SetLineColor(ci);
   Graph_Graph01194->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01194->GetXaxis()->SetLabelFont(42);
   Graph_Graph01194->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01194->GetXaxis()->SetTitleFont(42);
   Graph_Graph01194->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01194->GetYaxis()->SetLabelFont(42);
   Graph_Graph01194->GetYaxis()->SetTitleFont(42);
   Graph_Graph01194->GetZaxis()->SetLabelFont(42);
   Graph_Graph01194->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01194->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01194);
   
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
