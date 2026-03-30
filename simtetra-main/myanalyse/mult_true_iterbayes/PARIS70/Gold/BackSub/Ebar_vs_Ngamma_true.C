#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:35 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-5.185637,-3858.214,25.54004,13669.31);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1036[11] = { 0.2194316, 0.311501, 0.1108769, 0.08176671, 0.5327814, 2.128198, 6.587289, 7.801164, 14.69316, 12.45562, 0 };
   Double_t Graph0_fy1036[11] = { 714.3485, 422.5996, 1381.514, 5769.866, 3323.93, 2216.074, 1693.075, 1211.681, 852.2751, 242.1152, 0 };
   Double_t Graph0_fex1036[11] = { 0.09517409, 0.19314, 0.1755669, 0.06294575, 0.1826602, 0.507952, 1.176505, 1.972065, 4.683951, 7.96348, 0 };
   Double_t Graph0_fey1036[11] = { 369.9475, 407.9127, 2318.474, 4978.192, 1406.236, 677.7607, 548.5848, 531.6873, 518.9232, 225.1057, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1036,Graph0_fy1036,Graph0_fex1036,Graph0_fey1036);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01036 = new TH1F("Graph_Graph01036","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.113069,22.46748);
   Graph_Graph01036->SetMinimum(-2105.461);
   Graph_Graph01036->SetMaximum(11916.56);
   Graph_Graph01036->SetDirectory(nullptr);
   Graph_Graph01036->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01036->SetLineColor(ci);
   Graph_Graph01036->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01036->GetXaxis()->SetLabelFont(42);
   Graph_Graph01036->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01036->GetXaxis()->SetTitleFont(42);
   Graph_Graph01036->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01036->GetYaxis()->SetLabelFont(42);
   Graph_Graph01036->GetYaxis()->SetTitleFont(42);
   Graph_Graph01036->GetZaxis()->SetLabelFont(42);
   Graph_Graph01036->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01036->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01036);
   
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
