#include "G4MuonMinus.hh"
#include "PrimaryGeneratorAction.hh"
#include "G4ThreeVector.hh"
#include "G4ParticleDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4RandomTools.hh"

#include "G4Geantino.hh"
#include "G4IonTable.hh"

G4double PrimaryGeneratorAction::fzpos = 0.*cm;

PrimaryGeneratorAction::PrimaryGeneratorAction(): G4VUserPrimaryGeneratorAction()
{
    fPrimary = new G4ParticleGun();
	messenger = new G4GenericMessenger(this, "/gun/", "Primary control");
	messenger -> DeclarePropertyWithUnit("zpos", "cm", fzpos, "Cosmic muon z position");
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
    delete fPrimary;
	delete messenger;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event *event)
{
	auto parTable = G4ParticleTable::GetParticleTable();
	/*
	auto particle = parTable -> FindParticle("gamma");
   		fPrimary -> SetParticleDefinition(particle);
    	fPrimary -> SetParticleEnergy(22. *keV);
		fPrimary -> SetParticlePosition(G4ThreeVector(0., 5.0 *cm, fzpos));
	*/
		//Option 1: perpendicular to the scintillator surface
    	//fPrimary -> SetParticleMomentumDirection(G4ThreeVector(0., -1., 0.));

		//Option 2: 45 deg conic distribution
		//G4ThreeVector dir = G4RandomDirection(std::sqrt(0.5));
		//dir.rotateX(90. *deg);
		//fPrimary -> SetParticleMomentumDirection(dir);

		//Option 3: Decaying Cd109 directly

    	G4ParticleDefinition* ion =  G4IonTable::GetIonTable() -> GetIon(48, 109, 0.); //Cd-109 ion (Z = 48, A = 109)
    	fPrimary -> SetParticleDefinition(ion);
		fPrimary -> SetParticleEnergy(0.0);
    	fPrimary -> SetParticlePosition(G4ThreeVector(0., 5.0 *cm, fzpos));
    	fPrimary -> GeneratePrimaryVertex(event);
  		
    	fPrimary -> GeneratePrimaryVertex(event);
}                                                                                                       