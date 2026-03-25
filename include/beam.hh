#ifndef BEAM_HH
#define BEAM_HH
#include "dist.hh"

inline void beam(G4int &cut) {

//Events that generate opticalphotons less than "cut" are aborted in EventAction.
//Values of these cuts can be adjusted depending on the position of Poisson-like distribution in the n_photons histogram,
//that may rely on the surface models.
static constexpr G4int cutList[14] = {10, 10, 10, 10, 10, 10, 10, 10, 7, 5, 5, 5, 5, 5};

if ((10 <= dist) && (dist <= 140) && (dist % 10 == 0)) cut = cutList[(dist / 10) - 1];

else {
    G4cerr << "Invalid Distance!" << G4endl;
    exit(0);
}

}

#endif