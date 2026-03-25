#include "G4RunManager.hh"
#include <ctime>
#include "EventAction.hh"
#include "G4Event.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "G4RootAnalysisManager.hh"
#include "G4CsvAnalysisManager.hh"
#include "G4ParticleDefinition.hh"
#include "beam.hh"

using namespace std;

EventAction::EventAction() : G4UserEventAction()
{
    //Initialization
    m_NOp = 0;
    m_DeltaE = 0;
    m_Rnum = 0;
}

EventAction::~EventAction()
{
}

void EventAction::BeginOfEventAction(const G4Event *event)
{
    //Count the current event and display it as percent (total 1000 events in each beam position)
    G4int eventID = event -> GetEventID();
    G4double percent = eventID / 10.0;  //eventID/1000*100 (%)
    cout << fixed << setprecision(1) << "\rProgress: " << percent << "%" << " Completed" << flush;
    
    //Initialization
	m_NOp = 0;
	m_DeltaE = 0;
    m_Rnum = 0;
}

void EventAction::EndOfEventAction(const G4Event *event)
{
    //Analysis Managers
    G4CsvAnalysisManager *csvAM = G4CsvAnalysisManager::Instance(); 
    G4RootAnalysisManager *rootAM = G4RootAnalysisManager::Instance();
   
    rootAM -> FillNtupleDColumn(0, 0, m_DeltaE);    //Energy deposit in scintillator
    rootAM -> FillNtupleIColumn(0, 1, m_NOp);       //Number of optical photons generated in each event
    rootAM -> FillNtupleIColumn(0, 2, m_Rnum);      //Number of total reflections of the photons before entering the PMT

    rootAM -> AddNtupleRow(0);

    //Selecting events that are not generating sufficient amount of photons (invalid events)
    //These invalid eventIDs are later used in QE analysis by photoncounting.C

    //Adjust the value of "cut" using the inline function beam() defined in beam.hh
    G4int cut;
    beam(cut);

    //If the amount of photons created are less than "cut", the eventIDs are collected in "numbers_nt_Eid.csv".
    if(m_NOp < cut)
    {
        G4int ENofEvent = event -> GetEventID();
        csvAM -> FillNtupleIColumn(1,0,ENofEvent);
        csvAM -> AddNtupleRow(1);
    }
}

//Accumulate number of opticalphotons
void EventAction::AddOp()
{
	m_NOp++;
}

//Accumulate dE
void EventAction::AddDeltaE(G4double dE)
{
	m_DeltaE += dE;
}

//Count the number of total reflections of every opticalphotons
void EventAction::AddRef(G4int num)
{
    m_Rnum += num;
}