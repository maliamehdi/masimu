#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:40 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-5.27813,-41680.11,25.56384,53739.44);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1048[11] = { 0.2137469, 0.4172713, 0.03245758, 0.1063293, 0.5655925, 1.944027, 6.402926, 8.050129, 15.13968, 12.45561, 0 };
   Double_t Graph0_fy1048[11] = { 823.7548, 492.1721, 6029.664, 5353.589, 3268.765, 2291.014, 1747.566, 1205.52, 837.0811, 242.1153, 0 };
   Double_t Graph0_fex1048[11] = { 0.08644391, 0.2045561, 0.1702594, 0.07583781, 0.1800542, 0.5028828, 1.189411, 1.992223, 4.756852, 7.967901, 0 };
   Double_t Graph0_fey1048[11] = { 398.5681, 353.8087, 31806.51, 4311.844, 1307.465, 762.5043, 584.2383, 513.9582, 526.4117, 237.5443, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1048,Graph0_fy1048,Graph0_fex1048,Graph0_fey1048);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01048 = new TH1F("Graph_Graph01048","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.193933,22.47964);
   Graph_Graph01048->SetMinimum(-32138.15);
   Graph_Graph01048->SetMaximum(44197.48);
   Graph_Graph01048->SetDirectory(nullptr);
   Graph_Graph01048->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01048->SetLineColor(ci);
   Graph_Graph01048->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01048->GetXaxis()->SetLabelFont(42);
   Graph_Graph01048->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01048->GetXaxis()->SetTitleFont(42);
   Graph_Graph01048->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01048->GetYaxis()->SetLabelFont(42);
   Graph_Graph01048->GetYaxis()->SetTitleFont(42);
   Graph_Graph01048->GetZaxis()->SetLabelFont(42);
   Graph_Graph01048->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01048->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01048);
   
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
