#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cN/Ngamma vs nu
//=========  (Tue Mar  3 16:18:41 2026) by ROOT version 6.34.04
   TCanvas *cN = new TCanvas("cN", "Ngamma vs nu",2560,703,900,650);
   cN->Range(-1.375,-0.323142,12.375,3.019518);
   cN->SetFillColor(0);
   cN->SetBorderMode(0);
   cN->SetBorderSize(2);
   cN->SetFrameBorderMode(0);
   cN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1193[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1193[11] = { 1.395877, 1.689803, 2.093179, 2.421559, 2.371857, 1.888239, 1.260312, 0.7672309, 0.4735094, 0.3242414, 0.255516 };
   Double_t Graph0_fex1193[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1193[11] = { 0.1051416, 0.06387618, 0.04103816, 0.04084941, 0.05226058, 0.0538767, 0.03860502, 0.02759541, 0.02519814, 0.02330794, 0.02154793 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1193,Graph0_fy1193,Graph0_fex1193,Graph0_fey1193);
   gre->SetName("Graph0");
   gre->SetTitle("N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01193 = new TH1F("Graph_Graph01193","N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01193->SetMinimum(0.01112405);
   Graph_Graph01193->SetMaximum(2.685252);
   Graph_Graph01193->SetDirectory(nullptr);
   Graph_Graph01193->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01193->SetLineColor(ci);
   Graph_Graph01193->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01193->GetXaxis()->SetLabelFont(42);
   Graph_Graph01193->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01193->GetXaxis()->SetTitleFont(42);
   Graph_Graph01193->GetYaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01193->GetYaxis()->SetLabelFont(42);
   Graph_Graph01193->GetYaxis()->SetTitleFont(42);
   Graph_Graph01193->GetZaxis()->SetLabelFont(42);
   Graph_Graph01193->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01193->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01193);
   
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
