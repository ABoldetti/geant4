#include "DetectorMessenger.hpp"
#include "DetectorConstruction.hpp"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "G4UIcmdWithADoubleAndUnit.hh"
#include "G4UIcmdWithoutParameter.hh"
#include "G4UIcmdWithABool.hh"

DetectorMessenger::DetectorMessenger(DetectorConstruction* det)
    :detector(det),
    detDir(0)
{
    detDir = new G4UIdirectory("/det/");
    detDir -> SetGuidance("Detector Construction Commands");

    // X
    xShiftCmd = new G4UIcmdWithADoubleAndUnit("/det/xShift", this);
    xShiftCmd -> SetGuidance("Define xshift of detector");
    xShiftCmd -> SetParameterName("XShift" , true);
    xShiftCmd -> SetDefaultValue(0.);
    xShiftCmd -> SetUnitCategory("Lenght");
    xShiftCmd -> SetDefaultUnit("mm");

    // Y
    yShiftCmd = new G4UIcmdWithADoubleAndUnit("/det/yShift", this);
    yShiftCmd -> SetGuidance("Define yshift of detector");
    yShiftCmd -> SetParameterName("YShift" , true);
    yShiftCmd -> SetDefaultValue(0.);
    yShiftCmd -> SetUnitCategory("Lenght");
    yShiftCmd -> SetDefaultUnit("mm");

    updateCmd = new G4UIcmdWithoutParameter( "/det/update", this);
    updateCmd -> SetGuidance("force to recompute geometry");
    updateCmd -> SetGuidance("this commadn must be issued before starting /run/beamOn");
    updateCmd -> AvailableForStates(G4State_Idle);
}

DetectorMessenger::~DetectorMessenger(){
    delete xShiftCmd;
    delete yShiftCmd;
    delete updateCmd;
    delete detDir;
}
// in maniera analoga si possono settare diversi valori del rivelatore
void DetectorMessenger::SetNewValue(G4UIcommand* command, G4String newValue){
    if( command == xShiftCmd){
        G4ThreeVector pos = detector -> Position;
        pos.setX(xShiftCmd -> GetNewDoubleValue(newValue));
        detector -> SetPosition(pos);

    }
    if( command == xShiftCmd){
        G4ThreeVector pos = detector -> Position;
        pos.setY(xShiftCmd -> GetNewDoubleValue(newValue));
        detector -> SetPosition(pos);
    }
    detector -> UpdateGeometry();
}