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

//-----------------------------------------------------------------------------------------------------------
// Content  all functions and subfunction to switch overload behaviour
//
// Main function:
//  rba_IoExtCj950_XXX_Switch_OvLd  - interface functions for DIO, CDRV or PWM signals to switch SCB protection mode
//
//
//  rba_IoExtCj950_SetCurrProtMode  - helper function to do the work
//
//----------------------------------------------------------------------------------------------------------


//----------------------------------------------------------------------------------------------------------
// Includes
//----------------------------------------------------------------------------------------------------------
#include "rba_IoExtCj950.h"



#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCj950_Cfg_SchM.h"
#include "rba_IoExtCj950_Prv.h"

#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)                                                     \
     )
static Std_ReturnType rba_IoExtCj950_SetCurrProtMode(uint16 idSignal_u16 ,uint8  mode_u8);
#endif
/**
 *******************************************************************************************************************
 * \brief   rba_IoExtCj950_Dio_Switch_OvLd-Set the SCB mode Configuration(switch off or current control )to Power stage
 * incase of SCB for DIO controlled signals
 *  \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * e.g.: rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_CJ950_1_cmdhigh
 * \param   uint8   mode_u8 -RBA_IOEXTCJ950_SCBMODE_SWITCHOFF/RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT
 * RBA_IOEXTCJ950_SCBMODE_SWITCHOFF ->switch off the power stage in case of SCB
 * RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT->change the state to current limitation mode in case of SCB
 * \return  Std_ReturnType
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Dio_Switch_OvLd (rba_IoSigDio_idSignal_tu16 idSignal_u16, uint8 mode_u8)
{
    uint8 xPwrStgNumber_u8 = 0u;
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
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
                /*Call the internal to set the SCB mode*/
                retVal_uo = rba_IoExtCj950_SetCurrProtMode(idSignal_u16,mode_u8);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_DIO_SERVICE_ID_SCB_MODE,
                                         RBA_IOEXTCJ950_E_SCB_MODE_SET);
                }
#endif
            }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_DIO_SERVICE_ID_SCB_MODE,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_DIO_SERVICE_ID_SCB_MODE,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_DIO_SERVICE_ID_SCB_MODE,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)mode_u8;
    (void)xPwrStgNumber_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}
/**
 *******************************************************************************************************************
 * \brief   rba_IoExtCj950_Pwm_Switch_OvLd-Set the SCB mode Configuration(switch off or current control )to Powerstage
 * incase of SCB for PWM controlled signals
 *  \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,
 * e.g.: rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_CJ950_1_100Khz
 * \param   uint8   mode_u8 -RBA_IOEXTCJ950_SCBMODE_SWITCHOFF/RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT
 * RBA_IOEXTCJ950_SCBMODE_SWITCHOFF->switch off the powerstage incase of SCB
 * RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT->change the state to current limitation mode incase of SCB
 * \return  Std_ReturnType
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Pwm_Switch_OvLd (rba_IoSigPwm_idSignal_tu16 idSignal_u16, uint8 mode_u8)
{
    uint8 xPwrStgNumber_u8 = 0u;
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
    /* check whether driver is initialized */
    if(NULL_PTR != rba_IoExtCj950_Prv_PbConfig_pcst )
    {
        /* Check for valid PWM signal */
        if((idSignal_u16 >= RBA_IOEXTCJ950_MAXDIO_SIGNALS) &&
           (idSignal_u16 < (RBA_IOEXTCJ950_MAXDIO_SIGNALS + RBA_IOEXTCJ950_MAXPWM_SIGNALS)))
        {
            /* Get the power stage number of the requested signal */
            xPwrStgNumber_u8 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].pwrStgNum_u8;
            /*Check for upperlayer is called with signal which is configured on another post build but not on current
                working post build*/
            if(xPwrStgNumber_u8!=RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE)
            {
                /*Call the internal to set the SCB mode*/
                retVal_uo = rba_IoExtCj950_SetCurrProtMode(idSignal_u16,mode_u8);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_PWM_SERVICE_ID_SCB_MODE,
                                     RBA_IOEXTCJ950_E_SCB_MODE_SET);
                }
