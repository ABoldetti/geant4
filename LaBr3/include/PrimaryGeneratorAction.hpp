#pragma once


#include "G4VUserPrimaryGeneratorAction.hh"
#include <fstream>
#include "G4SystemOfUnits.hh"

G4VUserPrimaryGeneratorAction;

class G4VPrimaryGenerator;

class PrimaryGeneratorAction: public G4VUserPrimaryGeneratorAction{
    public:
        PrimaryGeneratorAction();
        ~PrimaryGeneratorAction();

        //! Mandatory
        // Defines primary particle 
        void GeneratePrimaries( G4Event *);

    private: 
        G4VPrimaryGenerator* InitializeGPS();
        G4VPrimaryGenerator* gun;
        std::ofstream* outfile;

};