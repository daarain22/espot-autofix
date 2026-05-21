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
 * \brief Get the pointer to the upstream buffer associated to the given MSC command index.
 *
 * \param[in]   idxCmd_uo   MSC command index.
 * \param[out]  xUsBuf_ppu8 Destination pointer for the pointer to upstream buffer.
 *
 * \retval  E_OK        Returned pointer to upstream buffer is valid (xUsBuf_pu8 in the example below).
 * \retval  E_NOT_OK    Returned pointer to upstream buffer is not valid because MSC driver is not initialized or
 *                      pointer xUsBuf_ppu8 is a null pointer or MSC command index idxCmd_uo is out of range.
 *
 * \rba_example
 * \code
 *  #include "rba_Msc.h"
 *  void main(void)
 *  {
 *      Std_ReturnType      stRet;
 *      rba_Msc_idxCmd_tuo  idxCmd_uo;
 *      uint8 *             xUsBuf_pu8;
 *
 *      idxCmd_uo = rba_MscConf_rba_Msc_Cmd_My_Msc_Command;
 *
 *      stRet = rba_Msc_GetUsBuf(idxCmd_uo, &xUsBuf_pu8);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_GetUsBuf(rba_Msc_idxCmd_tuo idxCmd_uo, uint8 ** xUsBuf_ppu8)
{
    Std_ReturnType  stRet = E_OK;

    // check if pointer to return value is valid
    // -> done first instead of "MSC is initialized" check to be able to return a null pointer
    //    also in case MSC is not yet initialized
    if (xUsBuf_ppu8 == NULL_PTR)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_US_BUF,
                              RBA_MSC_E_PARAM_IS_NULL);
#endif
        stRet = E_NOT_OK;
    }
    else
    {
        // set return value to null pointer until all other checks have passed
        *xUsBuf_ppu8 = NULL_PTR;
    }

#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
    // check if MSC is initialized
    // -> to optimize runtime do this check only if DET is enabled
    // -> since initialization calls are static configuration an error will be detected immediately when DET is on
    if (!rba_Msc_Prv_stInitialized_b)
    {
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_US_BUF,
                              RBA_MSC_E_UNINIT);

        stRet = E_NOT_OK;
    }
#endif

    // check if command index exceeds limit
    // -> the check if the command is valid in the current PB configuration is done by rba_Msc_Transmit()
    //    which will be called in any case to trigger the transmission of a command
    //    -> it is not done here intentionally to save runtime
    // -> limit check is necessary to prevent possible access of invalid memory
    if (idxCmd_uo >= RBA_MSC_CFG_NR_CMD_MAX)
    {
#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
        (void)Det_ReportError(RBA_MSC_MODULE_ID,
                              RBA_MSC_INSTANCE_ID,
                              RBA_MSC_SERVICE_ID_GET_US_BUF,
                              RBA_MSC_E_PARAM_CMD_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        // yes -> return the pointer to the upstream buffer to the given pointer location
        *xUsBuf_ppu8 = rba_Msc_Prv_xCmdCfg_pcst[idxCmd_uo].xUsBuf_pu8;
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
