#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_true_vs_Ngamma()
{
//=========Macro generated from canvas: cEbarVsN/Ebar vs Ngamma
//=========  (Fri Mar  6 14:17:56 2026) by ROOT version 6.34.04
   TCanvas *cEbarVsN = new TCanvas("cEbarVsN", "Ebar vs Ngamma",0,23,900,650);
   cEbarVsN->Range(-52.2883,-20673.94,260.9844,32807.1);
   cEbarVsN->SetFillColor(0);
   cEbarVsN->SetBorderMode(0);
   cEbarVsN->SetBorderSize(2);
   cEbarVsN->SetGridx();
   cEbarVsN->SetGridy();
   cEbarVsN->SetFrameBorderMode(0);
   cEbarVsN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1033[11] = { 0.187532, 0.3117265, 0.0346924, 0.1735155, 0.4798995, 1.396635, 6.192766, 6.524827, 22.8882, 24.16467, 132.1966 };
   Double_t Graph0_fy1033[11] = { 726.1996, 566.784, 6066.584, 4771.145, 3455.114, 2853.411, 1541.869, 1094.402, 2514.562, 375.2263, 549.8148 };
   Double_t Graph0_fex1033[11] = { 0.06704481, 0.1448132, 0.1108805, 0.06539294, 0.2007062, 0.4617445, 1.120354, 1.911519, 9.908999, 11.67034, 76.57569 };
   Double_t Graph0_fey1033[11] = { 132.4198, 134.1442, 17827.01, 1025.753, 687.5313, 545.2172, 247.2472, 229.035, 724.3694, 54.14771, 103.4483 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1033,Graph0_fy1033,Graph0_fex1033,Graph0_fey1033);
   gre->SetName("Graph0");
   gre->SetTitle("PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetLineWidth(2);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.1);
   
   TH1F *Graph_Graph01033 = new TH1F("Graph_Graph01033","PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)",100,-20.96103,229.6571);
   Graph_Graph01033->SetMinimum(-15325.83);
   Graph_Graph01033->SetMaximum(27459);
   Graph_Graph01033->SetDirectory(nullptr);
   Graph_Graph01033->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01033->SetLineColor(ci);
   Graph_Graph01033->GetXaxis()->SetTitle("N_{#gamma,true} per fission");
   Graph_Graph01033->GetXaxis()->SetLabelFont(42);
   Graph_Graph01033->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetXaxis()->SetTitleFont(42);
   Graph_Graph01033->GetYaxis()->SetTitle("<E>_{true} [keV]");
   Graph_Graph01033->GetYaxis()->SetLabelFont(42);
   Graph_Graph01033->GetYaxis()->SetTitleFont(42);
   Graph_Graph01033->GetZaxis()->SetLabelFont(42);
   Graph_Graph01033->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01033->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01033);
   
   gre->Draw("ap");
   
   TPaveText *pt = new TPaveText(0.15,0.9202396,0.85,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS90 Direct : <E>_{true} vs N_{#gamma,true} (E>100 keV)");
   pt->Draw();
   cEbarVsN->Modified();
   cEbarVsN->SetSelected(cEbarVsN);
}
