#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:42 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.323142,4389.747,3.019518,15459.06);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1195[11] = { 1.395877, 1.689803, 2.093179, 2.421559, 2.371857, 1.888239, 1.260312, 0.7672309, 0.4735094, 0.3242414, 0.255516 };
   Double_t Graph0_fy1195[11] = { 9721.646, 7994.801, 6742.161, 6437.44, 6676.686, 7052.504, 7532.617, 8325.44, 9572.146, 11036.34, 12228.23 };
   Double_t Graph0_fex1195[11] = { 0.1051416, 0.06387618, 0.04103816, 0.04084941, 0.05226058, 0.0538767, 0.03860502, 0.02759541, 0.02519814, 0.02330794, 0.02154793 };
   Double_t Graph0_fey1195[11] = { 1099.181, 502.4179, 235.5137, 202.8073, 278.3399, 368.2764, 394.3468, 469.5036, 752.9088, 1108.303, 1385.945 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1195,Graph0_fy1195,Graph0_fex1195,Graph0_fey1195);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01195 = new TH1F("Graph_Graph01195","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.01112405,2.685252);
   Graph_Graph01195->SetMinimum(5496.678);
   Graph_Graph01195->SetMaximum(14352.13);
   Graph_Graph01195->SetDirectory(nullptr);
   Graph_Graph01195->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01195->SetLineColor(ci);
   Graph_Graph01195->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01195->GetXaxis()->SetLabelFont(42);
   Graph_Graph01195->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01195->GetXaxis()->SetTitleFont(42);
   Graph_Graph01195->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01195->GetYaxis()->SetLabelFont(42);
   Graph_Graph01195->GetYaxis()->SetTitleFont(42);
   Graph_Graph01195->GetZaxis()->SetLabelFont(42);
   Graph_Graph01195->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01195->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01195);
   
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
