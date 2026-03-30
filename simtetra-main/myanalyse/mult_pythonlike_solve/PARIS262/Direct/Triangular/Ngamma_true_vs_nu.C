#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ngamma_true_vs_nu()
{
//=========Macro generated from canvas: cNgamma/Ngamma vs nu
//=========  (Fri Mar  6 14:21:06 2026) by ROOT version 6.34.04
   TCanvas *cNgamma = new TCanvas("cNgamma", "Ngamma vs nu",0,23,900,650);
   cNgamma->Range(-1.375,-67.8552,12.375,338.1455);
   cNgamma->SetFillColor(0);
   cNgamma->SetBorderMode(0);
   cNgamma->SetBorderSize(2);
   cNgamma->SetGridx();
   cNgamma->SetGridy();
   cNgamma->SetFrameBorderMode(0);
   cNgamma->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1079[11] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
   Double_t Graph0_fy1079[11] = { 0.4810858, 0.7372801, 0.06390813, 0.3347863, 1.142013, 3.478609, 8.838121, 20.47012, 27.77411, 21.73812, 162.115 };
   Double_t Graph0_fex1079[11] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t Graph0_fey1079[11] = { 0.1606685, 0.3623044, 0.2523159, 0.1452266, 0.3460739, 1.010683, 2.14351, 5.260443, 8.980987, 17.53441, 108.3638 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1079,Graph0_fy1079,Graph0_fex1079,Graph0_fey1079);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Direct : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01079 = new TH1F("Graph_Graph01079","PARIS262 Direct : N_{#gamma,true} (E>100 keV) vs #nu_{true}",100,0,11);
   Graph_Graph01079->SetMinimum(-27.25512);
   Graph_Graph01079->SetMaximum(297.5455);
   Graph_Graph01079->SetDirectory(nullptr);
   Graph_Graph01079->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01079->SetLineColor(ci);
   Graph_Graph01079->GetXaxis()->SetTitle("#nu_{true}");
   Graph_Graph01079->GetXaxis()->SetLabelFont(42);
   Graph_Graph01079->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01079->GetXaxis()->SetTitleFont(42);
   Graph_Graph01079->GetYaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01079->GetYaxis()->SetLabelFont(42);
   Graph_Graph01079->GetYaxis()->SetTitleFont(42);
   Graph_Graph01079->GetZaxis()->SetLabelFont(42);
   Graph_Graph01079->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01079->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01079);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Direct : N_{#gamma,true} (E>100 keV) vs #nu_{true}");
   pt->Draw();
   cNgamma->Modified();
   cNgamma->SetSelected(cNgamma);
}
