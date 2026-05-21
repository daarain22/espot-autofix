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
static const rba_IoDiagPs_Prv_xSignalServiceUsage_tst rba_IoDiagPs_xSigSrvUseGetDiagInfo_st = {
    RBA_IODIAGPS_SERVICE_ID_GETDIAGINFO,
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
 * @brief Return actual diagnosis information retrieved from chip in last raster
 * @param idxSignal_u16 signal identifier
 * @param xSigType_u8 type of signal
 * @param xDiagInfo_pu32 pointer to user defined variable to store diagnosis information
 *
 * Return the content of the diagnosis register from the corresponding signal output of chip. Driver provides
 * an interface to read the content. This API is called inside this function.
 */
/* MR12 RULE 8.3 VIOLATION: names for parameters signal id and signal type differ from RTE generated names
 * because they are defined as port-defined argument values */
FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_GetDiagInfo (
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) xDiagInfo_cpu32
    )
{
    rba_IoDiagPs_Prv_dataSrv_tst dataSrv_st;
    uint32 xLastGetErrorInfo_u32 = 0;
    Std_ReturnType xRetVal_u8 = E_NOT_OK;

    if ( NULL_PTR == xDiagInfo_cpu32 )
    {
        RBA_IODIAGPS_DET_REPORTERROR( rba_IoDiagPs_xSigSrvUseGetDiagInfo_st.xServiceId_u8,
                                      RBA_IODIAGPS_E_PARAM_INVLD_PARAM )
    }
    else
    {
        if ( E_OK == rba_IoDiagPs_Prv_CpyRlvSrvData( idSignal_cu16,
                                                     xSigType_cu8,
                                                     &rba_IoDiagPs_xSigSrvUseGetDiagInfo_st,
                                                     &dataSrv_st ))
        {
            /* copy data w/ lock and work on local copy which is consistent */
            SchM_Enter_rba_IoDiagPs_GlobalVariables();
            xLastGetErrorInfo_u32 = dataSrv_st.xSigVal_pst->cstLstPsInfo_u32;
            SchM_Exit_rba_IoDiagPs_GlobalVariables();

            *xDiagInfo_cpu32 = xLastGetErrorInfo_u32;

            xRetVal_u8 = E_OK;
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
