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
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
 */
#include "rba_IoExtCy327.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
 /* if rba_IoExtCy327_AllowStcApi is set to ture  only then the STC interfaces are available  */
#if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON)
#include "rba_IoExtCy327_Prv.h"
#include "rba_IoExtCy327_Cfg_SchM.h"
#include "rba_SyC.h"
#if ((!defined(RBA_SYC_AR_RELEASE_MAJOR_VERSION) ||                                                                     \
              (RBA_SYC_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION)))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(RBA_SYC_AR_RELEASE_MINOR_VERSION) ||                                                                     \
              (RBA_SYC_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION)))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "WdgIf.h"
#if ((!defined(WDGIF_AR_RELEASE_MAJOR_VERSION) ||                                                                     \
              (WDGIF_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION)))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(WDGIF_AR_RELEASE_MINOR_VERSION) ||                                                                     \
              (WDGIF_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION)))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Wdg.h"
/*
 *********************************************************************************************************************
 * Constants
 *********************************************************************************************************************
 */
#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoSigRtc_DeviceInterfaceCounter_tst rba_IoExtCy327_StcInterface_cst =
{
    &rba_IoExtCy327_GetStc,
    &rba_IoExtCy327_SetStc,
    &rba_IoExtCy327_StartStc,
    &rba_IoExtCy327_StopStc,
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
 */
#define  RBA_IOEXTCY327_START_SEC_POWER_ON_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

boolean rba_IoExtCy327_Stc_EcuWakeUp_b;
boolean rba_IoExtCy327_Stc_NvmFail_b;
boolean rba_IoExtCy327_Block_Stc_Read_Start_b;
boolean rba_IoExtCy327_FakeStcMode_b;
boolean rba_IoExtCy327_Previous_STC_Mode_WakeUpMode_b;

#define  RBA_IOEXTCY327_STOP_SEC_POWER_ON_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_32BIT
#include RBA_IOEXTCY327_MEMMAP_H

uint32 rba_IoExtCy327_xStcGetBuffer_u32 = 0;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_32BIT
#include RBA_IOEXTCY327_MEMMAP_H

#define  RBA_IOEXTCY327_START_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

Spi_DataType rba_IoExtCy327_xStcSetBuffer_auo[RBA_IOEXTCY327_STCSET_LEN] = {RBA_IOEXTCY327_STCSET_SEQ};

#define  RBA_IOEXTCY327_STOP_SEC_VAR_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

/*
 *********************************************************************************************************************
 * Code
 *********************************************************************************************************************
 */
#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H


/*
 *********************************************************************************************************************
 * rba_IoExtCy327_GetStc - Get function for stop counter interface
 *
 * This function retrieves stop counter values from stop counter Rx buffer variable.
 * It then inserts the retrieved data into referenced variables provided by the calling module.
 * The stop counter Rx buffer is updated by the CY327_proc.
 *
 * \param           Signal ID
 * \param           pointer to variable for the stop counter value
 * \param           pointer to variable for the stop counter mode
 * \param           pointer to variable for the stop counter status
 * \return          E_OK or E_NOT_OK
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_GetStc(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                     rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                     rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                     rba_IoSigRtc_stCounter_tu32  *stCounter_pu32)
{
    const rba_IoExtCy327_Device_ct* Dev_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_SequenceType SeqId_u8 = Dev_cpcst->STCGet_s.Id_cu8;
    uint8            stStc_u8;
    uint8            stStcMode_u8;
    uint8            stStcOffDis_u8;
    uint8            stStcWakDis_u8;
    Std_ReturnType   retVal = E_OK;

    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        if ( FALSE == rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst->isStcEnabled_b )
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                         RBA_IOEXTCY327_E_STC_DIS );
#endif
            retVal = E_NOT_OK;
        }
    }

    if (idSignal_u8 >= RBA_IOEXTCY327_NUM_TIMER_SIGNALS)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                        RBA_IOEXTCY327_E_PARAM_RANGE);
#endif
        retVal = E_NOT_OK;
    }

    if ((tiRemaining_pu32 == NULL_PTR) || (stMode_pen == NULL_PTR) || (stCounter_pu32 == NULL_PTR))
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                        RBA_IOEXTCY327_E_PARAM_NULL);
#endif
        retVal = E_NOT_OK;
    }

    if (rba_IoExtCy327_Stc_NvmFail_b != FALSE)
    {
        retVal = E_NOT_OK;
    }
    if(rba_IoExtCy327_Block_Stc_Read_Start_b != FALSE)
    {
        retVal = E_NOT_OK;
    }


        if (retVal == E_OK )
        {
            /* Check if the cyclic SPI Rx task is active */
            if (rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
            {
                /* Trigger the transmission of the STCGet SPI sequence */
                if (E_OK == Spi_RbTransmit(SeqId_u8))
                {
                    /* Wait until the SPI sequence has been send */
                    while (Spi_GetSequenceResult(SeqId_u8) == SPI_SEQ_PENDING)
                    {
                        /* Do nothing */
                    }
                    /* Check the final SPI sequence result */
                    if ((Spi_GetSequenceResult(SeqId_u8) != SPI_SEQ_OK))
                    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                        RBA_IOEXTCY327_INSTANCE_ID,
                                        RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                        RBA_IOEXTCY327_E_COM_SPI);
#endif
                        retVal = E_NOT_OK;
                    }
                }
                else
                {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                    RBA_IOEXTCY327_E_COM_SPI);
#endif
                    retVal = E_NOT_OK;
                }
            }
        }

        if (retVal == E_OK)
        {
            /* Fetch the received stop counter value from the SPI Rx buffer
             * Note: This must be done under global lock as this buffer is also accessed by the cyclic Rx process */
            SchM_Enter_rba_IoExtCy327_GlobalVariables();

            /* Check if the cyclic SPI Rx task is active */
            if (rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
            {
                /* Fetch the received stop counter value from the SPI Rx buffer */
                rba_IoExtCy327_UpdateStcGetBuffer();
            }

            /* Note: The STC in the CY327 is a downward counter. And it has a resolution of 1 second/tick.
             *     Therefore the internal stop counter value can directly be returned as the remaining counter time.*/
            *tiRemaining_pu32 = rba_IoExtCy327_xStcGetBuffer_u32;

            SchM_Exit_rba_IoExtCy327_GlobalVariables();

            /* Determine the current mode of the stop counter */
            /* Get the STC_MODE_bit */
            stStcMode_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_STC_CON,
                                                   RBA_IOEXTCY327_STCCON_RSTCMODE_MSK);
            /* Get the STC_OFF_DIS bit */
            stStcOffDis_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_WAKPIN_INI,
                                                     RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK);
            /* Get the STC_WAK_DIS bit */
            stStcWakDis_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_WAKPIN_INI,
                                                     RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK);

            // If the NVM and the actual value for the R_STC_MODE differ, then the counter went from 1->0 and
            // this resulted in a wakeup via STC. Thus we cannot write the mode
            if ( ( TRUE == rba_IoExtCy327_Stc_EcuWakeUp_b ) && ( RBA_IOEXTCY327_VAL_ZERO_8 == stStcMode_u8 ))
            {
                if ( rba_IoExtCy327_xStcGetBuffer_u32 == RBA_IOEXTCY327_VAL_ZERO_32 )
                {
                    *stMode_pen = rba_IoSigRtc_EcuWakeUp_e;
                }

            }
            else
            {

                /* Evaluate the retrieved bits to determine the mode we are in. */
                if ((stStcMode_u8 == RBA_IOEXTCY327_LOW) && (stStcOffDis_u8 == RBA_IOEXTCY327_LOW) &&
                    (stStcWakDis_u8 == RBA_IOEXTCY327_LOW))
                {
                    *stMode_pen = rba_IoSigRtc_EcuSwitchOff_e;
                }
                else if ((stStcMode_u8 == RBA_IOEXTCY327_LOW) && (stStcOffDis_u8 == RBA_IOEXTCY327_HIGH) &&
                         (stStcWakDis_u8 == RBA_IOEXTCY327_LOW))
                {
                    *stMode_pen = rba_IoSigRtc_EcuOffTimeMeas_e;
                }
                else if ((stStcMode_u8 == RBA_IOEXTCY327_HIGH) && (stStcOffDis_u8 == RBA_IOEXTCY327_HIGH) &&
                        (stStcWakDis_u8 == RBA_IOEXTCY327_LOW))
                {
                    *stMode_pen = rba_IoSigRtc_EcuWakeUp_e;
                }
                else if ((stStcMode_u8 == RBA_IOEXTCY327_LOW) && (stStcOffDis_u8 == RBA_IOEXTCY327_HIGH) &&
                        (stStcWakDis_u8 == RBA_IOEXTCY327_HIGH))
                {
                    *stMode_pen = rba_IoSigRtc_FreeRunngTimr_e;
                }
                else if ( (stStcMode_u8 == RBA_IOEXTCY327_INVALID_VALUE)   ||
                          (stStcOffDis_u8 == RBA_IOEXTCY327_INVALID_VALUE) ||
                          (stStcWakDis_u8 == RBA_IOEXTCY327_INVALID_VALUE)   )
                {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                    RBA_IOEXTCY327_E_COM_SPI);
    #endif
                    retVal = E_NOT_OK;
                }
                else
                {
    #if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                    RBA_IOEXTCY327_INSTANCE_ID,
                                    RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                    RBA_IOEXTCY327_E_PARAM_MODE);
    #endif
                    retVal = E_NOT_OK;
                }
            }

            /* Determine the current counter status */
            *stCounter_pu32 = 0; /* Initialize the return value */

            /* Get the stop counter enable bit */
            stStc_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_STC_CON, RBA_IOEXTCY327_STCCON_RSTCEN_MSK);
            if (stStc_u8 == RBA_IOEXTCY327_REGVAL_SET)
            {
                /* Set the corresponding bit in the return value */
                *stCounter_pu32 |= RBA_IOSIGRTC_ST_MASK_IS_COUNTING;
            }
            else if (stStc_u8 == RBA_IOEXTCY327_REGVAL_NOT_SET)
            {
                /* Do nothing, the corresponding bit was cleared earlier on. */
            }
            else
            {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                RBA_IOEXTCY327_E_COM_SPI);
