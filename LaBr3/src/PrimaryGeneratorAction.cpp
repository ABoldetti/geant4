#include "PrimaryGeneratorAction.hpp"

#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4GeneralParticleSource.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"

PrimaryGeneratorAction::PrimaryGeneratorAction()
  : outfile(0)
{
  gun = InitializeGPS();
  
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{ 
  gun->GeneratePrimaryVertex(anEvent);
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete gun;
  delete outfile;
}

G4VPrimaryGenerator* PrimaryGeneratorAction::InitializeGPS(){
    G4GeneralParticleSource* gps = new G4GeneralParticleSource();
    //parrticle type
    G4ParticleTable* particleTable = G4ParticleTable::GetParticleTable();
    G4ParticleDefinition* gamma = particleTable->FindParticle("gamma");
    gps->GetCurrentSource()->SetParticleDefinition(gamma);

    // set energy distribution of the incoming particle
    G4SPSEneDistribution* eneDist = gps->GetCurrentSource()->GetEneDist();
    eneDist->SetEnergyDisType("Mono"); //Gauss
    eneDist -> SetMonoEnergy(1.0*MeV);

    // set spatial distribution
    G4SPSPosDistribution* posDist = gps -> GetCurrentSource()->GetPosDist();
    posDist->SetPosDisType("Beam"); //Point, Plane, Volume
    posDist->SetCentreCoords(G4ThreeVector(0.0*cm , 0.0*cm, -20.0*cm));
    posDist->SetBeamSigmaInX(1*mm);
    posDist->SetBeamSigmaInY(1*mm);

    // set angular distribution
    G4SPSAngDistribution *angDist = gps ->GetCurrentSource()->GetAngDist();
    angDist->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
    angDist->SetAngDistType("beam2d");
    angDist->SetBeamSigmaInAngX(1*mrad);
    angDist->SetBeamSigmaInAngY(1*mrad);
    angDist->DefineAngRefAxes("angref1" , G4ThreeVector(-1.,0.,0.));

    return gps;
}