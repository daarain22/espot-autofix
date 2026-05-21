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
**********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
**********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagPs.h"
#include "rba_IoDiagPs_Prv.h"


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H

static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseCfgDgnsCrnt_st = {
    RBA_IODIAGPS_SERVICE_ID_CFGDGNSCRNT,
    RBA_IODIAGPS_USE_DIO | RBA_IODIAGPS_USE_PWM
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
 * @brief Switch on or off the diagnosis current for a specific power stage
 * @param idSignal_cu16 signal identifier
 * @param xSigType_cu8 type of signal
 * @param stDiagCrnt_u8 STD_ON for switching on, STD_OFF for switching off
 * @return E_OK if new state for the diagnosis current was accepted by power stage driver;
 *         E_NOT_OK when rejected (not supported by HW) or fault
 *
 * The diagnosis current is used to distinguish between an OL and a SCG error for a low-side power stage or
 * an OL and a SCB error for a high-side power stage. The diagnosis current is activated by default.
 * A reason to deactivate the diagnosis current could be to prevent a LED from glowing.
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgDgnsCrnt(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const uint8 stDiagCrnt_cu8
        )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    Std_ReturnType xRet_u8 = E_NOT_OK;

    if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                 xSigType_cu8,
                                                 &rba_IoDiagPs_xSigSrvUseCfgDgnsCrnt_st,
                                                 &dataSrv_st ))
    {
        if (( stDiagCrnt_cu8 == STD_ON ) || ( stDiagCrnt_cu8 == STD_OFF ))
        {
            /* call CfgDgnsCrnt function of the power stage connected to this signal */
            xRet_u8 = dataSrv_st.xCfgDiagCrnt_pfct( dataSrv_st.idIoExtSig_u16, stDiagCrnt_cu8 );
        }
        else
        {
            RBA_IODIAGPS_DET_REPORTERROR( rba_IoDiagPs_xSigSrvUseCfgDgnsCrnt_st.xServiceId_u8,
                                          RBA_IODIAGPS_E_PARAM_INVLD_PARAM )
        }
    }

    return xRet_u8;
}
#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
