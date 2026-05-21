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
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagPs.h"
#include "rba_IoDiagPs_Cfg_SchM.h"
#include "rba_IoDiagPs_Prv.h"


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseCfgSigDiagTstPlsDisbl_st = {
    RBA_IODIAGPS_SERVICE_ID_CFGSIGTSTPLS,
    RBA_IODIAGPS_USE_ALL
};
#define  RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H

/**
 * @brief Enable/Disable testpulses for the diagnosis of this signal
 * @param idxSignal_u16 signal identifier
 * @param xSigType_u8 type of signal
 * @param xCfgSigDiagTstPlsDisbl_b enable (FALSE) or disable (TRUE) testpulses
 * @return E_OK if configuration could be done; E_NOT_OK when fault
 *
 * Enable testpulses by setting xCfgSigDiagTstPlsDisbl_b to FALSE (default) and disable them by setting it to TRUE.
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgSigDiagTstPlsDisbl( const uint16 idSignal_cu16,
                                                                            const uint8 xSigType_cu8,
                                                                            const boolean xCfgSigDiagTstPlsDisbl_cb )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    Std_ReturnType xRetVal_u8 = E_NOT_OK;

    if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                 xSigType_cu8,
                                                 &rba_IoDiagPs_xSigSrvUseCfgSigDiagTstPlsDisbl_st,
                                                 &dataSrv_st ))
    {
        /**************************************************************************************************************
         * Set lock
         *************************************************************************************************************/
        SchM_Enter_rba_IoDiagPs_GlobalVariables();

        if ( xCfgSigDiagTstPlsDisbl_cb )
        {
            /* Disable testpulses */
            dataSrv_st.xSigVal_pst->stRtSigFctChg_u8 |= RBA_IODIAGPS_SIG_NO_TSTPLS;

            /* Reset testpulse state machine - DEM reports are still possible */
            dataSrv_st.xSigVal_pst->stTestPulseState_en = RBA_IODIAGPS_TSTPLS_NO_E;
        }
        else
        {
            dataSrv_st.xSigVal_pst->stRtSigFctChg_u8 &= (uint8)(~RBA_IODIAGPS_SIG_NO_TSTPLS);
        }

        /**************************************************************************************************************
         * Release lock
         *************************************************************************************************************/
        SchM_Exit_rba_IoDiagPs_GlobalVariables();

        xRetVal_u8 = E_OK;
    }

    return xRetVal_u8;
}

#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
