#ifndef TrackingAction_h
#define TrackingAction_h 1

#include "G4UserTrackingAction.hh"
#include "globals.hh"
#include <map>

struct GammaInfo {
	G4double totaldE = 0;
	G4double totaldx = 0;
};

struct PhotonInfo {
    G4int ref = 0;
    G4bool hitPMT = false;
    G4double hitTime = 0.0;
};

class TrackingAction : public G4UserTrackingAction 
{

    public:
        TrackingAction();
        ~TrackingAction();

        virtual void PreUserTrackingAction(const G4Track* track);
        virtual void PostUserTrackingAction(const G4Track* track);

        static std::map<G4int, GammaInfo>& GetGammaTrackMap();
        static std::map<G4int, PhotonInfo>& GetPhotonTrackMap();

    private:
	    static G4ThreadLocal std::map<G4int, GammaInfo> fGammaTrackMap;
        static G4ThreadLocal std::map<G4int, PhotonInfo> fPhotonTrackMap;
};

#endif