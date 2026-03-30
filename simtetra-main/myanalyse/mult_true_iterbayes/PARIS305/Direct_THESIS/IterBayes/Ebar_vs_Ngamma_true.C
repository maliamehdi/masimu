#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:49 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.0998035,4151.516,2.541343,13981.33);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1213[11] = { 1.391407, 1.576726, 1.833863, 2.059095, 2.069936, 1.784192, 1.351778, 0.9775779, 0.7386901, 0.6109203, 0.5471387 };
   Double_t Graph0_fy1213[11] = { 9092.913, 7643.226, 6428.294, 6039.532, 6317.069, 6885.804, 7652.403, 8669.016, 9796.629, 10713.46, 11259.28 };
   Double_t Graph0_fex1213[11] = { 0.1355163, 0.08121274, 0.04913104, 0.04720339, 0.06448376, 0.068871, 0.05156673, 0.04227876, 0.04175022, 0.03991115, 0.04041195 };
   Double_t Graph0_fey1213[11] = { 1327.613, 643.5593, 297.9684, 249.7127, 364.8805, 468.321, 467.2023, 543.8959, 763.5071, 933.9804, 1083.753 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1213,Graph0_fy1213,Graph0_fex1213,Graph0_fey1213);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01213 = new TH1F("Graph_Graph01213","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3439575,2.297189);
   Graph_Graph01213->SetMinimum(5134.498);
   Graph_Graph01213->SetMaximum(12998.35);
   Graph_Graph01213->SetDirectory(nullptr);
   Graph_Graph01213->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01213->SetLineColor(ci);
   Graph_Graph01213->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01213->GetXaxis()->SetLabelFont(42);
   Graph_Graph01213->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01213->GetXaxis()->SetTitleFont(42);
   Graph_Graph01213->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01213->GetYaxis()->SetLabelFont(42);
   Graph_Graph01213->GetYaxis()->SetTitleFont(42);
   Graph_Graph01213->GetZaxis()->SetLabelFont(42);
   Graph_Graph01213->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01213->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01213);
   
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
