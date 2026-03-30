#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:17 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.04863507,3506.974,2.68427,16129.52);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1135[11] = { 1.324487, 1.496345, 1.83993, 2.14323, 2.133845, 1.777591, 1.333679, 1.010247, 0.7893423, 0.6168148, 0.4942986 };
   Double_t Graph0_fy1135[11] = { 9536.846, 7737.101, 6425.971, 6039.093, 6189.797, 6647.843, 7544.948, 8855.009, 10038.79, 10821.37, 11306.61 };
   Double_t Graph0_fex1135[11] = { 0.1787968, 0.1150614, 0.07795499, 0.07117225, 0.09494049, 0.1032587, 0.07993746, 0.07296911, 0.07815493, 0.07677295, 0.0874495 };
   Double_t Graph0_fey1135[11] = { 2014.004, 1051.418, 525.9261, 399.5019, 579.0654, 774.6998, 803.3174, 1022.702, 1495.757, 1926.079, 2719.15 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1135,Graph0_fy1135,Graph0_fex1135,Graph0_fey1135);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01135 = new TH1F("Graph_Graph01135","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.2246555,2.41098);
   Graph_Graph01135->SetMinimum(4769.229);
   Graph_Graph01135->SetMaximum(14867.26);
   Graph_Graph01135->SetDirectory(nullptr);
   Graph_Graph01135->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01135->SetLineColor(ci);
   Graph_Graph01135->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01135->GetXaxis()->SetLabelFont(42);
   Graph_Graph01135->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01135->GetXaxis()->SetTitleFont(42);
   Graph_Graph01135->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01135->GetYaxis()->SetLabelFont(42);
   Graph_Graph01135->GetYaxis()->SetTitleFont(42);
   Graph_Graph01135->GetZaxis()->SetLabelFont(42);
   Graph_Graph01135->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01135->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01135);
   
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
