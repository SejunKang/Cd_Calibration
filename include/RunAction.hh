#ifndef RUNACTION_HH
#define RUNACTION_HH

#include "G4UserRunAction.hh"
#include "G4Run.hh"
#include "globals.hh"

struct eventList {
	G4int pos;
	G4int id;
	G4int num;
	G4int hit;
	G4int np;
};

struct trackList {
	G4int pos;
	G4int refl;
	G4int t;
};

extern G4ThreadLocal eventList eid;
extern G4ThreadLocal trackList tid;

class RunAction : public G4UserRunAction
{
public:
    RunAction();
    virtual ~RunAction() override;
    virtual void BeginOfRunAction(const G4Run* run) override;
    virtual void EndOfRunAction(const G4Run* run) override;
    static G4ThreadLocal G4int fTotalEvents;
};

#endif