#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:29 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1365558,3904.871,2.498507,14291.69);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1165[11] = { 1.439189, 1.539379, 1.769985, 2.013305, 2.029259, 1.732789, 1.322572, 1.005321, 0.8040159, 0.6762856, 0.5925987 };
   Double_t Graph0_fy1165[11] = { 9257.864, 7664.243, 6311.563, 5942.465, 6240.137, 6786.283, 7571.841, 8644.23, 9708.994, 10489.9, 10970.8 };
   Double_t Graph0_fex1165[11] = { 0.1631725, 0.09821941, 0.05803856, 0.05460168, 0.07558984, 0.08144156, 0.0615407, 0.05191067, 0.05267961, 0.05427898, 0.0623843 };
   Double_t Graph0_fey1165[11] = { 1619.947, 835.1993, 379.3097, 306.4573, 455.1474, 593.1691, 591.3829, 675.1585, 916.1176, 1180.796, 1589.759 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1165,Graph0_fy1165,Graph0_fex1165,Graph0_fey1165);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01165 = new TH1F("Graph_Graph01165","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3727509,2.262312);
   Graph_Graph01165->SetMinimum(4943.553);
   Graph_Graph01165->SetMaximum(13253.01);
   Graph_Graph01165->SetDirectory(nullptr);
   Graph_Graph01165->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01165->SetLineColor(ci);
   Graph_Graph01165->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01165->GetXaxis()->SetLabelFont(42);
   Graph_Graph01165->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01165->GetXaxis()->SetTitleFont(42);
   Graph_Graph01165->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01165->GetYaxis()->SetLabelFont(42);
   Graph_Graph01165->GetYaxis()->SetTitleFont(42);
   Graph_Graph01165->GetZaxis()->SetLabelFont(42);
   Graph_Graph01165->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01165->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01165);
   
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
