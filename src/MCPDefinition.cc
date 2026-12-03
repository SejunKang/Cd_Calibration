#include "MCPDefinition.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4ProcessManager.hh"
#include "G4eMultipleScattering.hh"
#include "G4CoulombScattering.hh"
#include "G4eCoulombScatteringModel.hh"
#include "G4StepLimiter.hh"
#include "G4WentzelVIModel.hh"
#include "G4eIonisation.hh"
#include "G4hIonisation.hh"

void MCPDefinition::ConstructParticle() {
  G4ParticleTable* pTable = G4ParticleTable::GetParticleTable();
  G4ParticleDefinition* mcp = new G4ParticleDefinition(
    "mcp",             //name
    10 *MeV,           //mass -> Must be changed if simulated with other mCP mass models!
    0. *MeV,           //width
    0.001 *eplus,      //charge  
    1,                 //iSpin (=2J)
    0,                 //parity
    0,                 //C-conjugation
    0,                 //iIsospin (=2I)
    0,                 //iIsospin3 (=2I3)
    0,                 //G-parity
    "lepton",          //type
    1,                 //lepton number
    0,                 //baryon number
    31,                //PDG code (Corresponding to PYTHIA8 simulation)
    true,              //stability 
    -1.0,              //lifetime 
    nullptr            //decay table
    );
  //pTable -> Insert(mcp);

    G4ParticleDefinition* anti_mcp = new G4ParticleDefinition(
    "anti_mcp",        //name
    10 *MeV,           //mass -> Must be changed if simulated with other mCP mass models!
    0. *MeV,           //width
    -0.001 *eplus,     //charge
    1,                 //iSpin (=2J)
    0,                 //parity
    0,                 //C-conjugation
    0,                 //iIsospin (=2I)
    0,                 //iIsospin3 (=2I3)
    0,                 //G-parity
    "lepton",          //type
    1,                 //lepton number
    0,                 //baryon number
    -31,               //PDG code (Corresponding to PYTHIA8 simulation)
    true,              //stability
    -1.0,              //lifetime
    nullptr            //decay table
    );
  //pTable -> Insert(anti_mcp);
}

void MCPDefinition::ConstructProcess() {
//--------------------------------------------------------------------------------
//Erase all decay channels of neutral mesons and let them only decay into mCPs.
//Currently not in use. Instead using PYTHIA8 event data.
//--------------------------------------------------------------------------------
/*
  #include "G4DecayTable.hh"
  #include "G4PhaseSpaceDecayChannel.hh"

  //Neutral mesons that potentially decay into mCPs
  auto parTable = G4ParticleTable::GetParticleTable();
  auto pi0 = parTable -> FindParticle("pi0");
  auto eta = parTable -> FindParticle("eta");
  auto rho0 = parTable -> FindParticle("rho0");
  auto omega = parTable -> FindParticle("omega");
  auto phi = parTable -> FindParticle("phi");
  auto jpsi = parTable -> FindParticle("J/psi"); 

  //Erase old decay channels and insert the mCP decay branch
  if (auto* oldChannel = pi0 -> GetDecayTable()) {
    delete oldChannel; 
    pi0 -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_pi0 = new G4DecayTable();
  dTable_pi0 -> Insert(new G4PhaseSpaceDecayChannel("pi0", 1.0, 3, "gamma", "mcp", "anti_mcp"));
  pi0 -> SetDecayTable(dTable_pi0);

  if (auto* oldChannel = eta -> GetDecayTable()) {
    delete oldChannel; 
    eta -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_eta = new G4DecayTable();
  dTable_eta -> Insert(new G4PhaseSpaceDecayChannel("eta", 1.0, 3, "gamma", "mcp", "anti_mcp"));
  eta -> SetDecayTable(dTable_eta);

  if (auto* oldChannel = rho0 -> GetDecayTable()) {
    delete oldChannel; 
    rho0 -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_rho0 = new G4DecayTable();
  dTable_rho0 -> Insert(new G4PhaseSpaceDecayChannel("rho0", 1.0, 2, "mcp", "anti_mcp"));
  rho0 -> SetDecayTable(dTable_rho0);

  if (auto* oldChannel = omega -> GetDecayTable()) {
    delete oldChannel; 
    omega -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_omega = new G4DecayTable();
  dTable_omega -> Insert(new G4PhaseSpaceDecayChannel("omega", 1.0, 2, "mcp", "anti_mcp"));
  omega -> SetDecayTable(dTable_omega);

  if (auto* oldChannel = phi -> GetDecayTable()) {
    delete oldChannel; 
    phi -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_phi = new G4DecayTable();
  dTable_phi -> Insert(new G4PhaseSpaceDecayChannel("phi", 1.0, 2, "mcp", "anti_mcp"));
  phi -> SetDecayTable(dTable_phi);

  if (auto* oldChannel = jpsi -> GetDecayTable()) {
    delete oldChannel; 
    jpsi -> SetDecayTable(nullptr);
  }
  
  G4DecayTable* dTable_jpsi = new G4DecayTable();
  dTable_jpsi -> Insert(new G4PhaseSpaceDecayChannel("jpsi", 1.0, 2, "mcp", "anti_mcp"));
  jpsi -> SetDecayTable(dTable_jpsi);
*/
//--------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------

//--------------------------------------------------------------------------------
//mCP scattering models (WentzelVI model is used for multiple scattering)
//--------------------------------------------------------------------------------
  G4ParticleTable* parTable = G4ParticleTable::GetParticleTable();
  auto mcp = parTable -> FindParticle("mcp");
  auto anti_mcp = parTable -> FindParticle("anti_mcp");
  mcp -> SetApplyCutsFlag(true);
  anti_mcp -> SetApplyCutsFlag(true);

  for (auto p : {mcp, anti_mcp}) {
    if (!p) continue;
    auto PM = p -> GetProcessManager();
    if (!PM) continue;
    
    //Multiple Scattering
    auto msc = new G4eMultipleScattering();
    auto wentzelvi = new G4WentzelVIModel();
    msc -> SetEmModel(wentzelvi);
    PM -> AddProcess(msc, -1, 1, 1);

    //Coulomb Scattering
    auto coulomb = new G4CoulombScattering();
    auto CoulombModel = new G4eCoulombScatteringModel();
    //CoulombModel -> SetPolarAngleLimit(0.0); //To force Coulomb scattering events
    coulomb -> SetEmModel(CoulombModel);
    PM -> AddDiscreteProcess(coulomb);

    PM -> AddDiscreteProcess(new G4StepLimiter());
    PM -> AddProcess(new G4eIonisation(), -1, 2, 2);
    PM -> AddProcess(new G4hIonisation(), -1, 2, 2);
}

}
