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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
 </RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagHbr.h"
#include "rba_IoDiagHbr_Cfg_SchM.h"
#include "rba_IoDiagHbr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHbr_SetSwtOffDiag
 * \brief This function is used to activate or deactivate switch-off diagnosis.
 *
 * \param[in]       idSignal_cu16         Identifier of the Hbr signal for which diag info is needed.
 * \param[in]       stSwtOffDiagCtrl_cu8  Controlling status for activating
 *                                        or deactivating switch-off diagnosis
 *  RBA_IODIAGHRB_SWTOFFDIAG_ACTIVE: activate switch-off diagnosis
 *  RBA_IODIAGHRB_SWTOFFDIAG_IDLE: deactivate switch-off diagnosis
 *
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 *
 ***************************************************************************************************
 */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SetSwtOffDiag(
        const uint16 idSignal_cu16,
        const rba_IoDiagHbr_SwtOffDiagCtrl_tu8 stSwtOffDiagCtrl_cu8
)
{
    Std_ReturnType stRetVal_u8;   /* Local variable for return value of this function*/
    uint16 cfgSigId_u16; /* pre-build config signal Id */
    uint8 localSwtOffDiagSts_u8; /* local variable for switch-off diagnosis state */
    boolean localDiagDisblSts_b; /* local variable for diagnosis disabled status */

    /* Initialise local variables */
    stRetVal_u8 = E_OK;
    cfgSigId_u16 = 0xFFFF;
    localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ;
    localDiagDisblSts_b = FALSE;

    /* Check signal Id */
    if( E_NOT_OK != ( rba_IoDiagHbr_Prv_GetCfgSigId (idSignal_cu16, &cfgSigId_u16,
            RBA_IODIAGHBR_SERVICE_ID_SETSWTOFFDIAG) ) )
    {

        /**********************************************************************************************************
         * Set lock
         *********************************************************************************************************/
        SchM_Enter_rba_IoDiagHbr_GlobalVariables();

        /* Get switch-off diagnosis state */
        localSwtOffDiagSts_u8 = rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16].stSwtOffDiag_u8;

        /* Get diagnosis disabled status */
        localDiagDisblSts_b = rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16].stDiagDisbl_b;

        /**********************************************************************************************************
         * Release lock
         *********************************************************************************************************/
        SchM_Exit_rba_IoDiagHbr_GlobalVariables();

        /* Diagnosis is enabled */
        if( TRUE != localDiagDisblSts_b )
        {
            /* Checking controlling status */
            if( (RBA_IODIAGHBR_SWTOFFDIAG_IDLE == stSwtOffDiagCtrl_cu8)
                    || (RBA_IODIAGHBR_SWTOFFDIAG_ACTIVE == stSwtOffDiagCtrl_cu8) )
            {
                /* Start switch-off diagnosis */
                if( RBA_IODIAGHBR_SWTOFFDIAG_ACTIVE == stSwtOffDiagCtrl_cu8 )
                {
                    /* Check switch-off diagnosis status not_request or finished or aborted */
                    if( (RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ == localSwtOffDiagSts_u8) ||
                            (RBA_IODIAGHBR_SWTOFFDIAG_FINSHD == localSwtOffDiagSts_u8) ||
                            (RBA_IODIAGHBR_SWTOFFDIAG_ABORTED == localSwtOffDiagSts_u8) )
                    {
                        /* Change to requested state
                         * Note: It is expected to reset debounce counter for Dem event
                         * for all other errors, but Dem module does not support it for base software */
                        localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_REQD;
                    }
                }
                /* Stop switch-off diagnosis */
                else
                {
                    /* Check switch-off diagnosis status running or requested */
                    if( (RBA_IODIAGHBR_SWTOFFDIAG_REQD == localSwtOffDiagSts_u8) ||
                            (RBA_IODIAGHBR_SWTOFFDIAG_RUNNG == localSwtOffDiagSts_u8) )
                    {
                        /* Change to aborted state */
                        localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_ABORTED;
                    }
                }
            }
            /* Controlling status is invalid */
            else
            {
                /* Exit with NOT_OK */
                stRetVal_u8 = E_NOT_OK;

                /* Control mode is invalid */
                RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_SETSWTOFFDIAG,
                        RBA_IODIAGHBR_E_PARAM_INVLDCTRLMODE)
            }
        }
        /* Diagnosis is disabled */
        else
        {
            /* Change to switch-off mode diagnosis state to not requested */
            localSwtOffDiagSts_u8 = RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ;

            /* Exit with NOT_OK */
            stRetVal_u8 = E_NOT_OK;

            /* Function called when integrated diagnosis is disabled */
            RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_SETSWTOFFDIAG, RBA_IODIAGHBR_E_ERR_DIAGDISBLD)
        }

        /**********************************************************************************************************
         * Set lock
         *********************************************************************************************************/
        SchM_Enter_rba_IoDiagHbr_GlobalVariables();

        /* Store the switch-off diagnosis state */
        rba_IoDiagHbr_SigDiagData_ast[cfgSigId_u16].stSwtOffDiag_u8 = localSwtOffDiagSts_u8;

        /**********************************************************************************************************
         * Release lock
         *********************************************************************************************************/
        SchM_Exit_rba_IoDiagHbr_GlobalVariables();

    }
    else
    {
        /* Exit with NOT_OK */
        stRetVal_u8 = E_NOT_OK;
    }

    return (stRetVal_u8);

}

#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


