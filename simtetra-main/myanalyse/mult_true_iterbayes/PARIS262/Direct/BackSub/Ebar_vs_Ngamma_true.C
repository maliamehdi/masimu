#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:28 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-70.28153,-28281.19,350.3375,40234.33);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1162[11] = { 0.4810858, 0.7372801, 0.06390813, 0.3347863, 1.142013, 3.478609, 8.838121, 20.47012, 27.77411, 21.73812, 162.115 };
   Double_t Graph0_fy1162[11] = { 586.3654, 808.0007, 5976.571, 4694.834, 3653.477, 2304.033, 1453.539, 1993.794, 694.4921, 375.7436, 504.9263 };
   Double_t Graph0_fex1162[11] = { 0.1536901, 0.3362765, 0.2422621, 0.1339745, 0.3492354, 0.9876406, 2.150812, 5.23424, 8.750912, 16.35755, 118.1193 };
   Double_t Graph0_fey1162[11] = { 267.7312, 455.3154, 22838.51, 2283.126, 1418.385, 850.5446, 551.9562, 878.0181, 355.3338, 426.2584, 565.8481 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1162,Graph0_fy1162,Graph0_fex1162,Graph0_fey1162);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01162 = new TH1F("Graph_Graph01162","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-28.21962,308.2756);
   Graph_Graph01162->SetMinimum(-21429.64);
   Graph_Graph01162->SetMaximum(33382.78);
   Graph_Graph01162->SetDirectory(nullptr);
   Graph_Graph01162->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01162->SetLineColor(ci);
   Graph_Graph01162->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01162->GetXaxis()->SetLabelFont(42);
   Graph_Graph01162->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01162->GetXaxis()->SetTitleFont(42);
   Graph_Graph01162->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01162->GetYaxis()->SetLabelFont(42);
   Graph_Graph01162->GetYaxis()->SetTitleFont(42);
   Graph_Graph01162->GetZaxis()->SetLabelFont(42);
   Graph_Graph01162->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01162->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01162);
   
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
