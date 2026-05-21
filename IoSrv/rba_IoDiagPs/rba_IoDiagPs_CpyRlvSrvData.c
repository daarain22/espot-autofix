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

#if ( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPs_Prv.h"

#if ( RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT == STD_ON )
/* Friend header which contains declaration of rba_IoSigDio_Cal() */
#include "rba_IoSigDio_rba_IoDiagPs.h"
#endif

#if ( RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT == STD_ON )
/* Friend header which contains declaration of rba_IoSigPwm_Cal() */
#include "rba_IoSigPwm_rba_IoDiagPs.h"
#endif

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
FUNC( Std_ReturnType, RBA_IODIAGPS_CODE ) rba_IoDiagPs_Prv_CpyRlvSrvData(
    uint16 idSignal_u16,
    uint8 xSigType_u8,
    P2CONST( rba_IoDiagPs_Prv_xSignalServiceUsage_tst, AUTOTMATIC, RBA_IODIAGPS_APPL_DATA ) xSignalServiceUsage_pst,
    P2VAR( rba_IoDiagPs_Prv_dataSrv_tst, AUTOTMATIC, RBA_IODIAGPS_APPL_DATA ) xSrvData_pst )
{
    Std_ReturnType xRetVal_u8 = E_NOT_OK;

    if( rba_IoDiagPs_Prv_PbConfig_pcst != NULL_PTR )
    {
        if( RBA_IODIAGPS_SIGTYPE_DIO == xSigType_u8 )
        {
#if (RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT == STD_ON)
            idSignal_u16 = rba_IoSigDio_Cal( idSignal_u16 );
#endif
            if (( xSignalServiceUsage_pst->xSignalUsage_u8 & RBA_IODIAGPS_USE_DIO ) == 0 )
            {
                /* service cannot be used with this signal type */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_SRV_UNSUPPORTD )
            }
            else if ( FALSE == RBA_IODIAGPS_DIO_SIG_ID_IS_IN_RANGE( idSignal_u16 ))
            {
                /* signal index is out of range */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_INVLD_SIGIDX )
            }
            else
            {
                /* it's a valid Dio signal id */
                xRetVal_u8 = E_OK;

                /* now copy service relevant data */
                switch ( xSignalServiceUsage_pst->xServiceId_u8 )
                {
                case RBA_IODIAGPS_SERVICE_ID_CFGERRDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDIAG:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGTSTPLS:
                case RBA_IODIAGPS_SERVICE_ID_GETDIAGINFO:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_DioDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]]);
                    break;

                case RBA_IODIAGPS_SERVICE_ID_CFGDGNSCRNT:
                    xSrvData_pst->xCfgDiagCrnt_pfct = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->CfgDiagCrnt_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXETSTPLS:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_DioDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXEELECDIAG:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_DioDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_pfct;

                    xSrvData_pst->xGetDiagInfo_pfct = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->GetDiagInfo_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;

                    xSrvData_pst->idxDemEventIdSCG_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCG_cu16;
                    xSrvData_pst->idxDemEventIdSCB_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCB_cu16;
                    xSrvData_pst->idxDemEventIdOL_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOL_cu16;
                    xSrvData_pst->idxDemEventIdOT_u16 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOT_cu16;
                    xSrvData_pst->stCfgStFlgs_u8 = rba_IoDiagPs_DiagSignalConfigDio_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->dioSignalConfig_cpcau16[ idSignal_u16 ]].stCfgStFlgs_cu8;
                    break;

                default:
                    /* don't copy anything */
                    break;
                }
            }
        }
        else if( RBA_IODIAGPS_SIGTYPE_PWM == xSigType_u8 )
        {
#if (RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT == STD_ON)
            idSignal_u16 = rba_IoSigPwm_Cal( idSignal_u16 );
#endif
            if (( xSignalServiceUsage_pst->xSignalUsage_u8 & RBA_IODIAGPS_USE_PWM ) == 0 )
            {
                /* service cannot be used with this signal type */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_SRV_UNSUPPORTD )
            }
            else if ( FALSE == RBA_IODIAGPS_PWM_SIG_ID_IS_IN_RANGE( idSignal_u16 ))
            {
                /* signal index is out of range */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_INVLD_SIGIDX )
            }
            else
            {
                /* it's a valid PWM signal id */
                xRetVal_u8 = E_OK;

                /* now copy service relevant data */
                switch ( xSignalServiceUsage_pst->xServiceId_u8 )
                {
                case RBA_IODIAGPS_SERVICE_ID_CFGERRDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDIAG:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGTSTPLS:
                case RBA_IODIAGPS_SERVICE_ID_GETDIAGINFO:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_PwmDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]]);
                    break;

                case RBA_IODIAGPS_SERVICE_ID_CFGDGNSCRNT:
                    xSrvData_pst->xCfgDiagCrnt_pfct = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->CfgDiagCrnt_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXETSTPLS:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_PwmDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXEELECDIAG:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_PwmDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_pfct;

                    xSrvData_pst->xGetDiagInfo_pfct = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->GetDiagInfo_pfct;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;

                    xSrvData_pst->idxDemEventIdSCG_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCG_cu16;
                    xSrvData_pst->idxDemEventIdSCB_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCB_cu16;
                    xSrvData_pst->idxDemEventIdOL_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOL_cu16;
                    xSrvData_pst->idxDemEventIdOT_u16 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOT_cu16;
                    xSrvData_pst->stCfgStFlgs_u8 = rba_IoDiagPs_DiagSignalConfigPwm_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->pwmSignalConfig_cpcau16[ idSignal_u16 ]].stCfgStFlgs_cu8;
                    break;

                default:
                    /* don't copy anything */
                    break;
                }
            }
        }
        else if( RBA_IODIAGPS_SIGTYPE_CDRV == xSigType_u8 )
        {
            if (( xSignalServiceUsage_pst->xSignalUsage_u8 & RBA_IODIAGPS_USE_CDRV ) == 0 )
            {
                /* service cannot be used with this signal type */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_SRV_UNSUPPORTD )
            }
            else if ( FALSE == RBA_IODIAGPS_CDRV_SIG_ID_IS_IN_RANGE( idSignal_u16 ))
            {
                /* signal index is out of range */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_INVLD_SIGIDX )
            }
            else if (( NULL_PTR == rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                       rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                       ->GetDiagInfo_cfp )
                     || ( NULL_PTR == rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                          rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                          ->TstImp_cfp ))
            {
                /* the Cdrv function descriptor contains a NULL_PTR */
                RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                              RBA_IODIAGPS_E_PARAM_OUT_OF_RANGE )
            }
            else
            {
                /* it's a valid CDRV signal id */
                xRetVal_u8 = E_OK;

                /* now copy service relevant data */
                switch ( xSignalServiceUsage_pst->xServiceId_u8 )
                {
                case RBA_IODIAGPS_SERVICE_ID_CFGERRDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDIAG:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGDEMREP:
                case RBA_IODIAGPS_SERVICE_ID_CFGSIGTSTPLS:
                case RBA_IODIAGPS_SERVICE_ID_GETDIAGINFO:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_CdrvDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]]);
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXETSTPLS:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_CdrvDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_cfp;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;
                    break;

                case RBA_IODIAGPS_SERVICE_ID_EXEELECDIAG:
                    xSrvData_pst->xSigVal_pst
                        = &( rba_IoDiagPs_CdrvDiagSignal_ast[
                                 rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]]);

                    xSrvData_pst->xTstImp_pfct = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->TstImp_cfp;

                    xSrvData_pst->xGetDiagInfo_pfct = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].adrDevIf_cpcst
                        ->GetDiagInfo_cfp;

                    xSrvData_pst->idIoExtSig_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idIoExtSig_cu16;

                    xSrvData_pst->idxDemEventIdSCG_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCG_cu16;
                    xSrvData_pst->idxDemEventIdSCB_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdSCB_cu16;
                    xSrvData_pst->idxDemEventIdOL_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOL_cu16;
                    xSrvData_pst->idxDemEventIdOT_u16 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].idxDemEventIdOT_cu16;
                    xSrvData_pst->stCfgStFlgs_u8 = rba_IoDiagPs_DiagSignalConfigCdrv_cast[
                        rba_IoDiagPs_Prv_PbConfig_pcst->cdrvSignalConfig_cpcau16[ idSignal_u16 ]].stCfgStFlgs_cu8;
                    break;

                default:
                    /* don't copy anything */
                    break;
                }
            }
        }
        else
        {
            RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                          RBA_IODIAGPS_E_PARAM_INVLD_SIGTYPE )
        }
    }
    else
    {
        RBA_IODIAGPS_DET_REPORTERROR( xSignalServiceUsage_pst->xServiceId_u8,
                                      RBA_IODIAGPS_E_PARAM_CONFIG )
    }

    return xRetVal_u8;
}

#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
