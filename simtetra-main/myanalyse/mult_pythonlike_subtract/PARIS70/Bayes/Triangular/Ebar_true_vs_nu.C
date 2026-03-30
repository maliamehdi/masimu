#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_nu()
{
//=========Macro generated from canvas: cEbar/Ebar vs nu
//=========  (Fri Mar  6 14:01:35 2026) by ROOT version 6.34.04
   TCanvas *cEbar = new TCanvas("cEbar", "Ebar vs nu",0,23,900,650);
   cEbar->Range(-1.375,-114.2341,12.375,1028.107);
   cEbar->SetFillColor(0);
   cEbar->SetBorderMode(0);
   cEbar->SetBorderSize(2);
   cEbar->SetGridx();
   cEbar->SetGridy();
   cEbar->SetFrameBorderMode(0);
   cEbar->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1014[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1014[11] = { 826.1086, 807.1261, 796.643, 791.3287, 784.4902, 771.8343, 769.7212, 658.4607, 531.7297, 188.3208, 0 };
   Double_t Graph0_fex1014[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1014[11] = { 4.684731, 1.917395, 2.323961, 4.501656, 10.91716, 25.01801, 47.42958, 74.43051, 123.4039, 73.37883, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1014,Graph0_fy1014,Graph0_fex1014,Graph0_fey1014);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Bayes : <E>_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01014 = new TH1F("Graph_Graph01014","PARIS70 Bayes : <E>_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01014->SetMinimum(0);
   Graph_Graph01014->SetMaximum(913.8726);
   Graph_Graph01014->SetDirectory(nullptr);
   Graph_Graph01014->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01014->SetLineColor(ci);
   Graph_Graph01014->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01014->GetXaxis()->SetLabelFont(42);
   Graph_Graph01014->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01014->GetXaxis()->SetTitleFont(42);
   Graph_Graph01014->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01014->GetYaxis()->SetLabelFont(42);
   Graph_Graph01014->GetYaxis()->SetTitleFont(42);
   Graph_Graph01014->GetZaxis()->SetLabelFont(42);
   Graph_Graph01014->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01014->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01014);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Bayes : <E>_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cEbar->Modified();
   cEbar->SetSelected(cEbar);
}
