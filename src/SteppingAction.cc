#include "SteppingAction.hh"
#include "RunAction.hh"
#include "G4VPhysicalVolume.hh"
#include "G4TrackStatus.hh"
#include "G4Step.hh"
#include "G4VProcess.hh"
#include "G4AnalysisManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4Track.hh"
#include "PMTAnalysis.hh"
#include "TrackingAction.hh"
#include "G4OpBoundaryProcess.hh"
#include "G4ProcessManager.hh"
#include <map>

SteppingAction::SteppingAction(EventAction* event) : G4UserSteppingAction(), fEvent(event)
{
}

SteppingAction::~SteppingAction()
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    G4AnalysisManager* AM = G4AnalysisManager::Instance();
    G4int eventID = G4RunManager::GetRunManager() -> GetCurrentEvent() -> GetEventID();
    G4int parentID = step -> GetTrack() -> GetParentID();
    G4Track *track = step -> GetTrack();
    G4int trackID = track -> GetTrackID();

    //Defining particle name
    G4String parName = step -> GetTrack() -> GetDefinition() -> GetParticleName();

    //Defining process
    const G4VProcess* creProc = step -> GetTrack() -> GetCreatorProcess();
    G4String creProcName;
    if (creProc) creProcName = creProc -> GetProcessName();
    else creProcName = "primary";
    const G4VProcess* proc = step -> GetPostStepPoint() -> GetProcessDefinedStep();
    G4String procName = proc -> GetProcessName();    

    //Defining Physical Volume
    G4String namePostPV;
    G4VPhysicalVolume* postPV = step -> GetPostStepPoint() -> GetPhysicalVolume();
    if (postPV != 0) namePostPV = postPV -> GetName();
    else namePostPV = "outside";

    G4String namePrePV;
    G4VPhysicalVolume* prePV = step -> GetPreStepPoint() -> GetPhysicalVolume();
    namePrePV = prePV -> GetName();

    //Defining position
    G4ThreeVector prePos = step -> GetPreStepPoint() -> GetPosition();
    G4ThreeVector postPos = step -> GetPostStepPoint() -> GetPosition();
    G4double dx = step -> GetStepLength() /mm;

    //Defining Kinetic Energy
    G4double preKinEgy  = step -> GetPreStepPoint()  -> GetKineticEnergy();
    G4double postKinEgy = step -> GetPostStepPoint() -> GetKineticEnergy();
    G4double dE = step -> GetTotalEnergyDeposit() /eV;

    //Defining Momentum
    auto preMomentum = step -> GetPreStepPoint() -> GetMomentum();
    auto postMomentum = step -> GetPostStepPoint() -> GetMomentum();

    //Normal vector of PMT surface
    G4ThreeVector pmtNormal(0.0, 0.0, 1.0);

    //Boundary process defintion
    static G4ThreadLocal G4OpBoundaryProcess* boundaryProcess = nullptr;
    if (!boundaryProcess) {
        G4ProcessManager* pm = track -> GetDefinition() -> GetProcessManager();
        G4ProcessVector* pv = pm -> GetProcessList();
        for (G4int i = 0; i < pv -> entries(); i++) {
            if ((*pv)[i] -> GetProcessName() == "OpBoundary") {
                boundaryProcess = dynamic_cast<G4OpBoundaryProcess*>((*pv)[i]);
                break;
            }
        }
    }

    if (boundaryProcess) {
        G4OpBoundaryProcessStatus status = boundaryProcess -> GetStatus();

        //Count the number of total reflections
        if (parName == "opticalphoton") {
            if (status == FresnelReflection || status == TotalInternalReflection || status == LambertianReflection || 
                status == LobeReflection || status == SpikeReflection || status == BackScattering) {
                    TrackingAction::GetPhotonTrackMap()[trackID].ref++;
            }
        }
    }

    //Count the number of the generated optical photons at each event
    if (parName == "opticalphoton" && track -> GetCurrentStepNumber() == 1 && step -> GetPreStepPoint() -> GetStepStatus() == fUndefined) {
        fEvent -> AddNum();
    }

    //Find NPE & total reflections as opticalphotons reach the PMT
    if (parName == "opticalphoton" && namePostPV == "PMTPhy" && namePrePV == "ScintPV") {
        TrackingAction::GetPhotonTrackMap()[trackID].hitPMT = true;
        TrackingAction::GetPhotonTrackMap()[trackID].hitTime = step -> GetPreStepPoint() -> GetGlobalTime();
        fEvent -> AddHits();
        fEvent -> AddNPE(PMTAnalysis::GetNPE(preKinEgy, preMomentum, pmtNormal));
        track -> SetTrackStatus(fStopAndKill);  
    }

    //Energy deposit of X-rays
    if (parName == "gamma" && namePrePV == "ScintPV" && namePostPV == "ScintPV") {
        if (dE >= 0 && dx > 0) {
            auto& GammaData = TrackingAction::GetGammaTrackMap()[trackID];
		    GammaData.totaldE += dE;
		    GammaData.totaldx += dx;
        }
    }
}