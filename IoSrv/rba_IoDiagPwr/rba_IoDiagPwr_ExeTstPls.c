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
 ***************************************************************************************************
</RBHead>*/

/*
 **********************************************************************************************************************
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Prv.h"
#include "rba_IoDiagPwr_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

/**
 * @brief Request a test pulse
 * @param idSignal_u16 number of signal
 * @param xSigType_u8 type of signal
 * @return E_OK if test pulse could be requested successfully; E_NOT_OK when fault
 *
 * This function calls the low level request pulse function of the device driver.
 */
FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_ExeTstPls( uint16 idSignal_u16, uint8 xSigType_u8 )
{
    const rba_IoDiagPwr_SigCfgMrly_tst * pConfigData_cpst;
    rba_IoDiagPwr_SigValMrly_tst * pSignalValues_pst;
    Std_ReturnType xRet_u8 = E_NOT_OK;

    /*
     * API is called from other modules or via RTE => check parameters and post build config first
     */
    if ( NULL_PTR == rba_IoDiagPwr_Prv_PbConfig_pcst )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_PARAM_CONFIG )
    }
    else if ( xSigType_u8 != RBA_IODIAGPWR_SIGTYPE_MRLY )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_PARAM_INVLD_SIGTYPE )
    }
    else if (( RBA_IODIAGPWR_SIGTYPE_MRLY == xSigType_u8 )
             && ( ! RBA_IODIAGPWR_MRLY_SIG_ID_IS_IN_RANGE( idSignal_u16 )))
    {
        RBA_IODIAGPWR_DET_REPORTERROR(  RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS, RBA_IODIAGPWR_E_PARAM_INVLD_SIGIDX )
    }
    else
    {   /* parameters and post build config ok => do request test pulse */
        /* get pointer to signal configuration and workspace */
        pConfigData_cpst = &( rba_IoDiagPwr_DiagSignalConfigMrly_cast[
                                  rba_IoDiagPwr_Prv_PbConfig_pcst->mrlySignalConfig_cpcau16[ idSignal_u16 ]]);
        pSignalValues_pst = &(rba_IoDiagPwr_MrlyDiagSignal_ast[
                                  rba_IoDiagPwr_Prv_PbConfig_pcst->mrlySignalConfig_cpcau16[ idSignal_u16 ]]);

        /* request test pulse from driver */
        xRet_u8 = pConfigData_cpst->adrDevIf_cpcst->TstImp_cpfct( pConfigData_cpst->idIoExtSig_cu16 );

        if ( E_OK == xRet_u8 )
        {   /* test pulse could be requested successfully */
            /**********************************************************************************************************
             * Set lock
             *********************************************************************************************************/
            SchM_Enter_rba_IoDiagPwr_GlobalVariables();

            /* Copy actual values to local variable */
            pSignalValues_pst->cntrTstPlsRqsted_u16++;
            pSignalValues_pst->stTstPlsState_u8 = RBA_IODIAGPWR_TSTPLS_RQSTD_E;

            /**********************************************************************************************************
             * Release lock
             *********************************************************************************************************/
            SchM_Exit_rba_IoDiagPwr_GlobalVariables();
        }
    }

    return xRet_u8;
}

#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif

/*
 *! @}
 */
