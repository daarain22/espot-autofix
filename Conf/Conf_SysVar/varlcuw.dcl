// *************************************************************************
// *                                                                       *
// *                      ROBERT BOSCH GMBH                                *
// *                          STUTTGART                                    *
// *                                                                       *
// *          Alle Rechte vorbehalten - All rights reserved                *
// *                                                                       *
// *************************************************************************
//					    
// module:           varlcuw.dcl
//					   
// derived from:     --
//							   
// function:         DAMOS script for definition of parameter coding	
//					 of supervision relevant data
//					 (DAMOS-Script zur Definition der Variantenkodierung
//	  				 der überwachungsrelevanten Kenngrößen)
//
//	 
// FDEF:             %VARLCUW 2.10
//													  
//													 



//------------------------------------------------------------------------------
// definition of supervision relevant parameter coded data
// Definition der überwachungsrelevanten variantenkodierten Kenngrößen

// %DrvPrgSwt_DD
anfuegeVKg( DrvPrgSwt_numPrgTab_CUR,       "PedCh")

// %EngTrqPtd1.30
anfuegeVKg( MoX_trqEngAPP_MAP,             "PedCh")
anfuegeVKg( MoX_trqConvNT_MAP,             "PedCh")
anfuegeVKg( MoX_trqConvNAP_MAP,            "PedCh")

// %MoXDrDem
anfuegeVKg( MoX_numDrvPrgSprt_C,           "PedCh")

// %ACCPED_DRVDEMDES
anfuegeVKg( AccPed_trqEng0_MAP,            "PedCh")
anfuegeVKg( AccPed_trqEng1_MAP,            "PedCh")
anfuegeVKg( AccPed_trqEng2_MAP,            "PedCh")
anfuegeVKg( AccPed_trqEng3_MAP,            "PedCh")

//%Conv_LdData
anfuegeVKg( Conv_trqLdActv_CW,             "PedCh")
anfuegeVKg( Conv_trqLd_CW,                 "PedCh")

// -------------------------------------------------------------------------