#endif
                retVal = E_NOT_OK;
            }

            /* Get the stop counter underflow bit */
            stStc_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_REGOV, RBA_IOEXTCY327_REGOV_STCUF_MSK);
            if (stStc_u8 == RBA_IOEXTCY327_REGVAL_SET)
            {
                /* Set the corresponding bit in the return value */
                *stCounter_pu32 |= RBA_IOSIGRTC_ST_MASK_COUNTER_UNDERFLOW;
            }
            else if (stStc_u8 == RBA_IOEXTCY327_REGVAL_NOT_SET)
            {
                /* Do nothing, the corresponding bit was cleared earlier on. */
            }
            else
            {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                RBA_IOEXTCY327_E_COM_SPI);
#endif
                retVal = E_NOT_OK;
            }

            /* Get the power fail bit */
            stStc_u8 = rba_IoExtCy327_PowerGet(RBA_IOEXTCY327_RP_IDX_RD_STC_CON, RBA_IOEXTCY327_STCCON_RPFUSUP_MSK);
            if (stStc_u8 == RBA_IOEXTCY327_REGVAL_SET)
            {
                /* Set the corresponding bit in the return value */
                *stCounter_pu32 |= RBA_IOSIGRTC_ST_MASK_COUNTER_POWER_FAILED;
            }
            else if (stStc_u8 == RBA_IOEXTCY327_REGVAL_NOT_SET)
            {
                /* Do nothing, the corresponding bit was cleared earlier on. */
            }
            else
            {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_GET_STC,
                                RBA_IOEXTCY327_E_COM_SPI);
