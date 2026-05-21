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
</RBHead>*/

/*!
 * \rba_comp rba_Etks
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Etks.h"
#include "rba_Reg.h" /* required by rba_Etks_Prv.h */
#include "rba_Etks_Prv_CalPrms.h"
#include "rba_Etks_Prv.h"


#ifdef RBA_ETKS_ENABLE


/*************************/
/* Measurements for A2L  */
/*************************/


/****************/
/* NoSerap-DATA */
/****************/
#define RBA_ETKS_START_SEC_CALIB_8
#include "rba_Etks_MemMap.h"
const uint8 rba_Etks_stDisableDetection_C = 0;
#define RBA_ETKS_STOP_SEC_CALIB_8
#include "rba_Etks_MemMap.h"


/***************/
/* DSERAP-DATA */
/****************/




/* RBA_ETKS_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
