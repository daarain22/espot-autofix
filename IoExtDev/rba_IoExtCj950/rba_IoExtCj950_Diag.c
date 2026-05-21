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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------


#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

static Std_ReturnType rba_IoExtCj950_DioGetDiag(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                uint32* stDiagInfo_pu32);

static Std_ReturnType rba_IoExtCj950_DioTstImp(rba_IoSigDio_idSignal_tu16 idSignal_u16 );

static Std_ReturnType rba_IoExtCj950_DioCfgDiagCrnt(rba_IoSigDio_idSignal_tu16 idSignal_u16, uint8 stDiagCrnt_u8 );

static Std_ReturnType rba_IoExtCj950_PwmGetDiag(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                uint32* stDiagInfo_pu32);

static Std_ReturnType rba_IoExtCj950_PwmTstImp(rba_IoSigPwm_idSignal_tu16 idSignal_u16 );

static Std_ReturnType rba_IoExtCj950_PwmCfgDiagCrnt(rba_IoSigPwm_idSignal_tu16 idSignal_u16, uint8 stDiagCrnt_u8 );

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO))

static Std_ReturnType rba_IoExtCj950_Prv_GetDiag( uint16 signalIdx_u16,
                                                 uint32* errorInfo_pu32 );

static Std_ReturnType rba_IoExtCj950_Prv_TstImp( uint16 idSignal_u16 );

#endif /* #if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS >RBA_IOEXTCJ950_VALUE_ZERO ) || ... */

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoDiagPs_DeviceInterfaceDio_tst rba_IoExtCj950_DioDiagInterface_cst =
{
    &rba_IoExtCj950_DioGetDiag,
    &rba_IoExtCj950_DioTstImp,
    &rba_IoExtCj950_DioCfgDiagCrnt
};

const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtCj950_PwmDiagInterface_cst =
{
    &rba_IoExtCj950_PwmGetDiag,
    &rba_IoExtCj950_PwmTstImp,
    &rba_IoExtCj950_PwmCfgDiagCrnt
};

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H



#define  RBA_IOEXTCJ950_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H
/* Global structure to hold the testpulse request information*/
rba_IoExtCj950_GlobalTstPulse_tst rba_IoExtCj950_Prv_GlobalTstPulse_st =
{
    0u,
    RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID,
    (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS),
    0u,
    FALSE
};

/* Global structure to hold the power stage diagnosis structure data */
rba_IoExtCj950_DiagStage_tst rba_IoExtCj950_Prv_DiagStage_ast[RBA_IOEXTCJ950_MAX_DEVICES * RBA_IOEXTCJ950_NUMPWRSTG]=

    RBA_IOEXTCJ950_DIAGSTAGE_GEN_INI_VAL;

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

/**
 * ***********************************************************************************************************
 *  rba_IoExtCj950_DioGetDiag :
 *  This function shall be used to collect the 32- bit Powerstage diagnosis information in
 *  the below described Bit-Code inorder to make it available to the IoDiagPs layers. error information and
 *  Tested flag will be cleared at the end of this function.
 *
 *  The 32- bit codded information is as described below.
  * =================================================================================================
 *
 *                updated since last call
 *                |
 *                | testimpulse since last call
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |         OL error (open load)
 *                | | | | | |         | |     | |         | | | |         | OT error (overtemperature)
 *                | | | | | |         | |     | |         | | | |         | | SCG error (short to ground)
 *                | | | | | |         | |     | |         | | | |         | | | SCB error (short to battery)
 *                | | | | | |         | |     | |         | | | |         | | | |
 *                V V V V V V         V V     V V         V V V V         V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0| | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *                31...           23                 15                   ...8 7 6 5 4 3 2 1 0
 *
 * Parameters :
 * uint16 idSignal_u16 : Signal IDx as defined in rba_IoExtCj950_Cfg.h
 * uint32* stDiagInfo_pu32 : Pointer which will hold the 32-bit coded Error Information of the Powerstage.
 * Return Value : Std_ReturnType
 *                    E_OK : If stage was found
 *                  E_NOT_OK : If stage was not found
 * *********************************************************************************************************
 * */