#endif
            retVal = E_NOT_OK;
        }

        /*If there is request for the FAKE mode then return the corresponding FAKE mode based on the previous
         * drive cycle  STC mode*/
        if (rba_IoExtCy327_FakeStcMode_b != FALSE)
        {

            if (rba_IoExtCy327_Previous_STC_Mode_WakeUpMode_b !=  FALSE)
            {
                *stMode_pen = rba_IoSigRtc_EcuWakeUp_e;

            }
            else
            {
                *stMode_pen = rba_IoSigRtc_EcuSwitchOff_e;
            }
        }

    }

    return (retVal);
}

/*
 *********************************************************************************************************************
 * rba_IoExtCy327_SetStc - Set function for stop counter interface
 *
 * This function sets the stop counter configuration. But it does not start nor stop it!
 *
 * \param           Signal ID
 * \param           new remaining time for the stop counter
 * \param           new stop counter mode
 * \return          E_OK or E_NOT_OK
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_SetStc(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                     rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                     rba_IoSigRtc_stCntrModes_ten stMode_en)
{
    const rba_IoExtCy327_Device_ct* Dev_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    uint16           stStcMode_u16;
    uint16           stStcOffDis_u16;
    uint16           stStcWakDis_u16;
    uint16           stStcAtrrib_u16;
    /* Helper array that contains init values for the SPI commands of the STCSet sequence */
    Spi_DataType           xTxData_uo[RBA_IOEXTCY327_STCSET_LEN] = {RBA_IOEXTCY327_STCSET_SEQ};
    uint8            i_u8;
    Std_ReturnType   retVal = E_OK;
  NvM_Rb_StatusType stNvM_en;

    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        if ( FALSE == rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst->isStcEnabled_b )
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                         RBA_IOEXTCY327_E_STC_DIS );
#endif
            retVal = E_NOT_OK;
        }
    }

    if (idSignal_u8 >= RBA_IOEXTCY327_NUM_TIMER_SIGNALS)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                        RBA_IOEXTCY327_E_PARAM_RANGE);
