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


#ifndef RBA_BYPDRV_CFG_CALPRMS_H
#define RBA_BYPDRV_CFG_CALPRMS_H

/*!
 * \rba_comp rba_Byp
 *  @{
 */

typedef enum
{
    rba_BypDrv_DisableHook_e  = 0,
    rba_BypDrv_EnableHook_e   = 1
} rba_BypDrv_HookEnable_ten;


/*************************/
/* Measurements for A2L  */
/*************************/

#define RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"



#define RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

/****************/
/* NoSerap-DATA */
/****************/

#define  RBA_BYP_START_SEC_CALIB_UNSPECIFIED
#include "rba_Byp_MemMap.h"



#define  RBA_BYP_STOP_SEC_CALIB_UNSPECIFIED
#include "rba_Byp_MemMap.h"



#define  RBA_BYP_START_SEC_CALIB_8
#include "rba_Byp_MemMap.h"



#define  RBA_BYP_STOP_SEC_CALIB_8
#include "rba_Byp_MemMap.h"

/***************/
/* DSERAP-DATA */
/****************/


/*! @} */

/* RBA_BYPDRV_CFG_CALPRMS_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
