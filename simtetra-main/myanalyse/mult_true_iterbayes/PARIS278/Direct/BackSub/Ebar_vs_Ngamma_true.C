#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:38 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-13.27187,-3999.599,66.02587,13065.37);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1186[11] = { 0.1616993, 0.5264594, 0.1506156, 0.140368, 0.396234, 2.152534, 4.413745, 12.54548, 22.28224, 34.94227, 0 };
   Double_t Graph0_fy1186[11] = { 890.6935, 906.8718, 2874.229, 5879.284, 4828.84, 2523.855, 2214.977, 1349.784, 1498.895, 748.7078, 0 };
   Double_t Graph0_fex1186[11] = { 0.10931, 0.2827504, 0.2061936, 0.09070901, 0.1960116, 0.4684469, 1.342073, 2.635243, 7.588735, 17.86731, 0 };
   Double_t Graph0_fey1186[11] = { 691.6404, 554.045, 4029.665, 4341.928, 2823.102, 761.1421, 938.2965, 497.1167, 950.1358, 675.8589, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1186,Graph0_fy1186,Graph0_fex1186,Graph0_fey1186);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01186 = new TH1F("Graph_Graph01186","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-5.342094,58.09609);
   Graph_Graph01186->SetMinimum(-2293.101);
   Graph_Graph01186->SetMaximum(11358.88);
   Graph_Graph01186->SetDirectory(nullptr);
   Graph_Graph01186->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01186->SetLineColor(ci);
   Graph_Graph01186->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01186->GetXaxis()->SetLabelFont(42);
   Graph_Graph01186->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01186->GetXaxis()->SetTitleFont(42);
   Graph_Graph01186->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01186->GetYaxis()->SetLabelFont(42);
   Graph_Graph01186->GetYaxis()->SetTitleFont(42);
   Graph_Graph01186->GetZaxis()->SetLabelFont(42);
   Graph_Graph01186->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01186->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01186);
   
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