#endif
            }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_PWM_SERVICE_ID_SCB_MODE,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_PWM_SERVICE_ID_SCB_MODE,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_PWM_SERVICE_ID_SCB_MODE,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)mode_u8;
    (void)xPwrStgNumber_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}
/**
 *******************************************************************************************************************
 * \brief   rba_IoExtCj950_Cdrv_Switch_OvLd-Set the SCB mode Configuration(switch off or current control )to Powerstage
 * incase of SCB for CDRV controlled signals
*  \param   uint16   idSignal_u16,
 * \param   uint8   mode_u8 -RBA_IOEXTCJ950_SCBMODE_SWITCHOFF/RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT
 * RBA_IOEXTCJ950_SCBMODE_SWITCHOFF->switch off the powerstage incase of SCB
 * RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT->change the state to current limitation mode incase of SCB
 * \return  Std_ReturnType
 *
 *******************************************************************************************************************
 */
Std_ReturnType rba_IoExtCj950_Cdrv_Switch_OvLd (uint16 idSignal_u16, uint8 mode_u8)
{
    uint8 xPwrStgNumber_u8 = 0u;
    Std_ReturnType retVal_uo = E_NOT_OK;
#if (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)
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
                /*Call the internal to set the SCB mode*/
                retVal_uo =rba_IoExtCj950_SetCurrProtMode(idSignal_u16,mode_u8);
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
                if(E_NOT_OK == retVal_uo)
                {
                    (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                         RBA_IOEXTCJ950_INSTANCE_ID,
                                         RBA_IOEXTCJ950_CDRV_SERVICE_ID_SCB_MODE,
                                         RBA_IOEXTCJ950_E_SCB_MODE_SET);
                }
#endif
            }
#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
            else
            {
                (void)Det_ReportError(RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_CDRV_SERVICE_ID_SCB_MODE,
                                     RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD);
            }
#endif
        }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_CDRV_SERVICE_ID_SCB_MODE,
                                 RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE );
        }
#endif
    }
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                             RBA_IOEXTCJ950_INSTANCE_ID,
                             RBA_IOEXTCJ950_CDRV_SERVICE_ID_SCB_MODE,
                             RBA_IOEXTCJ950_E_NO_INIT );
    }
#endif
#else /*else part of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    (void)idSignal_u16;
    (void)mode_u8;
    (void)xPwrStgNumber_u8;
#endif /*end of #if (RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) */
    return retVal_uo;
}

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)                                                     \
     )
/**
 **************************************************************************************************************
 * \brief   rba_IoExtCj950_SetCurrProtMode-Internal function does the SCB mode change for all Dio & Pwm Cdrv powerstages
 *
 * \param   uint16   idSignal_u16,
 * \param   uint8   mode_u8 -RBA_IOEXTCJ950_SCBMODE_SWITCHOFF/RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT
 * RBA_IOEXTCJ950_SCBMODE_SWITCHOFF->switch off the powerstage incase of SCB
 * RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT->change the state to current limitation mode incase of SCB
 * \return  Std_ReturnType
 ***************************************************************************************************************
 */
