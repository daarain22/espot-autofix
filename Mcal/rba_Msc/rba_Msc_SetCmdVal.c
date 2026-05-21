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
 * \brief Set the command value of the command associated to the given MSC command index.
 *
 * \param[in]   idxCmd_uo   MSC command index.
 * \param[in]   xCmdVal_uo  New command value for the command associated to the given MSC command index.
  *
 * \retval  E_OK        Command value is set successfully.
 * \retval  E_NOT_OK    Command value is not set successfully because MSC driver is not initialized or
 *                      MSC command index idxCmd_uo is out of range.
 *
 * To ensure data consistency the corresponding MSC command must not be in pending state (pending for transmission)
 * when this interface is called. This has to be ensured by the user.
 *
 * \rba_example
 * \code
 *  #include "rba_Msc.h"
 *  void main(void)
 *  {
 *      Std_ReturnType      stRet;
 *      rba_Msc_idxCmd_tuo  idxCmd_uo;
 *      rba_Msc_xCmdVal_tuo xCmdVal_uo;
 *
 *      idxCmd_uo   = rba_MscConf_rba_Msc_Cmd_My_Msc_Command;
 *      xCmdVal_uo  = 0x1234;
 *
 *      stRet = rba_Msc_SetCmdVal(idxCmd_uo, xCmdVal_uo);
 *      ...
 *  }
 * \endcode
 ***********************************************************************************************************************
*/
Std_ReturnType rba_Msc_SetCmdVal(rba_Msc_idxCmd_tuo idxCmd_uo, rba_Msc_xCmdVal_tuo xCmdVal_uo)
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
                              RBA_MSC_SERVICE_ID_SET_CMD_VAL,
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
                              RBA_MSC_SERVICE_ID_SET_CMD_VAL,
                              RBA_MSC_E_PARAM_CMD_IDX);
#endif
        stRet = E_NOT_OK;
    }

    // check if MSC driver is initialized and parameters are valid
    if (stRet == E_OK)
    {
        // yes -> set the new command value in the command table
        rba_Msc_Prv_xCmd_ast[idxCmd_uo].xCmdVal_uo = xCmdVal_uo;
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
