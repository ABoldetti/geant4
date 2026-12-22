#include "SensitiveDetector.hpp"
#include "G4Step.hh"
#include "Randomize.hh"
#include "G4HCofThisEvent.hh"
#include "G4HCtable.hh"
#include "G4SDManager.hh"
#include "G4UnitsTable.hh"
#include "G4TouchableHistory.hh"

// User 
#include "TrackParticle.hpp"
#include "TrackParentParticle.hpp"

SensitiveDetector::SensitiveDetector(G4String SDname) 
    : G4VSensitiveDetector(SDname)
{
    G4cout << "Creating SD with name" << SDname << G4endl;

    G4String myCollectionName = "LaBr3HitCollection";
    
    //! Mandatory
    // necessary to distinguish the detector
    collectionName.insert(myCollectionName)
}


SensitiveDetector::~SensitiveDetector(){}

G4bool SensitiveDetector::ProcessHits( G4Step* step, G4TouchableHistory* ROhist){
    // Performed everytime a G4step is taken in the logical volume to which the SensitiveDetector is attached to

    G4Touchable touchable = step ->GetPreStepPoint()->GetTouchableHandle();
    G4int copyNo = touchable->GetVolume(0)->GetCopyNo();
    G4int LaBr3Index = copyNo;
    // retrieve energy deposited
    G4double edep = step -> GetTotalEnergyDeposit();



    // Hit parts
    hitMap_t::iterator it = hitMap.find(LaBr3Index); // itera su tutta la mappa fino a trovare un elemento LaBr3Index
    LaBr3Hit* aHit = 0;
    if( it != hitMap.end()){
        // Found the Hit -> take the pointer
        aHit = it->second;
    }
    else{
        // No Hit -> create it
        aHit = new LaBr3Hit(LaBr3Index);
        hitMap.insert( std::make_pair(LaBr3Index, aHit));
        hitCollection->insert(aHit);
    }
    aHit -> AddEdep(edep); // AddEdep is a method of LaBr3Hit.hh to 
    return true;
}


void SensitiveDetector::Initialize(G4HCofThisEvent* HCE){
    // create collection
    hitCollection = new LaBr3HitCollection(GetName(), collectionName[0]);

    // to insert the collection in HCoftThisEvent we need to get the unique G4 assigned name by using the GetcollectionID() method
    G4int HCID = -1
    if(HCID<0) HCID = GetCollectionID(0); // this process is computationally heavy therefore we loop over this thing to remain the head
    HCE ->AddHitsCollection(HCID, hitCollection);
    hitCollection.clear();
}

void SensitiveDetector::EndOfEvent(G4HCofThisEvent*){
    hitCollection->PrintAllHits();
}