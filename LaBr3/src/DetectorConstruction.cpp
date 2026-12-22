// source
#include "DetectorConstruction.hpp"
#include "DetectorMessenger.hpp"

#include "G4Material.hh"
#include "G4Tubs.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"

#include "G4GeometryTolerance.hh"
#include "G4GeometryManager.hh"
#include "G4NistManager.hh"

#include "G4VisAttributes.hh"
#include "G4Colour.hh"

#include "SensitiveDetector.hpp"
#include "G4SDManager.hh"

// Include for the Update of the detector
#include "G4PhysicalVolumeStore.hh"
#include "G4LogicalVolumeStore.hh"
#include "G4SolidStore.hh"
#include "G4RunManager.hh"



DetectorConstruction::DetectorConstruction()
    // init members
    :vacumm(0),
    LaBr3_Mat(0),
    logicWorld(0),
    halfWorldLenght(5*m),
    Position(0.,0.,0.) //! Possibile errore: formato non corretto
{
    // Create a messenger (Custom UI commands)
    messenger = new DetectorMessenger(this);

    // Material definition
    DefineMaterials();

    // Geometrical definition
    ComputeParameters();
}

DetectorConstruction::~DetectorConstruction(){
    delete messenger;
    delete LaBr_Mat;
}

void DetectorConstruction::DefineMaterials(){
    // get material from NIST database
    G4NistManager* man = G4NistManager::Instance();
    man -> SetVerbose(2);

    // catch Lanthanum Definition inside Nist Database
    G4int LanthanumZ = 57;
    G4Element* La = man -> FindOrBuildElement(LanthanumZ);
    if(La) G4cout << "Lanthanum Retrieved" << G4endl;

    // catch Bromide Definition inside Nist Database
    G4int BromideZ = 57;
    G4Element* Br = man -> FindOrBuildElement(BromideZ);
    if(Br) G4cout << "Bromide Retrieved" << G4endl;

    // Building LaBr3 Material
    G4cout << "Building material" << G4endl;
    G4double LaBr3_density = 5.08 * g/cm3;
    G4int LaBr3_comp_atoms = 2;
    G4int n_La = 1;
    G4int n_Br = 3;

    LaBr3_mat = new G4Material("LaBr3_mat" , LaBr3_density, LaBr3_comp_atoms);

    // If fails it will unallocate the class and return 0 as address
    LaBr3_mat -> AddElement( La , n_La);
    LaBr3_mat -> AddElement( Br , n_Br);

    if(!LaBr3_mat) G4cout << "Problems Making LaBr3 Material"<< G4endl;

    vacuum = man -> FindOrBuildMaterial("G4_Galactic");
}

void DetectorConstruction::ComputeParamters(){

    // Half world lenght already defined
    // LaBr3 cylinder 3" x 3"

    LaBr3_radius = 3.81*cm; // 1.5in of radius
    LaBr3_halfLenght = 3.81*cm;
}

G4VPhysicalVolume* DetectorConstruction::Construct(){
    // - Implementation of mandatory method "Construct()"

    //! Not strictly needed but still a cap to the world size
    G4GeometryManager::GetInstance() -> SetWorldMaximumExtent(2*halfWorldLenght);


    G4cout << "Computed Tolerance = " << G4GeometryTolerance::GetInstance() -> GetSurfaceTolerance()/mm << G4endl;

    G4Box* solidWorld = new G4Box("world" , halfWorldLenght/* x */
                                           , halfWorldLenght/* y */ 
                                           , halfWorldLenght/* z */);
    
    logicWorld = new G4LogicalVolume(solidWorld , //corresponding G4Solid
                                     vacuum, // corresponding material
                                     "World",
                                     0, // Field Manager
                                     0, //Sensitive Detector
                                     0, //User Limits
                                     0) //Optimise
    
    // Must place the world physical volume unrotated at (0,0)
                                        // PV = Physical Volume
    G4VPhysicalVolume* phisWorld = new G4PVPlacement( 0 , //No rotation
                                                      G4ThreeVector(), // position at (0,0,0)
                                                      logicWorld,
                                                      "World",
                                                      0, //its mother volume
                                                      false, //no boolean operation
                                                      0), //copy numher
    // Visualization attributes

    G4Color
        green(0.0,1.0,0.0),
        blue(0.0,0.0,1.0),
        red(1.0,0.0,0.0),
        white(1.0,1.0,1.0),
        brown(0.4,0.4,0.1);

    logicWorld -> SetVisAttributes(G4VisAttributes::GetInvisible());
    Construct_LaBr3Detector();


    return physWorld;
}


DetectorConstruction::Construct_LaBr3Detector(){

    G4Color
        green(0.0,1.0,0.0),
        blue(0.0,0.0,1.0),
        red(1.0,0.0,0.0),
        white(1.0,1.0,1.0),
        brown(0.4,0.4,0.1);

    // Physical Volume
    G4Tubs* solidLaBr3 = new G4Tubs("solid_LaBr3", 0 , LaBr3_radius , LaBr3_halfLenght, 0*deg , 360*deg);

    LaBr3_log = G4LogicalVolume( solidLaBr3 , this->LaBr3_mat , "logic_LaBr3");

    G4int LaBr3_copy_number = 1;
    LaBr3_physic = new G4PVPlacement( 0 , //No rotation
                                    Position
                                    logicLaBr3,
                                    "phisic_LaBr3",
                                    logicWorld, //its mother volume
                                    false, //no boolean operation
                                    LaBr3_copy_number), //copy numher

    LaBr3_log -> SetVisAttributes(new G4VisAttributes(green));

    // define LaBr3 as Sensitive detector

    return LaBr3_physic;
}


void DetectorConstruction::UpdateGeometry(){
    G4GeometryManager::GetInstance() -> OpenGeometry;
    G4VPhysicalVolumeStore::GetInstance() -> Clean;
    G4VLogicalVolumeStore::GetInstance() -> Clean;
    G4VSolidStore::GetInstance() -> Clean;
    G4RunManager::GetRunManager() ->DefineWorldVolume(Construct())
    G4VPhi
}

void DetectorConstruction::SetPosition(G4ThreeVector pos){
    this -> Position = pos;
}