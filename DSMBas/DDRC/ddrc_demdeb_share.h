/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _DDRC_DEMDEB_SHARE_H
#define _DDRC_DEMDEB_SHARE_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DDRC shared declarations with DemDeb module
 *
 * \scope           INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variable Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
/* end marker (excluded) of DFCs using debounce method "Time in row" */
extern const uint16 DSM_ctCfgPreDebTiMax;
/* end marker (excluded) of DFCs using debounce method "Event in row" */
extern const uint16 DSM_ctCfgPreDebEvntMax;
/* end marker (excluded) of DFCs using debounce method "Time up/down" */
extern const uint16 DSM_ctCfgPreDebTiUDMax;
/* end marker (excluded) of DFCs using debounce method "Event up/down" */
extern const uint16 DSM_ctCfgPreDebEvntUDMax;
/* end marker (excluded) of DFCs using debounce method "Time up/down small" */
extern const uint16 DSM_ctCfgPreDebTiUDSmMax;
/* end marker (excluded) of DFCs using debounce method "Event up/down small" */
extern const uint16 DSM_ctCfgPreDebEvntUDSmMax;
/* end marker (excluded) of DFCs using debounce method "Time in row small" */
extern const uint16 DSM_ctCfgPreDebTiSmMax;
/* end marker (excluded) of DFCs using debounce method "Event in row small" */
extern const uint16 DSM_ctCfgPreDebEvntSmMax;
/* end marker (excluded) of DFCs using debounce method "No debounce" */
extern const uint16 DSM_ctCfgPreDebNoDebMax;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR Time" */
extern const uint16 DSM_ctCfgPreDebArTimeMax;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR Counter" */
extern const uint16 DSM_ctCfgPreDebArCounterMax;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR CounterBasedClass" */
extern const uint16 DSM_ctCfgPreDebArCtrBaseClassMax;
/* end marker (excluded) of DFCs using debounce method "AUTOSAR MonInternal" */
extern const uint16 DSM_ctCfgPreDebArMonInternalMax;
/* end marker (excluded) of DFCs with native interface */
extern const uint16 DSM_ctCfgPreDebNativeMax;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* mapping table for class mechanism */
extern const uint16 DSM_idxCalibArCtrBaseClass[];
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* corresponds to Dem_Deb debounceLevel */
extern sint16 DDRC_ctArDebLvl[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8 DDRC_stLstRprtEve[]; /* corresponds to Dem_Deb lastReportedEvent */
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

#endif
