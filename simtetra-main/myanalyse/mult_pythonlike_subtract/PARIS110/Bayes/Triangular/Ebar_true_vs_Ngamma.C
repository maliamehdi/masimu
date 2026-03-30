#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:03:18 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.2995795,32.70842,2.696216,1002.218);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1039[11] = { 1.544213, 2.172291, 0.6778194, 0.1236354, 0.01703113, 0.002145543, 0.0002733311, 3.65701e-05, 5.673872e-06, 1.487309e-06, 9.148039e-07 };
   Double_t Graph0_fy1039[11] = { 836.3845, 819.5842, 810.8508, 804.0802, 803.8772, 792.0748, 765.6648, 691.3046, 517.635, 412.5838, 232.4857 };
   Double_t Graph0_fex1039[11] = { 0.01169752, 0.006469598, 0.002187133, 0.0006204742, 0.0001996615, 6.521897e-05, 1.899405e-05, 4.869059e-06, 1.27215e-06, 5.087331e-07, 3.824101e-07 };
   Double_t Graph0_fey1039[11] = { 4.248144, 1.741399, 2.27743, 4.511306, 11.24317, 25.23837, 46.444, 72.39012, 75.36437, 84.05481, 38.19245 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1039,Graph0_fy1039,Graph0_fex1039,Graph0_fey1039);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01039 = new TH1F("Graph_Graph01039","PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.396636);
   Graph_Graph01039->SetMinimum(129.6593);
   Graph_Graph01039->SetMaximum(905.2666);
   Graph_Graph01039->SetDirectory(nullptr);
   Graph_Graph01039->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01039->SetLineColor(ci);
   Graph_Graph01039->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01039->GetXaxis()->SetLabelFont(42);
   Graph_Graph01039->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetXaxis()->SetTitleFont(42);
   Graph_Graph01039->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01039->GetYaxis()->SetLabelFont(42);
   Graph_Graph01039->GetYaxis()->SetTitleFont(42);
   Graph_Graph01039->GetZaxis()->SetLabelFont(42);
   Graph_Graph01039->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01039->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01039);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
