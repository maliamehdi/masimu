#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:38 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-5.199276,-38823.7,25.23107,50883.03);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1042[11] = { 0.2137469, 0.4172713, 0.03245758, 0.1063293, 0.5655925, 1.944027, 6.402926, 8.050129, 15.13968, 12.45561, 0 };
   Double_t Graph0_fy1042[11] = { 823.7548, 492.1721, 6029.664, 5353.589, 3268.765, 2291.014, 1747.566, 1205.52, 837.0811, 242.1153, 0 };
   Double_t Graph0_fex1042[11] = { 0.08743239, 0.2206697, 0.1600083, 0.08143821, 0.1813278, 0.4861855, 1.171686, 2.004304, 5.01967, 7.326252, 0 };
   Double_t Graph0_fey1042[11] = { 405.7393, 376.3248, 29902.24, 4529.404, 1317.077, 744.2308, 572.38, 513.1824, 559.4986, 217.6432, 0 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1042,Graph0_fy1042,Graph0_fex1042,Graph0_fey1042);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01042 = new TH1F("Graph_Graph01042","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-2.156241,22.18804);
   Graph_Graph01042->SetMinimum(-29853.02);
   Graph_Graph01042->SetMaximum(41912.35);
   Graph_Graph01042->SetDirectory(nullptr);
   Graph_Graph01042->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01042->SetLineColor(ci);
   Graph_Graph01042->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01042->GetXaxis()->SetLabelFont(42);
   Graph_Graph01042->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetXaxis()->SetTitleFont(42);
   Graph_Graph01042->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01042->GetYaxis()->SetLabelFont(42);
   Graph_Graph01042->GetYaxis()->SetTitleFont(42);
   Graph_Graph01042->GetZaxis()->SetLabelFont(42);
   Graph_Graph01042->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01042->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01042);
   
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
