#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:06:28 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.6336903,44.01716,5.703212,2167.077);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1081[11] = { 3.270186, 4.589408, 1.431269, 0.2606383, 0.03554665, 0.004543403, 0.000565675, 9.365222e-05, 1.61914e-05, 3.298789e-06, 2.12798e-06 };
   Double_t Graph0_fy1081[11] = { 882.4349, 859.147, 850.6013, 845.9153, 836.3651, 862.2687, 911.6228, 1521.621, 663.2034, 492.9058, 504.9263 };
   Double_t Graph0_fex1081[11] = { 0.03505471, 0.01924845, 0.005988973, 0.001537058, 0.0004375461, 0.0001404648, 4.350995e-05, 1.69659e-05, 4.629353e-06, 1.796268e-06, 1.330084e-06 };
   Double_t Graph0_fey1081[11] = { 7.944588, 3.35116, 4.225781, 7.776254, 15.97351, 36.01062, 92.31521, 291.613, 115.0255, 68.30682, 107.0658 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1081,Graph0_fy1081,Graph0_fex1081,Graph0_fey1081);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS262 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01081 = new TH1F("Graph_Graph01081","PARIS262 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,5.069522);
   Graph_Graph01081->SetMinimum(256.3232);
   Graph_Graph01081->SetMaximum(1954.771);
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