#endif
        retVal = E_NOT_OK;
    }

    /* Note: The STC in the CY327 is a downward counter. And it has a resolution of 1 second/tick.
     *       Therefore the given remaining time value can directly be used as the stop counter value. */
    if ((tiRemaining_u32 & RBA_IOEXTCY327_MASK_VALUE) > RBA_IOEXTCY327_VAL_ZERO_32)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                        RBA_IOEXTCY327_E_PARAM_RANGE);
#endif
        retVal = E_NOT_OK;
    }

    if (rba_IoExtCy327_Stc_NvmFail_b != FALSE)
    {
        retVal = E_NOT_OK;
    }

    if (tiRemaining_u32 == RBA_IOEXTCY327_VAL_ZERO_32)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                        RBA_IOEXTCY327_E_COUNTER_VALUE_ZERO);
#endif
        retVal = E_NOT_OK;
    }

    /* Determine the value of the configuration bits based on the requested mode */
    switch(stMode_en)
    {
        case rba_IoSigRtc_EcuSwitchOff_e:
        {
            stStcMode_u16   = RBA_IOEXTCY327_STCCON_CRSTCMODE;
            stStcOffDis_u16 = RBA_IOEXTCY327_VAL_ZERO;
            stStcWakDis_u16 = RBA_IOEXTCY327_VAL_ZERO;
        }
        break;
        case rba_IoSigRtc_EcuOffTimeMeas_e:
        {
            stStcMode_u16   = RBA_IOEXTCY327_STCCON_CRSTCMODE;
            stStcOffDis_u16 = RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK;
            stStcWakDis_u16 = RBA_IOEXTCY327_VAL_ZERO;
        }
        break;
        case rba_IoSigRtc_EcuWakeUp_e:
        {
            stStcMode_u16   = RBA_IOEXTCY327_STCCON_SRSTCMODE;
            stStcOffDis_u16 = RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK;
            stStcWakDis_u16 = RBA_IOEXTCY327_VAL_ZERO;
        }
        break;
        case rba_IoSigRtc_FreeRunngTimr_e:
        {
            stStcMode_u16   = RBA_IOEXTCY327_STCCON_CRSTCMODE;
            stStcOffDis_u16 = RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK;
            stStcWakDis_u16 = RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK;
        }
        break;
        default:
        {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                            RBA_IOEXTCY327_INSTANCE_ID,
                            RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                            RBA_IOEXTCY327_E_PARAM_MODE);
#endif
            retVal = E_NOT_OK;
        }
        break;
    }

    if (retVal == E_OK)
    {
        /* Put the new stop counter value into the helper array (replacing init values) */
        xTxData_uo[RBA_IOEXTCY327_SS_IDX_WR_STC0] |= ((Spi_DataType) RBA_IOEXTCY327_SET_STC0_IDX_VAL);
        xTxData_uo[RBA_IOEXTCY327_SS_IDX_WR_STC1] |= ((Spi_DataType) RBA_IOEXTCY327_SET_STC1_IDX_VAL);
        xTxData_uo[RBA_IOEXTCY327_SS_IDX_WR_STC2] |= ((Spi_DataType) RBA_IOEXTCY327_SET_STC2_IDX_VAL);

        SchM_Enter_rba_IoExtCy327_GlobalVariables();

        /* Copy the contents of the helper array to the SPI Tx buffer
         * Note: This must be done under global lock as this buffer is also accessed by the cyclic Tx process */
        for (i_u8 = 0 ; i_u8 <  RBA_IOEXTCY327_STCSET_LEN ; i_u8++)
        {
            rba_IoExtCy327_xStcSetBuffer_auo[i_u8] = xTxData_uo[i_u8];
        }

        /* Check if the cyclic SPI Tx task is active */
        if (rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
        {
            /* Copy the local stop counter Tx buffer to SPI Tx buffer */
            rba_IoExtCy327_CopyBackStcSetBuffer();
        }
        else
        {
            /* Activate sending of the STCSet SPI sequence in the next SPI Tx task */
            rba_IoExtCy327_VarChipInfo_s.ActSeq_u8 |= RBA_IOEXTCY327_REQ_STCSET;
        }

        SchM_Exit_rba_IoExtCy327_GlobalVariables();

        /* Check if the cyclic SPI Tx task is active */
        if (rba_IoExtCy327_stSpiInterruptMode_b == FALSE)
        {
            /* Trigger the transmission of the STCSet SPI sequence */
            if (E_OK != Spi_RbTransmit(Dev_cpcst->STCSet_s.Id_cu8))
            {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                                RBA_IOEXTCY327_E_COM_SPI);
#endif
                retVal = E_NOT_OK;
            }
        }
    }

    if (retVal == E_OK)
    {
        if(tiRemaining_u32 != RBA_IOEXTCY327_VAL_ZERO_32 )
        {
            /* STC set is called with non zero value now , clear flag indicating Stc_EcuWakeUp  */
            rba_IoExtCy327_Stc_EcuWakeUp_b = FALSE;
        }

        /* Set the R_STC_MODE bit */
        rba_IoExtCy327_STCRegSet(RBA_IOEXTCY327_SRS_IDX_WR_STC_CON,
                                RBA_IOEXTCY327_STCCON_CRSTCMODE|RBA_IOEXTCY327_STCCON_SRSTCMODE,
                                stStcMode_u16);

        /* Set the STC_OFF_DIS and STC_WAK_DIS bit */
        rba_IoExtCy327_STCRegSet(RBA_IOEXTCY327_SRS_IDX_WR_WAKPIN_INI,
                                RBA_IOEXTCY327_WAKINI_STCOFFDIS_MSK|RBA_IOEXTCY327_WAKINI_STCWAKDIS_MSK,
                                stStcOffDis_u16|stStcWakDis_u16);

        // Store the stStcOffDis_u16 and stStcWakDis_u16 bits in the PROTRAM, which would be reset by a Reset.
        stStcAtrrib_u16 = ( stStcOffDis_u16 | stStcWakDis_u16 );
        rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF0] = stStcAtrrib_u16;
        // Store the stStcMode_u16 bits in the PROTRAM, which would be reset by a Reset.
        rba_IoExtCy327_StcMode_Nvm_Prv_u16[RBA_IOEXTCY327_PRV_STC_NVM_BUF1] = stStcMode_u16;

        // Check if the ECU is in shutdown mode. If it is, then write the NVM block.
        // If we do not write this block, then NvmWriteAll should write the block at shutdown.
        if ( ( rba_IoExtCy327_osHasStarted_b == TRUE ) && ( rba_IoExtCy327_stSpiInterruptMode_b == FALSE ) )
        {
            /* store counter mode in the NVM block */
            if(E_NOT_OK == NvM_WriteBlock(NvMConf_NvMBlockDescriptor_rba_IoExtCy327_Blk,
                                                                           &rba_IoExtCy327_StcMode_Nvm_Prv_u16))
            {
                /*DET error*/
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                                RBA_IOEXTCY327_INSTANCE_ID,
                                RBA_IOEXTCY327_SERVICE_ID_SET_STC,
                                RBA_IOEXTCY327_E_NVM_WRITE_NOK);
#endif
            }
            else
            {
                /* Wait until the currect write request for NVM block is processed so mutliple */
                /*    NVM block write will be possible in shutdown*/
                // Wdg timeout of 10 seconds
                rba_Wdg_ServiceWDT();

                do
                {
                    // Check if there was a new wakeup event
                    rba_SyC_ShutdownServices_CheckWakeup();
                    // Serve external watchdog
                    WdgIf_Rb_WatchDogHandle();
                    // Schedule NvM main function
                    NvM_MainFunction();
                    // Get the current overall status of NvM
                   (void) NvM_Rb_GetStatus(&stNvM_en);
                    // Schedule MemIf main function
                    MemIf_Rb_MainFunction();
                    // Get the current overall status of MemIf
                }
                /* MISRA RULE 12.4 VIOLATION: No functional effect */
                while((stNvM_en == NVM_RB_STATUS_BUSY) || (MemIf_Rb_GetStatus() == MEMIF_BUSY));            }
        }

        if (rba_IoExtCy327_Block_Stc_Read_Start_b != FALSE)
        {
            /*As the first Set is done do not block the Get and start stc Api */
            rba_IoExtCy327_Block_Stc_Read_Start_b = FALSE;
        }

        if (rba_IoExtCy327_FakeStcMode_b != FALSE)
        {
            /*As the first Set is done fake mode is not required */
            rba_IoExtCy327_FakeStcMode_b = FALSE;
        }

    }
    return (retVal);
}

