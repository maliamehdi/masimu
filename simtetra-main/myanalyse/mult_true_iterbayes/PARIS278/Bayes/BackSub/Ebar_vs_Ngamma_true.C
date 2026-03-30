#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:33 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-27.04414,-150251.9,40.39894,159293.9);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1174[11] = { 1.908335, 0.6583965, 0.02069685, 0.06231435, 0.3578708, 1.400696, 3.003345, 15.80241, 9.989129, 16.61404, 0 };
   Double_t Graph0_fy1174[11] = { 173.462, 529.3949, 4520.999, 5175.334, 4416.441, 2645.53, 1838.074, 666.6842, 888.7772, 420.6787, 0 };
   Double_t Graph0_fex1174[11] = { 0.3655366, 0.8686114, 0.471868, 0.2876011, 0.4999992, 2.638088, 18.80698, 13.35601, 2.495086, 7.409871, 0 };
   Double_t Graph0_fey1174[11] = { 47.24031, 729.5707, 103181.9, 23976.54, 6254.105, 5009.315, 11532.42, 581.6754, 364.2748, 300.7798, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1174,Graph0_fy1174,Graph0_fex1174,Graph0_fey1174);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01174 = new TH1F("Graph_Graph01174","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-20.29984,33.65463);
   Graph_Graph01174->SetMinimum(-119297.3);
   Graph_Graph01174->SetMaximum(128339.3);
   Graph_Graph01174->SetDirectory(nullptr);
   Graph_Graph01174->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01174->SetLineColor(ci);
   Graph_Graph01174->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01174->GetXaxis()->SetLabelFont(42);
   Graph_Graph01174->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01174->GetXaxis()->SetTitleFont(42);
   Graph_Graph01174->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01174->GetYaxis()->SetLabelFont(42);
   Graph_Graph01174->GetYaxis()->SetTitleFont(42);
   Graph_Graph01174->GetZaxis()->SetLabelFont(42);
   Graph_Graph01174->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01174->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01174);
   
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
