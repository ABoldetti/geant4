#include <stdio.h>

// graphics initialization
#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "G4Version.hh"
#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

// sim initialization [MUST BE INCLUDED]
#include "DetectorConstruction.hpp" // Geometry
#include "PrimaryGeneratorAction.hpp" // Primary Particles
#include "QGSP_BERT_HP.hh" //physics list           [this is the default physics list i can use my own instead]

// secondary
#include "RunAction.hh"
#include "EventAction.hh"




int main(int argc, char const *argv[])
{
    // Choose Random Engine
    // TRandom3 ROOT and has a period of 2^19937
    CLHEP::HepRandom::setTheEngine(new CLHEP::MTwistEngine());

    // Run Manager
    G4RunManager* runManager = new G4RunManager(); // "crea un'istanza della classe nell'HEAP"

    // Mandatory initialization classes
    GVUserDetectorConstruction* detector = new DetectorConstruction(); //GV is a virtual class, which is an imposed structure of multiple method with no link whatsoever but has to exist
    G4cout << "Setting detector construction" << G4endl;
    runManager -> SetUserInitialization(detector);

    G4VUserPhyiscsList * physics = new QGSP_BERT_HP();
    G4cout << "Setting Physics List" << G4endl;

    runManager -> SetUserInitialization(physics);
    G4VUserPrimaryGeneratorAction* gen_action = new PrimaryGeneratorAction();
    runManager -> SetUserAction(gen_action);


    // Optimal user integration classes
    EventAction* event_action = new EventAction();
    RunAction* run_action = new RunAction();
    runManager -> SetUserAction(event_action);
    runManager -> SetUserAction(run_action);

    // Initialize Simulation Kernel
    runManager -> Initialize();

    // Visualization and GUI
    G4VisManager* visManager = new G4VisExecutive();
    visManager -> Initialize();

    G4UImanager * UImanager = G4UIManager::GetUIpointer();

    if (argc!=1){
        // batch mode [AKA doesn't open GUI it just does the simulation]
        G4String command = "/control/execute ";
        G4String filename = argv[1]; // run0.mac
        UImanager -> ApplyCommand( command + filename)
    }
    else{
        G4UIExecutive* ui = new G4UIExecutive(argc, argv);
        if ( ui -> IsGUI()) UImanager -> ApplyCommand( "/control/execute visQT.mac");
        else UImanager -> ApplyCommand( "/control/execute vis.mac");
        ui -> SessionStart()
        delete ui;

    }
    delete runManager;
    return 0;

}