/*
 *********************************************************************************************************************
 * rba_IoExtCy327_StartStc - Start counter function for stop counter interface
 *
 * This function enables the stop counter.
 * It can be used in normal operation (where the SPI handler transmitts data without any polling
 * from the device driver) and in shut down operation (where the SPI communication must be kept
 * alive via active polling).
 *
 * \param           Signal ID
 * \return          E_OK or E_NOT_OK
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_StartStc(rba_IoSigRtc_idSignal_tu8  idSignal_u8)
{
    Std_ReturnType   retVal = E_OK;

    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_START_STC,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        if ( FALSE == rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst->isStcEnabled_b )
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_START_STC,
                         RBA_IOEXTCY327_E_STC_DIS );
#endif
            retVal = E_NOT_OK;
        }
    }

    if (idSignal_u8 >= RBA_IOEXTCY327_NUM_TIMER_SIGNALS)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_START_STC,
                        RBA_IOEXTCY327_E_PARAM_RANGE);
#endif
        retVal = E_NOT_OK;
    }

    if (rba_IoExtCy327_Stc_NvmFail_b != FALSE)
    {
        retVal = E_NOT_OK;
    }

    if(rba_IoExtCy327_Block_Stc_Read_Start_b != FALSE)
    {
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        rba_IoExtCy327_STCRegSet(RBA_IOEXTCY327_SRS_IDX_WR_STC_CON,
                                RBA_IOEXTCY327_STCCON_CRSTCEN|RBA_IOEXTCY327_STCCON_SRSTCEN,
                                RBA_IOEXTCY327_STCCON_SRSTCEN);
   }

    return (retVal);
}

/*
 *********************************************************************************************************************
 * rba_IoExtCy327_StopStc - Stop counter function for stop counter interface
 *
 * This function disables the stop counter.
 * It can be used in normal operation (where the SPI handler transmits data without any polling
 * from the device driver) and in shut down operation (where the SPI communication must be kept
 * alive via active polling).
 *
 * \param           Signal ID
 * \return          E_OK or E_NOT_OK
 *********************************************************************************************************************
 */
