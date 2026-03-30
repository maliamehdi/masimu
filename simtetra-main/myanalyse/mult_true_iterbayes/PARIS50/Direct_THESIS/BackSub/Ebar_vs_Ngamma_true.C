#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:17:30 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(-33.45548,-26396.2,166.6934,32381.74);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1024[11] = { 0.08882898, 0.01783809, 0.05654658, 0.03627241, 0.4496363, 1.355124, 4.342342, 8.359407, 12.34898, 27.07915, 85.65866 };
   Double_t Graph0_fy1024[11] = { 1063.803, 2992.768, 5078.957, 6050.156, 3565.418, 2263.472, 1657.183, 1498.47, 903.0973, 535.029, 170.4811 };
   Double_t Graph0_fex1024[11] = { 0.05207572, 0.115178, 0.09892308, 0.05671041, 0.1875755, 0.4219496, 0.9083738, 2.146702, 4.942635, 13.89382, 47.67655 };
   Double_t Graph0_fey1024[11] = { 699.0294, 19592.65, 9019.698, 10770.22, 1824.263, 917.9297, 573.3661, 763.6121, 605.771, 405.9349, 134.1577 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1024,Graph0_fy1024,Graph0_fex1024,Graph0_fey1024);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01024 = new TH1F("Graph_Graph01024","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,-13.4406,146.6785);
   Graph_Graph01024->SetMinimum(-20518.41);
   Graph_Graph01024->SetMaximum(26503.94);
   Graph_Graph01024->SetDirectory(nullptr);
   Graph_Graph01024->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01024->SetLineColor(ci);
   Graph_Graph01024->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01024->GetXaxis()->SetLabelFont(42);
   Graph_Graph01024->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01024->GetXaxis()->SetTitleFont(42);
   Graph_Graph01024->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01024->GetYaxis()->SetLabelFont(42);
   Graph_Graph01024->GetYaxis()->SetTitleFont(42);
   Graph_Graph01024->GetZaxis()->SetLabelFont(42);
   Graph_Graph01024->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01024->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01024);
   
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
