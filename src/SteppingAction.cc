#include "SteppingAction.hh"
#include "G4String.hh"
#include "G4VPhysicalVolume.hh"
#include "G4TrackStatus.hh"
#include "G4Step.hh"
#include "G4VProcess.hh"
#include "G4CsvAnalysisManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4LogicalSkinSurface.hh"
#include "G4TransportationManager.hh"

SteppingAction::SteppingAction(EventAction* EA): G4UserSteppingAction(), m_EA(EA)
{
}

SteppingAction::~SteppingAction()
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    G4CsvAnalysisManager* csvAM = G4CsvAnalysisManager::Instance();

    //Defining particle name
    G4String parName = step -> GetTrack() -> GetDefinition() -> GetParticleName();

    //Defining incident angle with respect to PMT surface
    //To perform angular acceptance analysis
    auto incvec = step -> GetDeltaPosition();
    //PMT normal vector = (0, 1, 0)
    G4double dotproduct = incvec.getY();
    G4double vecmag = incvec.mag();
    G4double Cos = (vecmag != 0.0) ? dotproduct/vecmag : 0.0;
    
    //Defining Creator Process
    const G4VProcess* creProc = step -> GetTrack() -> GetCreatorProcess();
    G4String creProcName = (creProc) ? creProc -> GetProcessName() : "Primary";

    //Defining Process for further usage
    /*
    const G4VProcess* proc = step -> GetPostStepPoint() -> GetProcessDefinedStep();
    G4String procname = (proc) ? proc -> GetProcessName() : "Undefined";    
    */

    //Define Physical Volume
    G4VPhysicalVolume* prePV = step -> GetPreStepPoint() -> GetPhysicalVolume();
    G4String namePrePV = prePV -> GetName();
	G4VPhysicalVolume* postPV = step -> GetPostStepPoint() -> GetPhysicalVolume();
	G4String namePostPV = (postPV != 0) ? postPV -> GetName() : "outside";

    //Define Kinetic Energy
    G4double preKinEgy  = step -> GetPreStepPoint()  -> GetKineticEnergy();
    G4double postKinEgy = step -> GetPostStepPoint() -> GetKineticEnergy();
    G4double Delegy = (preKinEgy - postKinEgy) /keV;

    //Define Momentum
    auto preMomentum = step -> GetPreStepPoint() -> GetMomentum();
    auto postMomentum = step -> GetPostStepPoint() -> GetMomentum();
    
    //Other Important Properties to Use
    G4int ENofStep = G4RunManager::GetRunManager() -> GetCurrentEvent() -> GetEventID();
    G4Track *track = step -> GetTrack();
    G4int num = (step -> GetTrack() -> GetCurrentStepNumber() - 1)*0.5; //Calculated the number of total refelctions by (step number before reaching PMT - 1)/2

//-----------------------------------------------------------------------------
//Surface Model 4 : Introduced in DetectorConstruction.cc
//-----------------------------------------------------------------------------
    
    //Creating Random Reflection for Surface Model 4. 
    //For the refleted photon momentum direciton theta, 
    //add a Gaussian random deviation angle phi with mean = 0, sigma = 0.01*theta.
    //Then rotate this deviated angle for random angle psi to create a conic angle distribution.
    G4ThreeVector momDir = track -> GetMomentumDirection();
    
    //Normal vector of scintillator surface
    G4ThreeVector normal = step -> GetPreStepPoint() -> GetTouchableHandle()
                            -> GetHistory() -> GetTopTransform().Inverse().TransformAxis(G4ThreeVector(0., 0., 1.));
    normal = normal.unit();

    //To find the "safe" step length to prevent the step from getting stuck at a surface
    //And push the reflection point according to the "safe" length
    //Currently using (0.05 mm)*normal instead of calculating "safety" to save CPU time
    /*
    G4double safety = nav -> ComputeSafety(step -> GetPreStepPoint() -> GetPosition());
    G4double pushDist = std::max(0.5 *mm, 0.5*safety);
    */

    if (parName == "opticalphoton" && namePrePV == "ScintPV" && namePostPV == "PhysicalWorld")
    {
        //Ideal refelction angle theta
        G4ThreeVector reflectDir = momDir - 2*momDir.dot(normal)*normal;
        reflectDir = reflectDir.unit();
        G4double theta = momDir.angle(normal);

        //Add Gaussian noise phi for surface roughness
        G4double sigma = 0.01*theta;
        G4double phi = G4RandGauss::shoot(0.0, sigma);
        G4ThreeVector orthogonalAxis = reflectDir.orthogonal();
        G4ThreeVector deviatedDir = reflectDir;
        deviatedDir.rotate(orthogonalAxis, phi); //Rotate reflection direction for phi
        
        //Create conic distribution
        G4double psi = G4UniformRand()*CLHEP::twopi; 
        deviatedDir.rotate(reflectDir, psi);    //Rotate the deviated direction randomly for psi

        G4ThreeVector newPos = step -> GetPreStepPoint() -> GetPosition() + normal*0.05 *mm;  
        //Slightly moved the reflection point for (0.05 mm)*normal to prevent the step from getting stuck at a surface.

        //Allocate the newly constructed reflection vector to navigator and set the physical quantities to the new steps
        track -> SetMomentumDirection(deviatedDir);
        track -> SetPosition(newPos);
        G4TransportationManager::GetTransportationManager() -> GetNavigatorForTracking() -> LocateGlobalPointAndSetup(newPos);
        track -> SetKineticEnergy(preKinEgy);
        track -> SetTrackStatus(fAlive);      
    }

//-----------------------------------------------------------------------------
//
//-----------------------------------------------------------------------------

    //Counting Optical Photons
    if (parName == "opticalphoton" && namePrePV == "ScintPV" && namePostPV == "PMTPhy" && creProcName == "Scintillation")
    {   
        //To send to EventAction.cc
        m_EA -> AddOp();
        m_EA -> AddRef(num);

        //To add to ntuples
        csvAM -> FillNtupleDColumn(0,0, postKinEgy /eV);   //Kinetic energy of opticalphotons
        csvAM -> FillNtupleIColumn(0,1,ENofStep);          //EventID of step
        csvAM -> FillNtupleDColumn(0,2,Cos);               //Cosine of photon incident angle
        csvAM -> AddNtupleRow(0);
   	    step -> GetTrack() -> SetTrackStatus(fStopAndKill); //Prevent photons from multiple tracking inside PMT
    }
    
    //Accumulate dE to get energy deposit
    if (parName == "gamma")
    {   
        m_EA -> AddDeltaE(Delegy);
    }
}