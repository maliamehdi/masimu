#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:59 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.19074,4325.325,2.553975,13303.99);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1093[11] = { 1.310527, 1.502625, 1.807208, 2.074422, 2.093978, 1.780609, 1.325349, 0.9625376, 0.7532603, 0.6595658, 0.6350428 };
   Double_t Graph0_fy1093[11] = { 9102.583, 7624.861, 6437.957, 6077.606, 6335.465, 6855.902, 7607.087, 8667.357, 9762.637, 10458.21, 10688.95 };
   Double_t Graph0_fex1093[11] = { 0.1353328, 0.08194732, 0.04967249, 0.04738313, 0.06612465, 0.0708417, 0.05299784, 0.04622369, 0.04682729, 0.04207608, 0.0504303 };
   Double_t Graph0_fey1093[11] = { 1436.475, 696.045, 312.4077, 255.8364, 379.4832, 492.8262, 498.0562, 616.4817, 856.2717, 915.7522, 1118.598 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1093,Graph0_fy1093,Graph0_fex1093,Graph0_fey1093);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01093 = new TH1F("Graph_Graph01093","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.4270635,2.317651);
   Graph_Graph01093->SetMinimum(5223.192);
   Graph_Graph01093->SetMaximum(12406.13);
   Graph_Graph01093->SetDirectory(nullptr);
   Graph_Graph01093->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01093->SetLineColor(ci);
   Graph_Graph01093->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01093->GetXaxis()->SetLabelFont(42);
   Graph_Graph01093->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01093->GetXaxis()->SetTitleFont(42);
   Graph_Graph01093->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01093->GetYaxis()->SetLabelFont(42);
   Graph_Graph01093->GetYaxis()->SetTitleFont(42);
   Graph_Graph01093->GetZaxis()->SetLabelFont(42);
   Graph_Graph01093->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01093->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01093);
   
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
