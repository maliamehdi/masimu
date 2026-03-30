#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:01 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.09736832,4023.771,2.875979,15567.82);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1099[11] = { 1.33497, 1.707943, 2.09652, 2.331822, 2.232955, 1.787072, 1.234357, 0.8124851, 0.5751575, 0.4749014, 0.4418869 };
   Double_t Graph0_fy1099[11] = { 9598.937, 7928.073, 6663.539, 6192.826, 6345.749, 6792.464, 7543.187, 8831.673, 10432.59, 11582.45, 12024.88 };
   Double_t Graph0_fex1099[11] = { 0.1194978, 0.07212855, 0.04988871, 0.04859891, 0.05800271, 0.05835786, 0.04249412, 0.03460498, 0.03275111, 0.03335079, 0.04369726 };
   Double_t Graph0_fey1099[11] = { 1294.8, 559.3074, 285.625, 245.0461, 321.0789, 415.6544, 441.0709, 606.4632, 918.8206, 1162.058, 1618.938 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1099,Graph0_fy1099,Graph0_fex1099,Graph0_fey1099);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01099 = new TH1F("Graph_Graph01099","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.1999665,2.578645);
   Graph_Graph01099->SetMinimum(5178.176);
   Graph_Graph01099->SetMaximum(14413.42);
   Graph_Graph01099->SetDirectory(nullptr);
   Graph_Graph01099->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01099->SetLineColor(ci);
   Graph_Graph01099->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01099->GetXaxis()->SetLabelFont(42);
   Graph_Graph01099->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01099->GetXaxis()->SetTitleFont(42);
   Graph_Graph01099->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01099->GetYaxis()->SetLabelFont(42);
   Graph_Graph01099->GetYaxis()->SetTitleFont(42);
   Graph_Graph01099->GetZaxis()->SetLabelFont(42);
   Graph_Graph01099->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01099->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01099);
   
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
