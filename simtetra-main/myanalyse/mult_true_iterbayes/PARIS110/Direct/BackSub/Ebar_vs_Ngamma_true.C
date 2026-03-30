#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:58 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-40.80914,-12228,203.501,19115.05);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1090[11] = { 0.1187788, 0.211423, 0.04598313, 0.1041939, 0.842793, 2.796681, 4.72908, 9.422795, 10.83613, 31.2522, 110.7249 };
   Double_t Graph0_fy1090[11] = { 858.481, 950.9542, 3443.527, 4664.452, 3193.601, 2306.572, 1665.946, 1164.634, 808.528, 502.3548, 247.6182 };
   Double_t Graph0_fex1090[11] = { 0.07306519, 0.1710396, 0.1367743, 0.06735779, 0.1983732, 0.4715545, 1.051558, 2.044318, 4.293616, 13.84557, 52.05774 };
   Double_t Graph0_fey1090[11] = { 645.2437, 902.5691, 10447.68, 3468.854, 966.7386, 543.2923, 536.9187, 406.0908, 466.468, 355.9571, 172.4095 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1090,Graph0_fy1090,Graph0_fex1090,Graph0_fey1090);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01090 = new TH1F("Graph_Graph01090","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-16.37813,179.0699);
   Graph_Graph01090->SetMinimum(-9093.691);
   Graph_Graph01090->SetMaximum(15980.74);
   Graph_Graph01090->SetDirectory(nullptr);
   Graph_Graph01090->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01090->SetLineColor(ci);
   Graph_Graph01090->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01090->GetXaxis()->SetLabelFont(42);
   Graph_Graph01090->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetXaxis()->SetTitleFont(42);
   Graph_Graph01090->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01090->GetYaxis()->SetLabelFont(42);
   Graph_Graph01090->GetYaxis()->SetTitleFont(42);
   Graph_Graph01090->GetZaxis()->SetLabelFont(42);
   Graph_Graph01090->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01090->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01090);
   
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
