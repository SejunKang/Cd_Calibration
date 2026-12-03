#ifndef PMTANALYSIS_HH
#define PMTANALYSIS_HH

#include "TGraph.h"
#include "TSpline.h"
#include "G4SystemOfUnits.hh"
#include "G4ThreeVector.hh"

namespace PMTAnalysis {
    //Function to apply quantum efficiency
    inline G4double GetQE(const G4double E) {
        static G4ThreadLocal TGraph* qeGraph = nullptr;
        static G4ThreadLocal TSpline5* qeSpline = nullptr;

        if (!qeSpline) {
            G4double energy[72] = {
                        1.77*eV, 1.77*eV, 1.78*eV, 1.79*eV, 1.79*eV, 1.8*eV, 1.81*eV, 1.82*eV, 1.83*eV, 1.83*eV, 1.84*eV, 1.85*eV, 1.86*eV, 1.87*eV, 1.87*eV,
                        1.88*eV, 1.9*eV, 1.9*eV, 1.92*eV, 1.93*eV, 1.94*eV, 1.95*eV, 1.96*eV, 1.97*eV, 1.98*eV, 1.99*eV, 2.01*eV, 2.02*eV, 2.04*eV, 2.06*eV,
                        2.08*eV, 2.11*eV, 2.14*eV, 2.18*eV, 2.21*eV, 2.23*eV, 2.27*eV, 2.29*eV, 2.31*eV, 2.34*eV, 2.37*eV, 2.41*eV, 2.47*eV, 2.53*eV, 2.6*eV,
                        2.67*eV, 2.74*eV, 2.83*eV, 2.92*eV, 3.03*eV, 3.13*eV, 3.24*eV, 3.34*eV, 3.47*eV, 3.62*eV, 3.76*eV, 3.92*eV, 4.05*eV, 4.17*eV, 4.23*eV,
                        4.3*eV, 4.37*eV, 4.41*eV, 4.46*eV, 4.51*eV, 4.55*eV, 4.6*eV, 4.66*eV, 4.71*eV, 4.76*eV, 5.0*eV, 5.0*eV};

            G4double QE[72] = {
                        0.0, 0.0, 0.0003, 0.0004, 0.0004, 0.0005, 0.0006, 0.0007, 0.0009, 0.0011, 0.0013, 0.0015, 0.0018, 0.0022, 0.0026,
                        0.0031, 0.0036, 0.0043, 0.0051, 0.0059, 0.0067, 0.0077, 0.0087, 0.0098, 0.0115, 0.0135, 0.0157, 0.0184, 0.0219, 0.0252,
                        0.029, 0.0339, 0.0397, 0.0456, 0.0534, 0.0603, 0.0693, 0.0825, 0.0933, 0.1072, 0.1233, 0.1369, 0.1547, 0.1658, 0.181,
                        0.1974, 0.2192, 0.2351, 0.2434, 0.2521, 0.2565, 0.261, 0.261, 0.2565, 0.2434, 0.227, 0.2045, 0.181, 0.1547, 0.1322,
                        0.111, 0.0933, 0.077, 0.0635, 0.0515, 0.0425, 0.0351, 0.0295, 0.0248, 0.0208, 0.0, 0.0};

            qeGraph = new TGraph(72, energy, QE);
            qeSpline = new TSpline5("qeSpline", qeGraph);    
        }

        if (E > 5.0*eV || E < 1.77*eV) return 0.0;
        else return qeSpline -> Eval(E);
    }

    //Function to apply angular response
    inline G4double GetAR(const G4double cosTheta) {
        static G4ThreadLocal TGraph* arGraph = nullptr;
        static G4ThreadLocal TSpline5* arSpline = nullptr;

        if (!arSpline) {
            G4double cosVal[19] = {
                        0.013, 0.101, 0.183, 0.269, 0.358, 0.434, 0.502, 0.572, 0.646, 
                        0.711, 0.766, 0.82, 0.867, 0.908, 0.939, 0.966, 0.983, 0.996, 1.0};

            G4double AR[19] = {
                        0.0246, 0.0881, 0.2049, 0.334, 0.4365, 0.5225, 0.6168, 0.6578, 0.709, 
                        0.7418, 0.7848, 0.7992, 0.8094, 0.8176, 0.8176, 0.8197, 0.8176, 0.8197, 0.832};

            arGraph = new TGraph(19, cosVal, AR);
            arSpline = new TSpline5("arSpline", arGraph);
        }
        
        if (cosTheta > 1.0 || cosTheta < 0.013) return 0.0;
        else return arSpline -> Eval(cosTheta);
    }

    //Function to count NPE from the number of photons
    inline G4double GetNPE(const G4double photonE, const G4ThreeVector& photonMomentum, const G4ThreeVector& surfaceNormal) {
        //Get cos values of the incident photons
        double cosT = std::abs(photonMomentum.unit().dot(surfaceNormal.unit()));
            
        //NPE = QE*AR
        return GetQE(photonE)*GetAR(cosT);
    }
}
#endif