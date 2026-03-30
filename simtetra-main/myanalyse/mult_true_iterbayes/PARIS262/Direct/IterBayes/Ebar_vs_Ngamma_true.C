#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:27 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1378283,3920.218,2.495682,14268.79);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1159[11] = { 1.439981, 1.53939, 1.769025, 2.011733, 2.027792, 1.731986, 1.322567, 1.005936, 0.8049998, 0.6774502, 0.5938393 };
   Double_t Graph0_fy1159[11] = { 9252.831, 7664.19, 6314.931, 5947.028, 6244.578, 6789.382, 7571.873, 8639.01, 9697.251, 10472.04, 10948.09 };
   Double_t Graph0_fex1159[11] = { 0.1613069, 0.09709317, 0.0577272, 0.05376313, 0.07491457, 0.08119265, 0.06078267, 0.05112076, 0.05297194, 0.05516676, 0.0630354 };
   Double_t Graph0_fey1159[11] = { 1601.922, 826.6489, 378.5336, 302.0488, 452.2835, 593.3532, 586.1414, 666.9369, 922.4197, 1195.854, 1595.936 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1159,Graph0_fy1159,Graph0_fex1159,Graph0_fey1159);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01159 = new TH1F("Graph_Graph01159","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3736137,2.259897);
   Graph_Graph01159->SetMinimum(4955.075);
   Graph_Graph01159->SetMaximum(13233.93);
   Graph_Graph01159->SetDirectory(nullptr);
   Graph_Graph01159->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01159->SetLineColor(ci);
   Graph_Graph01159->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01159->GetXaxis()->SetLabelFont(42);
   Graph_Graph01159->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01159->GetXaxis()->SetTitleFont(42);
   Graph_Graph01159->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01159->GetYaxis()->SetLabelFont(42);
   Graph_Graph01159->GetYaxis()->SetTitleFont(42);
   Graph_Graph01159->GetZaxis()->SetLabelFont(42);
   Graph_Graph01159->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01159->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01159);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.2583742,0.9183227,0.7416258,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEN->Modified();
   cEN->SetSelected(cEN);
}
