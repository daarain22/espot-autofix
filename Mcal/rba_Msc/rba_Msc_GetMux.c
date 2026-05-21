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

/**
 ***********************************************************************************************************************
 * \brief Get the current state of the MSC signal multiplexer for the given signal.
 *
 * The MSC signal multiplexer can be set to internal (RBA_MSC_MUX_INT) or external (RBA_MSC_MUX_EXT).
 * Internal means that the value for the signal send on the data frame is taken from an internal register.
 * This value can be set using the API rba_Msc_SetSigVal().
 * External means that the value is taken from the alternative input which is typically GTM.
 *
 * \param[in]   idxSig_uo   MSC signal index.
 * \param[out]  stMux_pb    Destination pointer for the current state of the signal multiplexer.
 *
 * \retval  E_OK        Returned state of the signal multiplexer is valid (stMux_b in the example below).
 * \retval  E_NOT_OK    Returned state of the signal multiplexer is not valid because MSC driver is not initialized or
 *                      pointer stMux_pb is a null pointer or MSC signal index idxSig_uo is out of range.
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
 *
 *      stRet = rba_Msc_GetMux(idxSig_uo, &stMux_b);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_GetMux(rba_Msc_idxSig_tuo idxSig_uo, boolean * stMux_pb)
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
                              RBA_MSC_SERVICE_ID_GET_MUX,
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
                              RBA_MSC_SERVICE_ID_GET_MUX,
                              RBA_MSC_E_PARAM_SIG_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // check if pointer to return value is valid
    if (stMux_pb == NULL_PTR)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_MUX,
                              RBA_MSC_E_PARAM_IS_NULL);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        // check if the MUX bits selected by the signal specific mask are set
        if ((  (*rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].adrMuxReg_pvu32)
             & rba_Msc_Prv_xSigCfg_pcst[idxSig_uo].mskMuxReg_u32) != 0uL)
        {
            // yes, one of the bits is set
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            // -> for IFX the external signal is used -> return RBA_MSC_MUX_EXT
            *stMux_pb = RBA_MSC_MUX_EXT;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            // -> for JDP the internal signal is used -> return RBA_MSC_MUX_INT
            *stMux_pb = RBA_MSC_MUX_INT;
#else
#error Unsupported machine family.
#endif
        }
        else
        {
            // no bit is set
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
            // -> for IFX the internal signal is used -> return RBA_MSC_MUX_INT
            *stMux_pb = RBA_MSC_MUX_INT;
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            // -> for JDP the external signal is used -> return RBA_MSC_MUX_EXT
            *stMux_pb = RBA_MSC_MUX_EXT;
#else
#error Unsupported machine family.
#endif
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
