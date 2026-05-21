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
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtCJ950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)

/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H
/**
 **********************************************************************************************************************
 * \brief   rba_IoExtCj950_CdrvGetDiagInfo
 *
 * Function return the error information about the selected powerstage
 * =================================================================================================
 * provide Bitpos for Error Info interfaces of devices - given by Rba_IoDiagPs
 *
 *      updated since last call
 *      |
 *    ( | testimpulse since last call             <- not available for Cdrv )
 *    ( | | testimpulse running                   <- not available for Cdrv )
 *    ( | | | testimpulse requested               <- not available for Cdrv )
 *    ( | | | | diag running(for tst verify)      <- not available for Cdrv )
 *    ( | | | | | diag requested (for tst verify) <- not available for Cdrv )
 *      | | | | | |
 *      | | | | | |         INFO central chip error flag
 *      | | | | | |         | INFO central chip overtemp. flag
 *      | | | | | |         | |
 *      | | | | | |         | |     SPI error (content error)
 *      | | | | | |         | |     | COM error (communication error)
 *      | | | | | |         | |     | |
 *      | | | | | |         | |     | |       ( OL tested flag        <- not available for Cdrv )
 *      | | | | | |         | |     | |       ( | OT tested flag      <- not available for Cdrv )
 *      | | | | | |         | |     | |       ( | | SCG tested flag   <- not available for Cdrv )
 *      | | | | | |         | |     | |       ( | | | SCB tested flag <- not available for Cdrv )
 *      | | | | | |         | |     | |         | | | |
 *      | | | | | |         | |     | |         | | | |
 *      | | | | | |         | |     | |         | | | |         OL error (open load)
 *      | | | | | |         | |     | |         | | | |         | OT error (overtemperature)
 *      | | | | | |         | |     | |         | | | |         | | SCG error (short to ground)
 *      | | | | | |         | |     | |         | | | |         | | | SCB error (short to battery)
 *      | | | | | |         | |     | |         | | | |         | | | |
 *      V V V V V V         V V     V V         V V V V         V V V V
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     | |0|0|0|0|0|0|0|0|0| | |0|0| | |0|0|0|0|0|0|0|0|0|0|0|0| | | | |
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |       |       |       |       |       |       |       |       |
 *     3130292827262524....                          ..8 7 6 5 4 3 2 1 0
 *
 * =================================================================================================
 * \param   uint16   idSignal_u16,
 * \param   uint32   *diagInfo_pu32,
 *
   Return Value : Std_ReturnType
 *                    E_OK : If stage was found
 *                  E_NOT_OK : If stage was not found
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_CdrvGetDiagInfo( uint16 idSignal_u16,
                                               uint32* diagInfo_pu32 )
{
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint32 xParalleStageInfo_u32;
    uint32 xDiagInfo_u32=0u;
    uint8 xPwrStgNumber_u8;
    uint8 xIdxStage_u8;
    uint8 powerStageCntr_u8;
    uint8 xChipError_u8;
    uint8 xChipNumber_u8;
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst)
    {
        // check for valid cdrv signal
        if((idSignal_u16 >= (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)) &&
           (idSignal_u16 < RBA_IOEXTCJ950_MAX_SIGNALS))
        {
            /* Check for NULL parameter */
            if(NULL_PTR != diagInfo_pu32)
            {
                /* Get the chip number of the requested signal */
                xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
                 /* Get the power stage number of the requested signal */
                xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
                if(xPwrStgNumber_u8 != RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE )
                {
                    /*Decrement the chip and power stage number by one to access the correct signal structure */
                    xPwrStgNumber_u8--;
                    xChipNumber_u8 --;
                    xIdxStage_u8 = (((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+ xPwrStgNumber_u8);
                    /* Get the power stage parallel connection Info */
                    xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].
                                               xParallelStageInfo_u32;

                    /* Check for parallel connection */
                    if(xParalleStageInfo_u32 != (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << xPwrStgNumber_u8))
                    {
                        for(powerStageCntr_u8 = (uint8)rba_IoExtCj950_Power_Stage1_e;
                            powerStageCntr_u8 <= (uint8)rba_IoExtCj950_Power_Stage18_e;powerStageCntr_u8++)
                        {
                            /*  Check for parallel connection of power stages */
                            if(0u !=
                              (xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << powerStageCntr_u8)))
                            {
                                SchM_Enter_rba_IoExtCj950_GlobalVariables();
                                /* Get the stage error info */
                                xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[((xChipNumber_u8)*
                                                 RBA_IOEXTCJ950_NUMPWRSTG)+ powerStageCntr_u8].
                                                  xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_MASK)
                                                  << RBA_IOEXTCJ950_STAGEERROR_SHIFT);

                                xDiagInfo_u32 |=(((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[((xChipNumber_u8)*
                                        RBA_IOEXTCJ950_NUMPWRSTG)+ powerStageCntr_u8].
                                                   xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_NEW))<<
                                        RBA_IOEXTCJ950_STAGEERROR_NEW_SHIFT);
                                /* Clear the stage error */
                                rba_IoExtCj950_Prv_DiagStage_ast[((xChipNumber_u8)* RBA_IOEXTCJ950_NUMPWRSTG)+
                                                                 powerStageCntr_u8].xStageError_u8
                                                                                           = RBA_IOEXTCJ950_VALUE_ZERO;
                                SchM_Exit_rba_IoExtCj950_GlobalVariables();
                            }
                        }
                    }
                    /* No parallel connection */
                    else
                    {
                        SchM_Enter_rba_IoExtCj950_GlobalVariables();
                        /* Get the stage error info */
                        xDiagInfo_u32 |= ((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].
                                                   xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_MASK)
                                                    << RBA_IOEXTCJ950_STAGEERROR_SHIFT);
                        xDiagInfo_u32 |=(((uint32)(rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].
                             xStageError_u8 & RBA_IOEXTCJ950_STAGEERROR_NEW))
                            << RBA_IOEXTCJ950_STAGEERROR_NEW_SHIFT);
                        /* Clear the stage error */
                        rba_IoExtCj950_Prv_DiagStage_ast[xIdxStage_u8].xStageError_u8 = RBA_IOEXTCJ950_VALUE_ZERO;
                        SchM_Exit_rba_IoExtCj950_GlobalVariables();
                    }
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
                    /* Update new data flag */
                    *diagInfo_pu32 = xDiagInfo_u32;
                    retVal_uo = E_OK;
                }/*Check for upperlayer is called with signal which is configured on another post build but not on
                current working post build*/
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                else
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                        RBA_IOEXTCJ950_INSTANCE_ID,
                                        RBA_IOEXTCJ950_SERVICE_ID_CDRV_GET_DIAG,
                                        RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD );
                }
