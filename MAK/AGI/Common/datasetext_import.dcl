// ------------------------------------------------------------------
//
// - Einfuegen eines Objektspeichers in einen geoeffneten Projekt OSP
// - Einfuegen der zugelieferten AML
// - Ueberschreiben der Defaultparameter durch Projektkonfiguration
// - ggf. einfuegen eines Protokollabhaengigen Mappings
//
// Vorraussetzung: geöffneter Arbeits-OSP
//
// Übergabeparameter:
// P0:  Pfad, Name OSP-Datei
// P1:  Pfad, Name XOSP-Datei
// P2:  Pfad, Name AML-Datei
// P3:  Pfad, Name DEF_AML-Datei
// P4:  Pfad, Name ProjektParam-DCL-Datei
// P5:  Pfad, Name AddressMap-DCL-Datei
//
// ------------------------------------------------------------------

F_TOSP              = holeParameter( 0 )     // filename
F_TOSP_XML          = holeParameter( 1 )     // filename
F_AML               = holeParameter( 2 )     // filename
F_DEF_AML           = holeParameter( 3 )     // filename
F_Project_Param     = holeParameter( 4 )     // filename
F_AddressMapping    = holeParameter( 5 )     // filename


// --- oeffnen des zu importierenden OSP ----------------------------
wandleOSpUm( 'F_TOSP', 'F_TOSP_XML' )
//imFehlerfall("OSP-OBJ-OVERWRITTEN", exit)
oeffneOSp('F_TOSP_XML', Lesen)
  kdoOTypCheck(OSp, exit )
  // --- Name ermitteln -----------------------------------------------
  Name_8 = liefereName()
  // --- zum Projekt OPS zurueckkehren --------------------------------
  naechster()
// --- Objekte importieren und OSP schließen ------------------------
importiereObjekte('Name_8', j)
//imFehlerfall("OSP-OBJ-OVERWRITTEN")
vater()
schliesseOSp('Name_8')


sohn()
oeffnePV(,,BisAgIListe)
    kdoOTypCheck( PrV, exit )
    MyPrV = liefereName()

    // consistency checks
    // ...

//imFehlerfall("OSP-OBJ-OVERWRITTEN")
oeffneAgI(DATA_SET_EXT)
  kdoOTypCheck(AgI, exit )
  ruecksetzeAmlDef()
  setzeAmlDefAusDatei('F_DEF_AML')
  ruecksetzeAml()
  setzeAmlAusDatei('F_AML')
  ausfuehre('F_Project_Param')
vater()
schliesseAgI(j)
ausfuehre('F_AddressMapping')
vater()
schliessePV('MyPrV')
vater()
