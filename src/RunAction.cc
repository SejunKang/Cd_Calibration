#include "G4RunManager.hh"
#include "RunAction.hh"
#include "G4AnalysisManager.hh"
#include "PrimaryGeneratorAction.hh"
#include "TFile.h"

G4ThreadLocal eventList eid;
G4ThreadLocal trackList tid;
G4ThreadLocal G4int RunAction::fTotalEvents = 0;

RunAction::RunAction() : G4UserRunAction()
{
    G4AnalysisManager *AM = G4AnalysisManager::Instance();
    AM -> SetDefaultFileType("root");
    AM -> SetNtupleMerging(true);

    AM -> CreateNtuple("eventtree", "Data at event level");
    eid.pos = AM -> CreateNtupleDColumn(0, "zpos"); //Beam position
    eid.id = AM -> CreateNtupleIColumn(0, "eid");   //Event ID
    eid.num = AM -> CreateNtupleIColumn(0, "num");  //# of opticalphotons generated in each event 
    eid.hit = AM -> CreateNtupleIColumn(0, "hits"); //# of opticalphotons that reached the PMT in each event
    eid.np = AM -> CreateNtupleDColumn(0, "npe");   //NPE
    AM -> FinishNtuple(0);

    AM -> CreateNtuple("tracktree", "Data at track level");
    tid.pos = AM -> CreateNtupleDColumn(1, "zpos"); //Beam position
    tid.refl = AM -> CreateNtupleIColumn(1, "ref"); //# of total reflections for each opticalphoton
    tid.t = AM -> CreateNtupleDColumn(1, "time");   //Time that the opticalphoton reached the PMT
    AM -> FinishNtuple(1);

    AM -> CreateNtuple("gammatree", "Data from X-ray photons");
    AM -> CreateNtupleDColumn(2, "dedx");   //dE/dx of X-ray photons
    AM -> FinishNtuple(2);
}

RunAction::~RunAction()
{
}

void RunAction::BeginOfRunAction(const G4Run* run)
{
    fTotalEvents = run -> GetNumberOfEventToBeProcessed();
    G4AnalysisManager *AM = G4AnalysisManager::Instance();

    AM -> SetVerboseLevel(0);
    AM -> OpenFile();
}


void RunAction::EndOfRunAction(const G4Run* run)
{
    G4AnalysisManager *AM = G4AnalysisManager::Instance();
    AM -> Write();
    AM -> CloseFile();
}