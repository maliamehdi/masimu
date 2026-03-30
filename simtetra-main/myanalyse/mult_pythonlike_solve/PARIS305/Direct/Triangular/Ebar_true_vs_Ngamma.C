#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:22:48 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-23.99949,-2612.562,119.4822,7934.094);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1105[11] = { 0.1764003, 0.0478009, 0.06800799, 0.1804562, 0.4306385, 1.493854, 5.43018, 9.712142, 12.78544, 19.94692, 52.07297 };
   Double_t Graph0_fy1105[11] = { 661.0874, 1006.194, 2856.477, 4699.142, 3806.518, 2329.391, 1361.64, 1551.631, 942.2774, 288.0562, 423.0661 };
   Double_t Graph0_fex1105[11] = { 0.05858071, 0.1336816, 0.09301067, 0.06408545, 0.1934484, 0.5130972, 1.089108, 2.400694, 5.103628, 10.96223, 43.4956 };
   Double_t Graph0_fey1105[11] = { 117.3927, 1860.98, 3319.841, 772.8677, 885.7294, 530.5735, 211.433, 655.8771, 139.7328, 87.20825, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1105,Graph0_fy1105,Graph0_fex1105,Graph0_fey1105);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01105 = new TH1F("Graph_Graph01105","PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.651326,105.134);
   Graph_Graph01105->SetMinimum(-1557.896);
   Graph_Graph01105->SetMaximum(6879.428);
   Graph_Graph01105->SetDirectory(nullptr);
   Graph_Graph01105->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01105->SetLineColor(ci);
   Graph_Graph01105->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01105->GetXaxis()->SetLabelFont(42);
   Graph_Graph01105->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetXaxis()->SetTitleFont(42);
   Graph_Graph01105->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01105->GetYaxis()->SetLabelFont(42);
   Graph_Graph01105->GetYaxis()->SetTitleFont(42);
   Graph_Graph01105->GetZaxis()->SetLabelFont(42);
   Graph_Graph01105->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01105->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01105);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