static Std_ReturnType rba_IoExtCj950_DioGetDiag(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                uint32* stDiagInfo_pu32)
{
    Std_ReturnType  retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Check for valid DIO signal */
        if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)
        {
            /* Check for NULL parameter */
            if(NULL_PTR != stDiagInfo_pu32)
            {
                retVal_uo = rba_IoExtCj950_Prv_GetDiag((uint16)idSignal_u16,stDiagInfo_pu32);
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_DIO_GET_DIAG,
                                         RBA_IOEXTCJ950_E_DIO_GETDIAG);
                }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_DIO_GET_DIAG,
                                    RBA_IOEXTCJ950_E_PARAM_NULL );
            }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_DIO_GET_DIAG,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_GET_DIAG,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else // else of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0)
    (void)idSignal_u16;
    (void)*stDiagInfo_pu32;
#endif  // end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0)
    return retVal_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioTstImp
 *
 *    Interface to request the TestPulses for Dio signals
 *
 *    Parameters :
 *    rba_IoSigDio_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType
 *                          E_OK : Test impulse request is success
 *                          E_NOT_OK : Test impulse request is  failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioTstImp(rba_IoSigDio_idSignal_tu16 idSignal_u16 )
{
    Std_ReturnType  retVal_uo = E_NOT_OK;

#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Check for valid DIO signal */
        if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)
        {
            retVal_uo = rba_IoExtCj950_Prv_TstImp(idSignal_u16);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            if (retVal_uo != E_OK)
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_DIO_TST_IMP,
                                    RBA_IOEXTCJ950_E_PRV_TSTIMP_SET_NOK);
            }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_DIO_TST_IMP,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif  /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    } /* End of if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst ) */
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_TST_IMP,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /*  End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

#else // else of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0)
(void)(idSignal_u16);
#endif  // end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0)
    return retVal_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioCfgDiagCrnt
 *
 *    Interface to enable/disable the OL diagnosis current for dio controlled powerstages
 *
 *    Parameters :
 *    rba_IoSigDio_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    uint8 stDiagCrnt_u8 - STD_ON - enable diagnosis current
 *                        - STD_OFF - disable diagnois current
 *    Return Value : E_OK -run time configuration change of OL Diagnosis current is successful
 *    E_NOT_OK - run time configuration change of OL Diagnosis current is not successful
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioCfgDiagCrnt(rba_IoSigDio_idSignal_tu16 idSignal_u16, uint8 stDiagCrnt_u8 )
{
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xPwrStgNumber_u8;
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Check for valid DIO signal */
        if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)
        {
            /* Get the power stage number of the requested signal */
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            /*Check for upperlayer is called with signal which is configured on another post build but not on current
                working post build*/
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /*call the internal function to activate or deactivate the OL diagnosis current*/
                retVal_uo = rba_IoExtCj950_Prv_CfgDiagCrnt(idSignal_u16,stDiagCrnt_u8);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_DIO_CONFIG_DIAG_CRNT,
                                         RBA_IOEXTCJ950_E_OL_DIAG_SET);
                }
#endif
            }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_CONFIG_DIAG_CRNT,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_DIO_CONFIG_DIAG_CRNT,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_CONFIG_DIAG_CRNT,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)stDiagCrnt_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}

/**
 * ***********************************************************************************************************
 *  rba_IoExtCj950_PwmGetDiag :
 *  rba_IoExtCj950_PwmGetDiag is a local function used to collect the 32- bit Powerstage diagnosis information in
 *  the below described Bit-Code inorder to make it available to the  IoDiagPs layer .
 *
 *  The 32- bit codded information is as described below.
  * =================================================================================================
 *
 *                updated since last call
 *                |
 *                | testimpulse since last call
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |         OL error (open load)
 *                | | | | | |         | |     | |         | | | |         | OT error (overtemperature)
 *                | | | | | |         | |     | |         | | | |         | | SCG error (short to ground)
 *                | | | | | |         | |     | |         | | | |         | | | SCB error (short to battery)
 *                | | | | | |         | |     | |         | | | |         | | | |
 *                V V V V V V         V V     V V         V V V V         V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0| | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *                31...           23                 15                   ...8 7 6 5 4 3 2 1 0
 *
 * Parameters :
 * uint16 idSignal_u16 : Signal IDx as defined in rba_IoExtCj950_Cfg.h
 * uint32* stDiagInfo_pu32 : Pointer which will hold the 32-bit coded Error Information of the Powerstage.
 *  Return Value : Std_ReturnType
 *                    E_OK : If stage was found
 *                  E_NOT_OK : If stage was not found
 * *********************************************************************************************************
 * */

