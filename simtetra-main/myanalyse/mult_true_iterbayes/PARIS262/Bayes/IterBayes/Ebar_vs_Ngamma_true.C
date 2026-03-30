#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:22 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.3345978,3975.307,3.01138,17016.93);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1147[11] = { 1.68514, 1.925118, 2.212408, 2.399421, 2.26411, 1.775273, 1.164641, 0.6781875, 0.3894719, 0.248504, 0.182426 };
   Double_t Graph0_fy1147[11] = { 10335.98, 8480.772, 6951.696, 6389.709, 6510.206, 6824.63, 7159.141, 7665.389, 8633.777, 10055.51, 11383.7 };
   Double_t Graph0_fex1147[11] = { 0.1225822, 0.07480215, 0.04856776, 0.04705218, 0.05663941, 0.05800132, 0.04363525, 0.03446257, 0.03251799, 0.03373812, 0.03903848 };
   Double_t Graph0_fey1147[11] = { 1124.872, 548.8623, 280.8108, 240.7978, 326.6258, 441.5911, 499.7352, 671.9492, 1172.595, 2064.003, 3459.624 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1147,Graph0_fy1147,Graph0_fex1147,Graph0_fey1147);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01147 = new TH1F("Graph_Graph01147","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0,2.676782);
   Graph_Graph01147->SetMinimum(5279.469);
   Graph_Graph01147->SetMaximum(15712.77);
   Graph_Graph01147->SetDirectory(nullptr);
   Graph_Graph01147->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01147->SetLineColor(ci);
   Graph_Graph01147->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01147->GetXaxis()->SetLabelFont(42);
   Graph_Graph01147->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01147->GetXaxis()->SetTitleFont(42);
   Graph_Graph01147->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01147->GetYaxis()->SetLabelFont(42);
   Graph_Graph01147->GetYaxis()->SetTitleFont(42);
   Graph_Graph01147->GetZaxis()->SetLabelFont(42);
   Graph_Graph01147->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01147->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01147);
   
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
