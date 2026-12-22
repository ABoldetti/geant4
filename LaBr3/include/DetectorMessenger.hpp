// This class provides user interface to detector construction. It allows to change x,y position of the detector
#pragma once



#include "globals.hh"
#include "G4UImessenger.hh"

#define DetectorMessenger_h 1

class DetectorConstruction;
class G4UIdirectory;
class G4UIcmdWithAString;
class G4UIcmdWithADoubleAndUnit;
class G4UIcmdWith3VectorAndUnit;
class G4UIcmdWithoutParameter;
class G4UIcmdWithABool;

class DetectorMessenger: public G4UImessenger{
    public:
        //! Constructor
        DetectorMessenger(DetectorConstruction* );
        //! Destructor
        ~DetectorMessenger();

        void SetNewValue(G4UIcommand*, G4String);
    private:
        DetectorConstruction* detector; // target class
        G4UIdirectory* detDir; // detector dir
        G4UIcmdWithADoubleAndUnit* xShiftCmd; // some x coordinates cmd
        G4UIcmdWithADoubleAndUnit* yShiftCmd; // some y coordinate cmd
        G4UIcmdWithoutParameter* updateCmd;

};

