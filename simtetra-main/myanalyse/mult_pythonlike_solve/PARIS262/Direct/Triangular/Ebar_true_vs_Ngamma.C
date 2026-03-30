#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:21:13 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-67.8552,-26345.57,338.1455,38298.72);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1081[11] = { 0.4810858, 0.7372801, 0.06390813, 0.3347863, 1.142013, 3.478609, 8.838121, 20.47012, 27.77411, 21.73812, 162.115 };
   Double_t Graph0_fy1081[11] = { 586.3654, 808.0007, 5976.571, 4694.834, 3653.477, 2304.033, 1453.539, 1993.794, 694.4921, 375.7436, 504.9263 };
   Double_t Graph0_fex1081[11] = { 0.1606685, 0.3623044, 0.2523159, 0.1452266, 0.3460739, 1.010683, 2.14351, 5.260443, 8.980987, 17.53441, 108.3638 };
   Double_t Graph0_fey1081[11] = { 92.24162, 193.9466, 21548.1, 1101.601, 477.6232, 420.9112, 277.2734, 371.8464, 131.5959, 111.8726, 113.9275 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1081,Graph0_fy1081,Graph0_fex1081,Graph0_fey1081);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01081 = new TH1F("Graph_Graph01081","PARIS262 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-27.25512,297.5455);
   Graph_Graph01081->SetMinimum(-19881.14);
   Graph_Graph01081->SetMaximum(31834.29);
   Graph_Graph01081->SetDirectory(nullptr);
   Graph_Graph01081->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01081->SetLineColor(ci);
   Graph_Graph01081->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01081->GetXaxis()->SetLabelFont(42);
   Graph_Graph01081->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01081->GetXaxis()->SetTitleFont(42);
   Graph_Graph01081->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01081->GetYaxis()->SetLabelFont(42);
   Graph_Graph01081->GetYaxis()->SetTitleFont(42);
   Graph_Graph01081->GetZaxis()->SetLabelFont(42);
   Graph_Graph01081->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01081->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01081);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS262 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
