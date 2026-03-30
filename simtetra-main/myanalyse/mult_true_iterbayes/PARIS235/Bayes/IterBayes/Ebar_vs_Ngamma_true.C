#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:12 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.4013525,682.5972,3.612172,15632.1);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1123[11] = { 0.8087709, 1.509276, 2.345317, 2.878114, 2.779597, 2.128832, 1.323296, 0.6921342, 0.3159727, 0.1296242, 0.04887584 };
   Double_t Graph0_fy1123[11] = { 9232.782, 7821.721, 7265.154, 7209.382, 7381.875, 7569.95, 7694.715, 7784.801, 7889.3, 8021.773, 8157.347 };
   Double_t Graph0_fex1123[11] = { 0.08485251, 0.06129556, 0.04983452, 0.04377672, 0.04979079, 0.0518725, 0.04098876, 0.03202158, 0.02638541, 0.02000953, 0.01627354 };
   Double_t Graph0_fey1123[11] = { 1708.684, 607.4327, 304.9578, 221.1906, 266.6947, 365.1159, 457.261, 685.4925, 1277.001, 2419.748, 4983.167 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1123,Graph0_fy1123,Graph0_fex1123,Graph0_fey1123);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01123 = new TH1F("Graph_Graph01123","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,3.21082);
   Graph_Graph01123->SetMinimum(2177.547);
   Graph_Graph01123->SetMaximum(14137.15);
   Graph_Graph01123->SetDirectory(nullptr);
   Graph_Graph01123->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01123->SetLineColor(ci);
   Graph_Graph01123->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01123->GetXaxis()->SetLabelFont(42);
   Graph_Graph01123->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01123->GetXaxis()->SetTitleFont(42);
   Graph_Graph01123->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01123->GetYaxis()->SetLabelFont(42);
   Graph_Graph01123->GetYaxis()->SetTitleFont(42);
   Graph_Graph01123->GetZaxis()->SetLabelFont(42);
   Graph_Graph01123->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01123->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01123);
   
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