static Std_ReturnType rba_IoExtCj950_SetCurrProtMode(uint16 idSignal_u16,uint8 mode_u8 )
{
    const rba_IoExtCj950_MscCmdCnt_tst * MscCmdCnt_past;
    uint32 xParalleStageInfo_u32;
    uint16 xMscCmdVal_u16=0u;
    uint16 xSwOvld_Msk_ConReg1_u16=0u;
    uint16 xSwOvld_Msk_ConReg2_u16=0u;
    uint16 xSwOvld_Msk_Wrout1516_u16=0u;
    uint8 xTemp_u8;
    uint8 xChipNumber_u8;
    uint8 xMscCmdId_ConReg1_u8 = 0u;
    uint8 xMscCmdId_ConReg2_u8 = 0u;
    Std_ReturnType retVal_uo = E_OK;
    /* Get the chip number of the requested signal */
    xChipNumber_u8   = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].chipNum_u8;
    /* Get the parallel connection info of the requested signal */
    xParalleStageInfo_u32 = rba_IoExtCj950_Prv_PbConfig_pcst->SignalConfig_pcast[idSignal_u16].
                                                                                         xParallelStageInfo_u32;
    xChipNumber_u8--;
    MscCmdCnt_past= &rba_IoExtCj950_MscCmdCnt_cast[xChipNumber_u8];
    /*this for loop should iterate from 1-18.because power stage can be connected in parallel within 1-18  */
    for( xTemp_u8 = RBA_IOEXTCJ950_VALUE_ZERO; xTemp_u8 < RBA_IOEXTCJ950_NUMPWRSTG; xTemp_u8++)
    {
        if((( xParalleStageInfo_u32 & (uint32)((uint32)RBA_IOEXTCJ950_VALUE_ONE << xTemp_u8)) != 0u))
        {   if((xTemp_u8 < RBA_IOEXTCJ950_VALUE_EIGHT))/*if power stage number is 1-8*/
            {
                /* calculate the bit mask to clear the SCB mode bit of CONREG1 register of the requested power stage */
                xSwOvld_Msk_ConReg1_u16 |=
                        (uint16)((uint16)RBA_IOEXTCJ950_VALUE_ONE << (xTemp_u8 + RBA_IOEXTCJ950_CJ950_DATA_OFFSET));
                /*Get the WR_CONREG1 MSC command Id */
                xMscCmdId_ConReg1_u8 = MscCmdCnt_past->xMscCmd_WrConReg1_uo;
            }
            /*if power stage number is 9-14*/
            else if((xTemp_u8 < RBA_IOEXTCJ950_VALUE_FOURTEEN) && (xTemp_u8 > RBA_IOEXTCJ950_VALUE_SEVEN))
            {
                /* calculate the bit mask to clear the SCB mode bit of CONREG1 register of the requested power stage */
                xSwOvld_Msk_ConReg2_u16 |=
                        (uint16)((uint16)RBA_IOEXTCJ950_VALUE_ONE << ((xTemp_u8 - RBA_IOEXTCJ950_VALUE_EIGHT) +
                                                RBA_IOEXTCJ950_CJ950_DATA_OFFSET));
                /*Get the WR_CONREG2 MSC command Id */
                xMscCmdId_ConReg2_u8 = MscCmdCnt_past->xMscCmd_WrConReg2_uo;
            }
            /*if power stage number is 17-18*/
            else if((xTemp_u8 <= RBA_IOEXTCJ950_VALUE_SEVENTEEN) && (xTemp_u8 > RBA_IOEXTCJ950_VALUE_FIFTEEN))
            {
                /* calculate the bit mask to clear the SCB mode bit of CONREG1 register of the requested power stage */
                xSwOvld_Msk_ConReg2_u16 |=
                        (uint16)((uint16)RBA_IOEXTCJ950_VALUE_ONE << ((xTemp_u8 - RBA_IOEXTCJ950_VALUE_TEN) +
                                                RBA_IOEXTCJ950_CJ950_DATA_OFFSET));
                /*Get the WR_CONREG2 MSC command Id */
                xMscCmdId_ConReg2_u8 = MscCmdCnt_past->xMscCmd_WrConReg2_uo;
            }
            /*if power stage number is 15*/
            else if(xTemp_u8 == RBA_IOEXTCJ950_VALUE_FOURTEEN)
            {
                /* calculate the bit mask to clear the SCB mode bit of CONREG1 register of the requested powerstage */
                xSwOvld_Msk_Wrout1516_u16 |= (uint16)((uint16)RBA_IOEXTCJ950_VALUE_ONE <<
                                             (RBA_IOEXTCJ950_VALUE_THREE + RBA_IOEXTCJ950_CJ950_DATA_OFFSET)) ;
            }
            /*if power stage number is 16*/
            else
            {
                /* calculate the bit mask to clear the SCB mode bit of CONREG1 register of the requested powerstage */
                xSwOvld_Msk_Wrout1516_u16 |= (uint16)((uint16)RBA_IOEXTCJ950_VALUE_ONE << (RBA_IOEXTCJ950_VALUE_SEVEN +
                                                  RBA_IOEXTCJ950_CJ950_DATA_OFFSET));
            }
        }
    }
    if(xSwOvld_Msk_ConReg1_u16 !=0u)
    {
        if(E_OK == rba_Msc_GetCmdVal(xMscCmdId_ConReg1_u8, &xMscCmdVal_u16)) /*get the last write command*/
        {
            if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_SWITCHOFF)
            {
                /*set SCB mode*/
                xMscCmdVal_u16 |= (xSwOvld_Msk_ConReg1_u16);
            }
            else if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT)
            {
                /*clear the SCB mode bit of CONREG1 register of the requested power stage to set current limit mode*/
                xMscCmdVal_u16 &= (uint16)(~xSwOvld_Msk_ConReg1_u16);
            }
            else
            {
                retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE,
                                     RBA_IOEXTCJ950_E_WRONG_MODE );
