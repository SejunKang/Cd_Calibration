#include "G4RunManager.hh"
#include "EventAction.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"
#include "G4ParticleDefinition.hh"
#include "RunAction.hh"
#include "G4Threading.hh"
#include "PrimaryGeneratorAction.hh"

using namespace std;

EventAction::EventAction() : G4UserEventAction()
{
	nPhot = 0;
	nHits = 0;
	npe_init = 0.0;
}

EventAction::~EventAction()
{
}

void EventAction::BeginOfEventAction(const G4Event *event)
{
	if (G4Threading::G4GetThreadId() == 0) {
    		G4int eventID = event -> GetEventID();
    		G4int TotalEvents = RunAction::fTotalEvents;
    		cerr << fixed << setprecision(2) << "\rProgress: " << eventID << " Completed out of " << TotalEvents << " Events" << flush;
	}

    nPhot = 0;
	nHits = 0;
	npe_init = 0.0;
}

void EventAction::EndOfEventAction(const G4Event *event)
{    
	G4int eventID = event -> GetEventID();
	G4AnalysisManager *AM = G4AnalysisManager::Instance();

	AM -> FillNtupleDColumn(0, eid.pos, PrimaryGeneratorAction::fzpos);
	AM -> FillNtupleIColumn(0, eid.id, eventID);
	AM -> FillNtupleIColumn(0, eid.num, nPhot);
	AM -> FillNtupleIColumn(0, eid.hit, nHits);
	AM -> FillNtupleDColumn(0, eid.np, npe_init);
	AM -> AddNtupleRow(0);
}

void EventAction::AddNum() 
{
	nPhot++;
}

void EventAction::AddHits() 
{
	nHits++;
}

void EventAction::AddNPE(G4double npe) 
{
	npe_init += npe;
}