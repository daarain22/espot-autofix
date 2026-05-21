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

#if (RBA_IOEXTCJ950_CFG_DIO_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

static Std_ReturnType rba_IoExtCj950_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten *stSignal_pen);

static Std_ReturnType rba_IoExtCj950_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten stSignal_en);

static Std_ReturnType rba_IoExtCj950_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16);

static Std_ReturnType rba_IoExtCj950_DioSetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                               rba_IoSigDio_stDirection_ten stDirection_en);

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H


//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoSigDio_DeviceInterface_tst rba_IoExtCj950_DioInterface_cst =
{
    &rba_IoExtCj950_DioGet,
    &rba_IoExtCj950_DioSet,
    &rba_IoExtCj950_DioSwitchOff,
    &rba_IoExtCj950_DioSetDir
};

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioGet
 *
 *    This function gets the current value of DIO signal requested
 *
 *    Parameters :
 *      rba_IoSigDio_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *      rba_IoSigDio_stSignal_ten *stSignal_pen : pointer to signal state
 *    Return Value : Std_ReturnType
 *                    E_OK : stage found and read success
 *                  E_NOT_OK : stage not found or read failed
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten *stSignal_pen)
{
    uint16 xIdxMscSignal_u16;
    uint8 xPwrStgNumber_u8;
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        /* Check for valid DIO signal */
        if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)
        {
            if(stSignal_pen!=NULL_PTR)
            {
                /* Get the power stage number of the requested signal */
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            /*Check for upper layer is called with signal which is configured on another post build but not
             on current working post build*/
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                if((xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG16) &&(xPwrStgNumber_u8 != RBA_IOEXTCJ950_PWSTG15))

                {   /* Retrieve the Signal ID of  the MSC- Interface*/
                    xIdxMscSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                    retVal_uo = rba_IoExtCj950_Prv_DioGetViaMscSig (xIdxMscSignal_u16,stSignal_pen );
                }
                else
                {
                    retVal_uo = rba_IoExtCj950_Prv_DioGetViaMscCmd (idSignal_u16,stSignal_pen );
                }
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_GET,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_GET,
                                     RBA_IOEXTCJ950_E_PARAM_NULL );
            }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_DIO_GET,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_GET,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0) */
    (void)idSignal_u16;
    (void)stSignal_pen;
    (void)xIdxMscSignal_u16;
    (void)xPwrStgNumber_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > 0) */

    return retVal_uo;
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioSet
 *
 *    Control of the powerstages through the Dio Interfaces. Powerstages can be Switched On or Switch-Off through
 *    the rba_IoExtCj950_DioSet functions when configured for Dio Control.
 *
 *    Parameters :
 *    rba_IoSigDio_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *     rba_IoSigDio_stSignal_ten stSignal_en  : State of the Powerstage
 *                        rba_IoSigDio_stIdle_e : Switch off the power stage
 *                        rba_IoSigDio_stActive_e: Switch on the power stage
 *
 *      Return Value : Std_ReturnType
 *                    E_OK : stage found and msc set sig value success
 *                  E_NOT_OK : stage not found or msc set sig value failed
 *
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten stSignal_en)
{   uint16 xExtLibSigId_u16;
    uint16 xIdxMscSignal_u16;
    uint8 xIdxStage_u8;
    uint8 xPwrStgNumber_u8;
    uint8 xChipNumber_u8;
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)
        {
            /* Get the power stage number of the requested signal */
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /* Retrieve the Signal ID of  the MSC- Interface*/
                xIdxMscSignal_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].idSignal_u16;
                xExtLibSigId_u16 = rba_IoExtCj950_Prv_PbConfig_pcst->
                                                               SignalConfig_pcast[idSignal_u16].idxExtLibSignal_u16;
                /* Get the chip number of the requested signal */
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                /* save the request : If test pulse is running request will be processed
                after test impulse */
                rba_IoExtCj950_Prv_PbConfig_pcst->Dio_past[idSignal_u16].stSignal_en = stSignal_en;
                /*Decrement the chip and power stage number by one to access the correct signal structure */
                xPwrStgNumber_u8--;
                xChipNumber_u8 --;
                /* Check whether test pulse is running */
                /* If test pulses are not active, set state immediately*/
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                xIdxStage_u8 = (((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                if(RBA_IOEXTCJ950_VALUE_ZERO == (rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageFlags_u8 &
                                                                              RBA_IOEXTCJ950_STAGEFLAG_RUN))
#endif
                {
                    if( (xPwrStgNumber_u8 != ( RBA_IOEXTCJ950_PWSTG16-RBA_IOEXTCJ950_VALUE_ONE)) &&
                        (xPwrStgNumber_u8 != (RBA_IOEXTCJ950_PWSTG15-RBA_IOEXTCJ950_VALUE_ONE))
                      )
                    {
                        retVal_uo=  rba_IoExtCj950_Prv_DioSetViaMscSig ( xIdxMscSignal_u16,
                                                                         stSignal_en   );
#ifdef rba_IoExtLib_Dev_Cj950 /* this macro is used to check whether cj950 is registerd in IoExtLib to get the tested
                                 flag info */
#ifdef RBA_IOEXTCJ950_DIOEXTLIB_PUSHED
                        /* We need to call Extlib notification only if test pulse func is enabled for this signal */
                        if(RBA_IOEXTLIB_UNDEFINED_SIGNAL != xExtLibSigId_u16)
                        {
                             (void)rba_IoExtLib_TstdFlg_EdgeNotification(rba_IoExtLib_Dev_Cj950,
                                                                   xExtLibSigId_u16,
                                                                   stSignal_en );
                        }
#else   /* else of #ifdef RBA_IOEXTCJ950_DIOEXTLIB_DEFINED */
     (void)xExtLibSigId_u16;
#endif  /* else of #ifdef RBA_IOEXTCJ950_DIOEXTLIB_DEFINED */
#else   /* else of #ifdef rba_IoExtLib_Dev_Cj950 */
     (void)xExtLibSigId_u16;
#endif    /*end of  #ifdef rba_IoExtLib_Dev_Cj950 */
                    }
                     else
                    {
                        retVal_uo= rba_IoExtCj950_Prv_DioSetViaMscCmd( idSignal_u16,
                                                                       stSignal_en   );
                    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                    if(E_OK != retVal_uo)
                    {
                        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                             RBA_IOEXTCJ950_INSTANCE_ID,
                                             RBA_IOEXTCJ950_SERVICE_ID_DIO_SET,
                                             RBA_IOEXTCJ950_E_MSC_SET_SIG );
                    }
#endif
                }
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
                else
                {
                    retVal_uo = E_OK;
                }
#endif          /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)*/
            }/*Check for upperlayer is called with signal which is configured on another post build but not on current
             working post build*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_DIO_SET,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
            }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
        }/*if(idSignal_u16 < RBA_IOEXTCJ950_MAXDIO_SIGNALS)*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_DIO_SET,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_SET,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif   /* end of #if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON) */
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)stSignal_en;
    (void)xExtLibSigId_u16;
    (void)xIdxMscSignal_u16;
    (void)xIdxStage_u8;
    (void)xPwrStgNumber_u8;
    (void)xChipNumber_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioSwitchOff
 *
 *    SwitchOff of the powerstages through the Dio Interfaces. Powerstages can be Switch-Off through
 *    the rba_IoExtCj950_DioSwitchOff functions when configured for Dio Control.
 *
 *    Parameters :
 *    idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *
 *
 *    Return Value :
 *                  E_OK : stage found and power stage is switched off
 *                  E_NOT_OK : stage not found or stage switch off  failed
 *
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    Std_ReturnType retVal_uo = E_NOT_OK;
    retVal_uo = rba_IoExtCj950_DioSet(idSignal_u16,rba_IoSigDio_stIdle_e);
    return retVal_uo;
}
/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_DioSetDir
 *      Dummy interface function returning E_NOT_OK to support IoSigDio layer.
 *
 *    Parameters :
 *    rba_IoSigDio_idSignal_tu16 idSignal_u16 : Signal Idx as defined in rba_IoExtCj950_Cfg.h
 *    rba_IoSigDio_stDirection_ten stDirection_en : State of the Powerstage
 *                        rba_IoSigDio_stIdle_e : Switch off the power stage
 *                        rba_IoSigDio_stActive_e: Switch on the power stage
 *
 *      Return Value : Std_ReturnType : E_NOT_OK
 *
 *******************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_DioSetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                        rba_IoSigDio_stDirection_ten stDirection_en)
{
    // Parameter unused
    (void)idSignal_u16;
    // Parameter unused
    (void)stDirection_en;
    return E_NOT_OK;
}

