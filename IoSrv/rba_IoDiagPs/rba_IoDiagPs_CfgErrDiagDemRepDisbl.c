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
static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseCfgErrDiagDemRepDisbl_st = {
    RBA_IODIAGPS_SERVICE_ID_CFGERRDEMREP,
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
 * @brief Enable/Disable reports to Dem for a specific error of a signal
 * @param idxSignal_cu16 signal identifier
 * @param xSigType_cu8 type of signal
 * @param xErrType_cu8 type of error
 * @param xCfgSigDiagDemRepDisbl_cb enable (FALSE) or disable (TRUE) Dem report
 * @return E_OK if configuration could be done; E_NOT_OK when fault
 *
 * Enable Dem reports by setting xCfgErrDiagDemRepDisbl_b to FALSE (default) and disable them by setting it to TRUE.
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgErrDiagDemRepDisbl(
    const uint16 idSignal_cu16,
    const uint8 xSigType_cu8,
    const rba_IoDiagPs_xErrorType_tu8 xErrType_cu8,
    const boolean xCfgErrDiagDemRepDisbl_cb )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    Std_ReturnType xRetVal_u8 = E_NOT_OK;

    if (( xErrType_cu8 != RBA_IODIAGPS_ERRTYPE_SCB )
          && ( xErrType_cu8 != RBA_IODIAGPS_ERRTYPE_SCG )
          && ( xErrType_cu8 != RBA_IODIAGPS_ERRTYPE_OT )
          && ( xErrType_cu8 != RBA_IODIAGPS_ERRTYPE_OL ))
    {
        /* error type unsupported */
        RBA_IODIAGPS_DET_REPORTERROR( rba_IoDiagPs_xSigSrvUseCfgErrDiagDemRepDisbl_st.xServiceId_u8,
                                      RBA_IODIAGPS_E_PARAM_OUT_OF_RANGE )
    }
    else
    {
        if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                     xSigType_cu8,
                                                     &rba_IoDiagPs_xSigSrvUseCfgErrDiagDemRepDisbl_st,
                                                     &dataSrv_st ))
        {
            if (( dataSrv_st.xSigVal_pst->stRtSigFctChg_u8 & RBA_IODIAGPS_SIG_NO_DEMRPRT ) != 0u )
            {
                /* Dem report for the whole signal is deactivated */
                RBA_IODIAGPS_DET_REPORTERROR( rba_IoDiagPs_xSigSrvUseCfgErrDiagDemRepDisbl_st.xServiceId_u8,
                                              RBA_IODIAGPS_E_SEQ_SIG_DEM_DISBLD )
            }
            else
            {
                /******************************************************************************************************
                 * Set lock
                 *****************************************************************************************************/
                SchM_Enter_rba_IoDiagPs_GlobalVariables();

                if ( xCfgErrDiagDemRepDisbl_cb )
                {
                    dataSrv_st.xSigVal_pst->stRtErrDemRprtDeactvn_u8 |= (uint8)( 0x01u << xErrType_cu8 );
                }
                else
                {
                    dataSrv_st.xSigVal_pst->stRtErrDemRprtDeactvn_u8 &= (uint8)( ~((uint8)( 0x01u << xErrType_cu8 )));
                }
                /******************************************************************************************************
                 * Release lock
                 *****************************************************************************************************/
                SchM_Exit_rba_IoDiagPs_GlobalVariables();

                xRetVal_u8 = E_OK;
            }
        }
    }

    return xRetVal_u8;
}

#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
