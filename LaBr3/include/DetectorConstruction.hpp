#pragma once
// header
#include "globals.hh"
#include "G4VUserDetectorConstruction.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"


// Import classes from other files;
// Once I initialized these classes i can call them inside the code
class G4LogicalVolume;
class G4VPhysicalVolume;
class G4Material;
class DetectorMessenger;

/* header used to define geometry
   The user is responsible for:
   - Definition of Material
   - Construction of Geometry
   - Implementation of mandatory method "Construct()"
*/

// creating a son class via public linking to another class
class DetectorConstruction: public G4VUserDetectorConstruction{
    public: 
        //! Constructor
        DetectorConstruction();
        //! Destructor
        ~DetectorConstruction();

    public:
        // Constructor geometry
        G4VPhysicalVolume* Construct(); // - Implementation of mandatory method "Construct()"
        
        // Update Geometry
        void UpdateGeometry();

        void SetPosition( G4ThreeVector);
    
    public:
        G4ThreeVector Position; 

    private:
        void DefineMaterials();

        void ComputeParamters();

        G4VPhysicalVolume* Construct_LaBr3Detector();

        
    
    private:
        // init all material types
        G4Material* vacuum;
        G4Material* LaBr3_mat;

        // init logical volumes
        G4LogicalVolume* logicWorld;
        G4LogicalVolume* LaBr3_log;

        // init Physical Volumes
        G4VPhysicalVolume* LaBr3_physic;

        /*--------------------------------------------
                        WORLD
           -------------------------------------------*/
        G4double halfWorldLenght;
        G4double LaBr3_radius;
        G4double LaBr3_halfLenght;


        
        DetectorMessenger* messenger;
};