static Std_ReturnType rba_IoExtCj950_PwmGetDiag(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
                                                uint32* stDiagInfo_pu32)
{
    Std_ReturnType  retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid pwm signal */
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            /* Check for NULL parameter */
            if(NULL_PTR != stDiagInfo_pu32)
            {
                retVal_uo = rba_IoExtCj950_Prv_GetDiag((uint16)idSignal_u16,stDiagInfo_pu32);
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_PWM_GET_DIAG,
                                         RBA_IOEXTCJ950_E_PWM_GETDIAG);
                }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_PWM_GET_DIAG,
                                    RBA_IOEXTCJ950_E_PARAM_NULL );
            }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_GET_DIAG,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_GET_DIAG,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* End of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
#else // else of #if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    (void)idSignal_u16;
    (void)*stDiagInfo_pu32;
#endif  // end of #if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    return retVal_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_PwmTstImp
 *
 *    Interface to request the TestPulses for Pwm signals
 *
 *    Parameters :
 *    rba_IoSigPwm_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType
 *                      E_OK : Test impulse request is success
 *                      E_NOT_OK : Test impulse request is  failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_PwmTstImp(rba_IoSigPwm_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType  retVal_uo = E_NOT_OK;

#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Check for valid pwm signal */
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            retVal_uo = rba_IoExtCj950_Prv_TstImp(idSignal_u16);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            if (retVal_uo != E_OK)
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_PWM_TST_IMP,
                                    RBA_IOEXTCJ950_E_PRV_TSTIMP_SET_NOK);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_TST_IMP,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_TST_IMP,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */

#else // else of #if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0)
    (void)(idSignal_u16);
