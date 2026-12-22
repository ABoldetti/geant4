#pragma once

// Geant Derived
#include "G4VSensitiveDetector.hh"
#include "LaBr3Hit.hpp"
#include "G4SystemOfUnits.hh"

// User customized classes
#include "TrackParticle.hpp"
#include "TrackParentParticle.hpp"

class DetectorConstruction;
class RunAction;
class G4Step;
class G4TouchableHistory;
class G4HCofThisEvent // H(it) C(ollection) of this event

class SensitiveDetector: public G4VSensitiveDetector{
    public:
        SensitiveDetector( G4String SDname);
        ~SensitiveDetector();
    
    public:
        // Mandatory base class method, overloaded from the parent class
        G4bool ProcessHits( G4Step* step, G4TouchableHistory* ROhist);
        
        // optional method
        void Initialize( G4HCofThisEvent* HCE);
        void EndOfEvent( G4HCofThisEvent* HCE);
    
    private:
        typedef std::map<G4int, LaBr3Hit*> hitMap_t;
        hitMap_t hitMap;

        // hit collector
        LaBr3HitCollection* hitCollection;

        typedef std::map<G4int, TrackParticle*> trackMap_t;
        trackMap_t trackMap;

        typedef std::map<G4int, TrackParentParticle*> trackParentMap_t;
        trackParentMap_t trackParentMap;

    public:
        trackMap_t GetTrackMap() {return trackMap;} // negli header si possono definire solo In-line functions
        
};

