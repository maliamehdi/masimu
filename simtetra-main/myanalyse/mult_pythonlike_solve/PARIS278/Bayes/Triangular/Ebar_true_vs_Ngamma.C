#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:21:34 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-6.3144,-67989.66,30.28649,77031.66);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1087[11] = { 0.196073, 0.6583965, 0.02069685, 0.06231435, 0.3578708, 1.400696, 3.003345, 9.852688, 9.989129, 16.61404, 0 };
   Double_t Graph0_fy1087[11] = { 860.6813, 529.3949, 4520.999, 5175.334, 4416.441, 2645.53, 1838.074, 1012.046, 888.7772, 420.6787, 0 };
   Double_t Graph0_fex1087[11] = { 0.1096953, 0.2520902, 0.2349491, 0.08234198, 0.1503968, 0.3857188, 1.027622, 1.682466, 2.531559, 7.572298, 0 };
   Double_t Graph0_fey1087[11] = { 314.6258, 126.8505, 48340.44, 6036.413, 996.4965, 428.6123, 394.9022, 129.7685, 200.7098, 196.3881, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1087,Graph0_fy1087,Graph0_fex1087,Graph0_fey1087);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01087 = new TH1F("Graph_Graph01087","PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.654311,26.6264);
   Graph_Graph01087->SetMinimum(-53487.53);
   Graph_Graph01087->SetMaximum(62529.52);
   Graph_Graph01087->SetDirectory(nullptr);
   Graph_Graph01087->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01087->SetLineColor(ci);
   Graph_Graph01087->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01087->GetXaxis()->SetLabelFont(42);
   Graph_Graph01087->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetXaxis()->SetTitleFont(42);
   Graph_Graph01087->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01087->GetYaxis()->SetLabelFont(42);
   Graph_Graph01087->GetYaxis()->SetTitleFont(42);
   Graph_Graph01087->GetZaxis()->SetLabelFont(42);
   Graph_Graph01087->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01087->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01087);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS278 Bayes : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
