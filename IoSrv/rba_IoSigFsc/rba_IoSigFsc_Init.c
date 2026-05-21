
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
 * \brief Initializes this module.
 *
 * This function initializes all global data owned by this module. In particular, it stores the provided pointer
 * to the selected configuration data set for later reference by other module functions.
 *
 * \param [in] PbConfig_pcu16 Pointer to the selected configuration data set
 */
void rba_IoSigFsc_Init(const rba_IoSigFsc_ConfigType * PbConfig_pcu16)
{
    if(NULL_PTR == PbConfig_pcu16)
    {
        rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_INIT, RBA_IOSIGFSC_E_PARAM_CONFIG);
    }
    else if(*PbConfig_pcu16 >= RBA_IOSIGFSC_NR_OF_CONFIGSETS)
    {
        rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_INIT, RBA_IOSIGFSC_E_PARAM_OUT_OF_RANGE);
    }
    else if(rba_IoSigFsc_Prv_DriverState_en != RBA_IOSIGFSC_STATE_POWER_ON)
    {
        rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_INIT, RBA_IOSIGFSC_E_SEQ_REINIT);
    }
    else
    {
        // Initialise pointer to post-build configuration data and update driver status
        rba_IoSigFsc_Prv_PbConfig_pcst  = rba_IoSigFsc_Prv_IdArray_acpcst[*PbConfig_pcu16];
        rba_IoSigFsc_Prv_DriverState_en = RBA_IOSIGFSC_STATE_READY;
    }
}

#define  RBA_IOSIGFSC_STOP_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

#endif //(RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