/**
 *********************************************************************************************************
 * \brief   rba_IoExtCj950_DioSetViaMscSig - set the Stage to the given value
 *                                            used in case of stage 1..14,17..18 to setup the stage
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * e.g.: rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_CJ950_1_cmdhigh
 * \param   rba_IoSigDio_stSignal_tu8    stSignal_en, assumtion 0 =idle, other = active
 *
 * \return  Std_ReturnType
 *********************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_DioSetViaMscSig ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                rba_IoSigDio_stSignal_ten   stSignal_en   )
{
    Std_ReturnType retVal_uo = E_NOT_OK;
    /* In Cj950 have low side power stages and it is switched ON by writing 0 in Data frame */
    if (rba_IoSigDio_stIdle_e == stSignal_en)
    {
        retVal_uo = rba_Msc_SetSigVal((rba_Msc_idxSig_tuo)idSignal_u16,TRUE);
    }
    else
    {
        retVal_uo = rba_Msc_SetSigVal((rba_Msc_idxSig_tuo)idSignal_u16,FALSE);
    }
    return (retVal_uo);
}
/**
 ***********************************************************************************************************
 * \brief   rba_IoExtCj950_DioSetViaMscCmd - set the Stage to the given value
 *                                           used in case of stage 15,16 to setup the stage
 *
 * prepare the MSC command
 *
 *
 *              Data (CD7...0)            Command C(4...0)
 *     |<----------------------------->|<----------------->|
 *     +---+---+---+---+---+---+---+---+---+---+---+---+---+
 *     |   | x | x | x |   | x | x | x | 0 | 1 | 1 | 1 | 1 |
 *     +---+---+---+---+---+---+---+---+---+---+---+---+---+
 *       |               |
 *       |               +-- control stage 16 use bit 8  <--+
 *       |                                                  +---probably used in parallel connection
 *       +------------------ control Stage 15 use bit 12 <--+
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 *  e.g.: rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_CJ950_1_cmdhigh
 * \param   rba_IoSigDio_stSignal_ten    stSignal_en, assumtion 0 =idle, other = active
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_DioSetViaMscCmd ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                rba_IoSigDio_stSignal_ten   stSignal_en   )
{
    const rba_IoExtCj950_ConfigReg_tst* configReg_pcst;
    const rba_IoExtCj950_MscCmdCnt_tst * MscCmdCnt_past;
    uint32 xParalleStageInfo_u32;
    rba_Msc_xCmdVal_tuo xMscCmdVal_uo;
    rba_Msc_xCmdVal_tuo xMscCmdMsk_uo;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    Std_ReturnType  retVal_uo = E_OK;
    uint8 xDelayEnabled_u8;
    xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
    /* Get the power stage parallel connection Info */
    xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].xParallelStageInfo_u32;
    xChipNumber_u8--;
    MscCmdCnt_past= &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
    configReg_pcst = &rba_IoExtCj950_Prv_PbConfig_pcst->ConfigReg_pcst[xChipNumber_u8];
    xDelayEnabled_u8= RBA_IOEXTCJ950_VALUE_ZERO;
    /*get the WR_out1516 register content */
    xMscCmdVal_uo = 0x00u;
    xMscCmdMsk_uo = 0x00u;
    /*------------------------------------------------------------------------------------------- */
    /* check required output state */
    if (rba_IoSigDio_stIdle_e == stSignal_en)
    {
        /* idle state - bring the stage into OFF state by sending cmd  */
        if ((xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16))                //stage 16?
        {
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = (RBA_IOEXTCJ950_OUT15_SW_OFF | RBA_IOEXTCJ950_OUT16_SW_OFF);
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT1516_MASK;
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = RBA_IOEXTCJ950_OUT16_SW_OFF;                       //yes, use upper nibble,
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT16_MASK;
            }
        }
        else
        {
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = (RBA_IOEXTCJ950_OUT15_SW_OFF | RBA_IOEXTCJ950_OUT16_SW_OFF);
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT1516_MASK;
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = RBA_IOEXTCJ950_OUT15_SW_OFF;    //else lower nibble
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT15_MASK;
            }
        }
    }
    else
    {
        /* active state - bring the stage into ON state by sending cmd  */
        if ((xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16))                //stage 16?
        {
            if(RBA_IOEXTCJ950_PWSTG16_KEEP_STATE_MASK ==
                   (configReg_pcst->xMscKeepStateConReg1516_uo & RBA_IOEXTCJ950_PWSTG16_KEEP_STATE_MASK))
            {
                xDelayEnabled_u8 = RBA_IOEXTCJ950_VALUE_ONE;
            }
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = ((uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT) |
                                 (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT));
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT1516_MASK;
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT);
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT16_MASK;
            }
        }
        else
        {
            if(RBA_IOEXTCJ950_PWSTG15_KEEP_STATE_MASK ==
                             (configReg_pcst->xMscKeepStateConReg1516_uo & RBA_IOEXTCJ950_PWSTG15_KEEP_STATE_MASK))
            {
                xDelayEnabled_u8 = RBA_IOEXTCJ950_VALUE_ONE;
            }
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = ((uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT) |
                                 (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT));
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT1516_MASK;
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT);
                xMscCmdMsk_uo = RBA_IOEXTCJ950_OUT15_MASK;
            }
        }
    }
    SchM_Enter_rba_IoExtCj950_GlobalVariables();
    rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo &= xMscCmdMsk_uo;
    rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo |= xMscCmdVal_uo;
    SchM_Exit_rba_IoExtCj950_GlobalVariables();

    /*------------------------------------------------------------------------------ *
     * transmit new command if the system is in the ini state otherwise the          *
     * xMscCmd_WrConReg1516_uo is transmitted in the 10msec proc                     *
     *------------------------------------------------------------------------------ */
    if(rba_IoExtCj950_Prv_UsePollingMode_b == TRUE)
    {
        if(E_NOT_OK != rba_Msc_SetCmdVal((MscCmdCnt_past->xMscCmd_WrConReg1516_uo),
                                              rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo  ))
        {
            retVal_uo = rba_Msc_Transmit( MscCmdCnt_past->xMscCmd_WrConReg1516_uo );
        }
		else
		{
			retVal_uo = E_NOT_OK;
		}
    }
    return (retVal_uo);
}