#endif
            }
            /*Set the new value in MSC command table*/
            if(E_OK == retVal_uo)
            {
                retVal_uo = rba_Msc_SetCmdVal(xMscCmdId_ConReg1_u8, xMscCmdVal_u16 );
            }
        }
        else
        {
		    retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
		    (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE,
                                 RBA_IOEXTCJ950_E_MSC_GETCMDVAL );
#endif
        }
    }
    if((xSwOvld_Msk_ConReg2_u16 !=0) && (retVal_uo != E_NOT_OK))
    {
        /*get the last write command*/
        if(E_OK == rba_Msc_GetCmdVal(xMscCmdId_ConReg2_u8, &xMscCmdVal_u16))
        {
            if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_SWITCHOFF)
            {
                /*set SCB mode*/
                xMscCmdVal_u16 |= (xSwOvld_Msk_ConReg2_u16);
            }
            else if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT)
            {
                /*clear the SCB mode bit of CONREG2 register of the requested power stage*/
                xMscCmdVal_u16 &= (uint16)(~xSwOvld_Msk_ConReg2_u16);
            }
            else
            {
                retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE,
                                     RBA_IOEXTCJ950_E_WRONG_MODE );
#endif
            }
            /*Set the new value in MSC command table*/
            if(E_OK == retVal_uo )
            {
                retVal_uo = rba_Msc_SetCmdVal(xMscCmdId_ConReg2_u8, xMscCmdVal_u16 );
            }
        }
        else
        {
            retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
            (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                 RBA_IOEXTCJ950_INSTANCE_ID,
                                 RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE,
                                 RBA_IOEXTCJ950_E_MSC_GETCMDVAL );
#endif
        }
    }
    if(xSwOvld_Msk_Wrout1516_u16 !=0u)
    {
        /*get the last write cmd*/
        if(retVal_uo != E_NOT_OK)
        {
            if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_SWITCHOFF)
            {
                /*set SCB mode to switchoff*/
                SchM_Enter_rba_IoExtCj950_GlobalVariables();
                rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo |= (xSwOvld_Msk_Wrout1516_u16);
                SchM_Exit_rba_IoExtCj950_GlobalVariables();
            }
            else if(mode_u8 == RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT)
            {
                /*clear the SCB mode bit to current limit*/
                SchM_Enter_rba_IoExtCj950_GlobalVariables();
                rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xWrOut1516State_uo &=
                                                                                (uint16)(~xSwOvld_Msk_Wrout1516_u16);
                SchM_Exit_rba_IoExtCj950_GlobalVariables();
            }
            else
            {
                retVal_uo = E_NOT_OK;
#if ( RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON )
                (void)Det_ReportError( RBA_IOEXTCJ950_MODULE_ID,
                                     RBA_IOEXTCJ950_INSTANCE_ID,
                                     RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE,
                                     RBA_IOEXTCJ950_E_WRONG_MODE );
#endif
            }
        }
    }
    if(E_OK == retVal_uo)
    {
        /*Set SCB mode if requested powerstage is not equlas to out15,16*/
        if(xSwOvld_Msk_Wrout1516_u16 == 0u)
        {
            /*Set SCB mode flag which will be processed during Proc*/
            rba_IoExtCj950_Prv_VarChipInfo_ast[xChipNumber_u8].xActScbSeq_b = TRUE;
        }
    }
    return (retVal_uo);
}
#endif
#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#endif  //#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

