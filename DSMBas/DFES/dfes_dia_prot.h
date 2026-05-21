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

#ifndef _DFES_DIA_PROT_H
#define _DFES_DIA_PROT_H

/**
 ***************************************************************************************************
 * moduledescription
 *                     Definitions for diagnostic tester interface access to DFES
 *
 * scope               INTERN
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Mask definitions for handling of DiaP DTC: */
#define DFES_DIAP_FLT_ACT   0x8000u
#define DFES_DIAP_SPORADIC  0x4000u

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */
MEMLAY_USE_PROTRAM(extern uint8, DFES_stClearDTCGroupMskOrder);
MEMLAY_USE_PROTRAM(extern uint8, DFES_stClearDTCOriginMskOrder);


/* Prototypes */
/**************/
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DFES_GetClassVisibility(uint idxFES);
uint DFES_IsVisible (uint idxFES, uint clsMsk, uint stMsk, uint fltMsk);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_VisObsv(void);
__PRAGMA_USE__CODE__dsm__LowSpeed__END

#endif /* _DFES_DIA_PROT_H */
