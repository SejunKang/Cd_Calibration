#ifndef MCPDEFINITION_HH
#define MCPDEFINITION_HH

#include "G4VPhysicsConstructor.hh"
#include "G4MuBetheBlochModel.hh"
//#include "G4eBremsstrahlungModel.hh"
#include "G4MuBremsstrahlungModel.hh"
#include "G4MuPairProductionModel.hh"

class MCPDefinition : public G4VPhysicsConstructor {
public:
  MCPDefinition(const G4String& name="MCPDefinition") : G4VPhysicsConstructor(name) {}
  ~MCPDefinition() override = default;
  void ConstructParticle() override; 
  void ConstructProcess() override; 
};
#endif