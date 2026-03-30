#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:25 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-32.93818,-11447.47,164.2229,22178.56);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1012[11] = { 0.1126446, 0.03257409, 0.04612057, 0.03859076, 0.4264012, 1.297603, 4.135244, 7.95692, 12.09307, 25.83057, 85.65673 };
   Double_t Graph0_fy1012[11] = { 889.7517, 1972.112, 5365.548, 5869.433, 3488.028, 2285.905, 1653.694, 1553.877, 911.4387, 525.313, 170.4794 };
   Double_t Graph0_fex1012[11] = { 0.04832704, 0.1105699, 0.09518753, 0.06035616, 0.1906814, 0.4300442, 0.9045032, 2.170903, 4.902746, 14.03184, 45.706 };
   Double_t Graph0_fey1012[11] = { 441.8012, 6900.866, 11208.68, 10496.99, 1913.066, 983.9093, 593.5106, 811.3336, 613.1053, 425.14, 129.8156 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1012,Graph0_fy1012,Graph0_fex1012,Graph0_fey1012);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01012 = new TH1F("Graph_Graph01012","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-13.22207,144.5068);
   Graph_Graph01012->SetMinimum(-8084.863);
   Graph_Graph01012->SetMaximum(18815.96);
   Graph_Graph01012->SetDirectory(nullptr);
   Graph_Graph01012->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01012->SetLineColor(ci);
   Graph_Graph01012->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01012->GetXaxis()->SetLabelFont(42);
   Graph_Graph01012->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetXaxis()->SetTitleFont(42);
   Graph_Graph01012->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01012->GetYaxis()->SetLabelFont(42);
   Graph_Graph01012->GetYaxis()->SetTitleFont(42);
   Graph_Graph01012->GetZaxis()->SetLabelFont(42);
   Graph_Graph01012->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01012);
   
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
