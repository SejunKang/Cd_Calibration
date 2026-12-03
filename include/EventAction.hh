#ifndef EVENTACTION_HH
#define EVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4Event.hh"

class EventAction : public G4UserEventAction
{
	public:
 		EventAction();
 		virtual ~EventAction();
 		virtual void BeginOfEventAction(const G4Event *event) override;
 		virtual void EndOfEventAction(const G4Event *event) override;
		void AddNum();
		void AddHits();
		void AddNPE(G4double npe);

	private:
		G4int nPhot;
		G4int nHits;
		G4double npe_init;
};

#endif
