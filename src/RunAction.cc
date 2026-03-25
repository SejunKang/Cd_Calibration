
#include "G4RunManager.hh"
#include "G4Run.hh"
#include "RunAction.hh"
#include "G4CsvAnalysisManager.hh"
#include "G4RootAnalysisManager.hh"
#include "dist.hh"

RunAction::RunAction() : G4UserRunAction()
{
}

RunAction::~RunAction()
{
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    G4cout << "Current Distance = " << dist << G4endl;      //Print out the current distance at run-level

    //csvAM: AnalysisManager for creating csv files that are further analyzed by photoncounting.C
    //Two csv files : numbers_nt_num.csv, numbers_nt_Eid.csv are created
    G4CsvAnalysisManager *csvAM = G4CsvAnalysisManager::Instance();
	csvAM -> SetVerboseLevel(0);

    csvAM -> OpenFile("numbers");

    //Create numbers_nt_num.csv
    csvAM -> CreateNtuple("num", "PMT hits");
    csvAM -> CreateNtupleDColumn(0, "num");    //Number of photons that entered the PMT
    csvAM -> CreateNtupleIColumn(0,"ENofStep");    //EventID of photons that entered the PMT
    csvAM -> CreateNtupleDColumn(0, "Cos");    //Incident angle when entering the PMT
    csvAM -> FinishNtuple(0);
    
    //Create numbers_nt_Eid.csv
    csvAM -> CreateNtuple("Eid", "Eid to delete");
    csvAM -> CreateNtupleIColumn(1, "ENofEvent");     //Collecting eventID of photons to discard invalid entries for QE analysis
    csvAM -> FinishNtuple(1);

    //rootAM: AnalysisManager for creating ROOT file that contains physical informations of opticalphotons
    G4RootAnalysisManager *rootAM = G4RootAnalysisManager::Instance();
	rootAM -> SetVerboseLevel(0);

    //File name format
	std::ostringstream oss;
	oss << "events/event_" << dist << ".root";  //Must create directory "events" before use

    rootAM -> OpenFile(oss.str());
    rootAM -> CreateNtuple("event", "MC truth");
    rootAM -> CreateNtupleDColumn(0, "dE"); //Energy deposit in scintillator
    rootAM -> CreateNtupleIColumn(0, "n_photons"); //Number of optical photons generated in each event
    rootAM -> CreateNtupleIColumn(0, "n_Ref"); //Number of total reflections of the photons before entering the PMT

    rootAM -> FinishNtuple(0);  
}

void RunAction::EndOfRunAction(const G4Run*)
{
    G4CsvAnalysisManager *csvAM = G4CsvAnalysisManager::Instance();
    csvAM -> Write();
    csvAM -> CloseFile();

    G4RootAnalysisManager *rootAM = G4RootAnalysisManager::Instance();
    rootAM -> Write();
    rootAM -> CloseFile();
}