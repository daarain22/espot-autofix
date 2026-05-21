/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_Msc
 * @{
*/

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "rba_Msc.h"

// file content shall only be compiled if MSC is configured
#ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED

#include "rba_Msc_Prv.h"


#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Get the current state of the given signal in the internal signal register.
 *
 * The internal signal register is used for GPIO signals. The state of the signal is switched by SW means using the
 * API rba_Msc_SetSigVal().
 *
 * \param[in]   idxSig_uo   MSC signal index.
 * \param[out]  stSig_pb    Destination pointer for the current value of the signal.
 *
 * \retval  E_OK        Returned value of the signal is valid (stSig_b in the example below).
 * \retval  E_NOT_OK    Returned value of the signal is not valid because MSC driver is not initialized or
 *                      pointer stSig_pb is a null pointer or MSC signal index idxSig_uo is out of range.
 *
 * \rba_example
 * \code
 *  #include "rba_Msc.h"
 *  void main(void)
 *  {
 *      Std_ReturnType      stRet;
 *      rba_Msc_idxSig_tuo  idxSig_uo;
 *      boolean             stSig_b;
 *
 *      idxSig_uo = rba_MscConf_rba_Msc_Sig_My_Msc_Signal;
 *
 *      stRet = rba_Msc_GetSigVal(idxSig_uo, &stSig_b);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_GetSigVal(rba_Msc_idxSig_tuo idxSig_uo, boolean * stSig_pb)
{
    Std_ReturnType stRet = E_OK;

    // check if MSC is initialized
    // -> to optimize runtime do this check only if DET is enabled
    //    -> since initialization calls are static configuration an error will be detected immediately when DET is on
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
    if (!rba_Msc_Prv_stInitialized_b)
    {
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_SIG_VAL,
                              RBA_MSC_E_UNINIT);

        stRet = E_NOT_OK;
    }
#endif

    // check if signal index exceeds limit or if signal is not configured in current PB variant
    if (   (idxSig_uo >= RBA_MSC_CFG_NR_SIG_MAX)
        || (rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrDataReg_pvu32 == NULL_PTR))
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_SIG_VAL,
                              RBA_MSC_E_PARAM_SIG_IDX);
#endif
        stRet = E_NOT_OK;
    }

    if (stSig_pb == NULL_PTR)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_SIG_VAL,
                              RBA_MSC_E_PARAM_IS_NULL);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        // check if the data bits selected by the signal specific mask are set
        if ((  (*rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrDataReg_pvu32)
             & rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].mskDataReg_u32) != 0uL)
        {
            // yes, one of the bits is set -> return TRUE
            *stSig_pb = TRUE;
        }
        else
        {
            // no bit is set -> return FALSE
            *stSig_pb = FALSE;
        }
    }

    return(stRet);
}

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

// #ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED
#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
