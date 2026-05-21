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

/**
 ***********************************************************************************************************************
 * \brief Set the signal multiplexer of the MSC to the desired state.
 *
 * The MSC signal multiplexer can be set to internal (RBA_MSC_MUX_INT) or external (RBA_MSC_MUX_EXT).
 * Internal means that the value for the signal send on the data frame is taken from an internal register.
 * This value can be set using the API rba_Msc_SetSigVal().
 * External means that the value is taken from the alternative input which is typically GTM.
 *
 * \param[in]   idxSig_uo   MSC signal index.
 * \param[in]   stMux_b     New state for the signal multiplexer.
 *
 * \retval  E_OK        Signal multiplexer is set successfully.
 * \retval  E_NOT_OK    Signal multiplexer is not set successfully because MSC driver is not initialized or
 *                      MSC signal index idxSig_uo is out of range.
 *
 * \rba_example
 * \code
 *  #include "rba_Msc.h"
 *  void main(void)
 *  {
 *      Std_ReturnType      stRet;
 *      rba_Msc_idxSig_tuo  idxSig_uo;
 *      boolean             stMux_b;
 *
 *      idxSig_uo = rba_MscConf_rba_Msc_Sig_My_Msc_Signal;
 *      stMux_b   = RBA_MSC_MUX_INT;
 *
 *      stRet = rba_Msc_SetMux(idxSig_uo, stMux_b);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_SetMux(rba_Msc_idxSig_tuo idxSig_uo, boolean stMux_b)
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
                              RBA_MSC_SERVICE_ID_SET_MUX,
                              RBA_MSC_E_UNINIT);

        stRet = E_NOT_OK;
    }
#endif

    // check if signal index exceeds limit or if signal is not configured in current PB variant
    // -> this check will also fail in case the signal is internal as per configuration (GPIO)
    // -> in that case usage of this interface makes no sense
    if (   (idxSig_uo >= RBA_MSC_CFG_NR_SIG_MAX)
        || (rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrMuxReg_pvu32 == NULL_PTR))
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_SET_MUX,
                              RBA_MSC_E_PARAM_SIG_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        volatile uint32 * adrMuxReg_pvu32 = rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrMuxReg_pvu32;
        uint32            mskMuxReg_u32   = rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].mskMuxReg_u32;

        // check the desired MUX state
        if (stMux_b == RBA_MSC_MUX_INT)
        {
            // RBA_MSC_MUX_INT, select the internal signal
            // -> lock is required for atomic RMW of the register
            SchM_Enter_rba_Msc_Driver();
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            // -> for IFX clear MUX register bits selected by the signal specific mask
            *adrMuxReg_pvu32 &= (uint32)~mskMuxReg_u32;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            // -> for JDP set MUX register bits selected by the signal specific mask
            *adrMuxReg_pvu32 |= mskMuxReg_u32;
#else
#error Unsupported machine family.
#endif
            SchM_Exit_rba_Msc_Driver();
        }
        else
        {
            // RBA_MSC_MUX_EXT, select the external signal (e.g. GTM)
            // -> lock is required for atomic RMW of the register
            SchM_Enter_rba_Msc_Driver();
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            // -> for IFX set the MUX register bits assigned to the signal to 10b which selects the external signal
            // -> 10101010101010101010101010101010b = 0xAAAAAAAA
            {
                uint32 xMuxReg_u32;

                xMuxReg_u32 = *adrMuxReg_pvu32;
                xMuxReg_u32 &= (uint32)~mskMuxReg_u32;
                xMuxReg_u32 |= (mskMuxReg_u32 & 0xAAAAAAAAuL);
                *adrMuxReg_pvu32 = xMuxReg_u32;
            }
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            // -> for JDP clear MUX register bits selected by the signal specific mask
            *adrMuxReg_pvu32 &= (uint32)~mskMuxReg_u32;
#else
#error Unsupported machine family.
#endif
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