Std_ReturnType rba_IoExtCy327_StopStc(rba_IoSigRtc_idSignal_tu8  idSignal_u8)
{
    /*local variable used for bit masking  */
    uint16 xValue_u16;
    Std_ReturnType   retVal = E_OK;
    const rba_IoExtCy327_Device_ct* Dev_cps   = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType *  xTxData_puo    = Dev_cps->StcConSet_s.Ch_cps->Tx_puo;
    uint16 bitMask_u16 = 0;
    uint16 bitValue_u16 = 0;

    if ( NULL_PTR == rba_IoExtCy327_Prv_PbConfig_pcst )
    {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_STOP_STC,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        if ( FALSE == rba_IoExtCy327_Prv_PbConfig_pcst->Device_cpcst->isStcEnabled_b )
        {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_STOP_STC,
                         RBA_IOEXTCY327_E_STC_DIS );
#endif
            retVal = E_NOT_OK;
        }
    }

    if (idSignal_u8 >= RBA_IOEXTCY327_NUM_TIMER_SIGNALS)
    {
#if (RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTCY327_MODULE_ID,
                        RBA_IOEXTCY327_INSTANCE_ID,
                        RBA_IOEXTCY327_SERVICE_ID_STOP_STC,
                        RBA_IOEXTCY327_E_PARAM_RANGE);
