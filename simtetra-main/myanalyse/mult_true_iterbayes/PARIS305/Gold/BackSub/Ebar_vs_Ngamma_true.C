#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:46 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-24.14567,-161388.1,119.9437,175872.8);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1204[11] = { 0.2198563, 0.3170852, 0.009021319, 0.1723119, 0.3370423, 1.465098, 5.248758, 9.49099, 12.78378, 19.94653, 52.07297 };
   Double_t Graph0_fy1204[11] = { 460.8152, 445.5128, 7242.338, 4726.083, 3956.42, 2409.021, 1343.002, 1559.879, 942.2773, 288.0598, 423.0661 };
   Double_t Graph0_fex1204[11] = { 0.06982277, 0.1307566, 0.1397927, 0.06409996, 0.1886333, 0.5207726, 1.090664, 2.241021, 5.15236, 10.45457, 43.85585 };
   Double_t Graph0_fey1204[11] = { 196.4021, 248.8739, 112420.3, 2057.271, 2591.569, 1038.09, 420.782, 913.0267, 553.4373, 229.0799, 503.8932 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1204,Graph0_fy1204,Graph0_fex1204,Graph0_fey1204);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01204 = new TH1F("Graph_Graph01204","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-9.736731,105.5348);
   Graph_Graph01204->SetMinimum(-127662);
   Graph_Graph01204->SetMaximum(142146.7);
   Graph_Graph01204->SetDirectory(nullptr);
   Graph_Graph01204->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01204->SetLineColor(ci);
   Graph_Graph01204->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01204->GetXaxis()->SetLabelFont(42);
   Graph_Graph01204->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01204->GetXaxis()->SetTitleFont(42);
   Graph_Graph01204->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01204->GetYaxis()->SetLabelFont(42);
   Graph_Graph01204->GetYaxis()->SetTitleFont(42);
   Graph_Graph01204->GetZaxis()->SetLabelFont(42);
   Graph_Graph01204->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01204->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01204);
   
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
