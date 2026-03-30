#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:43 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-18.07166,-107960.4,89.81134,121163.1);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1054[11] = { 0.2132504, 0.342724, 0.008664922, 0.09007094, 0.303188, 1.030215, 4.526679, 4.680035, 8.069815, 12.12886, 46.5839 };
   Double_t Graph0_fy1054[11] = { 723.2396, 765.1919, 6601.387, 4522.374, 3663.428, 2809.446, 1424.321, 859.1405, 1078.691, 355.242, 498.4479 };
   Double_t Graph0_fex1054[11] = { 0.06620232, 0.1346921, 0.09982695, 0.04614343, 0.1546789, 0.3993135, 0.9103979, 1.249777, 2.547295, 5.21176, 25.24694 };
   Double_t Graph0_fey1054[11] = { 284.4148, 377.2437, 76374.5, 2648.378, 2179.958, 1277.633, 357.6552, 324.9024, 544.1585, 223.8095, 404.8977 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1054,Graph0_fy1054,Graph0_fex1054,Graph0_fey1054);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01054 = new TH1F("Graph_Graph01054","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-7.283362,79.02304);
   Graph_Graph01054->SetMinimum(-85048.02);
   Graph_Graph01054->SetMaximum(98250.79);
   Graph_Graph01054->SetDirectory(nullptr);
   Graph_Graph01054->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01054->SetLineColor(ci);
   Graph_Graph01054->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01054->GetXaxis()->SetLabelFont(42);
   Graph_Graph01054->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetXaxis()->SetTitleFont(42);
   Graph_Graph01054->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01054->GetYaxis()->SetLabelFont(42);
   Graph_Graph01054->GetYaxis()->SetTitleFont(42);
   Graph_Graph01054->GetZaxis()->SetLabelFont(42);
   Graph_Graph01054->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01054->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01054);
   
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
