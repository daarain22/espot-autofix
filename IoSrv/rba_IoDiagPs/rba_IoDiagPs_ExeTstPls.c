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
static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseExeTstPls_st = {
    RBA_IODIAGPS_SERVICE_ID_EXETSTPLS,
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
 * @brief Request a test pulse for a power stage to ensure that all errors are testable
 * @param idxSignal_u16 signal identifier
 * @param xSigType_u8 type of signal
 * @return E_OK if test pulse request was accepted by power stage driver; E_NOT_OK when rejected or fault
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_ExeTstPls( const uint16 idSignal_cu16, const uint8 xSigType_cu8 )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    Std_ReturnType xRet_u8 = E_OK;

    if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                 xSigType_cu8,
                                                 &rba_IoDiagPs_xSigSrvUseExeTstPls_st,
                                                 &dataSrv_st ))
    {
        /* call test pulse request function and increment counter for requested test pulses */
        xRet_u8 = dataSrv_st.xTstImp_pfct( dataSrv_st.idIoExtSig_u16 );

        /******************************************************************************************************
         * Set lock
         *****************************************************************************************************/
        SchM_Enter_rba_IoDiagPs_GlobalVariables();
        dataSrv_st.xSigVal_pst->cntrTestImpRqsted_u16++;
        /******************************************************************************************************
         * Release lock
         *****************************************************************************************************/
        SchM_Exit_rba_IoDiagPs_GlobalVariables();
    }
    else
    {
        xRet_u8 = E_NOT_OK;
    }

    return xRet_u8;
}
#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
