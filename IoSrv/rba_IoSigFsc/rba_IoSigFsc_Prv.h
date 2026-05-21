
/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGFSC_PRV_H
#define RBA_IOSIGFSC_PRV_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigFsc.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/* Enum for the driver state */
typedef enum
{
    RBA_IOSIGFSC_STATE_POWER_ON = 0,
    RBA_IOSIGFSC_STATE_READY    = 1
} rba_IoSigFsc_Prv_DriverState_ten;


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IOSIGFSC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"
extern rba_IoSigFsc_Prv_DriverState_ten rba_IoSigFsc_Prv_DriverState_en;
#define RBA_IOSIGFSC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

#define  RBA_IOSIGFSC_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

// Pointer to the selected post-build configuration data set
extern const rba_IoSigFsc_Prv_PbConfig_tst * rba_IoSigFsc_Prv_PbConfig_pcst;

#define  RBA_IOSIGFSC_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoSigFsc_Cfg_MemMap.h"

/*
 **********************************************************************************************************************
 * Inlines
 **********************************************************************************************************************
*/

LOCAL_INLINE void rba_IoSigFsc_Prv_CheckStateReady(uint8 serviceId_u8, Std_ReturnType * const retVal_pen)
{
    if(*retVal_pen == E_OK)
    {
        if(rba_IoSigFsc_Prv_DriverState_en != RBA_IOSIGFSC_STATE_READY)
        {
            rba_IoSigFsc_Det_ReportError(serviceId_u8, RBA_IOSIGFSC_E_SEQ_NO_INIT);
            *retVal_pen = E_NOT_OK;
        }
    }
}

LOCAL_INLINE void rba_IoSigFsc_Prv_CheckNullPtr(uint8 serviceId_u8, Std_ReturnType * const retVal_pen, const void * const ptr_cpcv)
{
    if(*retVal_pen == E_OK)
    {
        if(ptr_cpcv == NULL_PTR)
        {
            rba_IoSigFsc_Det_ReportError(serviceId_u8, RBA_IOSIGFSC_E_PARAM_OUT_OF_RANGE);
            *retVal_pen = E_NOT_OK;
        }
    }
}


/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/

#endif //(RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

#endif

