#include "PrimaryGenerator.hh"

#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "Randomize.hh"
#include "G4IonTable.hh"
#include "G4GenericMessenger.hh"
#include <algorithm>
#include <cmath>

PrimaryGeneratorAction::PrimaryGeneratorAction() {
  fGun = new G4ParticleGun(1);

  auto* neutron = G4ParticleTable::GetParticleTable()->FindParticle("neutron");
  fGun->SetParticleDefinition(neutron);

  // Default direction (overwritten every time)
  fGun->SetParticleMomentumDirection(G4ThreeVector(0,0,1));
  fGun->SetParticleEnergy(1.0 * MeV);
  fGun->SetParticlePosition(G4ThreeVector(0,0,0));
  // --- Messenger pour piloter le mode depuis une macro ---
  fMessenger = new G4GenericMessenger(this, "/mygen/", "Primary generator control");

  fMessenger->DeclareProperty("useRDM", fUseRDM,
                              "If true: generate Cf-252 ion at rest (RDM handles decay/fission). "
                              "If false: use custom prompt-neutron generator.");

  fMessenger->DeclareProperty("Z", fZ, "Atomic number (default 98 for Cf).");
  fMessenger->DeclareProperty("A", fA, "Mass number (default 252).");
  // pas en rdm
  fMessenger->DeclareProperty("nuFixed", fNuFixed,
  "If >0, force a fixed prompt-neutron multiplicity per event (custom generator only).");
}

PrimaryGeneratorAction::~PrimaryGeneratorAction() {
  delete fMessenger;
  delete fGun;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event) {
  // =====================================================
  // MODE 1: RDM (ion Cf-252 au repos) -> Geant4 gère la SF
  // =====================================================
  if (fUseRDM) {
    auto* ion = G4IonTable::GetIonTable()->GetIon(fZ, fA, 0.0); // 0 keV excitation
    if (!ion) {
      G4cerr << "[PrimaryGenerator] ERROR: cannot get ion Z=" << fZ << " A=" << fA << G4endl;
      return;
    }

    fGun->SetParticleDefinition(ion);
    fGun->SetParticleEnergy(0.0); // au repos
    fGun->SetParticleMomentumDirection(G4ThreeVector(0,0,1)); // irrelevant at rest
    fGun->SetParticlePosition(SamplePositionOnSurface());

    fGun->GeneratePrimaryVertex(event);

    // Important: remettre le neutron comme particule par défaut pour ne pas "polluer"
    // si tu repasses en mode custom dans la même session.
    auto* neutron = G4ParticleTable::GetParticleTable()->FindParticle("neutron");
    fGun->SetParticleDefinition(neutron);
    return;
  }
  // 1) multiplicity (option to force high-multiplicity tails)
  const G4int nu = (fNuFixed > 0) ? fNuFixed : SampleNu();
  if (nu <= 0) return;
  // // 1) multiplicity
  // const G4int nu = SampleNu();
  // if (nu <= 0) return;

  // 2) correlated TKE
  const G4double TKE = SampleTKE_given_nu(nu);

  // 3) excitation budget
  G4double EStar = ComputeEStar(TKE);
  if (EStar <= fEps) return;

  // One event = one fission: emit sequential prompt neutrons
  for (G4int i = 0; i < nu; ++i) {
    const G4double Delta = fSnEff + fEgammaEff;

    if (EStar <= Delta + fEps) break; // physically cannot emit next neutron

    const G4double Emax = EStar - Delta;
    const G4double T = LevelDensityT(EStar);
    const G4double En = SampleMaxwellEvapEnergy(T, Emax);

    fGun->SetParticlePosition(SamplePositionOnSurface());
    fGun->SetParticleMomentumDirection(SampleDirectionIsotropic());
    fGun->SetParticleEnergy(En);

    fGun->GeneratePrimaryVertex(event);

    EStar -= (Delta + En);
    if (EStar <= fEps) break;
  }
}

G4int PrimaryGeneratorAction::SampleNu() const {
  // Truncated Gaussian -> integer
  for (int tries = 0; tries < 10000; ++tries) {
    const G4double x = G4RandGauss::shoot(fNuBar, fNuSigma);
    if (x < fNuMin || x > fNuMax) continue;
    return static_cast<G4int>(std::lround(x));
  }
  return static_cast<G4int>(std::lround(std::clamp(fNuBar, (G4double)fNuMin, (G4double)fNuMax)));
}

G4double PrimaryGeneratorAction::SampleTKE_given_nu(G4int nu) const {
  const G4double mean = fTKEBar - fTKE_k * (static_cast<G4double>(nu) - fNuBar);
  return G4RandGauss::shoot(mean, fTKESigma);
}

G4double PrimaryGeneratorAction::ComputeEStar(G4double TKE) const {
  const G4double EStar = fE0 - TKE;
  return (EStar > 0.) ? EStar : 0.;
}

G4double PrimaryGeneratorAction::LevelDensityT(G4double EStar) const {
  if (EStar <= fEps) return 0.05 * MeV;
  const G4double T = std::sqrt(EStar / fAlevel);
  return std::max(T, 0.05 * MeV);
}

G4double PrimaryGeneratorAction::SampleMaxwellEvapEnergy(G4double T, G4double Emax) const {
  // Sample from p(E) ∝ sqrt(E) exp(-E/T), truncated [0, Emax]
  // Generate Gamma(k=3/2, theta=T) and reject if > Emax.

  if (Emax <= fEps) return fEps;

  for (int tries = 0; tries < 20000; ++tries) {
    const G4double z = G4RandGauss::shoot(0., 1.);
    const G4double g_half = (z*z) * (T/2.0);

    const G4double u = std::max(1e-16, G4UniformRand());
    const G4double g_one = -T * std::log(u);

    const G4double E = g_half + g_one;
    if (E > 0. && E < Emax) return E;
  }
  return 0.5 * Emax;
}

G4ThreeVector PrimaryGeneratorAction::SampleDirectionIsotropic() const {
  const G4double cosT = 2.0*G4UniformRand() - 1.0;
  const G4double sinT = std::sqrt(std::max(0.0, 1.0 - cosT*cosT));
  const G4double phi  = twopi * G4UniformRand();
  return G4ThreeVector(sinT*std::cos(phi), sinT*std::sin(phi), cosT);
}

G4ThreeVector PrimaryGeneratorAction::SamplePositionOnSurface() const {
  switch (fSurfaceType) {
    case SurfaceType::DiskXY: return SampleOnDiskXY(fDiskRadius);
    case SurfaceType::Sphere: return SampleOnSphereSurface(fSphereRadius);
    default: return G4ThreeVector(0,0,0);
  }
}

G4ThreeVector PrimaryGeneratorAction::SampleOnDiskXY(G4double radius) const {
  // Uniform on disk area: r = R*sqrt(U), phi uniform
  const G4double u = G4UniformRand();
  const G4double r = radius * std::sqrt(u);
  const G4double phi = twopi * G4UniformRand();
  const G4double x = r * std::cos(phi);
  const G4double y = r * std::sin(phi);
  return G4ThreeVector(x, y, 0.0);
}

G4ThreeVector PrimaryGeneratorAction::SampleOnSphereSurface(G4double radius) const {
  // Uniform on sphere surface
  const G4double cosT = 2.0*G4UniformRand() - 1.0;
  const G4double sinT = std::sqrt(std::max(0.0, 1.0 - cosT*cosT));
  const G4double phi  = twopi * G4UniformRand();
  return G4ThreeVector(radius*sinT*std::cos(phi),
                       radius*sinT*std::sin(phi),
                       radius*cosT);
}