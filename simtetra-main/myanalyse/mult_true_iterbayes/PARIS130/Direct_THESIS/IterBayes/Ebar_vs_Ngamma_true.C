#ifdef __CLING__
#pragma cling optimize(0)
#endif
void Ebar_vs_Ngamma_true()
{
//=========Macro generated from canvas: cEN/Ebar vs Ngamma
//=========  (Tue Mar  3 16:18:09 2026) by ROOT version 6.34.04
   TCanvas *cEN = new TCanvas("cEN", "Ebar vs Ngamma",2560,703,900,650);
   cEN->Range(0.1536651,3774.327,2.528909,14946.92);
   cEN->SetFillColor(0);
   cEN->SetBorderMode(0);
   cEN->SetBorderSize(2);
   cEN->SetFrameBorderMode(0);
   cEN->SetFrameBorderMode(0);
   
   Double_t Graph0_fx1117[11] = { 1.414927, 1.592115, 1.852949, 2.054498, 2.044937, 1.74704, 1.316918, 0.9660464, 0.7568215, 0.660465, 0.6233534 };
   Double_t Graph0_fy1117[11] = { 8974.143, 7596.529, 6396.508, 5968.694, 6222.923, 6807.78, 7692.212, 8947.178, 10217.35, 11019.92, 11333.24 };
   Double_t Graph0_fex1117[11] = { 0.1826753, 0.1111106, 0.06712612, 0.06241838, 0.08809794, 0.0945696, 0.07031839, 0.05806736, 0.05817329, 0.05873367, 0.07381423 };
   Double_t Graph0_fey1117[11] = { 1723.377, 861.5173, 407.204, 332.2681, 500.6469, 651.2761, 653.9712, 795.7974, 1112.314, 1322.456, 1751.577 };
   TGraphErrors *gre = new TGraphErrors(11,Graph0_fx1117,Graph0_fy1117,Graph0_fex1117,Graph0_fey1117);
   gre->SetName("Graph0");
   gre->SetTitle("#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   
   TH1F *Graph_Graph01117 = new TH1F("Graph_Graph01117","#LT E #GT_{true} vs N_{#gamma,true} (E>100 keV)",100,0.3911896,2.291385);
   Graph_Graph01117->SetMinimum(4891.587);
   Graph_Graph01117->SetMaximum(13829.66);
   Graph_Graph01117->SetDirectory(nullptr);
   Graph_Graph01117->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_Graph01117->SetLineColor(ci);
   Graph_Graph01117->GetXaxis()->SetTitle("N_{#gamma,true}");
   Graph_Graph01117->GetXaxis()->SetLabelFont(42);
   Graph_Graph01117->GetXaxis()->SetTitleOffset(1);
   Graph_Graph01117->GetXaxis()->SetTitleFont(42);
   Graph_Graph01117->GetYaxis()->SetTitle("#LT E #GT_{true} [keV]");
   Graph_Graph01117->GetYaxis()->SetLabelFont(42);
   Graph_Graph01117->GetYaxis()->SetTitleFont(42);
   Graph_Graph01117->GetZaxis()->SetLabelFont(42);
   Graph_Graph01117->GetZaxis()->SetTitleOffset(1);
   Graph_Graph01117->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_Graph01117);
   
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