#endif /* end of #if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON ) */
            }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                    RBA_IOEXTCJ950_INSTANCE_ID,
                                    RBA_IOEXTCJ950_SERVICE_ID_CDRV_GET_DIAG,
                                    RBA_IOEXTCJ950_E_PARAM_NULL );
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_CDRV_GET_DIAG,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_CDRV_GET_DIAG,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /* else of #if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > 0) */
     /*unused variables*/
    (void)idSignal_u16;
    *diagInfo_pu32 = RBA_IOEXTCJ950_VALUE_ZERO;
#endif /* end of #if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > 0) */
    return retVal_uo;
}

/**
 ******************************************************************************************************************
 *    rba_IoExtCj950_CdrvCfgDiagCrnt
 *
 *    Interface to enable/disable the OL diagnosis current for Cdrv controlled powerstages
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
Std_ReturnType rba_IoExtCj950_CdrvCfgDiagCrnt(uint16 idSignal_u16, uint8 stDiagCrnt_u8 )
{
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    uint8 xPwrStgNumber_u8;
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        // check for valid cdrv signal
        if((idSignal_u16 >= (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)) &&
           (idSignal_u16 < RBA_IOEXTCJ950_MAX_SIGNALS))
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
                                        RBA_IOEXTCJ950_SERVICE_ID_CDRV_CONFIG_DIAG_CRNT,
                                        RBA_IOEXTCJ950_E_OL_DIAG_SET);
                }
#endif
            }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_CDRV_CONFIG_DIAG_CRNT,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_CDRV_CONFIG_DIAG_CRNT,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_SERVICE_ID_CDRV_CONFIG_DIAG_CRNT,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) &&*/
    (void)idSignal_u16;
    (void)stDiagCrnt_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif
#endif

