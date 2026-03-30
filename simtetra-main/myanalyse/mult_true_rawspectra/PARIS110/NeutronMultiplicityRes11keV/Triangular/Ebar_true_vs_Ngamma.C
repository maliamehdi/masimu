#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 17:16:17 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-34849.36,81.57147,313644.3,706.3133);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1012[11] = { 180288.3, 253361.6, 78965.23, 14405.54, 1981.783, 249.3892, 31.39327, 4.112901, 0.6913311, 0.1791226, 0.09547423 };
   Double_t Graph0_fy1012[11] = { 601.472, 588.4846, 581.9943, 576.5072, 577.8996, 572.7423, 561.0224, 526.2002, 407.8637, 370.6612, 227.2074 };
   Double_t Graph0_fex1012[11] = { 138.0788, 88.32685, 46.51031, 19.69977, 7.299853, 2.582836, 0.9138613, 0.3278455, 0.1294141, 0.06519392, 0.04334845 };
   Double_t Graph0_fey1012[11] = { 0.7176611, 0.3257064, 0.542784, 1.239704, 3.402102, 9.795092, 24.78944, 50.11938, 67.32911, 92.36311, 41.51234 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1012,Graph0_fy1012,Graph0_fex1012,Graph0_fey1012);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS110 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01012 = new TH1F("Graph_Graph01012","PARIS110 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,278794.9);
   Graph_Graph01012->SetMinimum(144.0457);
   Graph_Graph01012->SetMaximum(643.8391);
   Graph_Graph01012->SetDirectory(nullptr);
   Graph_Graph01012->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01012->SetLineColor(ci);
   Graph_Graph01012->GetXaxis()->SetTitle("N_{#gamma,true} (arb.)");
   Graph_Graph01012->GetXaxis()->SetLabelFont(42);
   Graph_Graph01012->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetXaxis()->SetTitleFont(42);
   Graph_Graph01012->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01012->GetYaxis()->SetLabelFont(42);
   Graph_Graph01012->GetYaxis()->SetTitleFont(42);
   Graph_Graph01012->GetZaxis()->SetLabelFont(42);
   Graph_Graph01012->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01012->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01012);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9144888,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS110 NeutronMultiplicityRes11keV : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
