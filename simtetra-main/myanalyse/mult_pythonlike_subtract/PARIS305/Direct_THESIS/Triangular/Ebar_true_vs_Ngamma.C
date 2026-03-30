#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:08:24 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-0.258263,-233.23,2.324366,2367.741);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1108[11] = { 1.330058, 1.873138, 0.5849447, 0.1063166, 0.0147291, 0.001870196, 0.0002422797, 3.427973e-05, 7.097725e-06, 1.607703e-06, 6.835286e-07 };
   Double_t Graph0_fy1108[11] = { 826.4915, 806.7324, 798.2707, 792.4006, 799.7634, 826.303, 863.8132, 1378.916, 863.8209, 288.0562, 423.0661 };
   Double_t Graph0_fex1108[11] = { 0.008988362, 0.005138034, 0.001897916, 0.0006363711, 0.0002141811, 6.874759e-05, 2.144358e-05, 7.172712e-06, 2.666998e-06, 8.951092e-07, 6.372317e-07 };
   Double_t Graph0_fey1108[11] = { 6.568024, 2.929656, 4.191237, 8.095804, 17.96109, 41.04381, 91.40786, 555.3296, 139.855, 87.79103, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1108,Graph0_fy1108,Graph0_fex1108,Graph0_fey1108);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS305 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01108 = new TH1F("Graph_Graph01108","PARIS305 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.066103);
   Graph_Graph01108->SetMinimum(26.8671);
   Graph_Graph01108->SetMaximum(2107.644);
   Graph_Graph01108->SetDirectory(nullptr);
   Graph_Graph01108->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01108->SetLineColor(ci);
   Graph_Graph01108->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01108->GetXaxis()->SetLabelFont(42);
   Graph_Graph01108->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01108->GetXaxis()->SetTitleFont(42);
   Graph_Graph01108->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01108->GetYaxis()->SetLabelFont(42);
   Graph_Graph01108->GetYaxis()->SetTitleFont(42);
   Graph_Graph01108->GetZaxis()->SetLabelFont(42);
   Graph_Graph01108->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01108->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01108);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9164058,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS305 Direct_THESIS : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