#endif
        retVal = E_NOT_OK;
    }

    if (rba_IoExtCy327_Stc_NvmFail_b != FALSE)
    {
        retVal = E_NOT_OK;
    }

    if (retVal == E_OK)
    {
        /*when os is running transmit data using the the STCConSet sequence so that the Stop
         command will not be over written by the  Start command*/
        if (rba_IoExtCy327_stSpiInterruptMode_b != FALSE)
        {

            bitMask_u16 =RBA_IOEXTCY327_STCCON_CRSTCEN|RBA_IOEXTCY327_STCCON_SRSTCEN;
            bitValue_u16 = RBA_IOEXTCY327_STCCON_CRSTCEN ;

            /*copy the data from the powerset buffer to the STC con buffer  */

            SchM_Enter_rba_IoExtCy327_GlobalVariables();
            xValue_u16 = (uint16) rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_STC_CON];

            bitValue_u16 &= bitMask_u16;             /* mask bits in input value to avoid side effects            */
            xValue_u16   &= ((uint16)(~(uint16)(RBA_IOEXTCY327_STCCON_CRSTCEN|RBA_IOEXTCY327_STCCON_SRSTCEN)));
                                                     /* clear the bits inside the original value          */
            xValue_u16   |= bitValue_u16;            /* set the new value                                 */

           xTxData_puo[RBA_IOEXTCY327_SCS_IDX_WR_STC_CON ] = xValue_u16;
           rba_IoExtCy327_xStcRegSetBuffer_auo[RBA_IOEXTCY327_SRS_IDX_WR_STC_CON] = xValue_u16;
           SchM_Exit_rba_IoExtCy327_GlobalVariables();

           /* Set the flag to inform that the StcCon seq must be transmitted in next cycle  */
            rba_IoExtCy327_VarChipInfo_s.ActSeq2_u8 |= (uint8) RBA_IOEXTCY327_REQ_STCCONSET;

        }

        /*when os is not running we can transmit the stop and start sequence using the Pwrset sequence
         in this case the stop will be transmitted first and the Start will be transmitted no SPi queue */
        else
        {
            rba_IoExtCy327_STCRegSet(RBA_IOEXTCY327_SRS_IDX_WR_STC_CON,
                                    RBA_IOEXTCY327_STCCON_CRSTCEN|RBA_IOEXTCY327_STCCON_SRSTCEN,
                                    RBA_IOEXTCY327_STCCON_CRSTCEN);
        }
    }
    return (retVal);
}

