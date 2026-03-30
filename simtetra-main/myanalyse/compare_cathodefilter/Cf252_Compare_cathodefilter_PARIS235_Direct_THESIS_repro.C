// Auto-generated reproducibility macro
// Usage in ROOT:
//   .x compare_cathodefilter/Cf252_Compare_cathodefilter_PARIS235_Direct_THESIS_repro.C

void rerun_compare()
{
  gROOT->ProcessLine(".L CompareUnfoldWithReference.C+");
  CompareUnfoldWithReference("perMeVperFission_cathodefilter/cathodefilter_20260311_114635/cathodefilter_PARIS235_SpectrumProperties_Direct_THESIS.root",
                            "final_spectrum_per_fission_per_MeV",
                            "",
                            1,
                            "252Cf_PFG_ref.txt",
                            true,
                            "compare_cathodefilter/Cf252_Compare_cathodefilter_PARIS235_Direct_THESIS");
}
