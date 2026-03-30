#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:06:40 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-1.134326,90.10203,10.20894,1354.519);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1084[11] = { 5.747846, 8.130572, 2.544395, 0.4628096, 0.06395907, 0.008318263, 0.000978673, 0.0001634565, 2.782548e-05, 3.298789e-06, 2.12798e-06 };
   Double_t Graph0_fy1084[11] = { 545.8858, 529.2444, 522.9643, 520.8097, 509.9996, 517.1129, 569.8308, 915.2359, 428.4276, 492.9058, 504.9263 };
   Double_t Graph0_fex1084[11] = { 0.202797, 0.119072, 0.02985932, 0.005921277, 0.001004287, 0.0002290461, 6.786345e-05, 2.673708e-05, 8.772207e-06, 1.741108e-06, 1.522665e-06 };
   Double_t Graph0_fey1084[11] = { 16.16863, 6.509292, 5.506545, 7.126488, 11.60065, 24.14138, 64.83646, 228.5468, 127.5895, 66.29988, 115.9001 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1084,Graph0_fy1084,Graph0_fex1084,Graph0_fey1084);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01084 = new TH1F("Graph_Graph01084","PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,9.074609);
   Graph_Graph01084->SetMinimum(216.5437);
   Graph_Graph01084->SetMaximum(1228.077);
   Graph_Graph01084->SetDirectory(nullptr);
   Graph_Graph01084->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01084->SetLineColor(ci);
   Graph_Graph01084->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01084->GetXaxis()->SetLabelFont(42);
   Graph_Graph01084->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetXaxis()->SetTitleFont(42);
   Graph_Graph01084->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01084->GetYaxis()->SetLabelFont(42);
   Graph_Graph01084->GetYaxis()->SetTitleFont(42);
   Graph_Graph01084->GetZaxis()->SetLabelFont(42);
   Graph_Graph01084->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01084->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01084);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
