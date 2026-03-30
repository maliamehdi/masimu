#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:24 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.321115,3891.632,2.890035,16455.42);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1153[11] = { 1.677401, 1.88252, 2.131292, 2.302223, 2.184946, 1.737616, 1.184135, 0.7503254, 0.4827188, 0.3356655, 0.2558581 };
   Double_t Graph0_fy1153[11] = { 10108.7, 8283.884, 6768.948, 6253.847, 6459.767, 6869.514, 7345.304, 8043.613, 9038.773, 10165.7, 11142.39 };
   Double_t Graph0_fex1153[11] = { 0.1504737, 0.0900703, 0.05271092, 0.05163774, 0.06933294, 0.07134127, 0.0519325, 0.04334081, 0.04496105, 0.04743341, 0.05259065 };
   Double_t Graph0_fey1153[11] = { 1365.018, 664.3025, 304.5552, 268.2502, 406.11, 542.9308, 580.0364, 770.4029, 1312.935, 2108.88, 3219.06 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1153,Graph0_fy1153,Graph0_fex1153,Graph0_fey1153);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01153 = new TH1F("Graph_Graph01153","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.56892);
   Graph_Graph01153->SetMinimum(5148.011);
   Graph_Graph01153->SetMaximum(15199.04);
   Graph_Graph01153->SetDirectory(nullptr);
   Graph_Graph01153->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01153->SetLineColor(ci);
   Graph_Graph01153->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01153->GetXaxis()->SetLabelFont(42);
   Graph_Graph01153->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01153->GetXaxis()->SetTitleFont(42);
   Graph_Graph01153->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01153->GetYaxis()->SetLabelFont(42);
   Graph_Graph01153->GetYaxis()->SetTitleFont(42);
   Graph_Graph01153->GetZaxis()->SetLabelFont(42);
   Graph_Graph01153->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01153->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01153);
   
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
