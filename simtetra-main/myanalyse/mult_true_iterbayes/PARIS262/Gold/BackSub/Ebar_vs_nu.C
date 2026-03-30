#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:25 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,-100614.7,12.375,114675.9);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1155[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1155[11] = { 477.7091, 254.0243, 7030.605, 4973.034, 3671.569, 2339.14, 1379.503, 2030.611, 686.473, 374.5918, 504.9262 };
   Double_t Graph0_fex1155[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1155[11] = { 205.9008, 316.405, 71763.53, 2886.327, 1440.25, 885.4395, 487.5495, 954.5474, 394.8325, 531.6891, 516.4729 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1155,Graph0_fy1155,Graph0_fex1155,Graph0_fey1155);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01155 = new TH1F("Graph_Graph01155","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01155->SetMinimum(-79085.63);
   Graph_Graph01155->SetMaximum(93146.84);
   Graph_Graph01155->SetDirectory(nullptr);
   Graph_Graph01155->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01155->SetLineColor(ci);
   Graph_Graph01155->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01155->GetXaxis()->SetLabelFont(42);
   Graph_Graph01155->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01155->GetXaxis()->SetTitleFont(42);
   Graph_Graph01155->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01155->GetYaxis()->SetLabelFont(42);
   Graph_Graph01155->GetYaxis()->SetTitleFont(42);
   Graph_Graph01155->GetZaxis()->SetLabelFont(42);
   Graph_Graph01155->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01155->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01155);
   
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
