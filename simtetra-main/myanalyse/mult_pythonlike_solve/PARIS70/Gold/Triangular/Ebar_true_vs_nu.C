#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_nu()
{
//=========Macro generated from canvas: cEbar/Ebar vs nu
//=========  (Fri Mar  6 14:16:50 2026) by ROOT version 6.34.04
   TCanvas *cEbar = new TCanvas("cEbar", "Ebar vs nu",0,23,900,650);
   cEbar->Range(-1.375,-2639.553,12.375,12068.93);
   cEbar->SetFillColor(0);
   cEbar->SetBorderMode(0);
   cEbar->SetBorderSize(2);
   cEbar->SetGridx();
   cEbar->SetGridy();
   cEbar->SetFrameBorderMode(0);
   cEbar->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1017[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1017[11] = { 714.3485, 422.5996, 1381.514, 5769.866, 3323.93, 2216.074, 1693.075, 1211.681, 852.2751, 242.1152, 0 };
   Double_t Graph0_fex1017[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1017[11] = { 171.8939, 144.0655, 1569.654, 3847.646, 488.4658, 315.5457, 358.4974, 267.8199, 279.5984, 85.81424, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1017,Graph0_fy1017,Graph0_fex1017,Graph0_fey1017);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS70 Gold : <E>_{true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01017 = new TH1F("Graph_Graph01017","PARIS70 Gold : <E>_{true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01017->SetMinimum(-1168.705);
   Graph_Graph01017->SetMaximum(10598.08);
   Graph_Graph01017->SetDirectory(nullptr);
   Graph_Graph01017->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01017->SetLineColor(ci);
   Graph_Graph01017->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01017->GetXaxis()->SetLabelFont(42);
   Graph_Graph01017->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01017->GetXaxis()->SetTitleFont(42);
   Graph_Graph01017->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01017->GetYaxis()->SetLabelFont(42);
   Graph_Graph01017->GetYaxis()->SetTitleFont(42);
   Graph_Graph01017->GetZaxis()->SetLabelFont(42);
   Graph_Graph01017->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01017->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01017);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9221566,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS70 Gold : <E>_{true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cEbar->Modified();
   cEbar->SetSelected(cEbar);
}
