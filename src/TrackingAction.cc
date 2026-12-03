#include "TrackingAction.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"
#include "G4AnalysisManager.hh"
#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "G4Gamma.hh"
#include "G4OpticalPhoton.hh"

TrackingAction::TrackingAction() : G4UserTrackingAction()
{
}

TrackingAction::~TrackingAction()
{
}

std::map<G4int, GammaInfo> G4ThreadLocal TrackingAction::fGammaTrackMap;
std::map<G4int, GammaInfo>& TrackingAction::GetGammaTrackMap()
{
	return fGammaTrackMap;
}

std::map<G4int, PhotonInfo> G4ThreadLocal TrackingAction::fPhotonTrackMap;
std::map<G4int, PhotonInfo>& TrackingAction::GetPhotonTrackMap()
{
	return fPhotonTrackMap;
}

void TrackingAction::PreUserTrackingAction(const G4Track* track)
{
}

void TrackingAction::PostUserTrackingAction(const G4Track* track)
{
	G4AnalysisManager *AM = G4AnalysisManager::Instance();

    G4int trackID = track -> GetTrackID();

	//dE/dx informations of gamma
	if (track -> GetDefinition() == G4Gamma::GammaDefinition()) {
		auto FindIDGamma = fGammaTrackMap.find(trackID);
		if (FindIDGamma == fGammaTrackMap.end()) return;

		auto& GammaData = FindIDGamma -> second;

		if (GammaData.totaldx > 0 && GammaData.totaldE > 0) {
			G4double dedx = GammaData.totaldE/GammaData.totaldx;
			AM -> FillNtupleDColumn(2, 0, dedx);
			AM -> AddNtupleRow(2);
		}
		fGammaTrackMap.erase(FindIDGamma);
	}
	
	//Reflection informations of opticalphotons
	else if (track -> GetDefinition() == G4OpticalPhoton::OpticalPhotonDefinition()) {
		auto FindIDPhoton = fPhotonTrackMap.find(trackID);
		if (FindIDPhoton == fPhotonTrackMap.end()) return;

		auto& PhotonData = FindIDPhoton -> second;
		
		if (PhotonData.hitPMT) {
			AM -> FillNtupleDColumn(1, tid.pos, PrimaryGeneratorAction::fzpos);
			AM -> FillNtupleIColumn(1, tid.refl, PhotonData.ref);
			AM -> FillNtupleDColumn(1, tid.t, PhotonData.hitTime);
			AM -> AddNtupleRow(1);
		}
		fPhotonTrackMap.erase(FindIDPhoton);
	}
}