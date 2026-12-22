# 24 Marzo

## Geometria
### Unità di misura
Per definire una geometria non ci sono unità di misura di default. Ogni numero deve essere moltiplicato per una dimensione.



Esempio:
```cpp
#include"G4SystemOfUnits.hh"
G4double width = 5*m;
```

quando si vuole stampare un numero si deve dividere sempre per le unità

```cpp
G4cout << dE/MeV <<"MeV"<< G3endl;
```

mm, ns, MeV, eplus, kelvin,candela,mole, radian, steradian
are the only units possible, the other are derivatives

```cpp
G4cout << G4BestUnit(StepSize,[BOH])<< G4endl;
```

```cpp
G4UnitDefinition( name , symbol, category, value)
G4UnitDefinition( "grampercm2", "g/cm2" , "Massthickness" , g/cm2 );
```

```cpp
G4UnitsDefinition::PrintUnitsTable();
# nella interfaccia grafica basta /units/list
```

I due punti significa che stai chiamando un *singleton*, una classe che può essere chiamata una sola volta

### Materials

Caratteristiche macroscopiche di un materiale

G4Isotope, G4element per le proprietà microscopiche del materiale

G4Material descrive le proprietà macroscopiche del materiale

```cpp
G4Isotope( name, z, n ,a);
G4Element( G4String& name, G4string& symbol, G4int nIso);
G4Isotope::addIsotope(G4Element);
```

```cpp
G4Material* lAr = new G4Material( name , density, ncomp)
```
Create a material class and then add Elements that compose the material
```cpp
G4Elelement* elH = new G4Element(...);
G4Elelement* elO = new G4Element(...);

G4double density = 1;
G4Material* H2O = new G4Material(name, density, components);
H2O -> AddElelemtn(elH, 70*perCent);
H2O -> AddElelemtn(elO, 30*perCent);
```

Se voglio creare un gas devo specificare densità temperature a pressione.
```cpp
G4Elelement* elH = new G4Element(...);
G4Elelement* elO = new G4Element(...);

G4double density = 1;
G4Material* H2O = new G4Material(name, density, components , kStateGaas, temperature, pressure);
H2O -> AddElelemtn(elH, natoms = 1);
H2O -> AddElelemtn(elO, natoms = 2);
```

Il vuoto non esiste quindi prendiamo un gas molto molto rarefatto

### Material mixture

basta creare un gas con N moli di elemento 1, M moli di elemento 2, ecc per tutti i materiali necessari.

### Nist database
In generale in GEANT ci sono già dei database per importare i dati **NIST material database**

Preso direttamente dai dati del NIST miglior precisione dei dati

più di 3000 masse isotopiche

è possibile mischiare materiali definiti dal NIST e materiali custom

```cpp
G4NistManager* manager = G4NistManager::Instance();
G4Material* H2O = manager -> FindOrBuildMaterial("G4_WATER")

G4Material* newMaterial = manager -> ContructNewMaterial( "name", std::vector<G4String>&elelements, std::vector<G4double>& weights , density , isotopes )

G4double isotopeMass = manager ->GetMass( G4int Z , G4int N)
```

/control/matScan

### Descrizione della Geometria

per scrivere il rivelatore si deve derivare la classe dalla classe G4VUserDetectorConstruction

Affinchè venga riconosciuta come tale, bisogna implementare il metodo Construct();
Costruire i materiali necessari, specificare le forme e le dimensioni della geometria, posizionare la geometria nello spazio.

Incoltre si possono includere DIOCANE 

#### Creare un volume

- Shape & Size
- Logical Volume: si aggungono materiali, campi magnetici e se è "sensitive detector"
- Physical Volume: lo piazzo in un altro volume. (in un singolo posto o usando una funzione)

1) G4VSolid
shape, size
2) G4LogicalVolume
daughter physical volume, material, sensitivity, ecc
3) G4PhysicalVolume
place rotation


Di base i solidi sono dentro il CSG Constructed Solid Geometry per i più standard

Specific Solids per le cose più specifiche

BREP( Boundary REPresented)


Se la geometria è malformata, un modo per controllare è fare:
```cpp
/geometry/test/run
/geometry/test/grid_test
/geometry/test/cylinder_test
/geometry/test/line_test
/geometry/test/point_testxs
```

