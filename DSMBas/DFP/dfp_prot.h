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

#ifndef _DFP_PROT_H
#define _DFP_PROT_H


/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - Legacy interface
 *
 * \scope      INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define  SY_DSM_FA_FADEMSK_ENABLE  0
#define  SY_DSM_SHADOW_ENABLE     0









/*
 ***************************************************************************************************
 * Variable Prototypes
 ***************************************************************************************************
 */

extern const uint16 DSM_DfpToDFC[];

__PRAGMA_USE__dsm__1_5ms__constant__arr8__START
extern const uint8 DSM_UDStep[];
__PRAGMA_USE__dsm__1_5ms__constant__arr8__END

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
extern const uint16 DSM_ctCfgDFPMax;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

/*
 ***************************************************************************************************
 * prototype definitions
 ***************************************************************************************************
 */

/* belongs to legacy interface - therefore here declared -> otherwise InfoTyp public  */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
InfoType DFES_GetInfoLine(uint idxFES);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



#endif
