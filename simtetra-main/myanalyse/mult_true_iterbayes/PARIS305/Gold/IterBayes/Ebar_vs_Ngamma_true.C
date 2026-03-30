#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:44 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-0.2452922,4320.92,2.884485,15074.18);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1201[11] = { 1.596853, 1.804117, 2.101753, 2.319378, 2.211904, 1.755145, 1.194594, 0.76291, 0.5085403, 0.3768407, 0.3092885 };
   Double_t Graph0_fy1201[11] = { 9708.229, 8106.36, 6780.297, 6329.883, 6488.951, 6867.022, 7397.353, 8254.173, 9470.937, 10711.68, 11634.99 };
   Double_t Graph0_fex1201[11] = { 0.1261913, 0.07558526, 0.04401092, 0.0434775, 0.05978267, 0.06210327, 0.04513964, 0.03551325, 0.03449036, 0.03300786, 0.03295116 };
   Double_t Graph0_fey1201[11] = { 1133.097, 551.1013, 249.9931, 216.7522, 330.5521, 446.629, 477.8966, 597.9443, 936.5407, 1295.668, 1646.983 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1201,Graph0_fy1201,Graph0_fex1201,Graph0_fey1201);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01201 = new TH1F("Graph_Graph01201","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.06768553,2.571507);
   Graph_Graph01201->SetMinimum(5396.247);
   Graph_Graph01201->SetMaximum(13998.86);
   Graph_Graph01201->SetDirectory(nullptr);
   Graph_Graph01201->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01201->SetLineColor(ci);
   Graph_Graph01201->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01201->GetXaxis()->SetLabelFont(42);
   Graph_Graph01201->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01201->GetXaxis()->SetTitleFont(42);
   Graph_Graph01201->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01201->GetYaxis()->SetLabelFont(42);
   Graph_Graph01201->GetYaxis()->SetTitleFont(42);
   Graph_Graph01201->GetZaxis()->SetLabelFont(42);
   Graph_Graph01201->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01201->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01201);
   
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
