#include "PrimaryGeneratorAction.hh"
#include "G4Gamma.hh"
#include "G4RandomTools.hh"
#include "beam.hh"
#include "dist.hh"

//Headers used for decaying Cd-109 nucleus itself
//#include "G4Geantino.hh"
//#include "G4IonTable.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction() : G4VUserPrimaryGeneratorAction()
{
  fPrimary = new G4ParticleGun();

  //22 keV X-ray beam source (Main decay product of Cd-109)
  fPrimary -> SetParticleDefinition(G4Gamma::Definition());
  fPrimary -> SetParticleEnergy(22. *keV);
  fPrimary -> SetParticleCharge(0. *eplus);
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fPrimary;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event *anEvent)
{
  //Beam position changes depending on the value of dist, which is controlled by dist.hh & beam.hh.
  G4int yPos = 75 - dist;  
  fPrimary -> SetParticlePosition(G4ThreeVector(0., yPos *cm, -25 *mm));

  //Random momentum distribution
  fPrimary -> SetParticleMomentumDirection(G4RandomDirection(std::sqrt(0.5));	//45 deg conic distribution
  fPrimary -> GeneratePrimaryVertex(anEvent);

//---------------------------------------------------------------------------------------------
//Decaying the Cd-109 nucleus itself instead of shooting X-ray photons (Currently Not in Use)
//---------------------------------------------------------------------------------------------
/*
  G4ParticleTable *particletable = G4ParticleTable::GetParticleTable();
  G4ParticleDefinition *particle = particletable -> FindParticle("geantino");

  if(particle == G4Geantino::Geantino()) {
    G4ParticleDefinition* ion =  G4IonTable::GetIonTable() -> GetIon(48, 109, 0.); //Cd-109 ion (Z = 48, A = 109)
    fPrimary -> SetParticleDefinition(ion);
    fPrimary -> SetParticlePosition(G4ThreeVector(0., yPos *cm, -25 *mm));
    fPrimary -> GeneratePrimaryVertex(anEvent);
  }
*/

}
