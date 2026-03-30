#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:47 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.2271258,4055.268,2.486908,13757.89);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1063[11] = { 1.395702, 1.524862, 1.767715, 2.018226, 2.044777, 1.742987, 1.305625, 0.9615, 0.7672653, 0.6858873, 0.6554117 };
   Double_t Graph0_fy1063[11] = { 8943.203, 7496.716, 6266.867, 5929.214, 6248.735, 6825.182, 7631.604, 8724.965, 9836.221, 10600.86, 10986.16 };
   Double_t Graph0_fex1063[11] = { 0.1364419, 0.08333865, 0.05049186, 0.04786856, 0.06550121, 0.07015483, 0.05350384, 0.04818361, 0.04985776, 0.04796351, 0.05165543 };
   Double_t Graph0_fey1063[11] = { 1313.331, 672.5685, 312.3801, 256.8421, 370.4652, 480.6084, 498.0358, 637.8235, 886.1871, 999.0804, 1154.63 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1063,Graph0_fy1063,Graph0_fex1063,Graph0_fey1063);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01063 = new TH1F("Graph_Graph01063","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.4531041,2.26093);
   Graph_Graph01063->SetMinimum(5025.53);
   Graph_Graph01063->SetMaximum(12787.63);
   Graph_Graph01063->SetDirectory(nullptr);
   Graph_Graph01063->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01063->SetLineColor(ci);
   Graph_Graph01063->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01063->GetXaxis()->SetLabelFont(42);
   Graph_Graph01063->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetXaxis()->SetTitleFont(42);
   Graph_Graph01063->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01063->GetYaxis()->SetLabelFont(42);
   Graph_Graph01063->GetYaxis()->SetTitleFont(42);
   Graph_Graph01063->GetZaxis()->SetLabelFont(42);
   Graph_Graph01063->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01063->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01063);
   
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
