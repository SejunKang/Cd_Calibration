#ifndef EVENTACTION_HH
#define EVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4Types.hh"
#include "globals.hh"

class EventAction : public G4UserEventAction
{
public:
    EventAction();
    virtual ~EventAction();

    virtual void BeginOfEventAction(const G4Event *event) override;
    virtual void EndOfEventAction(const G4Event *event) override;

    //Functions for collecting physical properties for opticalphotons
    void AddOp();   //To count the number of generated photons in each event
    void AddDeltaE(G4double dE);    //To collect the energy deposit in the scintillator in each event
    void AddRef(G4int num);   //To count the number of total reflections in each event
    
private:
    G4int m_NOp;
    G4double m_DeltaE;
    G4int m_Rnum;
};

#endif