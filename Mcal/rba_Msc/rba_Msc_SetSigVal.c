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
#include "SchM_rba_Msc.h"


#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

/*!
 ***********************************************************************************************************************
 * \brief Set the state of the given signal in the internal signal register.
 *
 * The internal signal register is used for GPIO signals.
 *
 * \param[in]   idxSig_uo   MSC signal index.
 * \param[in]   stSig_b     New value of the signal.
 *
 * \retval  E_OK        New value of the signal is set successfully.
 * \retval  E_NOT_OK    New value of the signal is not set successfully because MSC driver is not initialized or
 *                      MSC signal index idxSig_uo is out of range.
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
 *      stSig_b   = TRUE;
 *
 *      stRet = rba_Msc_SetSigVal(idxSig_uo, stSig_b);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_SetSigVal(rba_Msc_idxSig_tuo idxSig_uo, boolean stSig_b)
{
    Std_ReturnType  stRet = E_OK;

    // check if MSC is initialized
    // -> to optimize runtime do this check only if DET is enabled
    //    -> since initialization calls are static configuration an error will be detected immediately when DET is on
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
    if (!rba_Msc_Prv_stInitialized_b)
    {
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_SET_SIG_VAL,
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
                              RBA_MSC_SERVICE_ID_SET_SIG_VAL,
                              RBA_MSC_E_PARAM_SIG_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        volatile uint32 * adrDataReg_pvu32 = rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrDataReg_pvu32;
        uint32            mskDataReg_u32   = rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].mskDataReg_u32;

        // check the state of the passed signal value
        if (stSig_b == FALSE)
        {
            // 0 -> clear data register bits selected by the signal specific mask
            // -> lock is required for atomic RMW of the register
            SchM_Enter_rba_Msc_Driver();
            *adrDataReg_pvu32 &= (uint32)~mskDataReg_u32;
            SchM_Exit_rba_Msc_Driver();
        }
        else
        {
            // 1 -> set data register bits selected by the signal specific mask
            // -> lock is required for atomic RMW of the register
            SchM_Enter_rba_Msc_Driver();
            *adrDataReg_pvu32 |= mskDataReg_u32;
            SchM_Exit_rba_Msc_Driver();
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