#endif  // end of #if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0)
    return retVal_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_PwmCfgDiagCrnt
 *
 *    Interface to enable/disable the OL diagnosis current for Pwm controlled powerstages
 *
 *    Parameters :
 *    rba_IoSigPwm_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    uint8 stDiagCrnt_u8 - STD_ON - enable diagnosis current
 *                        - STD_OFF - disable diagnois current
 *    Return Value : E_OK -run time configuration change of OL Diagnosis current is successful
 *    E_NOT_OK - run time configuration change of OL Diagnosis current is not successful
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_PwmCfgDiagCrnt(rba_IoSigPwm_idSignal_tu16 idSignal_u16, uint8 stDiagCrnt_u8 )
{

    Std_ReturnType  retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xPwrStgNumber_u8;
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Get the power stage number of the requested signal */
        xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
        /*Check for upperlayer is called with signal which is configured on another post build but not on current
            working post build*/
        if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
        {
            /* Check for valid PWM signal */
            if( (idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
                (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
            {
                /*call the internal function to activate or deactivate the OL diagnosis current*/
                retVal_uo =   rba_IoExtCj950_Prv_CfgDiagCrnt(idSignal_u16, stDiagCrnt_u8);
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_SERVICE_ID_PWM_CONFIG_DIAG_CRNT,
                                         RBA_IOEXTCJ950_E_OL_DIAG_SET);
                }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_PWM_CONFIG_DIAG_CRNT,
                                     RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
            }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
        }/*Check for upperlayer is called with signal which is configured on another post build but not on current
             working post build*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_PWM_CONFIG_DIAG_CRNT,
                                 RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
        }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
    }/*if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_PWM_CONFIG_DIAG_CRNT,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)stDiagCrnt_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO))
/**
 * ***********************************************************************************************************
 *  rba_IoExtCj950_Prv_GetDiag :
 *  rba_IoExtCj950_Prv_GetDiag is a local function used to collect the 32- bit Powerstage diagnosis information in
 *  the below described Bit-Code inorder to make it available to the IoSigDio and the IoSigPwm layers.
 *
 *  The 32- bit codded information is as described below.
  * =================================================================================================
 *
 *                updated since last call
 *                |
 *                | testimpulse since last call
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |         OL error (open load)
 *                | | | | | |         | |     | |         | | | |         | OT error (overtemperature)
 *                | | | | | |         | |     | |         | | | |         | | SCG error (short to ground)
 *                | | | | | |         | |     | |         | | | |         | | | SCB error (short to battery)
 *                | | | | | |         | |     | |         | | | |         | | | |
 *                V V V V V V         V V     V V         V V V V         V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0| | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *                31...           23                 15                   ...8 7 6 5 4 3 2 1 0
 *
 * Parameters :
 * uint16 signalIdx_u16 : Signal IDx as defined in rba_IoExtCj950_Cfg.h
 * uint32* errorInfo_pu32 : Pointer which will hold the 32-bit coded Error Information of the Powerstage.
 * *********************************************************************************************************
 * */
static Std_ReturnType rba_IoExtCj950_Prv_GetDiag( uint16 signalIdx_u16,uint32* errorInfo_pu32)
{
    uint32 xDiagInfo_u32 = RBA_IOEXTCJ950_VALUE_ZERO;
    uint32 xParalleStageInfo_u32 = RBA_IOEXTCJ950_VALUE_ZERO;
    uint8 xPwrStgNumber_u8;
    uint8 xIdxStage_u8;
    uint8 powerStageCntr_u8;
    uint8 xChipError_u8;
    uint8 xStageFlags_u8;
    uint8 xChipNumber_u8;
    uint8 Idx_Powerstage_u8 ;

    /* Get the chip number of the requested signal */
    xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[signalIdx_u16].chipNum_u8;
    /* Get the power stage number of the requested signal */
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[signalIdx_u16].pwrStgNum_u8;
    if(xPwrStgNumber_u8 != RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
    {
        /*Decrement the chip and power stage number by one to access the correct signal structure */
        xPwrStgNumber_u8--;
        xChipNumber_u8 --;
        xIdxStage_u8 = (((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
        /* Get the power stage parallel connection Info */
        xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[signalIdx_u16].
                                               xParallelStageInfo_u32;
        /* Check for parallel connection */
        if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << xPwrStgNumber_u8))
        {
            // Parallel power stage is configured for the signal
            for(powerStageCntr_u8 = (uint8)rba_IoExtCj950_Power_Stage1_e;
                powerStageCntr_u8 <= (uint8)rba_IoExtCj950_Power_Stage18_e;powerStageCntr_u8++)
            {
                if(0u != (xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << powerStageCntr_u8)))
                {
                    SchM_Enter_rba_IoExtCj950_GlobalVariables();
                    /* Get the stage error info */
                    Idx_Powerstage_u8 = ((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+powerStageCntr_u8;
                    /* Check if Abort flag is set, If it is set dont consider the diagnosis info  */
                    if((rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_ABORT)
                                                                                                               == 0u)
                    {
                        xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].
                                          xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_MASK)
                                          << RBA_IOEXTCJ950_STAGEERROR_SHIFT);
                        /* Copy the stage tested Info */
                        xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].
                                         xStageTested_u8 & RBA_IOEXTCJ950_TESTEDFLAG_MASK)
                                         << RBA_IOEXTCJ950_TESTEDFLAG_SHIFT);

                        xDiagInfo_u32 |=(((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].
                                        xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_NEW))
                                        << RBA_IOEXTCJ950_STAGEERROR_NEW_SHIFT);
                    }
                    /* Clear the stage error */
                    rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].xStageError_u8 = RBA_IOEXTCJ950_VALUE_ZERO;

                    /* Clear the stage tested information */
                    rba_IoExtCj950_Prv_DiagStage_ast[Idx_Powerstage_u8].xStageTested_u8 = RBA_IOEXTCJ950_VALUE_ZERO;
                    SchM_Exit_rba_IoExtCj950_GlobalVariables();
                }
            }
        }
        /* No parallel connection */
        else
        {
            SchM_Enter_rba_IoExtCj950_GlobalVariables();
            /* Check if Abort flag is set */
            if((rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_ABORT)
                                                                                                        == 0u)
            {
                /* Get the stage error info */
                xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].
                                           xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_MASK)
                                            << RBA_IOEXTCJ950_STAGEERROR_SHIFT);
                /* Copy the stage tested Info */
                xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].
                                   xStageTested_u8 & RBA_IOEXTCJ950_TESTEDFLAG_MASK)
                                   << RBA_IOEXTCJ950_TESTEDFLAG_SHIFT);

                xDiagInfo_u32 |=(((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].
                                 xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_NEW))
                                << RBA_IOEXTCJ950_STAGEERROR_NEW_SHIFT);
            }

            /* Clear the stage error */
            rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageError_u8 = RBA_IOEXTCJ950_VALUE_ZERO;
            /* Clear the stage tested information */
            rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageTested_u8 = RBA_IOEXTCJ950_VALUE_ZERO;
            SchM_Exit_rba_IoExtCj950_GlobalVariables();
        }
        /* Get the stage flags */
        SchM_Enter_rba_IoExtCj950_GlobalVariables();
        xStageFlags_u8 = rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8;
        /* Clear stage flag Finish */
        rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 &= (uint8)~RBA_IOEXTCJ950_STAGEFLAG_FIN;
        SchM_Exit_rba_IoExtCj950_GlobalVariables();
        /* Get the chip error information */
        xChipError_u8 = rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].chipErrorInfo_u8;
        /* update the COM error */
        xDiagInfo_u32 |=(((uint32)(xChipError_u8 & RBA_IOEXTCJ950_CHIPERROR_COM_MASK))
                        << RBA_IOEXTCJ950_CHIPERROR_COM_SHIFT);
        /* Update the over temperature flag */
        xDiagInfo_u32 |=(((uint32)(xChipError_u8 & RBA_IOEXTCJ950_CHIPERROR_OT_MASK))
                            << RBA_IOEXTCJ950_CHIPERROR_COT_SHIFT);
        /* update the CEF error */
        xDiagInfo_u32 |=(((uint32)(xChipError_u8 & RBA_IOEXTCJ950_CHIPERROR_CEF_MASK))
                        << RBA_IOEXTCJ950_CHIPERROR_CEF_SHIFT);
        /* update the Chip error new flag */
        xDiagInfo_u32 |=(((uint32)(xChipError_u8 & RBA_IOEXTCJ950_CHIPERROR_NEW_MASK))
                        << RBA_IOEXTCJ950_CHIPERROR_NEW_SHIFT);
        /* update the diag req info */
        xDiagInfo_u32 |=(((uint32)(xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_DIAGMASK))
                            << RBA_IOEXTCJ950_STAGEFLAG_DIAGSHIFT);
        /* Update test impulse states */
        xDiagInfo_u32 |=(((uint32)(xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_MASK))
                            << RBA_IOEXTCJ950_STAGEFLAG_SHIFT);
        /* Check if test pulse abort bit is set */
        if(0u != (rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 & RBA_IOEXTCJ950_STAGEFLAG_ABORT))
        {
            /* Clear the testability, Error */
            xDiagInfo_u32 &= (uint32)~((uint32)RBA_IOEXTCJ950_CLR_ERR_TESTABILITY);
            /* Set the test pulse finish flag, Set New data, Set COM error */
            xDiagInfo_u32 |= (uint32)(RBA_IOEXTCJ950_SET_FINFLG_COMERR_NEWDATA);
            SchM_Enter_rba_IoExtCj950_GlobalVariables();
            /* Clear Abort Flag */
            rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 &= (uint8)~RBA_IOEXTCJ950_STAGEFLAG_ABORT;
            SchM_Exit_rba_IoExtCj950_GlobalVariables();

        }
        *errorInfo_pu32 = xDiagInfo_u32;

        return E_OK;
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_GET_DIAG,
                             RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
        return E_NOT_OK;
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_TstImp
 *
 *    It is Private function which will be called by dio or pwm test impulse request interfaces.
 *
 *    Parameters :
 *    uint16 idSignal_u16 : Signal Idx of pwm or dio signals as defined in rba_IoExtCj950_Cfg.h
 *    Return Value : Std_ReturnType
 *                      E_OK : Test pulse request has been set sucessfully for the requested power stage
 *                      E_NOT_OK : Test pulse request has been not set sucessfully for the requested power stage
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_Prv_TstImp(uint16 idSignal_u16 )
{
    uint8* xStageFlags_pu8;
    uint8  xChipNumber_u8;
    uint8  xPwrStgNumber_u8;
    uint8  idxPwrStage_u8;
    Std_ReturnType retValue_uo = E_NOT_OK;

    // Check If test pulse functionality is enabled for this signal(Testpulse Active & Idle time are configured)
    if(RBA_IOEXTLIB_UNDEFINED_SIGNAL != rba_IoExtCj950_Prv_PbConfig_pcst->
                    SignalConfig_pcast[idSignal_u16].idxExtLibSignal_u16)
    {
        xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
        xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
        /* Chip number and Power stage number starts with zero */
        xChipNumber_u8--;
        xPwrStgNumber_u8--;
        /* Get the power stage array index */
        idxPwrStage_u8 = (xChipNumber_u8 * RBA_IOEXTCJ950_NUMPWRSTG)+xPwrStgNumber_u8;
        /* Get the stage flags of the requested power stage */
        xStageFlags_pu8 = &rba_IoExtCj950_Prv_DiagStage_ast[idxPwrStage_u8].xStageFlags_u8;
        /* Check if test pulse is already requested for the stage */
        if(0u == (*xStageFlags_pu8 & RBA_IOEXTCJ950_STAGEFLAG_REQ))
        {
            SchM_Enter_rba_IoExtCj950_GlobalVariables();
            /* Set test impulse request flag */
            *xStageFlags_pu8 |= RBA_IOEXTCJ950_STAGEFLAG_REQ;
            /* Increment the test impuse request count */
            rba_IoExtCj950_Prv_GlobalTstPulse_st.xTstPulseReqCnt_u8++;
            SchM_Exit_rba_IoExtCj950_GlobalVariables();
            retValue_uo = E_OK;
        }
    }
    return retValue_uo;
}
#endif /* End of #if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0) || (RBA_IOEXTCJ950_MAXPWM_SIGNALS > 0)) */

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)                                                     \
    )
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_Prv_CfgDiagCrnt
 *
 *    Interface to enable/disable the OL diagnosis current for all Dio,Pwm,Cdrv controlled powerstages
 *
 *    Parameters :
 *    uint16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    uint8 stDiagCrnt_u8 - STD_ON - enable diagnosis current
 *                        - STD_OFF - disable diagnois current
 *    Return Value : E_OK -run time configuration change of OL Diagnosis current is successful
 *    E_NOT_OK - run time configuration change of OL Diagnosis current is not successful
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_CfgDiagCrnt(uint16 idSignal_u16, uint8 stDiagCrnt_u8)
{
    const rba_IoExtCj950_MscCmdCnt_tst * MscCmdCnt_past;
    uint32 xParalleStageInfo_u32;
    uint16 xMscCmdVal_u16=0u;
    uint16 xDiagCrntMsk_u16 =0u;
    uint16  xMscCmdVal_au16[RBA_IOEXTCJ950_NO_OF_SUPPORTED_SW_OFF_STAGES] =
    {
            RBA_IOEXTCJ950_STAGE11_MASK, RBA_IOEXTCJ950_STAGE12_MASK,
            RBA_IOEXTCJ950_STAGE13_MASK, RBA_IOEXTCJ950_STAGE14_MASK,
            RBA_IOEXTCJ950_STAGE15_MASK, RBA_IOEXTCJ950_STAGE16_MASK,
            RBA_IOEXTCJ950_STAGE17_MASK, RBA_IOEXTCJ950_STAGE18_MASK
    };
    uint8 xIdPwstg_u8;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    uint8 xTemp_u8;
    uint8 xIdxStage_u8;
    uint8 xMscCmdId_u8;
    uint8 pwrStgCntr_u8;
    Std_ReturnType retVal_uo = E_OK;
    xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
    /*Get the power stage number for the requested signal*/
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
    /*Get the parallal info of the requested signal*/
    xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].xParallelStageInfo_u32;
    xChipNumber_u8--;
    MscCmdCnt_past= &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
    /* allowed parallel connection in between (11-14,17-18,15||16) */
    if((xParalleStageInfo_u32 & 0x000003FFu) == 0u)
    {
        /*Check the requested powerstage will support OL diag current configuration change run time*/
        if((xPwrStgNumber_u8 >= RBA_IOEXTCJ950_MIN_PWSTG_SW_CURR_NUM) &&
           (xPwrStgNumber_u8 <= RBA_IOEXTCJ950_MAX_PWSTG_SW_CURR_NUM)
           )
        {
            xIdxStage_u8 = (((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+ (xPwrStgNumber_u8 - RBA_IOEXTCJ950_VALUE_ONE));
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
            /*check test pulse is running for the requested powerstage*/
            if(RBA_IOEXTCJ950_VALUE_ZERO == (rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 &
                                                                          RBA_IOEXTCJ950_STAGEFLAG_RUN))
#endif
            {
                /*check the requested powerstage 15 or 16 ?*/
                if((xPwrStgNumber_u8 == RBA_IOEXTCJ950_STAGE15) || (xPwrStgNumber_u8 == RBA_IOEXTCJ950_STAGE16))
                {   /*get the MSC command Id*/
                    xMscCmdId_u8  = MscCmdCnt_past->xMscCmd_WrConReg1516_uo;
                    for( xTemp_u8 = RBA_IOEXTCJ950_PWSTG15-1u;xTemp_u8 < RBA_IOEXTCJ950_PWSTG16; xTemp_u8++)
                    {
                        if(0uL != (xParalleStageInfo_u32 & (1uL << xTemp_u8)))
                        {
                            /*find the index of mask array(xMscCmdVal_au16)from the powerstage number*/
                            xIdPwstg_u8  = (xTemp_u8 - RBA_IOEXTCJ950_VALUE_TEN);
                            /* calculate bitmask to enable /disable OL diagnostic current of the requested powerstage*/
                            xDiagCrntMsk_u16 |= (xMscCmdVal_au16[xIdPwstg_u8]);
                        }
                    }
                }
                else/*Requseted powerstage is 11-14,17,18*/
                {   /*get the MSC command Id*/
                    xMscCmdId_u8  = MscCmdCnt_past->xMscCmd_WrConReg3_uo;
                    for( xTemp_u8 = RBA_IOEXTCJ950_VALUE_TEN;
                         xTemp_u8 < RBA_IOEXTCJ950_MAX_PWSTG_SW_CURR_NUM; xTemp_u8++)
                    {
                        if(0uL != ( xParalleStageInfo_u32 & (1uL << xTemp_u8) ))
                        {
                            /*find the index of mask array(xMscCmdVal_au16)from the powerstage number*/
                            xIdPwstg_u8  = (xTemp_u8 - RBA_IOEXTCJ950_VALUE_TEN);
                            /* calculate bitmask to enable /disable OL diagnostic current of the requested powerstage*/
                            xDiagCrntMsk_u16 |= (xMscCmdVal_au16[xIdPwstg_u8]);
                        }
                    }
                }
                /* get register content from last write command */
                if (E_OK == rba_Msc_GetCmdVal(xMscCmdId_u8, &xMscCmdVal_u16))
                {
                    if (stDiagCrnt_u8 == STD_ON)/*activate OL diag current*/
                    {
                        /*set the OL diag current bit to activate the OL diagnosis current*/
                        xMscCmdVal_u16 |= xDiagCrntMsk_u16;
                        // Parallel power stage is configured for the signal
                        for(pwrStgCntr_u8 = (RBA_IOEXTCJ950_DIAC_MIN_PWRSTGNUM-1u);
                                pwrStgCntr_u8 < RBA_IOEXTCJ950_DIAC_MAX_PWRSTGNUM; pwrStgCntr_u8++)
                        {
                            if(0u !=
                                  (xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << pwrStgCntr_u8)))
                            {
                                // Update in both slave and parallel
                                xIdxStage_u8 = ((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+pwrStgCntr_u8;
                                rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].isOlDiagnosisDisabled_b = FALSE;
                            }
                        }
                        /* Variable to enable OL tested flag information */
                    }
                    else if (stDiagCrnt_u8 == STD_OFF)/*deactivate OL diag current*/
                    {
                        /* clear OL bit of the powerstage to deactivate the OL diagnosis current*/
                        xMscCmdVal_u16 &= (uint16)(~xDiagCrntMsk_u16);
                        /* Variable to disable OL tested flag information */
                        // Parallel power stage is configured for the signal
                        for(pwrStgCntr_u8 = (RBA_IOEXTCJ950_DIAC_MIN_PWRSTGNUM-1u);
                                pwrStgCntr_u8 < RBA_IOEXTCJ950_DIAC_MAX_PWRSTGNUM; pwrStgCntr_u8++)
                        {
                            if(0u !=
                                  (xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << pwrStgCntr_u8)))
                            {
                                // Update in both slave and parallel
                                xIdxStage_u8 = ((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+pwrStgCntr_u8;
                                rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].isOlDiagnosisDisabled_b = TRUE;
                            }
                        }
                    }
                   else
                    {
                        retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                            RBA_IOEXTCJ950_INSTANCE_ID,
                                            RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                                            RBA_IOEXTCJ950_E_WRONG_MODE);
#endif
                    }
                     /* prepare message and send it in proc */
                    if (retVal_uo != E_NOT_OK)
                    {
                        if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_STAGE15) && (xPwrStgNumber_u8 != RBA_IOEXTCJ950_STAGE16))
                        {
                            if(E_OK == rba_Msc_SetCmdVal(xMscCmdId_u8, xMscCmdVal_u16 ))
                            {
                                /* Variable to indicate Deactivation or activation is requested */
                                rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xActivateSwOffDiagCmd_b = TRUE;
                            }
                            else
                            {
                                retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                                      RBA_IOEXTCJ950_INSTANCE_ID,
                                                      RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                                                      RBA_IOEXTCJ950_E_MSC_SETCMDVAL);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                            }
                        }
                        else
                        {
                            if(stDiagCrnt_u8 == STD_ON)
                            {
                                  /*set the OL diag current bit to activate the OL diagnosis current*/
                                  SchM_Enter_rba_IoExtCj950_GlobalVariables();
                                  rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo |=
                                                                                                      xDiagCrntMsk_u16;
                                  SchM_Exit_rba_IoExtCj950_GlobalVariables();
                            }
                            else
                            {
                                  /* clear OL bit of the powerstage to deactivate the OL diagnosis current*/
                                  SchM_Enter_rba_IoExtCj950_GlobalVariables();
                                  rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo &=
                                                                                           (uint16)(~xDiagCrntMsk_u16);
                                  SchM_Exit_rba_IoExtCj950_GlobalVariables();
                            }
                        }
                    }
                }
                else
                {
                    retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                          RBA_IOEXTCJ950_INSTANCE_ID,
                                          RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                                          RBA_IOEXTCJ950_E_MSC_GETCMDVAL);
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
                }
            }
            else
            {
                retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                                    RBA_IOEXTCJ950_E_TPULS_RUNNING);
#endif
            }

        }
        else
        {
            retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                RBA_IOEXTCJ950_INSTANCE_ID,
                                RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                                RBA_IOEXTCJ950_E_POWERSTAGE_NOT_SUPPORTED_CFGDIAGCRNT);
#endif
        }
    }
    else
    {
         retVal_uo = E_NOT_OK;
         /* Powerstage not in possible range (11..18)? */
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT,
                             RBA_IOEXTCJ950_E_CONFIG_DIAG_CURRENT_INVALID_PARALLEL_CONNECTION);
#endif
    }

    return(retVal_uo);
}
#endif /* End of #if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                  \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)                                                     \
     ) */

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif /* end of (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
#endif /* end of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */

