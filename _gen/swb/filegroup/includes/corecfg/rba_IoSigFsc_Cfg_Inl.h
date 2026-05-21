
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

#ifndef RBA_IOSIGFSC_CFG_INL_H
#define RBA_IOSIGFSC_CFG_INL_H

#if (RBA_IOSIGFSC_CFG_MODULE_ACTIVE == STD_ON)

#define  RBA_IOSIGFSC_START_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

extern Std_ReturnType rba_IoSigFsc_GetConfig(const uint16 idHwConfig_cu16, sint32 * const xValue_cps32);

#define  RBA_IOSIGFSC_STOP_SEC_CODE
#include "rba_IoSigFsc_Cfg_MemMap.h"

// generated, configuration dependant DET service IDs
#define RBA_IOSIGFSC_SERVICE_ID_GETCONFIG        0x10 /* Service ID of rba_IoSigFsc_CmplxGetConfig */
#define RBA_IOSIGFSC_SERVICE_ID_GETDSET          0x11 /* Service ID of rba_IoSigFsc_CmplxGetDSet */
#define RBA_IOSIGFSC_SERVICE_ID_GETDIAG          0x12 /* Service ID of rba_IoSigFsc_CmplxGetDiag */
#define RBA_IOSIGFSC_SERVICE_ID_GETVAR           0x13 /* Service ID of rba_IoSigFsc_CmplxGetVar */
#define RBA_IOSIGFSC_SERVICE_ID_INITDSET         0x14 /* Service ID of rba_IoSigFsc_CmplxInitDSet */
#define RBA_IOSIGFSC_SERVICE_ID_INITVAR          0x15 /* Service ID of rba_IoSigFsc_CmplxInitVar */
#define RBA_IOSIGFSC_SERVICE_ID_SETDSET          0x16 /* Service ID of rba_IoSigFsc_CmplxSetDSet */
#define RBA_IOSIGFSC_SERVICE_ID_SETVAR           0x17 /* Service ID of rba_IoSigFsc_CmplxSetVar */


// generated, configuration dependant inline functions
//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetConfig( rba_IoSigFsc_Signal_ten xSignal_en, sint32 * xValue_ps32 )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( CHRGCURRMAX_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH_TOLR_0:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( CHRGCURRMAX_TOLR_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( CHRGCURRMIN_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL_TOLR_0:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( CHRGCURRMIN_TOLR_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_DCDC_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( SETPNTVOLT_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT_TOLR_0:
        {
            retVal = rba_IoExtFscDcdc_GetConfig( SETPNTVOLT_TOLR_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DOSVLV_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_DOSVLV_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_HLFBR_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_HLFBR_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ALLINJ_BANK0:
        {
            retVal = rba_IoExtFscInjS_GetConfig( ALLINJ_BANK0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ALLINJ_BANK1:
        {
            retVal = rba_IoExtFscInjS_GetConfig( ALLINJ_BANK1, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_BANK_INJ0:
        {
            retVal = rba_IoExtFscInjS_GetConfig( BANK_INJ0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_BANK_INJ1:
        {
            retVal = rba_IoExtFscInjS_GetConfig( BANK_INJ1, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_BANK_INJ2:
        {
            retVal = rba_IoExtFscInjS_GetConfig( BANK_INJ2, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_BANK_INJ3:
        {
            retVal = rba_IoExtFscInjS_GetConfig( BANK_INJ3, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DEV_NUM_INJ0:
        {
            retVal = rba_IoExtFscInjS_GetConfig( DEV_NUM_INJ0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DEV_NUM_INJ1:
        {
            retVal = rba_IoExtFscInjS_GetConfig( DEV_NUM_INJ1, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DEV_NUM_INJ2:
        {
            retVal = rba_IoExtFscInjS_GetConfig( DEV_NUM_INJ2, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DEV_NUM_INJ3:
        {
            retVal = rba_IoExtFscInjS_GetConfig( DEV_NUM_INJ3, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1ACTMEASDLY_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( FD1ACTMEASDLY_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASDLY_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( FD1MEASDLY_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASLSOFF_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( FD1MEASLSOFF_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD2LNGTH_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( FD2LNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD2LSOFF:
        {
            retVal = rba_IoExtFscInjS_GetConfig( FD2LSOFF, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IBOOSTMAX_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IBOOSTMAX_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IBOOSTMIN_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IBOOSTMIN_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IHOLDMAX_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IHOLDMAX_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IHOLDMIN_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IHOLDMIN_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IPULLMAX_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IPULLMAX_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_IPULLMIN_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( IPULLMIN_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_MEASLNGTH_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( MEASLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_MEASSMPL:
        {
            retVal = rba_IoExtFscInjS_GetConfig( MEASSMPL, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_INJ_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_PRETIM:
        {
            retVal = rba_IoExtFscInjS_GetConfig( PRETIM, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_PRSMPL1:
        {
            retVal = rba_IoExtFscInjS_GetConfig( PRSMPL1, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_PRSMPL2:
        {
            retVal = rba_IoExtFscInjS_GetConfig( PRSMPL2, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_TIBOOST_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( TIBOOST_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_TIPULL_TOLR:
        {
            retVal = rba_IoExtFscInjS_GetConfig( TIPULL_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_NR_DEVICES:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_NR_DEVICES, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_PROVLV_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_PROVLV_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_ACTDLYLSHS_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_ACTDLYLSHS_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_CURRISEMAX_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_CURRISEMAX_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_CURRISEMIN_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_CURRISEMIN_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_CURR_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_CURR_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_FWLNGTH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_FWLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_HCURH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_HCURH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_HCURL_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_HCURL_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_QCV_NR_SIGNALS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PCURH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PCURH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PCURL_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PCURL_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PLNGTH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PRETIM:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PRETIM, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PRLNGTH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PRLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PRSMPL1_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PRSMPL1_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PSLNGTH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PSLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM1HT_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM1HT_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM1PER_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM1PER_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM2HT_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM2HT_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM2PER_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM2PER_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM3HT_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM3HT_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_PWM3PER_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_PWM3PER_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_SDLNGTH_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_SDLNGTH_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_TIME_TOLR:
        {
            retVal = rba_IoExtFscQcv_GetConfig( RBA_IOEXTFSCQCV_TIME_TOLR, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_SPS_NR_SIGNALS:
        {
            retVal = rba_IoSigFsc_GetConfig( RBA_IOSIGFSC_PRV_ID_SPS_NR_SIGNALS, xValue_ps32 );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_GETCONFIG, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetDSet( rba_IoSigFsc_Signal_ten xSignal_en, void * xDataDest_pv )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_0:
        {
            retVal = rba_IoExtFscInjS_GetDSet( DSET_0, xDataDest_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_1:
        {
            retVal = rba_IoExtFscInjS_GetDSet( DSET_1, xDataDest_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_2:
        {
            retVal = rba_IoExtFscInjS_GetDSet( DSET_2, xDataDest_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_3:
        {
            retVal = rba_IoExtFscInjS_GetDSet( DSET_3, xDataDest_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_NORM:
        {
            retVal = rba_IoExtFscQcv_GetDSet( RBA_IOEXTFSCQCV_DSET_NORM_0, xDataDest_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_RECAP:
        {
            retVal = rba_IoExtFscQcv_GetDSet( RBA_IOEXTFSCQCV_DSET_RECAP_0, xDataDest_pv );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_GETDSET, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetDiag( rba_IoSigFsc_Signal_ten xSignal_en, uint32 * xValue_pu32 )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_C_0_ERR:
        {
            retVal = rba_IoExtFscSrv_GetDiag( C_0_ERR, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_0_CERR:
        {
            retVal = rba_IoExtFscDcdc_GetDiag( CERR_0, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_0_DIAG:
        {
            retVal = rba_IoExtFscDcdc_GetDiag( DIAG_0, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CERR:
        {
            retVal = rba_IoExtFscDcdc_GetDiag( CERR, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_DIAG:
        {
            retVal = rba_IoExtFscDcdc_GetDiag( DIAG, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_0_CERR:
        {
            retVal = rba_IoExtFscInjS_GetDiag( CERR_0, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_0:
        {
            retVal = rba_IoExtFscInjS_GetDiag( DIAG_0, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_1:
        {
            retVal = rba_IoExtFscInjS_GetDiag( DIAG_1, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_2:
        {
            retVal = rba_IoExtFscInjS_GetDiag( DIAG_2, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_3:
        {
            retVal = rba_IoExtFscInjS_GetDiag( DIAG_3, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_CERR:
        {
            retVal = rba_IoExtFscQcv_GetDiag( RBA_IOEXTFSCQCV_CERR_0, xValue_pu32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DIAG:
        {
            retVal = rba_IoExtFscQcv_GetDiag( RBA_IOEXTFSCQCV_DIAG_0, xValue_pu32 );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_GETDIAG, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxGetVar( rba_IoSigFsc_Signal_ten xSignal_en, sint32 * xValue_ps32 )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_C_0_DRVEN:
        {
            retVal = rba_IoExtFscSrv_GetVar( C_0_DRVEN, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_C_0_VER_HW:
        {
            retVal = rba_IoExtFscSrv_GetVar( C_0_VER_HW, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_C_0_VER_SW:
        {
            retVal = rba_IoExtFscSrv_GetVar( C_0_VER_SW, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT:
        {
            retVal = rba_IoExtFscDcdc_GetVar( ACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( ACT_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BMFTIM:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BMFTIM, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BMFTIM_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BMFTIM_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BMFTYPE:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BMFTYPE, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BMFTYPE_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BMFTYPE_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BSTCURMAX1:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BSTCURMAX1, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BSTCURMAX1_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BSTCURMAX1_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BSTCURMAX2:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BSTCURMAX2, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_BSTCURMAX2_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( BSTCURMAX2_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH:
        {
            retVal = rba_IoExtFscDcdc_GetVar( CHRGCURRMAX, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( CHRGCURRMAX_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL:
        {
            retVal = rba_IoExtFscDcdc_GetVar( CHRGCURRMIN, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( CHRGCURRMIN_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_DRVENCTRL:
        {
            retVal = rba_IoExtFscDcdc_GetVar( DRVENCTRL, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_DRVENCTRL_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( DRVENCTRL_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMCHRGTMACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMCHRGTMACT_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMCHRGTMDEACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMCHRGTMDEACT_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_PWMMODE:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_PWMMODE_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWMACT_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWRUPTIMEMAX, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_PWRUPTIMEMAX_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( PWRUPTIMEMAX_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SETPNTVOLT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SETPNTVOLT_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SLEWRLSOFF:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SLEWRLSOFF, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SLEWRLSOFF_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SLEWRLSOFF_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SLEWRLSON:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SLEWRLSON, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SLEWRLSON_0:
        {
            retVal = rba_IoExtFscDcdc_GetVar( SLEWRLSON_0, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACT:
        {
            retVal = rba_IoExtFscInjS_GetVar( ACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACTDLYHSBS:
        {
            retVal = rba_IoExtFscInjS_GetVar( ACTDLYHSBS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DACTDLYHSLS:
        {
            retVal = rba_IoExtFscInjS_GetVar( DACTDLYHSLS, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_ACT:
        {
            retVal = rba_IoExtFscInjS_GetVar( DIAG_ACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSETSEL:
        {
            retVal = rba_IoExtFscInjS_GetVar( DSETSEL, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1ACTMEASDLY:
        {
            retVal = rba_IoExtFscInjS_GetVar( FD1ACTMEASDLY, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASDLY:
        {
            retVal = rba_IoExtFscInjS_GetVar( FD1MEASDLY, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASLSOFF:
        {
            retVal = rba_IoExtFscInjS_GetVar( FD1MEASLSOFF, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1SKIP:
        {
            retVal = rba_IoExtFscInjS_GetVar( FD1SKIP, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD2LNGTH:
        {
            retVal = rba_IoExtFscInjS_GetVar( FD2LNGTH, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_MEASLNGTH:
        {
            retVal = rba_IoExtFscInjS_GetVar( MEASLNGTH, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_TICOUNTER:
        {
            retVal = rba_IoExtFscInjS_GetVar( TICOUNTER, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_ACT:
        {
            retVal = rba_IoExtFscQcv_GetVar( RBA_IOEXTFSCQCV_ACT, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_FWLNGTH:
        {
            retVal = rba_IoExtFscQcv_GetVar( RBA_IOEXTFSCQCV_FWLNGTH, xValue_ps32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_SDLNGTH:
        {
            retVal = rba_IoExtFscQcv_GetVar( RBA_IOEXTFSCQCV_SDLNGTH, xValue_ps32 );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_GETVAR, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxInitDSet( rba_IoSigFsc_Signal_ten xSignal_en, const void * xDataSource_pv )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_0:
        {
            retVal = rba_IoExtFscInjS_InitDSet( DSET_0, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_1:
        {
            retVal = rba_IoExtFscInjS_InitDSet( DSET_1, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_2:
        {
            retVal = rba_IoExtFscInjS_InitDSet( DSET_2, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_3:
        {
            retVal = rba_IoExtFscInjS_InitDSet( DSET_3, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_NORM:
        {
            retVal = rba_IoExtFscQcv_InitDSet( RBA_IOEXTFSCQCV_DSET_NORM_0, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_RECAP:
        {
            retVal = rba_IoExtFscQcv_InitDSet( RBA_IOEXTFSCQCV_DSET_RECAP_0, xDataSource_pv );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_INITDSET, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxInitVar( rba_IoSigFsc_Signal_ten xSignal_en, sint32 xValue_s32 )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT:
        {
            retVal = rba_IoExtFscDcdc_InitVar( ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( ACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH:
        {
            retVal = rba_IoExtFscDcdc_InitVar( CHRGCURRMAX, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( CHRGCURRMAX_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL:
        {
            retVal = rba_IoExtFscDcdc_InitVar( CHRGCURRMIN, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( CHRGCURRMIN_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT:
        {
            retVal = rba_IoExtFscDcdc_InitVar( PWMCHRGTMACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( PWMCHRGTMACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT:
        {
            retVal = rba_IoExtFscDcdc_InitVar( PWMCHRGTMDEACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( PWMCHRGTMDEACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT:
        {
            retVal = rba_IoExtFscDcdc_InitVar( SETPNTVOLT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT_0:
        {
            retVal = rba_IoExtFscDcdc_InitVar( SETPNTVOLT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACT:
        {
            retVal = rba_IoExtFscInjS_InitVar( ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACTDLYHSBS:
        {
            retVal = rba_IoExtFscInjS_InitVar( ACTDLYHSBS, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DACTDLYHSLS:
        {
            retVal = rba_IoExtFscInjS_InitVar( DACTDLYHSLS, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSETSEL:
        {
            retVal = rba_IoExtFscInjS_InitVar( DSETSEL, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1ACTMEASDLY:
        {
            retVal = rba_IoExtFscInjS_InitVar( FD1ACTMEASDLY, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASDLY:
        {
            retVal = rba_IoExtFscInjS_InitVar( FD1MEASDLY, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASLSOFF:
        {
            retVal = rba_IoExtFscInjS_InitVar( FD1MEASLSOFF, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1SKIP:
        {
            retVal = rba_IoExtFscInjS_InitVar( FD1SKIP, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD2LNGTH:
        {
            retVal = rba_IoExtFscInjS_InitVar( FD2LNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_MEASLNGTH:
        {
            retVal = rba_IoExtFscInjS_InitVar( MEASLNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_TICOUNTER:
        {
            retVal = rba_IoExtFscInjS_InitVar( TICOUNTER, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_ACT:
        {
            retVal = rba_IoExtFscQcv_InitVar( RBA_IOEXTFSCQCV_ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_FWLNGTH:
        {
            retVal = rba_IoExtFscQcv_InitVar( RBA_IOEXTFSCQCV_FWLNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_SDLNGTH:
        {
            retVal = rba_IoExtFscQcv_InitVar( RBA_IOEXTFSCQCV_SDLNGTH, xValue_s32 );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_INITVAR, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxSetDSet( rba_IoSigFsc_Signal_ten xSignal_en, const void * xDataSource_pv )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_0:
        {
            retVal = rba_IoExtFscInjS_SetDSet( DSET_0, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_1:
        {
            retVal = rba_IoExtFscInjS_SetDSet( DSET_1, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_2:
        {
            retVal = rba_IoExtFscInjS_SetDSet( DSET_2, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSET_3:
        {
            retVal = rba_IoExtFscInjS_SetDSet( DSET_3, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_NORM:
        {
            retVal = rba_IoExtFscQcv_SetDSet( RBA_IOEXTFSCQCV_DSET_NORM_0, xDataSource_pv );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_0_DSET_RECAP:
        {
            retVal = rba_IoExtFscQcv_SetDSet( RBA_IOEXTFSCQCV_DSET_RECAP_0, xDataSource_pv );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_SETDSET, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}


//=====================================================================================================================
LOCAL_INLINE Std_ReturnType rba_IoSigFsc_CmplxSetVar( rba_IoSigFsc_Signal_ten xSignal_en, sint32 xValue_s32 )
{
    Std_ReturnType retVal;

    //-----------------------------------------------------------------------------------------------------------------
    switch( xSignal_en )
    {
        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT:
        {
            retVal = rba_IoExtFscDcdc_SetVar( ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_ACT_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( ACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH:
        {
            retVal = rba_IoExtFscDcdc_SetVar( CHRGCURRMAX, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRH_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( CHRGCURRMAX_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL:
        {
            retVal = rba_IoExtFscDcdc_SetVar( CHRGCURRMIN, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_CHRGCURRL_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( CHRGCURRMIN_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT:
        {
            retVal = rba_IoExtFscDcdc_SetVar( PWMCHRGTMACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMACT_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( PWMCHRGTMACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT:
        {
            retVal = rba_IoExtFscDcdc_SetVar( PWMCHRGTMDEACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_FIXCHRGTMDEACT_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( PWMCHRGTMDEACT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT:
        {
            retVal = rba_IoExtFscDcdc_SetVar( SETPNTVOLT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_DCDC_SETPNTVOLT_0:
        {
            retVal = rba_IoExtFscDcdc_SetVar( SETPNTVOLT_0, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACT:
        {
            retVal = rba_IoExtFscInjS_SetVar( ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_ACTDLYHSBS:
        {
            retVal = rba_IoExtFscInjS_SetVar( ACTDLYHSBS, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DACTDLYHSLS:
        {
            retVal = rba_IoExtFscInjS_SetVar( DACTDLYHSLS, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DIAG_ACT:
        {
            retVal = rba_IoExtFscInjS_SetVar( DIAG_ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_DSETSEL:
        {
            retVal = rba_IoExtFscInjS_SetVar( DSETSEL, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1ACTMEASDLY:
        {
            retVal = rba_IoExtFscInjS_SetVar( FD1ACTMEASDLY, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASDLY:
        {
            retVal = rba_IoExtFscInjS_SetVar( FD1MEASDLY, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1MEASLSOFF:
        {
            retVal = rba_IoExtFscInjS_SetVar( FD1MEASLSOFF, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD1SKIP:
        {
            retVal = rba_IoExtFscInjS_SetVar( FD1SKIP, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_FD2LNGTH:
        {
            retVal = rba_IoExtFscInjS_SetVar( FD2LNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_MEASLNGTH:
        {
            retVal = rba_IoExtFscInjS_SetVar( MEASLNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_INJ_TICOUNTER:
        {
            retVal = rba_IoExtFscInjS_SetVar( TICOUNTER, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_ACT:
        {
            retVal = rba_IoExtFscQcv_SetVar( RBA_IOEXTFSCQCV_ACT, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_FWLNGTH:
        {
            retVal = rba_IoExtFscQcv_SetVar( RBA_IOEXTFSCQCV_FWLNGTH, xValue_s32 );
        }
        break;

        //.............................................................................................................
        case RBA_IOSIGFSC_QCV_SDLNGTH:
        {
            retVal = rba_IoExtFscQcv_SetVar( RBA_IOEXTFSCQCV_SDLNGTH, xValue_s32 );
        }
        break;


        //.............................................................................................................
        default:
        {
            rba_IoSigFsc_Det_ReportError(RBA_IOSIGFSC_SERVICE_ID_SETVAR, RBA_IOSIGFSC_E_PARAM_SIGNAL);
            retVal = E_NOT_OK;
        }
        break;

    }//switch( xSignal_en )

    //-----------------------------------------------------------------------------------------------------------------
    return( retVal );
}




#endif

#endif
