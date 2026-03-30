// LoadRunUnfolding.C
// ------------------------------------------------------------
// Convenience loader: compiles/loads all macros needed by RunUnfolding.C
// in the correct order, then compiles/loads RunUnfolding.C.
//
// Usage:
//   root -l
//   .x LoadRunUnfolding.C
//   RunUnfolding();
//   // or, for response-matrix systematics (3 responses -> SysResp + Total cov):
//   // RunUnfolding_RespSys3(...);
//
// Notes:
// - Uses ACLiC ("+") compilation.
// - Safe to re-run; ROOT will reuse .so when up to date.

#include <TSystem.h>
#include <TROOT.h>
#include <iostream>
#include <vector>
#include <string>

static bool CompileOne(const char* path)
{
  if (!gSystem) return false;

  // "k" keeps the .so; "O" enables optimizations.
  // Return value: <0 on error; >=0 means success (compiled/loaded or already up-to-date).
  int rc = gSystem->CompileMacro(path, "kO");
  if (rc < 0) {
    std::cerr << "[LoadRunUnfolding] ERROR: CompileMacro failed for " << path << " (rc=" << rc << ")\n";
    return false;
  }
  std::cout << "[LoadRunUnfolding] OK: " << path << " (rc=" << rc << ")\n";
  return true;
}

void LoadRunUnfolding()
{
  // Compile prerequisites first (provides symbols referenced by RunUnfolding.C)
  const std::vector<std::string> prereq = {
    "IterativeUnfoldBayes.C",
    "IterativeUnfoldGold.C",
    "DirectSpectralUnfold.C",
    "DirectSpectralUnfold_THESIS.C"
  };

  bool ok = true;
  for (const auto& f : prereq) ok = CompileOne(f.c_str()) && ok;

  // Finally compile the driver
  ok = CompileOne("RunUnfolding.C") && ok;

  if (!ok) {
    std::cerr << "[LoadRunUnfolding] One or more macros failed to compile.\n";
  } else {
    std::cout << "[LoadRunUnfolding] All macros compiled/loaded. You can now call RunUnfolding().\n";
  }
}

// Allow `.x LoadRunUnfolding.C` to work (ROOT will call the function matching the file name)
void LoadRunUnfolding_C() { LoadRunUnfolding(); }
