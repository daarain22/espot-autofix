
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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigFsc_Prv.h"

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGFSC_START_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

/*!
 * \brief Returns the hardware configuration to the specified signals
 *
 * \param [in]  idHwConfig_cu16 ID of the hardware configuration
 * \param [out] xValue_cps32    Pointer to the result buffer where the hardware resource is stored
 *
 * \retval E_OK      Signal State is valid
 * \retval E_NOT_OK  Signal State is invalid
 */

Std_ReturnType rba_IoSigFsc_GetConfig(const uint16 idHwConfig_cu16, sint32 * const xValue_cps32)
{
    Std_ReturnType retVal_en = E_OK;

    rba_IoSigFsc_Prv_CheckStateReady(RBA_IOSIGFSC_SERVICE_ID_GET_CONFIG, &retVal_en);
    rba_IoSigFsc_Prv_CheckNullPtr(RBA_IOSIGFSC_SERVICE_ID_GET_CONFIG, &retVal_en, (const void * const)xValue_cps32);

    if(RBA_IOSIGFSC_NR_OF_HWCONFIG <= idHwConfig_cu16)
    {
        retVal_en = E_NOT_OK;
        rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_GET_CONFIG, RBA_IOSIGFSC_E_PARAM_OUT_OF_RANGE);
    }

    if(E_OK == retVal_en)
    {
        *xValue_cps32 = (sint32)rba_IoSigFsc_Prv_PbConfig_pcst->hwConfig_cpcau8[idHwConfig_cu16];
    }

    return(retVal_en);
}

#define  RBA_IOSIGFSC_STOP_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

#endif //(RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

