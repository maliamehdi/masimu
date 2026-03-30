#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:41 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-81.64284,-62592.3,297.0111,68340.76);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1192[11] = { 5.051398, 0.5264594, 0.1506156, 0.140368, 0.396234, 2.152534, 4.413745, 12.54548, 150.1497, 34.94227, 0 };
   Double_t Graph0_fy1192[11] = { 120.246, 906.8718, 2874.229, 5879.284, 4828.84, 2523.855, 2214.977, 1349.784, 303.1404, 748.7078, 0 };
   Double_t Graph0_fex1192[11] = { 6.606205, 13.77533, 2.285351, 0.08646945, 0.2039521, 0.4690521, 1.345685, 31.07934, 83.75233, 18.4948, 0 };
   Double_t Graph0_fey1192[11] = { 200.519, 23859.57, 43644.35, 4144.257, 2910.228, 768.2504, 937.8809, 3379.043, 215.3907, 712.966, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1192,Graph0_fy1192,Graph0_fex1192,Graph0_fey1192);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01192 = new TH1F("Graph_Graph01192","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-43.77745,259.1457);
   Graph_Graph01192->SetMinimum(-49498.99);
   Graph_Graph01192->SetMaximum(55247.45);
   Graph_Graph01192->SetDirectory(nullptr);
   Graph_Graph01192->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01192->SetLineColor(ci);
   Graph_Graph01192->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01192->GetXaxis()->SetLabelFont(42);
   Graph_Graph01192->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01192->GetXaxis()->SetTitleFont(42);
   Graph_Graph01192->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01192->GetYaxis()->SetLabelFont(42);
   Graph_Graph01192->GetYaxis()->SetTitleFont(42);
   Graph_Graph01192->GetZaxis()->SetLabelFont(42);
   Graph_Graph01192->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01192->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01192);
   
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
