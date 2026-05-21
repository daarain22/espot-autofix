/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#include "rba_IoSigStm_Prv.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H

const rba_IoSigStm_PbConfig_tst *rba_IoSigStm_Prv_PbConfig_pcst;

#define  RBA_IOSIGSTM_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOSIGSTM_CFG_MEMMAP_H


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGSTM_START_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to switch the STM power stage to active state.
 *
 * rba_IoSigStm_SwitchOn API will make the specified STM power stage to active state if the call is successful.
 * STM supports maximum two power stages so the valid  values that can be passed to idSignal_u16 are 0 or 1.
 * If the the value passed is 0, then power stage1 will be active, if value passed is 1 then power stage2
 * will be active.
 *
 * \param [in] idSignal_u16 ID of Stm power stage signal which should be made active.
 *
 * \retval E_OK      Valid signal index provided. Successful operation.
 * \retval E_NOT_OK  Signal index out of range and request rejected.
 */
// ARREF: IoSigStm_RBA_605
Std_ReturnType rba_IoSigStm_SwitchOn( rba_IoSigStm_idSignal_tu16 idSignal_u16 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHON,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_647
    else if (idSignal_u16 >= RBA_IOSIGSTM_NUMBER_OF_PS_STAGES)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHON,
                               RBA_IOSIGSTM_E_PARAM_INVALID_ID);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_655
    else if (rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16] == \
                                                                                  RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHON,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2774
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16];
        retVal = rba_IoSigDio_Set(signalId_u16, (uint8)rba_IoSigStm_stActive_e);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to switch the STM power stage to Idle state.
 *
 * rba_IoSigStm_SwitchOff API will switch OFF makes the specified STM power stage to Idle state if the call is
 * successful. STM supports maximum two power stages so the valid  values that can be passed to idSignal_u16
 * are 0 or 1. If the the value passed is 0 then power stage1 will be changed to Idle state, if value passed
 * is 1 then power stage2 will be changed to Idle state.
 *
 * \param [in] idSignal_u16 ID of Stm power stage signal which should be change to Idle state.
 *
 * \retval E_OK      Valid signal index provided. Successful operation.
 * \retval E_NOT_OK  Signal index out of range and request rejected.
 */
// ARREF: IoSigStm_RBA_2782
Std_ReturnType rba_IoSigStm_SwitchOff( rba_IoSigStm_idSignal_tu16 idSignal_u16 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHOFF,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2778
    else if (idSignal_u16 >= RBA_IOSIGSTM_NUMBER_OF_PS_STAGES)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHOFF,
                               RBA_IOSIGSTM_E_PARAM_INVALID_ID);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2779
    else if (rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16] == \
                                                                               RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_SWITCHOFF,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2777
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16];
        retVal = rba_IoSigDio_Set(signalId_u16, (uint8)rba_IoSigStm_stIdle_e);
    }
    return retVal;
}

/*!
 * \brief Returns determines whether interface get invoked successfully or not.
 *
 * Interface to read the specified power stage state.
 *
 * rba_IoSigStm_GetPsState API will  get the status (Idle state or Active) of specified STM power stage if
 * the call is successful. STM supports maximum two power stages so the valid  values that can be passed to
 * idSignal_u16 are 0 or 1. If the the value passed is 0 then power stage1 status will be read, if value
 * passed is 1 then power stage2 status will be read.
 *
 * \param [in] idSignal_u16   ID of Stm power stage signal whose state should be read.
 *             stPsState_cpu8 Pointer to the power stage state.
 *
 * \retval E_OK      Valid signal index provided. Successful operation.
 * \retval E_NOT_OK  Signal index out of range and request rejected.
 */
// ARREF: IoSigStm_RBA_2949
Std_ReturnType rba_IoSigStm_GetPsState( rba_IoSigStm_idSignal_tu16 idSignal_u16,
                                    CONSTP2VAR( rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA ) stPsState_cpu8 )
{
    rba_IoSigStm_idSignal_tu16 signalId_u16;
    Std_ReturnType retVal = E_OK;

    // ARREF: IoSigStm_RBA_3037
    if (rba_IoSigStm_Prv_PbConfig_pcst == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETPSSTATE,
                               RBA_IOSIGSTM_E_SEQ_NO_INIT);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2951
    else if (idSignal_u16 >= RBA_IOSIGSTM_NUMBER_OF_PS_STAGES)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETPSSTATE,
                               RBA_IOSIGSTM_E_PARAM_INVALID_ID);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_3038
    else if (rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16] == \
                                                                                  RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETPSSTATE,
                               RBA_IOSIGSTM_E_PARAM_SIGNAL_NOT_CONFIGURED);
#endif
        retVal = E_NOT_OK;
    }
    // ARREF: IoSigStm_RBA_2953
    else if (stPsState_cpu8 == NULL_PTR)
    {
#if (RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGSTM_MODULE_ID,
                               RBA_IOSIGSTM_INSTANCE_ID,
                               RBA_IOSIGSTM_SERVICE_ID_GETPSSTATE,
                               RBA_IOSIGSTM_E_PARAM_INVALID_PTR);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // ARREF: IoSigStm_RBA_2950
        signalId_u16 = rba_IoSigStm_Prv_PbConfig_pcst->rba_IoSigStm_ConfigSet_SignalNames_au16[idSignal_u16];
        retVal = rba_IoSigDio_Get(signalId_u16, stPsState_cpu8);
    }
    return retVal;
}

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