/*
 *********************************************************************************************************************
 * rba_IoExtCy327_UpdateStopCounterBuffer - Updates the stop counter Rx buffer with the received SPI data
 *
 * WARNING: This function must be called under global lock because it writes to the global STC buffer.
 *          The stop counter API functions also access this buffer.
 *
 * \param           void; The SPI Rx buffer is accessed as a side effect.
 * \return          void; The global stop counter Rx buffer is written as a side effect.
 * \seealso
 *********************************************************************************************************************
 */
void rba_IoExtCy327_UpdateStcGetBuffer(void)
{
    const rba_IoExtCy327_Device_ct * Dev_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType* xRxData_puo = Dev_cpcst->STCGet_s.Ch_cps->Rx_puo;
    uint32        regStc0_u32; /* STC_REG0 value */
    uint32        regStc1_u32; /* STC_REG1 value */
    uint32        regStc2_u32; /* STC_REG2 value */

    /* Extract the received stop counter value from the SPI buffers */
    regStc2_u32 = xRxData_puo[RBA_IOEXTCY327_SG_IDX_RD_STC2];
    regStc1_u32 = xRxData_puo[RBA_IOEXTCY327_SG_IDX_RD_STC1];
    regStc0_u32 = xRxData_puo[RBA_IOEXTCY327_SG_IDX_RD_STC0];

    regStc2_u32 &= 0xFFuL;
    regStc1_u32 &= 0xFFuL;
    regStc0_u32 &= 0xFFuL;

    rba_IoExtCy327_xStcGetBuffer_u32 = ((regStc2_u32 << RBA_IOEXTCY327_SHIFT_LEFT_BY_16) |
                                        (regStc1_u32 << RBA_IOEXTCY327_SHIFT_LEFT_BY_8) |
                                        (regStc0_u32 ));
}

/*
 *********************************************************************************************************************
 * rba_IoExtCy327_CopyBackStopCounter - Copies the stop counter Tx buffer to SPI Tx buffer
 *
 * WARNING: This function must be called under global lock because it reads from the global STC buffer.
 *          The stop counter API functions also access this buffer.
 *
 * \param           void; The global stop counter Tx buffer is accessed as a side effect.
 * \return          void; The SPI Tx buffer is written as a side effect.
 * \seealso
 *********************************************************************************************************************
 */
void rba_IoExtCy327_CopyBackStcSetBuffer(void)
{
    const rba_IoExtCy327_Device_ct * Dev_cpcst = rba_IoExtCy327_Prv_PbConfig_pcst->Device_cast;
    Spi_DataType* xTxData_puo = Dev_cpcst->STCSet_s.Ch_cps->Tx_puo;
    uint8         cntrTemp_u8;

    /* Copy the local stop counter Tx buffer to SPI Tx buffer */
    for (cntrTemp_u8 = 0; cntrTemp_u8 <  RBA_IOEXTCY327_STCSET_LEN; cntrTemp_u8++)
    {
        xTxData_puo[cntrTemp_u8] = rba_IoExtCy327_xStcSetBuffer_auo[cntrTemp_u8];
    }
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H
#endif /*** End of -- #if (RBA_IOEXTCY327_CFG_STC_API ==  STD_ON) **/
#endif /*** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

