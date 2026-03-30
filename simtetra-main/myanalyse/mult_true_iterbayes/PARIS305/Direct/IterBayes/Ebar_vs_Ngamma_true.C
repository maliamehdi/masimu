#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:47 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.09902847,4152.935,2.541025,14000.05);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1207[11] = { 1.391407, 1.576726, 1.833863, 2.059095, 2.069936, 1.784192, 1.351778, 0.9775779, 0.7386901, 0.6109203, 0.5471387 };
   Double_t Graph0_fy1207[11] = { 9092.913, 7643.226, 6428.294, 6039.532, 6317.069, 6885.804, 7652.403, 8669.016, 9796.629, 10713.46, 11259.28 };
   Double_t Graph0_fex1207[11] = { 0.1338795, 0.08077997, 0.04939134, 0.04642485, 0.06408924, 0.06899314, 0.05153541, 0.0419395, 0.04129502, 0.03993909, 0.04111088 };
   Double_t Graph0_fey1207[11] = { 1311.122, 639.5592, 299.799, 245.4102, 362.899, 469.2643, 466.725, 539.1328, 755.3604, 933.5965, 1099.59 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1207,Graph0_fy1207,Graph0_fex1207,Graph0_fey1207);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01207 = new TH1F("Graph_Graph01207","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3432281,2.296825);
   Graph_Graph01207->SetMinimum(5137.647);
   Graph_Graph01207->SetMaximum(13015.34);
   Graph_Graph01207->SetDirectory(nullptr);
   Graph_Graph01207->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01207->SetLineColor(ci);
   Graph_Graph01207->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01207->GetXaxis()->SetLabelFont(42);
   Graph_Graph01207->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01207->GetXaxis()->SetTitleFont(42);
   Graph_Graph01207->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01207->GetYaxis()->SetLabelFont(42);
   Graph_Graph01207->GetYaxis()->SetTitleFont(42);
   Graph_Graph01207->GetZaxis()->SetLabelFont(42);
   Graph_Graph01207->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01207->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01207);
   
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
