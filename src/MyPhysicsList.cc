#include "MyPhysicsList.hh"
#include "G4EmStandardPhysics.hh"
#include "G4OpticalPhysics.hh"
#include "G4DecayPhysics.hh"
#include "G4RadioactiveDecayPhysics.hh"

MyPhysicsList::MyPhysicsList()
{
    //EM Physics
	RegisterPhysics (new G4EmStandardPhysics());

    //Optical Physics
	RegisterPhysics (new G4OpticalPhysics());

    //Decay Physics (Used for Cd-109 decay)
    RegisterPhysics (new G4DecayPhysics());
    RegisterPhysics (new G4RadioactiveDecayPhysics());
}

MyPhysicsList::~MyPhysicsList()
{
}