#ifdef __CLING__
#pragma cling optimize(0)
#endif
void simulated_efficiencies()
{
//=========Macro generated from canvas: c2/Individual PARIS Efficiencies
//=========  (Tue Feb 17 16:52:35 2026) by ROOT version 6.34.04
   TCanvas *c2 = new TCanvas("c2", "Individual PARIS Efficiencies",410,169,1440,853);
   c2->Range(0,0,1,1);
   c2->SetFillColor(0);
   c2->SetBorderMode(0);
   c2->SetBorderSize(2);
   c2->SetFrameBorderMode(0);
  
// ------------>Primitives in pad: c2_1
   TPad *c2_1__0 = new TPad("c2_1", "c2_1",0.01,0.6766667,0.3233333,0.99);
   c2_1__0->Draw();
   c2_1__0->cd();
   c2_1__0->Range(0.625,-0.02116718,4.375,0.2255046);
   c2_1__0->SetFillColor(0);
   c2_1__0->SetBorderMode(0);
   c2_1__0->SetBorderSize(2);
   c2_1__0->SetLogx();
   c2_1__0->SetGridx();
   c2_1__0->SetGridy();
   c2_1__0->SetFrameBorderMode(0);
   c2_1__0->SetFrameBorderMode(0);
   
   TMultiGraph *multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 0 (50)");
   
   Double_t efficiency_PARIS0_fx1001[93] = { 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380,
   400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000,
   1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800,
   1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400,
   4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600,
   7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS0_fy1001[93] = { 0.008, 0.036, 0.085, 0.16, 0.156, 0.155, 0.149, 0.147, 0.142, 0.139, 0.139, 0.133, 0.122, 0.118, 0.117, 0.116, 0.109,
   0.106, 0.101, 0.094, 0.09, 0.085, 0.087, 0.085, 0.076, 0.071, 0.068, 0.06, 0.054, 0.048, 0.048, 0.045, 0.043,
   0.059, 0.058, 0.059, 0.057, 0.056, 0.053, 0.049, 0.049, 0.048, 0.045, 0.047, 0.043, 0.044, 0.042, 0.042, 0.04,
   0.038, 0.037, 0.038, 0.042, 0.035, 0.036, 0.03, 0.034, 0.031, 0.027, 0.026, 0.027, 0.027, 0.022, 0.026, 0.026,
   0.019, 0.02, 0.021, 0.013, 0.012, 0.015, 0.012, 0.013, 0.015, 0.014, 0.011, 0.01, 0.008, 0.01, 0.014, 0.011,
   0.011, 0.011, 0.014, 0.007, 0.012, 0.013, 0.008, 0.01, 0.011, 0.008, 0.008, 0.007 };
   Double_t efficiency_PARIS0_fex1001[93] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS0_fey1001[93] = { 0.002828427, 0.006, 0.009219544, 0.01264911, 0.01249, 0.0124499, 0.01220656, 0.01212436, 0.01191638, 0.01178983, 0.01178983, 0.01153256, 0.01104536, 0.01086278, 0.01081665, 0.01077033, 0.01044031,
   0.01029563, 0.01004988, 0.00969536, 0.009486833, 0.009219544, 0.009327379, 0.009219544, 0.008717798, 0.00842615, 0.008246211, 0.007745967, 0.007348469, 0.006928203, 0.006928203, 0.006708204, 0.006557439,
   0.007681146, 0.007615773, 0.007681146, 0.007549834, 0.007483315, 0.00728011, 0.007, 0.007, 0.006928203, 0.006708204, 0.006855655, 0.006557439, 0.00663325, 0.006480741, 0.006480741, 0.006324555,
   0.006164414, 0.006082763, 0.006164414, 0.006480741, 0.00591608, 0.006, 0.005477226, 0.005830952, 0.005567764, 0.005196152, 0.00509902, 0.005196152, 0.005196152, 0.004690416, 0.00509902, 0.00509902,
   0.004358899, 0.004472136, 0.004582576, 0.003605551, 0.003464102, 0.003872983, 0.003464102, 0.003605551, 0.003872983, 0.003741657, 0.003316625, 0.003162278, 0.002828427, 0.003162278, 0.003741657, 0.003316625,
   0.003316625, 0.003316625, 0.003741657, 0.002645751, 0.003464102, 0.003605551, 0.002828427, 0.003162278, 0.003316625, 0.002828427, 0.002828427, 0.002645751 };
   TGraphErrors *gre = new TGraphErrors(93,efficiency_PARIS0_fx1001,efficiency_PARIS0_fy1001,efficiency_PARIS0_fex1001,efficiency_PARIS0_fey1001);
   gre->SetName("efficiency_PARIS0");
   gre->SetTitle("PARIS 0");
   gre->SetFillStyle(1000);
   gre->SetMarkerStyle(20);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS01001 = new TH1F("Graph_efficiency_PARIS01001","PARIS 0",100,81,10991);
   Graph_efficiency_PARIS01001->SetMinimum(0.003918824);
   Graph_efficiency_PARIS01001->SetMaximum(0.1894786);
   Graph_efficiency_PARIS01001->SetDirectory(nullptr);
   Graph_efficiency_PARIS01001->SetStats(0);

   Int_t ci;      // for color index setting
   TColor *color; // for color definition with alpha
   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS01001->SetLineColor(ci);
   Graph_efficiency_PARIS01001->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS01001->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS01001->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS01001->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS01001->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS01001->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS01001->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS01001->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS01001);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS0_fx1002[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS0_fy1002[9] = { 0.1673645, 0.1463765, 0.1252791, 0.0754019, 0.063597, 0.0489009, 0.0456353, 0.0500396, 0.0386739 };
   Double_t exp_PARIS0_fex1002[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS0_fey1002[9] = { 0.008368225, 0.007318825, 0.006263955, 0.003770095, 0.00317985, 0.002445045, 0.002281765, 0.00250198, 0.001933695 };
   gre = new TGraphErrors(9,exp_PARIS0_fx1002,exp_PARIS0_fy1002,exp_PARIS0_fex1002,exp_PARIS0_fey1002);
   gre->SetName("exp_PARIS0");
   gre->SetTitle("PARIS 0 (50)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS01002 = new TH1F("Graph_exp_PARIS01002","PARIS 0 (50)",100,109.6035,1536.628);
   Graph_exp_PARIS01002->SetMinimum(0.02284095);
   Graph_exp_PARIS01002->SetMaximum(0.189632);
   Graph_exp_PARIS01002->SetDirectory(nullptr);
   Graph_exp_PARIS01002->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS01002->SetLineColor(ci);
   Graph_exp_PARIS01002->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS01002->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS01002->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS01002->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS01002->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS01002->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS01002->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS01002->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS01002);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.0035);
   multigraph->SetMaximum(0.2008374);
   
   TPaveText *pt = new TPaveText(0.3897113,0.9331242,0.6102887,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   TText *pt_LaTex = pt->AddText("PARIS 0 (50)");
   pt->Draw();
   
   Double_t exp_PARIS0_fx1003[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS0_fy1003[9] = { 0.1673645, 0.1463765, 0.1252791, 0.0754019, 0.063597, 0.0489009, 0.0456353, 0.0500396, 0.0386739 };
   Double_t exp_PARIS0_fex1003[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS0_fey1003[9] = { 0.008368225, 0.007318825, 0.006263955, 0.003770095, 0.00317985, 0.002445045, 0.002281765, 0.00250198, 0.001933695 };
   gre = new TGraphErrors(9,exp_PARIS0_fx1003,exp_PARIS0_fy1003,exp_PARIS0_fex1003,exp_PARIS0_fey1003);
   gre->SetName("exp_PARIS0");
   gre->SetTitle("PARIS 0 (50)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS01003 = new TH1F("Graph_exp_PARIS01003","PARIS 0 (50)",100,109.6035,1536.628);
   Graph_exp_PARIS01003->SetMinimum(0.02284095);
   Graph_exp_PARIS01003->SetMaximum(0.189632);
   Graph_exp_PARIS01003->SetDirectory(nullptr);
   Graph_exp_PARIS01003->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS01003->SetLineColor(ci);
   Graph_exp_PARIS01003->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS01003->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS01003->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS01003->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS01003->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS01003->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS01003->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS01003->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS01003);
   
   gre->Draw("p ");
   
   TLegend *leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   TLegendEntry *entry=leg->AddEntry("efficiency_PARIS0","Simulated","lp");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);
   entry->SetMarkerColor(1);
   entry->SetMarkerStyle(20);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS0","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_1__0->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_2
   TPad *c2_2__1 = new TPad("c2_2", "c2_2",0.3433333,0.6766667,0.6566667,0.99);
   c2_2__1->Draw();
   c2_2__1->cd();
   c2_2__1->Range(0.625,-0.025875,4.375,0.262875);
   c2_2__1->SetFillColor(0);
   c2_2__1->SetBorderMode(0);
   c2_2__1->SetBorderSize(2);
   c2_2__1->SetLogx();
   c2_2__1->SetGridx();
   c2_2__1->SetGridy();
   c2_2__1->SetFrameBorderMode(0);
   c2_2__1->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 1 (70)");
   
   Double_t efficiency_PARIS1_fx1004[93] = { 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380,
   400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000,
   1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800,
   1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400,
   4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600,
   7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS1_fy1004[93] = { 0.008, 0.048, 0.113, 0.195, 0.19, 0.187, 0.186, 0.179, 0.179, 0.175, 0.169, 0.16, 0.155, 0.146, 0.141, 0.135, 0.135,
   0.127, 0.123, 0.116, 0.118, 0.114, 0.108, 0.101, 0.097, 0.093, 0.089, 0.087, 0.085, 0.081, 0.074, 0.074, 0.071,
   0.057, 0.057, 0.048, 0.049, 0.047, 0.047, 0.043, 0.045, 0.043, 0.039, 0.038, 0.039, 0.039, 0.038, 0.037, 0.038,
   0.037, 0.038, 0.037, 0.035, 0.032, 0.035, 0.032, 0.023, 0.025, 0.025, 0.023, 0.021, 0.017, 0.021, 0.024, 0.022,
   0.021, 0.017, 0.013, 0.021, 0.02, 0.014, 0.009, 0.015, 0.016, 0.012, 0.015, 0.015, 0.014, 0.015, 0.016, 0.009,
   0.011, 0.016, 0.01, 0.015, 0.01, 0.01, 0.01, 0.013, 0.007, 0.007, 0.007, 0.006 };
   Double_t efficiency_PARIS1_fex1004[93] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS1_fey1004[93] = { 0.002828427, 0.006928203, 0.01063015, 0.01396424, 0.01378405, 0.01367479, 0.01363818, 0.01337909, 0.01337909, 0.01322876, 0.013, 0.01264911, 0.0124499, 0.01208305, 0.01187434, 0.01161895, 0.01161895,
   0.01126943, 0.01109054, 0.01077033, 0.01086278, 0.01067708, 0.0103923, 0.01004988, 0.009848858, 0.009643651, 0.009433981, 0.009327379, 0.009219544, 0.009, 0.008602325, 0.008602325, 0.00842615,
   0.007549834, 0.007549834, 0.006928203, 0.007, 0.006855655, 0.006855655, 0.006557439, 0.006708204, 0.006557439, 0.006244998, 0.006164414, 0.006244998, 0.006244998, 0.006164414, 0.006082763, 0.006164414,
   0.006082763, 0.006164414, 0.006082763, 0.00591608, 0.005656854, 0.00591608, 0.005656854, 0.004795832, 0.005, 0.005, 0.004795832, 0.004582576, 0.004123106, 0.004582576, 0.004898979, 0.004690416,
   0.004582576, 0.004123106, 0.003605551, 0.004582576, 0.004472136, 0.003741657, 0.003, 0.003872983, 0.004, 0.003464102, 0.003872983, 0.003872983, 0.003741657, 0.003872983, 0.004, 0.003,
   0.003316625, 0.004, 0.003162278, 0.003872983, 0.003162278, 0.003162278, 0.003162278, 0.003605551, 0.002645751, 0.002645751, 0.002645751, 0.00244949 };
   gre = new TGraphErrors(93,efficiency_PARIS1_fx1004,efficiency_PARIS1_fy1004,efficiency_PARIS1_fex1004,efficiency_PARIS1_fey1004);
   gre->SetName("efficiency_PARIS1");
   gre->SetTitle("PARIS 1");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(21);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS11004 = new TH1F("Graph_efficiency_PARIS11004","PARIS 1",100,81,10991);
   Graph_efficiency_PARIS11004->SetMinimum(0.003195459);
   Graph_efficiency_PARIS11004->SetMaximum(0.2295056);
   Graph_efficiency_PARIS11004->SetDirectory(nullptr);
   Graph_efficiency_PARIS11004->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS11004->SetLineColor(ci);
   Graph_efficiency_PARIS11004->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS11004->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS11004->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS11004->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS11004->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS11004->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS11004->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS11004->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS11004);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS1_fx1005[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS1_fy1005[9] = { 0.1665054, 0.1439142, 0.1233673, 0.0749202, 0.0654135, 0.0496787, 0.0497268, 0.0423066, 0.0392003 };
   Double_t exp_PARIS1_fex1005[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS1_fey1005[9] = { 0.00832527, 0.00719571, 0.006168365, 0.00374601, 0.003270675, 0.002483935, 0.00248634, 0.00211533, 0.001960015 };
   gre = new TGraphErrors(9,exp_PARIS1_fx1005,exp_PARIS1_fy1005,exp_PARIS1_fex1005,exp_PARIS1_fey1005);
   gre->SetName("exp_PARIS1");
   gre->SetTitle("PARIS 1 (70)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS11005 = new TH1F("Graph_exp_PARIS11005","PARIS 1 (70)",100,109.6035,1536.628);
   Graph_exp_PARIS11005->SetMinimum(0.02348125);
   Graph_exp_PARIS11005->SetMaximum(0.1885897);
   Graph_exp_PARIS11005->SetDirectory(nullptr);
   Graph_exp_PARIS11005->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS11005->SetLineColor(ci);
   Graph_exp_PARIS11005->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS11005->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS11005->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS11005->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS11005->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS11005->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS11005->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS11005->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS11005);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.003);
   multigraph->SetMaximum(0.234);
   
   pt = new TPaveText(0.3897113,0.9331242,0.6102887,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 1 (70)");
   pt->Draw();
   
   Double_t exp_PARIS1_fx1006[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS1_fy1006[9] = { 0.1665054, 0.1439142, 0.1233673, 0.0749202, 0.0654135, 0.0496787, 0.0497268, 0.0423066, 0.0392003 };
   Double_t exp_PARIS1_fex1006[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS1_fey1006[9] = { 0.00832527, 0.00719571, 0.006168365, 0.00374601, 0.003270675, 0.002483935, 0.00248634, 0.00211533, 0.001960015 };
   gre = new TGraphErrors(9,exp_PARIS1_fx1006,exp_PARIS1_fy1006,exp_PARIS1_fex1006,exp_PARIS1_fey1006);
   gre->SetName("exp_PARIS1");
   gre->SetTitle("PARIS 1 (70)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS11006 = new TH1F("Graph_exp_PARIS11006","PARIS 1 (70)",100,109.6035,1536.628);
   Graph_exp_PARIS11006->SetMinimum(0.02348125);
   Graph_exp_PARIS11006->SetMaximum(0.1885897);
   Graph_exp_PARIS11006->SetDirectory(nullptr);
   Graph_exp_PARIS11006->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS11006->SetLineColor(ci);
   Graph_exp_PARIS11006->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS11006->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS11006->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS11006->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS11006->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS11006->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS11006->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS11006->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS11006);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS1","Simulated","lp");

   ci = TColor::GetColor("#ff0000");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(21);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS1","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_2__1->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_3
   TPad *c2_3__2 = new TPad("c2_3", "c2_3",0.6766667,0.6766667,0.99,0.99);
   c2_3__2->Draw();
   c2_3__2->cd();
   c2_3__2->Range(0.625,-0.026175,4.375,0.245575);
   c2_3__2->SetFillColor(0);
   c2_3__2->SetBorderMode(0);
   c2_3__2->SetBorderSize(2);
   c2_3__2->SetLogx();
   c2_3__2->SetGridx();
   c2_3__2->SetGridy();
   c2_3__2->SetFrameBorderMode(0);
   c2_3__2->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 2 (90)");
   
   Double_t efficiency_PARIS2_fx1007[94] = { 85, 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360,
   380, 400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950,
   1000, 1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750,
   1800, 1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200,
   4400, 4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400,
   7600, 7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS2_fy1007[94] = { 0.002, 0.005, 0.03, 0.095, 0.182, 0.18, 0.179, 0.176, 0.174, 0.169, 0.166, 0.158, 0.15, 0.146, 0.145, 0.137, 0.131,
   0.124, 0.118, 0.116, 0.116, 0.115, 0.111, 0.11, 0.1, 0.095, 0.091, 0.084, 0.077, 0.072, 0.069, 0.07, 0.065,
   0.06, 0.058, 0.055, 0.056, 0.052, 0.048, 0.043, 0.042, 0.044, 0.043, 0.043, 0.042, 0.038, 0.038, 0.039, 0.04,
   0.041, 0.039, 0.04, 0.034, 0.031, 0.037, 0.033, 0.029, 0.026, 0.025, 0.022, 0.022, 0.025, 0.022, 0.022, 0.02,
   0.018, 0.021, 0.02, 0.02, 0.02, 0.017, 0.01, 0.011, 0.014, 0.009, 0.01, 0.013, 0.014, 0.015, 0.011, 0.008,
   0.012, 0.01, 0.012, 0.009, 0.01, 0.007, 0.007, 0.006, 0.008, 0.007, 0.006, 0.006, 0.004 };
   Double_t efficiency_PARIS2_fex1007[94] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS2_fey1007[94] = { 0.001414214, 0.002236068, 0.005477226, 0.009746794, 0.01349074, 0.01341641, 0.01337909, 0.0132665, 0.01319091, 0.013, 0.0128841, 0.01256981, 0.01224745, 0.01208305, 0.01204159, 0.0117047, 0.01144552,
   0.01113553, 0.01086278, 0.01077033, 0.01077033, 0.01072381, 0.01053565, 0.01048809, 0.01, 0.009746794, 0.009539392, 0.009165151, 0.008774964, 0.008485281, 0.008306624, 0.0083666, 0.008062258,
   0.007745967, 0.007615773, 0.007416198, 0.007483315, 0.007211103, 0.006928203, 0.006557439, 0.006480741, 0.00663325, 0.006557439, 0.006557439, 0.006480741, 0.006164414, 0.006164414, 0.006244998, 0.006324555,
   0.006403124, 0.006244998, 0.006324555, 0.005830952, 0.005567764, 0.006082763, 0.005744563, 0.005385165, 0.00509902, 0.005, 0.004690416, 0.004690416, 0.005, 0.004690416, 0.004690416, 0.004472136,
   0.004242641, 0.004582576, 0.004472136, 0.004472136, 0.004472136, 0.004123106, 0.003162278, 0.003316625, 0.003741657, 0.003, 0.003162278, 0.003605551, 0.003741657, 0.003872983, 0.003316625, 0.002828427,
   0.003464102, 0.003162278, 0.003464102, 0.003, 0.003162278, 0.002645751, 0.002645751, 0.00244949, 0.002828427, 0.002645751, 0.00244949, 0.00244949, 0.002 };
   gre = new TGraphErrors(94,efficiency_PARIS2_fx1007,efficiency_PARIS2_fy1007,efficiency_PARIS2_fex1007,efficiency_PARIS2_fey1007);
   gre->SetName("efficiency_PARIS2");
   gre->SetTitle("PARIS 2");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#0000ff");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#0000ff");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(22);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS21007 = new TH1F("Graph_efficiency_PARIS21007","PARIS 2",100,76.5,10991.5);
   Graph_efficiency_PARIS21007->SetMinimum(0.0005272078);
   Graph_efficiency_PARIS21007->SetMaximum(0.2149812);
   Graph_efficiency_PARIS21007->SetDirectory(nullptr);
   Graph_efficiency_PARIS21007->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS21007->SetLineColor(ci);
   Graph_efficiency_PARIS21007->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS21007->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS21007->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS21007->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS21007->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS21007->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS21007->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS21007->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS21007);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS2_fx1008[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS2_fy1008[9] = { 0.1321961, 0.1233022, 0.1101188, 0.067808, 0.0594896, 0.0467394, 0.047049, 0.0401008, 0.0375827 };
   Double_t exp_PARIS2_fex1008[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS2_fey1008[9] = { 0.006609805, 0.00616511, 0.00550594, 0.0033904, 0.00297448, 0.00233697, 0.00235245, 0.00200504, 0.001879135 };
   gre = new TGraphErrors(9,exp_PARIS2_fx1008,exp_PARIS2_fy1008,exp_PARIS2_fex1008,exp_PARIS2_fey1008);
   gre->SetName("exp_PARIS2");
   gre->SetTitle("PARIS 2 (90)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS21008 = new TH1F("Graph_exp_PARIS21008","PARIS 2 (90)",100,109.6035,1536.628);
   Graph_exp_PARIS21008->SetMinimum(0.02539333);
   Graph_exp_PARIS21008->SetMaximum(0.1491161);
   Graph_exp_PARIS21008->SetDirectory(nullptr);
   Graph_exp_PARIS21008->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS21008->SetLineColor(ci);
   Graph_exp_PARIS21008->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS21008->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS21008->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS21008->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS21008->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS21008->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS21008->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS21008->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS21008);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.001);
   multigraph->SetMaximum(0.2184);
   
   pt = new TPaveText(0.3897113,0.9331242,0.6102887,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 2 (90)");
   pt->Draw();
   
   Double_t exp_PARIS2_fx1009[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS2_fy1009[9] = { 0.1321961, 0.1233022, 0.1101188, 0.067808, 0.0594896, 0.0467394, 0.047049, 0.0401008, 0.0375827 };
   Double_t exp_PARIS2_fex1009[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS2_fey1009[9] = { 0.006609805, 0.00616511, 0.00550594, 0.0033904, 0.00297448, 0.00233697, 0.00235245, 0.00200504, 0.001879135 };
   gre = new TGraphErrors(9,exp_PARIS2_fx1009,exp_PARIS2_fy1009,exp_PARIS2_fex1009,exp_PARIS2_fey1009);
   gre->SetName("exp_PARIS2");
   gre->SetTitle("PARIS 2 (90)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS21009 = new TH1F("Graph_exp_PARIS21009","PARIS 2 (90)",100,109.6035,1536.628);
   Graph_exp_PARIS21009->SetMinimum(0.02539333);
   Graph_exp_PARIS21009->SetMaximum(0.1491161);
   Graph_exp_PARIS21009->SetDirectory(nullptr);
   Graph_exp_PARIS21009->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS21009->SetLineColor(ci);
   Graph_exp_PARIS21009->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS21009->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS21009->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS21009->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS21009->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS21009->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS21009->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS21009->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS21009);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS2","Simulated","lp");

   ci = TColor::GetColor("#0000ff");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#0000ff");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(22);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS2","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_3__2->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_4
   TPad *c2_4__3 = new TPad("c2_4", "c2_4",0.01,0.3433333,0.3233333,0.6566667);
   c2_4__3->Draw();
   c2_4__3->cd();
   c2_4__3->Range(0.625,-0.029025,4.375,0.271225);
   c2_4__3->SetFillColor(0);
   c2_4__3->SetBorderMode(0);
   c2_4__3->SetBorderSize(2);
   c2_4__3->SetLogx();
   c2_4__3->SetGridx();
   c2_4__3->SetGridy();
   c2_4__3->SetFrameBorderMode(0);
   c2_4__3->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 3 (110)");
   
   Double_t efficiency_PARIS3_fx1010[94] = { 85, 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360,
   380, 400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950,
   1000, 1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750,
   1800, 1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200,
   4400, 4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400,
   7600, 7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS3_fy1010[94] = { 0.002, 0.016, 0.04, 0.104, 0.201, 0.199, 0.198, 0.193, 0.187, 0.184, 0.181, 0.174, 0.169, 0.162, 0.16, 0.153, 0.146,
   0.137, 0.134, 0.134, 0.126, 0.123, 0.123, 0.114, 0.108, 0.1, 0.098, 0.094, 0.087, 0.086, 0.08, 0.076, 0.076,
   0.075, 0.068, 0.062, 0.063, 0.063, 0.059, 0.06, 0.059, 0.058, 0.058, 0.054, 0.052, 0.052, 0.053, 0.05, 0.047,
   0.048, 0.047, 0.045, 0.042, 0.047, 0.043, 0.04, 0.041, 0.039, 0.037, 0.035, 0.029, 0.031, 0.032, 0.02, 0.023,
   0.018, 0.026, 0.02, 0.021, 0.015, 0.012, 0.014, 0.012, 0.011, 0.013, 0.013, 0.011, 0.015, 0.01, 0.005, 0.009,
   0.01, 0.009, 0.01, 0.007, 0.01, 0.004, 0.004, 0.01, 0.008, 0.009, 0.009, 0.01, 0.008 };
   Double_t efficiency_PARIS3_fex1010[94] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS3_fey1010[94] = { 0.001414214, 0.004, 0.006324555, 0.01019804, 0.01417745, 0.01410674, 0.01407125, 0.01389244, 0.01367479, 0.01356466, 0.01345362, 0.01319091, 0.013, 0.01272792, 0.01264911, 0.01236932, 0.01208305,
   0.0117047, 0.01157584, 0.01157584, 0.01122497, 0.01109054, 0.01109054, 0.01067708, 0.0103923, 0.01, 0.009899495, 0.00969536, 0.009327379, 0.009273618, 0.008944272, 0.008717798, 0.008717798,
   0.008660254, 0.008246211, 0.007874008, 0.007937254, 0.007937254, 0.007681146, 0.007745967, 0.007681146, 0.007615773, 0.007615773, 0.007348469, 0.007211103, 0.007211103, 0.00728011, 0.007071068, 0.006855655,
   0.006928203, 0.006855655, 0.006708204, 0.006480741, 0.006855655, 0.006557439, 0.006324555, 0.006403124, 0.006244998, 0.006082763, 0.00591608, 0.005385165, 0.005567764, 0.005656854, 0.004472136, 0.004795832,
   0.004242641, 0.00509902, 0.004472136, 0.004582576, 0.003872983, 0.003464102, 0.003741657, 0.003464102, 0.003316625, 0.003605551, 0.003605551, 0.003316625, 0.003872983, 0.003162278, 0.002236068, 0.003,
   0.003162278, 0.003, 0.003162278, 0.002645751, 0.003162278, 0.002, 0.002, 0.003162278, 0.002828427, 0.003, 0.003, 0.003162278, 0.002828427 };
   gre = new TGraphErrors(94,efficiency_PARIS3_fx1010,efficiency_PARIS3_fy1010,efficiency_PARIS3_fex1010,efficiency_PARIS3_fey1010);
   gre->SetName("efficiency_PARIS3");
   gre->SetTitle("PARIS 3");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#009900");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#009900");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS31010 = new TH1F("Graph_efficiency_PARIS31010","PARIS 3",100,76.5,10991.5);
   Graph_efficiency_PARIS31010->SetMinimum(0.0005272078);
   Graph_efficiency_PARIS31010->SetMaximum(0.2366366);
   Graph_efficiency_PARIS31010->SetDirectory(nullptr);
   Graph_efficiency_PARIS31010->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS31010->SetLineColor(ci);
   Graph_efficiency_PARIS31010->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS31010->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS31010->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS31010->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS31010->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS31010->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS31010->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS31010->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS31010);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS3_fx1011[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS3_fy1011[9] = { 0.1588102, 0.1461648, 0.122367, 0.0728371, 0.0624022, 0.0499558, 0.0487315, 0.0418369, 0.0390796 };
   Double_t exp_PARIS3_fex1011[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS3_fey1011[9] = { 0.00794051, 0.00730824, 0.00611835, 0.003641855, 0.00312011, 0.00249779, 0.002436575, 0.002091845, 0.00195398 };
   gre = new TGraphErrors(9,exp_PARIS3_fx1011,exp_PARIS3_fy1011,exp_PARIS3_fex1011,exp_PARIS3_fey1011);
   gre->SetName("exp_PARIS3");
   gre->SetTitle("PARIS 3 (110)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS31011 = new TH1F("Graph_exp_PARIS31011","PARIS 3 (110)",100,109.6035,1536.628);
   Graph_exp_PARIS31011->SetMinimum(0.02416311);
   Graph_exp_PARIS31011->SetMaximum(0.1797132);
   Graph_exp_PARIS31011->SetDirectory(nullptr);
   Graph_exp_PARIS31011->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS31011->SetLineColor(ci);
   Graph_exp_PARIS31011->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS31011->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS31011->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS31011->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS31011->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS31011->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS31011->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS31011->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS31011);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.001);
   multigraph->SetMaximum(0.2412);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 3 (110)");
   pt->Draw();
   
   Double_t exp_PARIS3_fx1012[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS3_fy1012[9] = { 0.1588102, 0.1461648, 0.122367, 0.0728371, 0.0624022, 0.0499558, 0.0487315, 0.0418369, 0.0390796 };
   Double_t exp_PARIS3_fex1012[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS3_fey1012[9] = { 0.00794051, 0.00730824, 0.00611835, 0.003641855, 0.00312011, 0.00249779, 0.002436575, 0.002091845, 0.00195398 };
   gre = new TGraphErrors(9,exp_PARIS3_fx1012,exp_PARIS3_fy1012,exp_PARIS3_fex1012,exp_PARIS3_fey1012);
   gre->SetName("exp_PARIS3");
   gre->SetTitle("PARIS 3 (110)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS31012 = new TH1F("Graph_exp_PARIS31012","PARIS 3 (110)",100,109.6035,1536.628);
   Graph_exp_PARIS31012->SetMinimum(0.02416311);
   Graph_exp_PARIS31012->SetMaximum(0.1797132);
   Graph_exp_PARIS31012->SetDirectory(nullptr);
   Graph_exp_PARIS31012->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS31012->SetLineColor(ci);
   Graph_exp_PARIS31012->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS31012->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS31012->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS31012->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS31012->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS31012->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS31012->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS31012->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS31012);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS3","Simulated","lp");

   ci = TColor::GetColor("#009900");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#009900");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS3","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_4__3->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_5
   TPad *c2_5__4 = new TPad("c2_5", "c2_5",0.3433333,0.3433333,0.6566667,0.6566667);
   c2_5__4->Draw();
   c2_5__4->cd();
   c2_5__4->Range(0.625,-0.02279688,4.375,0.2251719);
   c2_5__4->SetFillColor(0);
   c2_5__4->SetBorderMode(0);
   c2_5__4->SetBorderSize(2);
   c2_5__4->SetLogx();
   c2_5__4->SetGridx();
   c2_5__4->SetGridy();
   c2_5__4->SetFrameBorderMode(0);
   c2_5__4->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 4 (130)");
   
   Double_t efficiency_PARIS4_fx1013[90] = { 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380, 400, 420, 440,
   460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000, 1050, 1100, 1150,
   1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800, 1850, 1900, 1950,
   2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400, 4600, 4800, 5000,
   5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600, 7800, 8000, 8200,
   8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS4_fy1013[90] = { 0.088, 0.151, 0.157, 0.152, 0.152, 0.147, 0.142, 0.14, 0.135, 0.133, 0.126, 0.122, 0.119, 0.118, 0.116, 0.114, 0.107,
   0.102, 0.102, 0.093, 0.095, 0.089, 0.082, 0.083, 0.081, 0.076, 0.074, 0.075, 0.072, 0.074, 0.056, 0.054, 0.054,
   0.055, 0.052, 0.05, 0.052, 0.052, 0.048, 0.049, 0.046, 0.05, 0.049, 0.05, 0.049, 0.05, 0.05, 0.048, 0.043,
   0.041, 0.039, 0.038, 0.041, 0.031, 0.029, 0.026, 0.027, 0.032, 0.03, 0.026, 0.021, 0.019, 0.019, 0.019, 0.021,
   0.017, 0.017, 0.017, 0.013, 0.011, 0.011, 0.015, 0.017, 0.015, 0.018, 0.01, 0.012, 0.011, 0.015, 0.012, 0.017,
   0.018, 0.018, 0.015, 0.009, 0.012, 0.009, 0.007, 0.006, 0.004 };
   Double_t efficiency_PARIS4_fex1013[90] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS4_fey1013[90] = { 0.009380832, 0.01228821, 0.01252996, 0.01232883, 0.01232883, 0.01212436, 0.01191638, 0.01183216, 0.01161895, 0.01153256, 0.01122497, 0.01104536, 0.01090871, 0.01086278, 0.01077033, 0.01067708, 0.01034408,
   0.0100995, 0.0100995, 0.009643651, 0.009746794, 0.009433981, 0.009055385, 0.009110434, 0.009, 0.008717798, 0.008602325, 0.008660254, 0.008485281, 0.008602325, 0.007483315, 0.007348469, 0.007348469,
   0.007416198, 0.007211103, 0.007071068, 0.007211103, 0.007211103, 0.006928203, 0.007, 0.00678233, 0.007071068, 0.007, 0.007071068, 0.007, 0.007071068, 0.007071068, 0.006928203, 0.006557439,
   0.006403124, 0.006244998, 0.006164414, 0.006403124, 0.005567764, 0.005385165, 0.00509902, 0.005196152, 0.005656854, 0.005477226, 0.00509902, 0.004582576, 0.004358899, 0.004358899, 0.004358899, 0.004582576,
   0.004123106, 0.004123106, 0.004123106, 0.003605551, 0.003316625, 0.003316625, 0.003872983, 0.004123106, 0.003872983, 0.004242641, 0.003162278, 0.003464102, 0.003316625, 0.003872983, 0.003464102, 0.004123106,
   0.004242641, 0.004242641, 0.003872983, 0.003, 0.003464102, 0.003, 0.002645751, 0.00244949, 0.002 };
   gre = new TGraphErrors(90,efficiency_PARIS4_fx1013,efficiency_PARIS4_fy1013,efficiency_PARIS4_fex1013,efficiency_PARIS4_fey1013);
   gre->SetName("efficiency_PARIS4");
   gre->SetTitle("PARIS 4");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#ff00ff");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#ff00ff");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(24);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS41013 = new TH1F("Graph_efficiency_PARIS41013","PARIS 4",100,108,10988);
   Graph_efficiency_PARIS41013->SetMinimum(0.0018);
   Graph_efficiency_PARIS41013->SetMaximum(0.186283);
   Graph_efficiency_PARIS41013->SetDirectory(nullptr);
   Graph_efficiency_PARIS41013->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS41013->SetLineColor(ci);
   Graph_efficiency_PARIS41013->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS41013->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS41013->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS41013->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS41013->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS41013->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS41013->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS41013->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS41013);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS4_fx1014[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS4_fy1014[9] = { 0.0307475, 0.1669792, 0.1339269, 0.0794068, 0.0679582, 0.0527384, 0.0533492, 0.0456759, 0.0414912 };
   Double_t exp_PARIS4_fex1014[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS4_fey1014[9] = { 0.001537375, 0.00834896, 0.006696345, 0.00397034, 0.00339791, 0.00263692, 0.00266746, 0.002283795, 0.00207456 };
   gre = new TGraphErrors(9,exp_PARIS4_fx1014,exp_PARIS4_fy1014,exp_PARIS4_fex1014,exp_PARIS4_fey1014);
   gre->SetName("exp_PARIS4");
   gre->SetTitle("PARIS 4 (130)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS41014 = new TH1F("Graph_exp_PARIS41014","PARIS 4 (130)",100,109.6035,1536.628);
   Graph_exp_PARIS41014->SetMinimum(0.01459832);
   Graph_exp_PARIS41014->SetMaximum(0.18994);
   Graph_exp_PARIS41014->SetDirectory(nullptr);
   Graph_exp_PARIS41014->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS41014->SetLineColor(ci);
   Graph_exp_PARIS41014->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS41014->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS41014->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS41014->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS41014->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS41014->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS41014->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS41014->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS41014);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.002);
   multigraph->SetMaximum(0.200375);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 4 (130)");
   pt->Draw();
   
   Double_t exp_PARIS4_fx1015[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS4_fy1015[9] = { 0.0307475, 0.1669792, 0.1339269, 0.0794068, 0.0679582, 0.0527384, 0.0533492, 0.0456759, 0.0414912 };
   Double_t exp_PARIS4_fex1015[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS4_fey1015[9] = { 0.001537375, 0.00834896, 0.006696345, 0.00397034, 0.00339791, 0.00263692, 0.00266746, 0.002283795, 0.00207456 };
   gre = new TGraphErrors(9,exp_PARIS4_fx1015,exp_PARIS4_fy1015,exp_PARIS4_fex1015,exp_PARIS4_fey1015);
   gre->SetName("exp_PARIS4");
   gre->SetTitle("PARIS 4 (130)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS41015 = new TH1F("Graph_exp_PARIS41015","PARIS 4 (130)",100,109.6035,1536.628);
   Graph_exp_PARIS41015->SetMinimum(0.01459832);
   Graph_exp_PARIS41015->SetMaximum(0.18994);
   Graph_exp_PARIS41015->SetDirectory(nullptr);
   Graph_exp_PARIS41015->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS41015->SetLineColor(ci);
   Graph_exp_PARIS41015->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS41015->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS41015->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS41015->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS41015->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS41015->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS41015->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS41015->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS41015);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS4","Simulated","lp");

   ci = TColor::GetColor("#ff00ff");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff00ff");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(24);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS4","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_5__4->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_6
   TPad *c2_6__5 = new TPad("c2_6", "c2_6",0.6766667,0.3433333,0.99,0.6566667);
   c2_6__5->Draw();
   c2_6__5->cd();
   c2_6__5->Range(0.625,-0.0160125,4.375,0.1591125);
   c2_6__5->SetFillColor(0);
   c2_6__5->SetBorderMode(0);
   c2_6__5->SetBorderSize(2);
   c2_6__5->SetLogx();
   c2_6__5->SetGridx();
   c2_6__5->SetGridy();
   c2_6__5->SetFrameBorderMode(0);
   c2_6__5->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 5 (235)");
   
   Double_t efficiency_PARIS5_fx1016[93] = { 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380,
   400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000,
   1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800,
   1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400,
   4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600,
   7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS5_fy1016[93] = { 0.008, 0.023, 0.065, 0.114, 0.115, 0.115, 0.118, 0.115, 0.109, 0.111, 0.106, 0.099, 0.098, 0.093, 0.088, 0.084, 0.082,
   0.08, 0.076, 0.072, 0.071, 0.069, 0.067, 0.063, 0.061, 0.055, 0.052, 0.048, 0.048, 0.043, 0.042, 0.04, 0.035,
   0.053, 0.05, 0.049, 0.046, 0.044, 0.045, 0.042, 0.043, 0.046, 0.043, 0.042, 0.04, 0.039, 0.043, 0.042, 0.042,
   0.042, 0.041, 0.039, 0.036, 0.033, 0.031, 0.028, 0.028, 0.027, 0.027, 0.023, 0.022, 0.023, 0.019, 0.016, 0.015,
   0.014, 0.013, 0.013, 0.017, 0.015, 0.018, 0.017, 0.013, 0.013, 0.013, 0.012, 0.011, 0.015, 0.011, 0.012, 0.008,
   0.012, 0.013, 0.015, 0.016, 0.016, 0.011, 0.009, 0.009, 0.009, 0.003, 0.003, 0.007 };
   Double_t efficiency_PARIS5_fex1016[93] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS5_fey1016[93] = { 0.002828427, 0.004795832, 0.008062258, 0.01067708, 0.01072381, 0.01072381, 0.01086278, 0.01072381, 0.01044031, 0.01053565, 0.01029563, 0.009949874, 0.009899495, 0.009643651, 0.009380832, 0.009165151, 0.009055385,
   0.008944272, 0.008717798, 0.008485281, 0.00842615, 0.008306624, 0.008185353, 0.007937254, 0.00781025, 0.007416198, 0.007211103, 0.006928203, 0.006928203, 0.006557439, 0.006480741, 0.006324555, 0.00591608,
   0.00728011, 0.007071068, 0.007, 0.00678233, 0.00663325, 0.006708204, 0.006480741, 0.006557439, 0.00678233, 0.006557439, 0.006480741, 0.006324555, 0.006244998, 0.006557439, 0.006480741, 0.006480741,
   0.006480741, 0.006403124, 0.006244998, 0.006, 0.005744563, 0.005567764, 0.005291503, 0.005291503, 0.005196152, 0.005196152, 0.004795832, 0.004690416, 0.004795832, 0.004358899, 0.004, 0.003872983,
   0.003741657, 0.003605551, 0.003605551, 0.004123106, 0.003872983, 0.004242641, 0.004123106, 0.003605551, 0.003605551, 0.003605551, 0.003464102, 0.003316625, 0.003872983, 0.003316625, 0.003464102, 0.002828427,
   0.003464102, 0.003605551, 0.003872983, 0.004, 0.004, 0.003316625, 0.003, 0.003, 0.003, 0.001732051, 0.001732051, 0.002645751 };
   gre = new TGraphErrors(93,efficiency_PARIS5_fx1016,efficiency_PARIS5_fy1016,efficiency_PARIS5_fex1016,efficiency_PARIS5_fey1016);
   gre->SetName("efficiency_PARIS5");
   gre->SetTitle("PARIS 5");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#00ffff");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#00ffff");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(25);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS51016 = new TH1F("Graph_efficiency_PARIS51016","PARIS 5",100,81,10991);
   Graph_efficiency_PARIS51016->SetMinimum(0.001141154);
   Graph_efficiency_PARIS51016->SetMaximum(0.1416223);
   Graph_efficiency_PARIS51016->SetDirectory(nullptr);
   Graph_efficiency_PARIS51016->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS51016->SetLineColor(ci);
   Graph_efficiency_PARIS51016->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS51016->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS51016->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS51016->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS51016->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS51016->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS51016->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS51016->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS51016);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS5_fx1017[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS5_fy1017[9] = { 0.0904692, 0.1154751, 0.09812, 0.074943, 0.0508798, 0.042412, 0.0505626, 0.0469547, 0.0394444 };
   Double_t exp_PARIS5_fex1017[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS5_fey1017[9] = { 0.00452346, 0.005773755, 0.004906, 0.00374715, 0.00254399, 0.0021206, 0.00252813, 0.002347735, 0.00197222 };
   gre = new TGraphErrors(9,exp_PARIS5_fx1017,exp_PARIS5_fy1017,exp_PARIS5_fex1017,exp_PARIS5_fey1017);
   gre->SetName("exp_PARIS5");
   gre->SetTitle("PARIS 5 (235)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS51017 = new TH1F("Graph_exp_PARIS51017","PARIS 5 (235)",100,109.6035,1536.628);
   Graph_exp_PARIS51017->SetMinimum(0.02909451);
   Graph_exp_PARIS51017->SetMaximum(0.1296265);
   Graph_exp_PARIS51017->SetDirectory(nullptr);
   Graph_exp_PARIS51017->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS51017->SetLineColor(ci);
   Graph_exp_PARIS51017->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS51017->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS51017->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS51017->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS51017->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS51017->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS51017->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS51017->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS51017);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.0015);
   multigraph->SetMaximum(0.1416);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 5 (235)");
   pt->Draw();
   
   Double_t exp_PARIS5_fx1018[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS5_fy1018[9] = { 0.0904692, 0.1154751, 0.09812, 0.074943, 0.0508798, 0.042412, 0.0505626, 0.0469547, 0.0394444 };
   Double_t exp_PARIS5_fex1018[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS5_fey1018[9] = { 0.00452346, 0.005773755, 0.004906, 0.00374715, 0.00254399, 0.0021206, 0.00252813, 0.002347735, 0.00197222 };
   gre = new TGraphErrors(9,exp_PARIS5_fx1018,exp_PARIS5_fy1018,exp_PARIS5_fex1018,exp_PARIS5_fey1018);
   gre->SetName("exp_PARIS5");
   gre->SetTitle("PARIS 5 (235)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS51018 = new TH1F("Graph_exp_PARIS51018","PARIS 5 (235)",100,109.6035,1536.628);
   Graph_exp_PARIS51018->SetMinimum(0.02909451);
   Graph_exp_PARIS51018->SetMaximum(0.1296265);
   Graph_exp_PARIS51018->SetDirectory(nullptr);
   Graph_exp_PARIS51018->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS51018->SetLineColor(ci);
   Graph_exp_PARIS51018->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS51018->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS51018->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS51018->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS51018->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS51018->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS51018->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS51018->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS51018);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS5","Simulated","lp");

   ci = TColor::GetColor("#00ffff");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#00ffff");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(25);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS5","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_6__5->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_7
   TPad *c2_7__6 = new TPad("c2_7", "c2_7",0.01,0.01,0.3233333,0.3233333);
   c2_7__6->Draw();
   c2_7__6->cd();
   c2_7__6->Range(0.625,-0.0165375,4.375,0.1538375);
   c2_7__6->SetFillColor(0);
   c2_7__6->SetBorderMode(0);
   c2_7__6->SetBorderSize(2);
   c2_7__6->SetLogx();
   c2_7__6->SetGridx();
   c2_7__6->SetGridy();
   c2_7__6->SetFrameBorderMode(0);
   c2_7__6->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 6 (262)");
   
   Double_t efficiency_PARIS6_fx1019[92] = { 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380, 400,
   420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000, 1050,
   1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800, 1850,
   1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400, 4600,
   4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600, 7800,
   8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS6_fy1019[92] = { 0.001, 0.006, 0.099, 0.114, 0.104, 0.099, 0.101, 0.103, 0.095, 0.093, 0.109, 0.088, 0.078, 0.082, 0.071, 0.08, 0.069,
   0.062, 0.072, 0.064, 0.059, 0.062, 0.053, 0.051, 0.052, 0.053, 0.04, 0.037, 0.039, 0.035, 0.042, 0.041, 0.044,
   0.039, 0.037, 0.027, 0.025, 0.03, 0.021, 0.03, 0.03, 0.034, 0.027, 0.029, 0.029, 0.025, 0.023, 0.02, 0.026,
   0.032, 0.026, 0.028, 0.024, 0.025, 0.021, 0.019, 0.02, 0.008, 0.019, 0.013, 0.01, 0.011, 0.014, 0.007, 0.014,
   0.011, 0.009, 0.009, 0.01, 0.01, 0.012, 0.005, 0.002, 0.011, 0.008, 0.006, 0.008, 0.008, 0.009, 0.007, 0.009,
   0.008, 0.008, 0.01, 0.004, 0.007, 0.002, 0.008, 0.005, 0.005, 0.006, 0.005 };
   Double_t efficiency_PARIS6_fex1019[92] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS6_fey1019[92] = { 0.001, 0.00244949, 0.009949874, 0.01067708, 0.01019804, 0.009949874, 0.01004988, 0.01014889, 0.009746794, 0.009643651, 0.01044031, 0.009380832, 0.008831761, 0.009055385, 0.00842615, 0.008944272, 0.008306624,
   0.007874008, 0.008485281, 0.008, 0.007681146, 0.007874008, 0.00728011, 0.007141428, 0.007211103, 0.00728011, 0.006324555, 0.006082763, 0.006244998, 0.00591608, 0.006480741, 0.006403124, 0.00663325,
   0.006244998, 0.006082763, 0.005196152, 0.005, 0.005477226, 0.004582576, 0.005477226, 0.005477226, 0.005830952, 0.005196152, 0.005385165, 0.005385165, 0.005, 0.004795832, 0.004472136, 0.00509902,
   0.005656854, 0.00509902, 0.005291503, 0.004898979, 0.005, 0.004582576, 0.004358899, 0.004472136, 0.002828427, 0.004358899, 0.003605551, 0.003162278, 0.003316625, 0.003741657, 0.002645751, 0.003741657,
   0.003316625, 0.003, 0.003, 0.003162278, 0.003162278, 0.003464102, 0.002236068, 0.001414214, 0.003316625, 0.002828427, 0.00244949, 0.002828427, 0.002828427, 0.003, 0.002645751, 0.003,
   0.002828427, 0.002828427, 0.003162278, 0.002, 0.002645751, 0.001414214, 0.002828427, 0.002236068, 0.002236068, 0.00244949, 0.002236068 };
   gre = new TGraphErrors(92,efficiency_PARIS6_fx1019,efficiency_PARIS6_fy1019,efficiency_PARIS6_fex1019,efficiency_PARIS6_fey1019);
   gre->SetName("efficiency_PARIS6");
   gre->SetTitle("PARIS 6");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#ffcc00");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#ffcc00");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(26);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS61019 = new TH1F("Graph_efficiency_PARIS61019","PARIS 6",100,85.5,10990.5);
   Graph_efficiency_PARIS61019->SetMinimum(0);
   Graph_efficiency_PARIS61019->SetMaximum(0.1371448);
   Graph_efficiency_PARIS61019->SetDirectory(nullptr);
   Graph_efficiency_PARIS61019->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS61019->SetLineColor(ci);
   Graph_efficiency_PARIS61019->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS61019->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS61019->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS61019->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS61019->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS61019->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS61019->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS61019->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS61019);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS6_fx1020[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS6_fy1020[9] = { 0.0618753, 0.0773918, 0.0761478, 0.0528175, 0.0464953, 0.0387785, 0.0373599, 0.032999, 0.032928 };
   Double_t exp_PARIS6_fex1020[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS6_fey1020[9] = { 0.003093765, 0.00386959, 0.00380739, 0.002640875, 0.002324765, 0.001938925, 0.001867995, 0.00164995, 0.0016464 };
   gre = new TGraphErrors(9,exp_PARIS6_fx1020,exp_PARIS6_fy1020,exp_PARIS6_fex1020,exp_PARIS6_fey1020);
   gre->SetName("exp_PARIS6");
   gre->SetTitle("PARIS 6 (262)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS61020 = new TH1F("Graph_exp_PARIS61020","PARIS 6 (262)",100,109.6035,1536.628);
   Graph_exp_PARIS61020->SetMinimum(0.02628362);
   Graph_exp_PARIS61020->SetMaximum(0.08625937);
   Graph_exp_PARIS61020->SetDirectory(nullptr);
   Graph_exp_PARIS61020->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS61020->SetLineColor(ci);
   Graph_exp_PARIS61020->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS61020->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS61020->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS61020->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS61020->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS61020->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS61020->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS61020->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS61020);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.0005);
   multigraph->SetMaximum(0.1368);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 6 (262)");
   pt->Draw();
   
   Double_t exp_PARIS6_fx1021[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS6_fy1021[9] = { 0.0618753, 0.0773918, 0.0761478, 0.0528175, 0.0464953, 0.0387785, 0.0373599, 0.032999, 0.032928 };
   Double_t exp_PARIS6_fex1021[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS6_fey1021[9] = { 0.003093765, 0.00386959, 0.00380739, 0.002640875, 0.002324765, 0.001938925, 0.001867995, 0.00164995, 0.0016464 };
   gre = new TGraphErrors(9,exp_PARIS6_fx1021,exp_PARIS6_fy1021,exp_PARIS6_fex1021,exp_PARIS6_fey1021);
   gre->SetName("exp_PARIS6");
   gre->SetTitle("PARIS 6 (262)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS61021 = new TH1F("Graph_exp_PARIS61021","PARIS 6 (262)",100,109.6035,1536.628);
   Graph_exp_PARIS61021->SetMinimum(0.02628362);
   Graph_exp_PARIS61021->SetMaximum(0.08625937);
   Graph_exp_PARIS61021->SetDirectory(nullptr);
   Graph_exp_PARIS61021->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS61021->SetLineColor(ci);
   Graph_exp_PARIS61021->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS61021->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS61021->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS61021->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS61021->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS61021->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS61021->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS61021->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS61021);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS6","Simulated","lp");

   ci = TColor::GetColor("#ffcc00");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ffcc00");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(26);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS6","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_7__6->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_8
   TPad *c2_8__7 = new TPad("c2_8", "c2_8",0.3433333,0.01,0.6566667,0.3233333);
   c2_8__7->Draw();
   c2_8__7->cd();
   c2_8__7->Range(0.625,-0.02535,4.375,0.24815);
   c2_8__7->SetFillColor(0);
   c2_8__7->SetBorderMode(0);
   c2_8__7->SetBorderSize(2);
   c2_8__7->SetLogx();
   c2_8__7->SetGridx();
   c2_8__7->SetGridy();
   c2_8__7->SetFrameBorderMode(0);
   c2_8__7->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 7 (278)");
   
   Double_t efficiency_PARIS7_fx1022[92] = { 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380, 400,
   420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000, 1050,
   1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800, 1850,
   1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400, 4600,
   4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600, 7800,
   8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS7_fy1022[92] = { 0.004, 0.015, 0.181, 0.184, 0.183, 0.183, 0.18, 0.179, 0.169, 0.166, 0.164, 0.154, 0.147, 0.14, 0.134, 0.135, 0.129,
   0.122, 0.12, 0.12, 0.117, 0.113, 0.105, 0.096, 0.093, 0.09, 0.088, 0.086, 0.078, 0.079, 0.077, 0.073, 0.056,
   0.05, 0.049, 0.049, 0.049, 0.048, 0.046, 0.044, 0.044, 0.046, 0.043, 0.043, 0.046, 0.043, 0.043, 0.042, 0.039,
   0.036, 0.035, 0.034, 0.035, 0.033, 0.03, 0.027, 0.024, 0.026, 0.025, 0.023, 0.026, 0.021, 0.024, 0.017, 0.017,
   0.019, 0.013, 0.013, 0.016, 0.017, 0.013, 0.011, 0.016, 0.013, 0.017, 0.01, 0.013, 0.01, 0.01, 0.01, 0.012,
   0.012, 0.012, 0.009, 0.006, 0.006, 0.006, 0.008, 0.006, 0.004, 0.005, 0.008 };
   Double_t efficiency_PARIS7_fex1022[92] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS7_fey1022[92] = { 0.002, 0.003872983, 0.01345362, 0.01356466, 0.01352775, 0.01352775, 0.01341641, 0.01337909, 0.013, 0.0128841, 0.01280625, 0.01240967, 0.01212436, 0.01183216, 0.01157584, 0.01161895, 0.01135782,
   0.01104536, 0.01095445, 0.01095445, 0.01081665, 0.01063015, 0.01024695, 0.009797959, 0.009643651, 0.009486833, 0.009380832, 0.009273618, 0.008831761, 0.008888194, 0.008774964, 0.008544004, 0.007483315,
   0.007071068, 0.007, 0.007, 0.007, 0.006928203, 0.00678233, 0.00663325, 0.00663325, 0.00678233, 0.006557439, 0.006557439, 0.00678233, 0.006557439, 0.006557439, 0.006480741, 0.006244998,
   0.006, 0.00591608, 0.005830952, 0.00591608, 0.005744563, 0.005477226, 0.005196152, 0.004898979, 0.00509902, 0.005, 0.004795832, 0.00509902, 0.004582576, 0.004898979, 0.004123106, 0.004123106,
   0.004358899, 0.003605551, 0.003605551, 0.004, 0.004123106, 0.003605551, 0.003316625, 0.004, 0.003605551, 0.004123106, 0.003162278, 0.003605551, 0.003162278, 0.003162278, 0.003162278, 0.003464102,
   0.003464102, 0.003464102, 0.003, 0.00244949, 0.00244949, 0.00244949, 0.002828427, 0.00244949, 0.002, 0.002236068, 0.002828427 };
   gre = new TGraphErrors(92,efficiency_PARIS7_fx1022,efficiency_PARIS7_fy1022,efficiency_PARIS7_fex1022,efficiency_PARIS7_fey1022);
   gre->SetName("efficiency_PARIS7");
   gre->SetTitle("PARIS 7");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#999900");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#999900");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(27);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS71022 = new TH1F("Graph_efficiency_PARIS71022","PARIS 7",100,85.5,10990.5);
   Graph_efficiency_PARIS71022->SetMinimum(0.0018);
   Graph_efficiency_PARIS71022->SetMaximum(0.2171211);
   Graph_efficiency_PARIS71022->SetDirectory(nullptr);
   Graph_efficiency_PARIS71022->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS71022->SetLineColor(ci);
   Graph_efficiency_PARIS71022->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS71022->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS71022->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS71022->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS71022->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS71022->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS71022->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS71022->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS71022);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS7_fx1023[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS7_fy1023[9] = { 0.1829337, 0.1589657, 0.1389854, 0.0847459, 0.0708664, 0.056297, 0.0549926, 0.0472095, 0.0449159 };
   Double_t exp_PARIS7_fex1023[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS7_fey1023[9] = { 0.009146685, 0.007948285, 0.00694927, 0.004237295, 0.00354332, 0.00281485, 0.00274963, 0.002360475, 0.002245795 };
   gre = new TGraphErrors(9,exp_PARIS7_fx1023,exp_PARIS7_fy1023,exp_PARIS7_fex1023,exp_PARIS7_fey1023);
   gre->SetName("exp_PARIS7");
   gre->SetTitle("PARIS 7 (278)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS71023 = new TH1F("Graph_exp_PARIS71023","PARIS 7 (278)",100,109.6035,1536.628);
   Graph_exp_PARIS71023->SetMinimum(0.02772908);
   Graph_exp_PARIS71023->SetMaximum(0.2070214);
   Graph_exp_PARIS71023->SetDirectory(nullptr);
   Graph_exp_PARIS71023->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS71023->SetLineColor(ci);
   Graph_exp_PARIS71023->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS71023->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS71023->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS71023->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS71023->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS71023->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS71023->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS71023->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS71023);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.002);
   multigraph->SetMaximum(0.2208);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 7 (278)");
   pt->Draw();
   
   Double_t exp_PARIS7_fx1024[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS7_fy1024[9] = { 0.1829337, 0.1589657, 0.1389854, 0.0847459, 0.0708664, 0.056297, 0.0549926, 0.0472095, 0.0449159 };
   Double_t exp_PARIS7_fex1024[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS7_fey1024[9] = { 0.009146685, 0.007948285, 0.00694927, 0.004237295, 0.00354332, 0.00281485, 0.00274963, 0.002360475, 0.002245795 };
   gre = new TGraphErrors(9,exp_PARIS7_fx1024,exp_PARIS7_fy1024,exp_PARIS7_fex1024,exp_PARIS7_fey1024);
   gre->SetName("exp_PARIS7");
   gre->SetTitle("PARIS 7 (278)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS71024 = new TH1F("Graph_exp_PARIS71024","PARIS 7 (278)",100,109.6035,1536.628);
   Graph_exp_PARIS71024->SetMinimum(0.02772908);
   Graph_exp_PARIS71024->SetMaximum(0.2070214);
   Graph_exp_PARIS71024->SetDirectory(nullptr);
   Graph_exp_PARIS71024->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS71024->SetLineColor(ci);
   Graph_exp_PARIS71024->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS71024->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS71024->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS71024->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS71024->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS71024->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS71024->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS71024->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS71024);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS7","Simulated","lp");

   ci = TColor::GetColor("#999900");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#999900");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(27);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS7","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_8__7->Modified();
   c2->cd();
  
// ------------>Primitives in pad: c2_9
   TPad *c2_9__8 = new TPad("c2_9", "c2_9",0.6766667,0.01,0.99,0.3233333);
   c2_9__8->Draw();
   c2_9__8->cd();
   c2_9__8->Range(0.625,-0.023175,4.375,0.238575);
   c2_9__8->SetFillColor(0);
   c2_9__8->SetBorderMode(0);
   c2_9__8->SetBorderSize(2);
   c2_9__8->SetLogx();
   c2_9__8->SetGridx();
   c2_9__8->SetGridy();
   c2_9__8->SetFrameBorderMode(0);
   c2_9__8->SetFrameBorderMode(0);
   
   multigraph = new TMultiGraph();
   multigraph->SetName("");
   multigraph->SetTitle("PARIS 8 (305)");
   
   Double_t efficiency_PARIS8_fx1025[93] = { 90, 95, 100, 120, 140, 160, 180, 200, 220, 240, 260, 280, 300, 320, 340, 360, 380,
   400, 420, 440, 460, 480, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950, 1000,
   1050, 1100, 1150, 1200, 1250, 1300, 1350, 1400, 1450, 1500, 1550, 1600, 1650, 1700, 1750, 1800,
   1850, 1900, 1950, 2000, 2200, 2400, 2600, 2800, 3000, 3200, 3400, 3600, 3800, 4000, 4200, 4400,
   4600, 4800, 5000, 5200, 5400, 5600, 5800, 6000, 6200, 6400, 6600, 6800, 7000, 7200, 7400, 7600,
   7800, 8000, 8200, 8400, 8600, 8800, 9000, 9200, 9400, 9600, 9800, 10000 };
   Double_t efficiency_PARIS8_fy1025[93] = { 0.006, 0.036, 0.093, 0.174, 0.177, 0.176, 0.176, 0.176, 0.172, 0.172, 0.165, 0.153, 0.151, 0.144, 0.144, 0.139, 0.136,
   0.132, 0.131, 0.128, 0.125, 0.123, 0.123, 0.118, 0.105, 0.105, 0.098, 0.094, 0.09, 0.088, 0.085, 0.081, 0.079,
   0.069, 0.066, 0.069, 0.066, 0.061, 0.06, 0.061, 0.059, 0.058, 0.048, 0.049, 0.046, 0.048, 0.044, 0.042, 0.04,
   0.039, 0.033, 0.036, 0.034, 0.032, 0.027, 0.03, 0.027, 0.034, 0.031, 0.029, 0.028, 0.028, 0.025, 0.022, 0.018,
   0.021, 0.017, 0.017, 0.024, 0.02, 0.019, 0.019, 0.016, 0.017, 0.017, 0.018, 0.015, 0.016, 0.016, 0.011, 0.018,
   0.015, 0.014, 0.01, 0.014, 0.015, 0.014, 0.014, 0.015, 0.011, 0.015, 0.009, 0.012 };
   Double_t efficiency_PARIS8_fex1025[93] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
   0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t efficiency_PARIS8_fey1025[93] = { 0.00244949, 0.006, 0.009643651, 0.01319091, 0.01330413, 0.0132665, 0.0132665, 0.0132665, 0.01311488, 0.01311488, 0.01284523, 0.01236932, 0.01228821, 0.012, 0.012, 0.01178983, 0.0116619,
   0.01148913, 0.01144552, 0.01131371, 0.01118034, 0.01109054, 0.01109054, 0.01086278, 0.01024695, 0.01024695, 0.009899495, 0.00969536, 0.009486833, 0.009380832, 0.009219544, 0.009, 0.008888194,
   0.008306624, 0.008124038, 0.008306624, 0.008124038, 0.00781025, 0.007745967, 0.00781025, 0.007681146, 0.007615773, 0.006928203, 0.007, 0.00678233, 0.006928203, 0.00663325, 0.006480741, 0.006324555,
   0.006244998, 0.005744563, 0.006, 0.005830952, 0.005656854, 0.005196152, 0.005477226, 0.005196152, 0.005830952, 0.005567764, 0.005385165, 0.005291503, 0.005291503, 0.005, 0.004690416, 0.004242641,
   0.004582576, 0.004123106, 0.004123106, 0.004898979, 0.004472136, 0.004358899, 0.004358899, 0.004, 0.004123106, 0.004123106, 0.004242641, 0.003872983, 0.004, 0.004, 0.003316625, 0.004242641,
   0.003872983, 0.003741657, 0.003162278, 0.003741657, 0.003872983, 0.003741657, 0.003741657, 0.003872983, 0.003316625, 0.003872983, 0.003, 0.003464102 };
   gre = new TGraphErrors(93,efficiency_PARIS8_fx1025,efficiency_PARIS8_fy1025,efficiency_PARIS8_fex1025,efficiency_PARIS8_fey1025);
   gre->SetName("efficiency_PARIS8");
   gre->SetTitle("PARIS 8");
   gre->SetFillStyle(1000);

   ci = TColor::GetColor("#ff0033");
   gre->SetLineColor(ci);

   ci = TColor::GetColor("#ff0033");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(28);
   gre->SetMarkerSize(1.2);
   
   TH1F *Graph_efficiency_PARIS81025 = new TH1F("Graph_efficiency_PARIS81025","PARIS 8",100,81,10991);
   Graph_efficiency_PARIS81025->SetMinimum(0.003195459);
   Graph_efficiency_PARIS81025->SetMaximum(0.2089795);
   Graph_efficiency_PARIS81025->SetDirectory(nullptr);
   Graph_efficiency_PARIS81025->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_efficiency_PARIS81025->SetLineColor(ci);
   Graph_efficiency_PARIS81025->GetXaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS81025->GetXaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS81025->GetXaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS81025->GetYaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS81025->GetYaxis()->SetTitleFont(42);
   Graph_efficiency_PARIS81025->GetZaxis()->SetLabelFont(42);
   Graph_efficiency_PARIS81025->GetZaxis()->SetTitleOffset(1);
   Graph_efficiency_PARIS81025->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_efficiency_PARIS81025);
   
   multigraph->Add(gre,"APL");
   
   Double_t exp_PARIS8_fx1026[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS8_fy1026[9] = { 0.1669923, 0.1667509, 0.1309781, 0.0810829, 0.0698719, 0.0554681, 0.0543281, 0.0467986, 0.0438457 };
   Double_t exp_PARIS8_fex1026[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS8_fey1026[9] = { 0.008349615, 0.008337545, 0.006548905, 0.004054145, 0.003493595, 0.002773405, 0.002716405, 0.00233993, 0.002192285 };
   gre = new TGraphErrors(9,exp_PARIS8_fx1026,exp_PARIS8_fy1026,exp_PARIS8_fex1026,exp_PARIS8_fey1026);
   gre->SetName("exp_PARIS8");
   gre->SetTitle("PARIS 8 (305)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS81026 = new TH1F("Graph_exp_PARIS81026","PARIS 8 (305)",100,109.6035,1536.628);
   Graph_exp_PARIS81026->SetMinimum(0.02828456);
   Graph_exp_PARIS81026->SetMaximum(0.1887108);
   Graph_exp_PARIS81026->SetDirectory(nullptr);
   Graph_exp_PARIS81026->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS81026->SetLineColor(ci);
   Graph_exp_PARIS81026->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS81026->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS81026->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS81026->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS81026->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS81026->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS81026->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS81026->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS81026);
   
   multigraph->Add(gre,"P");
   multigraph->Draw("A");
   multigraph->GetXaxis()->SetLimits(10, 10000);
   multigraph->GetXaxis()->SetTitle("Energy (keV)");
   multigraph->GetXaxis()->SetLabelFont(42);
   multigraph->GetXaxis()->SetTitleOffset(1);
   multigraph->GetXaxis()->SetTitleFont(42);
   multigraph->GetYaxis()->SetTitle("Efficiency (%)");
   multigraph->GetYaxis()->SetLabelFont(42);
   multigraph->GetYaxis()->SetTitleFont(42);
   multigraph->SetMinimum(0.003);
   multigraph->SetMaximum(0.2124);
   
   pt = new TPaveText(0.3808362,0.9331242,0.6191638,0.995,"blNDC");
   pt->SetName("title");
   pt->SetBorderSize(0);
   pt->SetFillColor(0);
   pt->SetFillStyle(0);
   pt->SetTextFont(42);
   pt_LaTex = pt->AddText("PARIS 8 (305)");
   pt->Draw();
   
   Double_t exp_PARIS8_fx1027[9] = { 121.7817, 244.6975, 344.2785, 661.657, 778.904, 964.079, 1173.228, 1332.501, 1408.006 };
   Double_t exp_PARIS8_fy1027[9] = { 0.1669923, 0.1667509, 0.1309781, 0.0810829, 0.0698719, 0.0554681, 0.0543281, 0.0467986, 0.0438457 };
   Double_t exp_PARIS8_fex1027[9] = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
   Double_t exp_PARIS8_fey1027[9] = { 0.008349615, 0.008337545, 0.006548905, 0.004054145, 0.003493595, 0.002773405, 0.002716405, 0.00233993, 0.002192285 };
   gre = new TGraphErrors(9,exp_PARIS8_fx1027,exp_PARIS8_fy1027,exp_PARIS8_fex1027,exp_PARIS8_fey1027);
   gre->SetName("exp_PARIS8");
   gre->SetTitle("PARIS 8 (305)");

   ci = TColor::GetColor("#ff0000");
   gre->SetFillColor(ci);
   gre->SetFillStyle(3004);

   ci = TColor::GetColor("#ff0000");
   gre->SetLineColor(ci);
   gre->SetLineWidth(2);

   ci = TColor::GetColor("#ff0000");
   gre->SetMarkerColor(ci);
   gre->SetMarkerStyle(23);
   gre->SetMarkerSize(1.8);
   
   TH1F *Graph_exp_PARIS81027 = new TH1F("Graph_exp_PARIS81027","PARIS 8 (305)",100,109.6035,1536.628);
   Graph_exp_PARIS81027->SetMinimum(0.02828456);
   Graph_exp_PARIS81027->SetMaximum(0.1887108);
   Graph_exp_PARIS81027->SetDirectory(nullptr);
   Graph_exp_PARIS81027->SetStats(0);

   ci = TColor::GetColor("#000099");
   Graph_exp_PARIS81027->SetLineColor(ci);
   Graph_exp_PARIS81027->GetXaxis()->SetLabelFont(42);
   Graph_exp_PARIS81027->GetXaxis()->SetTitleOffset(1);
   Graph_exp_PARIS81027->GetXaxis()->SetTitleFont(42);
   Graph_exp_PARIS81027->GetYaxis()->SetLabelFont(42);
   Graph_exp_PARIS81027->GetYaxis()->SetTitleFont(42);
   Graph_exp_PARIS81027->GetZaxis()->SetLabelFont(42);
   Graph_exp_PARIS81027->GetZaxis()->SetTitleOffset(1);
   Graph_exp_PARIS81027->GetZaxis()->SetTitleFont(42);
   gre->SetHistogram(Graph_exp_PARIS81027);
   
   gre->Draw("p ");
   
   leg = new TLegend(0.6,0.7,0.9,0.9,NULL,"brNDC");
   leg->SetBorderSize(1);
   leg->SetLineColor(1);
   leg->SetLineStyle(1);
   leg->SetLineWidth(1);
   leg->SetFillColor(0);
   leg->SetFillStyle(1001);
   entry=leg->AddEntry("efficiency_PARIS8","Simulated","lp");

   ci = TColor::GetColor("#ff0033");
   entry->SetLineColor(ci);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0033");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(28);
   entry->SetMarkerSize(1.2);
   entry->SetTextFont(42);
   entry=leg->AddEntry("exp_PARIS8","Experimental","p");
   entry->SetLineColor(1);
   entry->SetLineStyle(1);
   entry->SetLineWidth(1);

   ci = TColor::GetColor("#ff0000");
   entry->SetMarkerColor(ci);
   entry->SetMarkerStyle(23);
   entry->SetMarkerSize(1.8);
   entry->SetTextFont(42);
   leg->Draw();
   c2_9__8->Modified();
   c2->cd();
   c2->Modified();
   c2->SetSelected(c2);
}
