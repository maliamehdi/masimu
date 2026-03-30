#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_nu()
{
//=========Macro generated from canvas: cE/Ebar vs nu
//=========  (Tue Mar  3 16:18:44 2026) by ROOT version 6.34.04
   TCanvas *cE = new TCanvas("cE", "Ebar vs nu",2560,703,900,650);
   cE->Range(-1.375,4320.92,12.375,15074.18);
   cE->SetFillColor(0);
   cE->SetBorderMode(0);
   cE->SetBorderSize(2);
   cE->SetFrameBorderMode(0);
   cE->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1200[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1200[11] = { 9708.229, 8106.36, 6780.297, 6329.883, 6488.951, 6867.022, 7397.353, 8254.173, 9470.937, 10711.68, 11634.99 };
   Double_t Graph0_fex1200[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1200[11] = { 1133.097, 551.1013, 249.9931, 216.7522, 330.5521, 446.629, 477.8966, 597.9443, 936.5407, 1295.668, 1646.983 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1200,Graph0_fy1200,Graph0_fex1200,Graph0_fey1200);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01200 = new TH1F("Graph_Graph01200","#LT E #GT_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01200->SetMinimum(5396.247);
   Graph_Graph01200->SetMaximum(13998.86);
   Graph_Graph01200->SetDirectory(nullptr);
   Graph_Graph01200->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01200->SetLineColor(ci);
   Graph_Graph01200->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01200->GetXaxis()->SetLabelFont(42);
   Graph_Graph01200->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01200->GetXaxis()->SetTitleFont(42);
   Graph_Graph01200->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01200->GetYaxis()->SetLabelFont(42);
   Graph_Graph01200->GetYaxis()->SetTitleFont(42);
   Graph_Graph01200->GetZaxis()->SetLabelFont(42);
   Graph_Graph01200->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01200->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01200);
   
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