/**
 ****************************************************************************************************
 * \brief   rba_IoExtCj950_DioGetViaMscSig - supported for this IC
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigDio_stSignal_ten    *stSignal_pen
 *
 * \return  Std_ReturnType
 ****************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_DioGetViaMscSig ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                rba_IoSigDio_stSignal_ten   *stSignal_pen )
{
    Std_ReturnType retVal_uo = E_NOT_OK;
    boolean stSigMsc_b;
    retVal_uo = rba_Msc_GetSigVal((rba_Msc_idxSig_tuo)idSignal_u16, &stSigMsc_b );
    if(retVal_uo == E_OK)
    {
        if( stSigMsc_b == FALSE )
        {
            *stSignal_pen = rba_IoSigDio_stActive_e;
        }
        else
        {
            *stSignal_pen = rba_IoSigDio_stIdle_e;
        }
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_DIO_GET,
                             RBA_IOEXTCJ950_E_MSC_GET_SIG );
    }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )*/

return (retVal_uo);
}
/**
 ******************************************************************************************
 * \brief   rba_IoExtCj950_DioGetViaMscCmd - get the state of Stage to the given value
 *                                            used in case of stage 1..14,17..18 to setup the stage
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * \param   rba_IoSigDio_stSignal_ten    *stSignal_en, assumtion 0 =idle, other = active
 *
 * \return  Std_ReturnType
 *********************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_DioGetViaMscCmd ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                rba_IoSigDio_stSignal_ten   *stSignal_pen )
{
    const rba_IoExtCj950_MscCmdCnt_tst * MscCmdCnt_past;
    rba_Msc_xCmdVal_tuo xMscCmdVal_uo;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    Std_ReturnType retVal_uo = E_OK;
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
    xChipNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
    xChipNumber_u8--;
    MscCmdCnt_past = &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
    if ( (xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16) || (xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG15) )
    {
        //rba_MscConf_rba_Msc_Cmd_rba_IoExtCj950_0X_WR_OUT1516
        if (E_OK == rba_Msc_GetCmdVal(MscCmdCnt_past->xMscCmd_WrConReg1516_uo, &xMscCmdVal_uo))
        // move content by data offset to get data from message
        {
            xMscCmdVal_uo >>= RBA_IOEXTCJ950_MSC_CMD_OFFSET;
            if (xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16)  //stage 16?
            {
                xMscCmdVal_uo >>= RBA_IOEXTCJ950_SHIFT_BY_FOUR;       //yes, use upper nibble, else lower nibble
            }
            xMscCmdVal_uo &= RBA_IOEXTCJ950_OUT1516_STAT_MSK;         // mask relevant bits
            if (xMscCmdVal_uo == RBA_IOEXTCJ950_OUT1516_STAT_OFF)
            {
                *stSignal_pen = rba_IoSigDio_stIdle_e;
            }
            else if(xMscCmdVal_uo==RBA_IOEXTCJ950_OUT1516_STAT_KEEP)
            {
                *stSignal_pen = rba_IoSigDio_stIdle_e;
                retVal_uo=E_NOT_OK;
            }
            else
            {
                *stSignal_pen = rba_IoSigDio_stActive_e;
            }
        }
    }
    return (retVal_uo);
}
#endif/*  end of (RBA_IOEXTCJ950_CFG_DIO_API == STD_ON)*/
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
/**
 ***********************************************************************************************************
 * \brief   rba_IoExtCj950_Prv_DioSetViaTpMscCmd -
 * set the Stage to the given value used in case of stage 15,16 to setup the stage by testpulse.
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 *  e.g.: rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_CJ950_1_cmdhigh
 * \param   rba_IoSigDio_stSignal_ten    stSignal_en, assumtion 0 =idle, other = active
 *
 * \return  Std_ReturnType
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Prv_DioSetViaTpMscCmd ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                      rba_IoSigDio_stSignal_ten   stSignal_en   )
{
    const rba_IoExtCj950_ConfigReg_tst* configReg_pcast;
    const rba_IoExtCj950_MscCmdCnt_tst* xMscCmdCnt_pcast;
    uint32 xParalleStageInfo_u32;
    rba_Msc_xCmdVal_tuo xMscCmdVal_uo = 0u;
    rba_Msc_xCmdVal_tuo xMscOut1516CmdVal_uo;
    uint8 xChipNumber_u8;
    uint8 xPwrStgNumber_u8;
    Std_ReturnType  retVal_uo = E_NOT_OK;
    uint8 xDelayEnabled_u8 = RBA_IOEXTCJ950_VALUE_ZERO;

    xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
    xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
    /* Get the power stage parallel connection Info */
    xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].xParallelStageInfo_u32;
    xChipNumber_u8--;
    xMscCmdCnt_pcast = &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
    configReg_pcast = &rba_IoExtCj950_Prv_PbConfig_pcst->ConfigReg_pcst[xChipNumber_u8];

    /* check required output state */
    if (rba_IoSigDio_stIdle_e == stSignal_en)
    {
        /* idle state - bring the stage into OFF state by sending cmd  */
        if ((xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16))                //stage 16?
        {
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = (RBA_IOEXTCJ950_OUT16_SW_OFF | RBA_IOEXTCJ950_OUT15_SW_OFF);
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = RBA_IOEXTCJ950_OUT16_SW_OFF;                       //yes, use upper nibble,
            }
        }
        else
        {
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = (RBA_IOEXTCJ950_OUT16_SW_OFF | RBA_IOEXTCJ950_OUT15_SW_OFF);
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = RBA_IOEXTCJ950_OUT15_SW_OFF;                       //yes, use upper nibble,
            }
        }
    } /* end of  if (rba_IoSigDio_stIdle_e == stSignal_en) */
    else
    {
        /* active state - bring the stage into ON state by sending cmd  */
        if ((xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16))                //stage 16?
        {
            if((configReg_pcast->xMscKeepStateConReg1516_uo & RBA_IOEXTCJ950_PWSTG16_KEEP_STATE_MASK) ==
                    RBA_IOEXTCJ950_PWSTG16_KEEP_STATE)
            {
                xDelayEnabled_u8 = RBA_IOEXTCJ950_VALUE_ONE;
            }
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = ((uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT) |
                                 (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT));
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT);
            }
        }
        else
        {
            if((configReg_pcast->xMscKeepStateConReg1516_uo & RBA_IOEXTCJ950_PWSTG15_KEEP_STATE_MASK) ==
                    RBA_IOEXTCJ950_PWSTG15_KEEP_STATE)
            {
                xDelayEnabled_u8 = RBA_IOEXTCJ950_VALUE_ONE;
            }
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscCmdVal_uo = ((uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT16_DELAY_SHIFT) |
                                   (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT));
            }
            else
            {
                // No parallel connection
                xMscCmdVal_uo = (uint16)((uint16)xDelayEnabled_u8 << RBA_IOEXTCJ950_OUT15_DELAY_SHIFT);
            }
        }
    }
    SchM_Enter_rba_IoExtCj950_GlobalVariables(); // Lock
    if(E_OK == rba_Msc_GetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg1516_uo,&xMscOut1516CmdVal_uo))
    {
        if ((xPwrStgNumber_u8 == RBA_IOEXTCJ950_PWSTG16))                //stage 16?
        {
            /* check if power stages are connected in parallel */
           if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
           {
               xMscOut1516CmdVal_uo &= (uint16)RBA_IOEXTCJ950_OUT1516_MASK;
           }
           else
           {
               // No parallel connection
               xMscOut1516CmdVal_uo &= (uint16)RBA_IOEXTCJ950_OUT16_MASK;
           }
           xMscOut1516CmdVal_uo |= xMscCmdVal_uo;                       //yes, use upper nibble,
        }
        else
        {
            /* check if power stages are connected in parallel */
            if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << (xPwrStgNumber_u8 - 1u)))
            {
                xMscOut1516CmdVal_uo &= (uint16)RBA_IOEXTCJ950_OUT1516_MASK;
            }
            else
            {
                // No parallel connection
                xMscOut1516CmdVal_uo &= (uint16)RBA_IOEXTCJ950_OUT15_MASK;
            }
            xMscOut1516CmdVal_uo |= xMscCmdVal_uo;                      //else lower nibble
        }
        retVal_uo = rba_Msc_SetCmdVal(xMscCmdCnt_pcast->xMscCmd_WrConReg1516TstPls_uo,xMscOut1516CmdVal_uo);
    }
    SchM_Exit_rba_IoExtCj950_GlobalVariables(); // Unlock
    if(E_OK == retVal_uo)
    {
        /* transmit new command                                                     */
        retVal_uo = rba_Msc_Transmit(xMscCmdCnt_pcast->xMscCmd_WrConReg1516TstPls_uo);
    }
    return (retVal_uo);
}

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif/*  end of (RBA_IOEXTCJ950_CFG_DIO_API == STD_ON)*/

#endif /* end of #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON) */
//! @}

