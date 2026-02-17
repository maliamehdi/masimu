#pragma once

#include "G4VUserPrimaryGeneratorAction.hh"
#include "globals.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"
#include <CLHEP/Units/SystemOfUnits.h>
#include "G4GenericMessenger.hh"
class G4ParticleGun;
class G4Event;

class PrimaryGeneratorAction final : public G4VUserPrimaryGeneratorAction {
public:
  PrimaryGeneratorAction();
  ~PrimaryGeneratorAction() override;

  void GeneratePrimaries(G4Event* event) override;

private:
  // --- Sampling helpers
  G4int    SampleNu() const;                       // multiplicité ν (gaussienne tronquée)
  G4double SampleTKE_given_nu(G4int nu) const;      // corrélation TKE(ν)
  G4double ComputeEStar(G4double TKE) const;        // E* = E0 - TKE
  G4double LevelDensityT(G4double EStar) const;     // T = sqrt(E*/a)
  G4double SampleMaxwellEvapEnergy(G4double T, G4double Emax) const;

  G4ThreeVector SampleDirectionIsotropic() const;

  // Remember: "surfacique" -> pick one:
  enum class SurfaceType { DiskXY, Sphere };

  G4ThreeVector SamplePositionOnSurface() const;
  G4ThreeVector SampleOnDiskXY(G4double radius) const;
  G4ThreeVector SampleOnSphereSurface(G4double radius) const;

private:
  G4ParticleGun* fGun{nullptr};

  // --- Source surface at world center
  SurfaceType fSurfaceType{SurfaceType::DiskXY};

  // Disk in XY plane at z=0 (typical for a Cf deposit on a backing)
  G4double fDiskRadius{12.5 * CLHEP::mm};

  // Sphere surface radius (if you need it)
  G4double fSphereRadius{2.0 * CLHEP::mm};

  // --- Cf-252(sf) prompt neutrons: starter parameters (tune later)
  G4double fNuBar{3.76};
  G4double fNuSigma{1.26};
  G4int    fNuMin{0};
  G4int    fNuMax{12};

  G4double fTKEBar{184.0 * CLHEP::MeV};
  G4double fTKESigma{8.0 * CLHEP::MeV};
  G4double fTKE_k{1.0 * CLHEP::MeV};  // anticorrélation modeste

  G4double fE0{255.0 * CLHEP::MeV};   // E* = E0 - TKE

  G4double fSnEff{6 * CLHEP::MeV};
  G4double fEgammaEff{0.8 * CLHEP::MeV};

  G4double fAlevel{30.0 / CLHEP::MeV}; // ~A/8 MeV^-1

  G4double fEps{1e-6 * CLHEP::MeV};


  // --- mode switch: custom neutrons vs RDM ion Cf-252 ---
  G4bool fUseRDM{false};                 // false = ton générateur actuel
  G4GenericMessenger* fMessenger{nullptr};
  G4int fZ{98};                          // Cf
  G4int fA{252};                         // 252
  G4int fNuFixed = -1; // -1 => disabled
};