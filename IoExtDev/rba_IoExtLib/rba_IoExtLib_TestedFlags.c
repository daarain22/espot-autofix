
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
***********************************************************************************************************************
* Includes
***********************************************************************************************************************
*/
#include "rba_IoExtLib.h"

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if( defined(RBA_IOEXTLIB_TESTEDFLAGS_PWM) || defined(RBA_IOEXTLIB_TESTEDFLAGS_HBR) )
#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#include "rba_IoExtLib_Cfg_SchM.h"
#include "rba_IoExtLib_Prv.h"

/*
***********************************************************************************************************************
* Variables
***********************************************************************************************************************
*/


/*
***********************************************************************************************************************
* local inline functions
***********************************************************************************************************************
*/

/*===================================================================================================================*/
LOCAL_INLINE Std_ReturnType check_devType_and_devNumb( uint8                               apiId_u8,
                                                       const rba_IoExtLib_TstdFlg_Pb_tst  *Pb_pcst,
                                                       uint16                              extLibDevType_u16,
                                                       uint16                              devNumb_u16 )
{
    Std_ReturnType retVal = E_OK;
    uint16         devTypeId_u16;

#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_OFF)
    /* "apiId_u8" is only used in case DET is activated. */
    /* Following line uses the parameter and avoids a compiler warning: */
    (void)apiId_u8;
#endif

    /*---------------------------------------------------------------------------------------------------------------*/
    if( NULL_PTR == Pb_pcst )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_PBNULLPTR);
#endif
        retVal = E_NOT_OK;
    }
    /*---------------------------------------------------------------------------------------------------------------*/
    else if( RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES <= extLibDevType_u16 )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_TSTDFLG_UNKNOWN_DEV_TYPE);
#endif
        retVal = E_NOT_OK;
    }
    /*---------------------------------------------------------------------------------------------------------------*/
    else if( RBA_IOEXTLIB_TSTDFLGDEVTYPEMAP_T_NULL == Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16 )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_TSTDFLG_DEV_TYPE_NOT_PRESENT);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        devTypeId_u16     = Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        if( Pb_pcst->deviceType_pcast[devTypeId_u16].numbOfDevices_cu16 <= devNumb_u16 )
        {

#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_TSTDFLG_DEV_NUM_OUT_OF_RANGE);
#endif
        retVal = E_NOT_OK;
        }
        else
        {
            if( RBA_IOEXTLIB_UNDEFINED_DEVICE
                    == Pb_pcst->deviceType_pcast[devTypeId_u16].deviceIdMapping_pcast[devNumb_u16].devId_cu16)
            {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                      RBA_IOEXTLIB_INSTANCE_ID,
                                      apiId_u8,
                                      RBA_IOEXTLIB_E_TSTDFLG_DEV_NUM_NOT_PRESENT);
#endif
                retVal = E_NOT_OK;
            }
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return retVal;
}

/*===================================================================================================================*/
LOCAL_INLINE Std_ReturnType check_devType_and_sigId( uint8                               apiId_u8,
                                                     const rba_IoExtLib_TstdFlg_Pb_tst  *Pb_pcst,
                                                     uint16                              extLibDevType_u16,
                                                     uint16                              extLibSigId_u16 )
{
    Std_ReturnType                    retVal = E_OK;
    uint16                            devTypeId_u16;

#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_OFF)
    /* "apiId_u8" is only used in case DET is activated. */
    /* Following line uses the parameter and avoids a compiler warning: */
    (void)apiId_u8;
#endif

    /*---------------------------------------------------------------------------------------------------------------*/
    if( NULL_PTR == Pb_pcst )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_PBNULLPTR);
#endif
        retVal = E_NOT_OK;
    }
    /*---------------------------------------------------------------------------------------------------------------*/
    else if( RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES <= extLibDevType_u16 )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_TSTDFLG_UNKNOWN_DEV_TYPE);
#endif
        retVal = E_NOT_OK;
    }
    /*---------------------------------------------------------------------------------------------------------------*/
    else if( RBA_IOEXTLIB_TSTDFLGDEVIDMAP_T_NULL == Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16 )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              apiId_u8,
                              RBA_IOEXTLIB_E_TSTDFLG_DEV_TYPE_NOT_PRESENT);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        devTypeId_u16     = Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        if( Pb_pcst->deviceType_pcast[devTypeId_u16].numbOfSigIds_cu16 <= extLibSigId_u16 )
        {

#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                  RBA_IOEXTLIB_INSTANCE_ID,
                                  apiId_u8,
                                  RBA_IOEXTLIB_E_TSTDFLG_SIG_ID_OUT_OF_RANGE);
#endif
            retVal = E_NOT_OK;
        }
        else
        {
            if( RBA_IOEXTLIB_UNDEFINED_DEVICE
                    == Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devId_cu16)
            {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                                      RBA_IOEXTLIB_INSTANCE_ID,
                                      apiId_u8,
                                      RBA_IOEXTLIB_E_TSTDFLG_SIG_NOT_PRESENT);
#endif
                retVal = E_NOT_OK;
            }
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return retVal;
}

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
/*===================================================================================================================*/
LOCAL_INLINE void calc_TestedFlagsDio( rba_IoExtLib_TstdFlg_Signal_tst *signalData_pst,
                                       uint32                           deltaTime_u32,
                                       uint8                            sigState_u8 )
{
    /*---------------------------------------------------------------------------------------------------------------*/
    /* handle idle signal */
    if( sigState_u8 == STD_IDLE )
    {
        if( deltaTime_u32 >= signalData_pst->sigType_un.dio_st.diagMinTimeSigIdle_u32 )
        {
                signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.dio_st.tstdFlgsSigIdle_u8;
        }
    }
    /* handle active signal */
    else
    {
        if( deltaTime_u32 >= signalData_pst->sigType_un.dio_st.diagMinTimeSigActive_u32 )
        {
                signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.dio_st.tstdFlgsSigActive_u8;
        }
    }
}
#endif

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
/*===================================================================================================================*/
LOCAL_INLINE void calc_TestedFlagsPwm( rba_IoExtLib_TstdFlg_Signal_tst *signalData_pst,
                                       uint32                           deltaTime_u32,
                                       uint8                            sigState_u8 )
{
    /*---------------------------------------------------------------------------------------------------------------*/
    /* handle idle signal */
    if( sigState_u8 == STD_IDLE )
    {
        if( deltaTime_u32 >= signalData_pst->sigType_un.pwm_st.diagMinTimeSigIdle_u32 )
        {
                signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.pwm_st.tstdFlgsSigIdle_u8;
        }
    }
    /* handle active signal */
    else
    {
        if( deltaTime_u32 >= signalData_pst->sigType_un.pwm_st.diagMinTimeSigActive_u32 )
        {
                signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.pwm_st.tstdFlgsSigActive_u8;
        }
    }
}
#endif

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
/*===================================================================================================================*/
/*= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = =*/
LOCAL_INLINE void calc_TestedFlagsHbr( rba_IoExtLib_TstdFlg_Signal_tst *signalData_pst,
                                       uint32                           deltaTime_u32,
                                       rba_IoExtLib_stHbrSigDir_ten     dirState_en,
                                       uint8                            sigState_u8 )
{
    /*---------------------------------------------------------------------------------------------------------------*/
    if( dirState_en == rba_IoSigHbr_stHbrSigDirForward_e )
    {
        /*...........................................................................................................*/
        /* handle forward direction */
        if( sigState_u8 == STD_IDLE )
        {
            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            /* handle idle signal */
            if( deltaTime_u32 >= signalData_pst->sigType_un.hbr_st.diagMinTimeSigFwdIdle_u32 )
            {
                    signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.hbr_st.tstdFlgsSigFwdIdle_u8;
            }
        }
        else
        {
            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            /* handle active signal */
            if( deltaTime_u32 >= signalData_pst->sigType_un.hbr_st.diagMinTimeSigFwdActive_u32 )
            {
                    signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.hbr_st.tstdFlgsSigFwdActive_u8;
            }
        }
    }
    else
    {
        /*...........................................................................................................*/
        /* handle reverse direction */
        if( sigState_u8 == STD_IDLE )
        {
            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            /* handle idle signal */
            if( deltaTime_u32 >= signalData_pst->sigType_un.hbr_st.diagMinTimeSigRevIdle_u32 )
            {
                    signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.hbr_st.tstdFlgsSigRevIdle_u8;
            }
        }
        else
        {
            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            /* handle active signal */
            if( deltaTime_u32 >= signalData_pst->sigType_un.hbr_st.diagMinTimeSigRevActive_u32 )
            {
                    signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.hbr_st.tstdFlgsSigRevActive_u8;
            }
        }
    }
}

/*= = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = = =*/
LOCAL_INLINE Std_ReturnType update_TestedFlagsHbr( rba_IoExtLib_TstdFlg_Signal_tst *signalData_pst,
                                                   uint16                           extLibDevType_u16,
                                                   uint32                           deltaTime_u32 )
{
    /*---------------------------------------------------------------------------------------------------------------*/
    Pwm_SnapshotType                         pwmSnapshot_st;
    uint32                                   dt1_u32;        /* delta time t1 in CPU-Ticks */
    uint32                                   dt2_u32;        /* delta time t2 in CPU-Ticks */
    uint32                                   dt3_u32;        /* delta time t3 in CPU-Ticks */
    uint8                                    sigLevel_u8;    /* physical value (0/1)        */
    uint8                                    sigState_u8;    /* logical value (active/idle) */
    rba_IoExtLib_stHbrSigDir_ten             dirState_en;    /* direction of H-Bridge-Signal */

    Std_ReturnType                           retVal = E_OK;

    /*---------------------------------------------------------------------------------------------------------------*/
    // Calculation only possible if HBR is enabled (Switched on)
    // Special HW info neede for disabled HBR therefore switch off tested flags handling has to be done by
    // device driver
    if( signalData_pst->sigType_un.hbr_st.previousHbrDisableState_en == rba_IoSigHbr_stHbrEnabled_e )
    {
        if( E_OK == rba_IoMcuPwm_GetSnapshot( signalData_pst->sigType_un.hbr_st.mcuPwmSigId_u16,
                                              &pwmSnapshot_st ) )
        {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
            trcCallOfPwmSnapShot( extLibDevType_u16, signalData_pst->extLibSigId_u16, pwmSnapshot_st );
#else
            /* Following line is only to avoid a compiler warning: */
            (void)extLibDevType_u16;
#endif
            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            // get correct signal state (active/idle) based on current level
            sigLevel_u8 = pwmSnapshot_st.stLevel_u8;
            sigState_u8 = ( sigLevel_u8 == 0 ) ? STD_IDLE : STD_ACTIVE;

            /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
            // calculation of tested flags for PWM-Signals with usage of GetSnapshot function:
            // (for details have a look to the design-specification or fs-docu)
            //
            //                                                       time at which GetSnapshot
            //                                                         |           was called
            //                                                         |
            //                                                         |
            //        +---------------------+               +----------V----------+               +-----
            //        |                     |               |                     |               |
            //        |<........dt3........>|<.....dt2.....>|<...dt1...>          |               |
            //        |                     |               |                     |               |
            //   -----+                     +---------------+                     +---------------+
            //
            //  <................. deltaTime ..........................>
            //                     deltaTime --> passed time since measurement has been started or signal has ben changed
            //
            dt1_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[0] );
            dt2_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[1] );
            dt3_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[2] );

            dirState_en = signalData_pst->sigType_un.hbr_st.previousHbrSigDirState_en;
            if( dt1_u32 >= deltaTime_u32 )
            {
                calc_TestedFlagsHbr( signalData_pst, deltaTime_u32, dirState_en, sigState_u8 );
            }
            else
            {
                calc_TestedFlagsHbr( signalData_pst, dt1_u32, dirState_en, sigState_u8 );

                sigState_u8 = ( sigState_u8 == STD_IDLE ) ? STD_ACTIVE : STD_IDLE; /* toggle sig-state */
                if( dt2_u32 >= ( deltaTime_u32 - dt1_u32 ) )
                {
                    calc_TestedFlagsHbr( signalData_pst, ( deltaTime_u32 - dt1_u32 ), dirState_en, sigState_u8 );
                }
                else
                {
                    calc_TestedFlagsHbr( signalData_pst, dt2_u32, dirState_en, sigState_u8 );

                    sigState_u8 = ( sigState_u8 == STD_IDLE ) ? STD_ACTIVE : STD_IDLE; /* toggle sig-state */
                    if( dt3_u32 >= ( deltaTime_u32 - ( dt1_u32 + dt2_u32 ) ) )
                    {
                        calc_TestedFlagsHbr( signalData_pst, ( deltaTime_u32 - ( dt1_u32 + dt2_u32 ) ), dirState_en,
                                                                                                        sigState_u8 );
                    }
                    else
                    {
                        calc_TestedFlagsHbr( signalData_pst, dt3_u32, dirState_en, sigState_u8 );
                    }
                }
            }
        }
        else
        {
            signalData_pst->tstdFlgs_u8 |= 0u; // we can't do the calculation, because of getSanpShot return value
            retVal = E_NOT_OK;
        }
    }
    /*---------------------------------------------------------------------------------------------------------------*/
    return retVal;
}
#endif

/*
***********************************************************************************************************************
* Code
***********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_TstdFlg_Ini
 * rba_IoExtLib_TstdFlg_Ini initializes the TestedFlag-Data
 *
 * \return  void
 *
 **********************************************************************************************************************
 */
FUNC(void, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_Ini( void )
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    uint16                                   extLibDevType_u16;
    uint16                                   devTypeId_u16;
    uint16                                   numbOfDevices_u16;
    uint16                                   devNumb_u16;

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
    trcInitialize();
#endif

    /*---------------------------------------------------------------------------------------------------------------*/
    if( NULL_PTR == Pb_pcst )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID,
                              RBA_IOEXTLIB_INSTANCE_ID,
                              RBA_IOEXTLIB_SERVICE_TSTDFLG_INI,
                              RBA_IOEXTLIB_E_PBNULLPTR);
#endif
    }
    else
    {
        for( extLibDevType_u16=0; extLibDevType_u16 < RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES; extLibDevType_u16++ )
        {
            devTypeId_u16 = Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
            if( RBA_IOEXTLIB_TSTDFLGDEVIDMAP_T_NULL != devTypeId_u16 )
            {
                numbOfDevices_u16 = Pb_pcst->deviceType_pcast[devTypeId_u16].numbOfDevices_cu16;
                for( devNumb_u16=0; devNumb_u16 < numbOfDevices_u16; devNumb_u16++ )
                {
                    if( RBA_IOEXTLIB_UNDEFINED_DEVICE
                        != Pb_pcst->deviceType_pcast[devTypeId_u16].deviceIdMapping_pcast[devNumb_u16].devId_cu16)
                    {
                        (void) rba_IoExtLib_TstdFlg_MeasurementEnd( extLibDevType_u16, devNumb_u16 );
                    }
                }
            }
        }
    }
}


/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_TstdFlg_MeasurementStart
 * The function has to be called from the device drivers callback-function, which itself is called from SPI or MSC
 * when the transmission of the getDiag-Sequence towards a device has been finished. At this point a device starts
 * its diagnosis. This is necessary because the Tested-Flags have to be synchronous to diagnosis info of a device.
 *
 * Inside the function all necessary data will be initialized for doing the calculation of the Tested-Flags:
 *   - get the current time as starting time of the measurement-window
 *   - for DIO-Signals catch the current signal-state (activ/idle)
 *   - update measurement-state
 *
 * \param  [in]  extLibDevType_u16  = device-type
 * \param  [in]  devNumb_u16        = device-number   ( 0 .. n )
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_MeasurementStart(
     uint16 extLibDevType_u16,
     uint16 devNumb_u16
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    uint16                                   devTypeId_u16;
    uint16                                   devId_u16;
    rba_IoExtLib_TstdFlg_Device_tst        * deviceData_pst;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    uint16                                   devBasedSigId_u16;
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
    rba_IoSigDio_stSignal_ten                sigState_en;
#endif
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
    rba_IoSigHbr_stHbrDisable_ten            stHbrDisable_en;
    rba_IoSigHbr_stHbrSigDir_ten             stHbrDirection_en;
#endif

    Std_ReturnType                           retVal;

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
    trcCallOfMeasurementStart( extLibDevType_u16, devNumb_u16 );
#endif
    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_devNumb( RBA_IOEXTLIB_SERVICE_TSTDFLG_MEASUREMENT_START,
                                        Pb_pcst, extLibDevType_u16, devNumb_u16);

    /*---------------------------------------------------------------------------------------------------------------*/
    if( E_OK == retVal )
    {

        devTypeId_u16  = Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16      = Pb_pcst->deviceType_pcast[devTypeId_u16].deviceIdMapping_pcast[devNumb_u16].devId_cu16;
        deviceData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16];
        for( devBasedSigId_u16 = 0; devBasedSigId_u16 < deviceData_pst->numbOfSignals_u16; devBasedSigId_u16++ )
        {
            signalData_pst = &deviceData_pst->signals_past[devBasedSigId_u16];

            /*.......................................................................................................*/
            if( signalData_pst->sigType_en == RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E )
            {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
                SchM_Enter_rba_IoExtLib_GlobalVariables();
                signalData_pst->timeStamp_u32 = Mcu_Rb_GetSysTicks();
                if( E_OK != signalData_pst->sigType_un.dio_st.dioInterface_pcst->Get_pfct(
                                                                        signalData_pst->ddrvSigId_u16, &sigState_en ) )
                {
                    signalData_pst->tstdFlgs_u8 = RBA_IOEXTLIB_INVALID_FLAGS;
                }
                else
                {
                    signalData_pst->sigType_un.dio_st.previousOutputState_en = sigState_en;
                }
                SchM_Exit_rba_IoExtLib_GlobalVariables();
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcSignalMeasurementBegin( extLibDevType_u16, signalData_pst->extLibSigId_u16, (uint8)sigState_en );
#endif
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_DIO */
            }
            /*.......................................................................................................*/
            else if( signalData_pst->sigType_en == RBA_IOEXTLIB_TSTDFLG_SIGTYPE_HBR_E )
            {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
                SchM_Enter_rba_IoExtLib_GlobalVariables();
                signalData_pst->timeStamp_u32 = Mcu_Rb_GetSysTicks();
                if( E_OK != signalData_pst->sigType_un.hbr_st.hbrInterface_pcst->GetDisDirSt(
                                                signalData_pst->ddrvSigId_u16, &stHbrDisable_en, &stHbrDirection_en ) )
                {
                    signalData_pst->tstdFlgs_u8 = RBA_IOEXTLIB_INVALID_FLAGS;
                }
                else
                {
                    signalData_pst->sigType_un.hbr_st.previousHbrDisableState_en = stHbrDisable_en;
                    signalData_pst->sigType_un.hbr_st.previousHbrSigDirState_en  = stHbrDirection_en;
                }
                SchM_Exit_rba_IoExtLib_GlobalVariables();
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcSignalMeasurementBegin( extLibDevType_u16, signalData_pst->extLibSigId_u16, (uint8)stHbrDisable_en );
#endif
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_DIO */
            }
            /*.......................................................................................................*/
            else
            {
                signalData_pst->timeStamp_u32 = Mcu_Rb_GetSysTicks();
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcSignalMeasurementBegin( extLibDevType_u16, signalData_pst->extLibSigId_u16, 0 );
#endif
            }
        } /* for( devBasedSigId_u16 = 0; devBasedSigId_u16 < deviceData_pst->numbOfSignals_u16; devBasedSigId_u16++ ) */

        deviceData_pst->measurementState_en = RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E;
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return (retVal);
}


/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_tstdFlg_EdgeNotification
 * rba_IoExtLib_tstdFlg_EdgeNotification has to be called from a device-driver if the level
 * of a DIO-Signal has been changed.
 *
 * The function is called asynchronously and is only relevant for DIO-Signals.
 *
 * \param  [in]  extLibDevType_u16  = device-type
 * \param  [in]  extLibSigId_u16    = signal-id (extLib-based)
 * \param  [in]  sigState_en        = status after the change of the signal-level
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **********************************************************************************************************************
 */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_EdgeNotification(
     uint16                     extLibDevType_u16,
     uint16                     extLibSigId_u16,
     rba_IoSigDio_stSignal_ten  sigState_en
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    rba_IoExtLib_TstdFlg_Device_tst        * deviceData_pst;
    uint16                                   devTypeId_u16;
    uint16                                   devId_u16;
    uint16                                   sigId_u16;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    uint32                                   localTimeStamp_u32;
    uint32                                   deltaTime_u32;

    Std_ReturnType                           retVal;

    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_sigId( RBA_IOEXTLIB_SERVICE_TSTDFLG_EDGE_NOTIFIC,
                                      Pb_pcst, extLibDevType_u16, extLibSigId_u16 );
    if( E_OK == retVal )
    {
        /* get device data */
        devTypeId_u16  =  Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devId_cu16;
        deviceData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16];

        if(RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E == deviceData_pst->measurementState_en)
        {
            /*.......................................................................................................*/
            /* get signal */
            sigId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devSigId_cu16;
            signalData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16].signals_past[sigId_u16];

            /*.......................................................................................................*/
            /* time calculations */
            localTimeStamp_u32 = Mcu_Rb_GetSysTicks();
            deltaTime_u32      = localTimeStamp_u32 - signalData_pst->timeStamp_u32;

            /*.......................................................................................................*/
            /* previous signal state is invalid */
            if( RBA_IOEXTLIB_INVALID_FLAGS == signalData_pst->tstdFlgs_u8 )
            {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcEdgeNotificationSignalError( extLibDevType_u16, signalData_pst->extLibSigId_u16, (uint8)sigState_en,  signalData_pst->tstdFlgs_u8 );
#endif
                signalData_pst->tstdFlgs_u8 = 0; // restart calculation
            }
            /*.......................................................................................................*/
            /* signal was not changed */
            else if( signalData_pst->sigType_un.dio_st.previousOutputState_en == sigState_en )
            {
                calc_TestedFlagsDio( signalData_pst, deltaTime_u32, (uint8)sigState_en );
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcEdgeNotificationSignalError( extLibDevType_u16, signalData_pst->extLibSigId_u16, (uint8)sigState_en,  signalData_pst->tstdFlgs_u8 );
#endif
            }
            /*.......................................................................................................*/
            /* signal was changed */
            else
            {
                /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
                /* handle falling edge */
                if( sigState_en == rba_IoSigDio_stIdle_e )
                {
                    if( deltaTime_u32 >= signalData_pst->sigType_un.dio_st.diagMinTimeSigActive_u32 )
                    {
                        signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.dio_st.tstdFlgsSigActive_u8;
                    }
                }
                /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
                /* handle rising edge */
                else
                {
                    if( deltaTime_u32 >= signalData_pst->sigType_un.dio_st.diagMinTimeSigIdle_u32 )
                    {
                        signalData_pst->tstdFlgs_u8 |= signalData_pst->sigType_un.dio_st.tstdFlgsSigIdle_u8;
                    }
                }
            }
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
            trcCallOfEdgeNotification( extLibDevType_u16, signalData_pst->extLibSigId_u16, (uint8)sigState_en,  signalData_pst->tstdFlgs_u8 );
#endif

            /*.......................................................................................................*/
            /* update signal data */
            signalData_pst->timeStamp_u32          = localTimeStamp_u32;
            signalData_pst->sigType_un.dio_st.previousOutputState_en = sigState_en;
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return (retVal);
}
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_DIO */


#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_tstdFlg_HbrDirChangeNotification
 * rba_IoExtLib_tstdFlg_HbrDirChangeNotification has to be called from a Hbr-Device-Driver directly after the
 * direction of a Hbr-Signal has be changed and before a change of the duty has been done.
 *
 * The function is called asynchronously and is only relevant for Hbr-Signals.
 *
 * \param  [in]  extLibDevType_u16  = device-type (rba_IoExtLib_Dev_DEVICENAME --> example: rba_IoExtLib_Dev_L9959)
 * \param  [in]  extLibSigId_u16    = signal-id (extLib-based)
 * \param  [in]  stSigDirection_en  = state of the direction after the change of the Hbr-Signal-Direction
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_tstdFlg_HbrDirChangeNotification(
     uint16                        extLibDevType_u16,
     uint16                        extLibSigId_u16,
     rba_IoExtLib_stHbrSigDir_ten  stSigDirection_en
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    rba_IoExtLib_TstdFlg_Device_tst        * deviceData_pst;
    uint16                                   devTypeId_u16;
    uint16                                   devId_u16;
    uint16                                   sigId_u16;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    uint32                                   localTimeStamp_u32;
    uint32                                   deltaTime_u32;

    Std_ReturnType                           retVal;

    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_sigId( RBA_IOEXTLIB_SERVICE_TSTDFLG_HBR_DIR_CHNG_NOTIFIC,
                                      Pb_pcst, extLibDevType_u16, extLibSigId_u16 );
    if( E_OK == retVal )
    {
        /* get device data */
        devTypeId_u16  =  Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devId_cu16;
        deviceData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16];

        // Only if measurement window is active calculation is allowed
        if(RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E == deviceData_pst->measurementState_en)
        {
            /*.......................................................................................................*/
            /* get signal */
            sigId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devSigId_cu16;
            signalData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16].signals_past[sigId_u16];

            /*.......................................................................................................*/
            /* time calculations */
            localTimeStamp_u32 = Mcu_Rb_GetSysTicks();
            deltaTime_u32      = localTimeStamp_u32 - signalData_pst->timeStamp_u32;

            /*.......................................................................................................*/
            /* previous signal state is invalid */
            if( RBA_IOEXTLIB_INVALID_FLAGS == signalData_pst->tstdFlgs_u8 )
            {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcHbrDirectionChangeNotificationError( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                        (uint8)stSigDirection_en,  signalData_pst->tstdFlgs_u8 );
#endif
                signalData_pst->tstdFlgs_u8 = 0; // restart calculation
            }
            /*.......................................................................................................*/
            /* signal was not changed */
            else if( signalData_pst->sigType_un.hbr_st.previousHbrSigDirState_en == stSigDirection_en )
            {
                retVal = update_TestedFlagsHbr( signalData_pst, extLibDevType_u16, deltaTime_u32 );
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcHbrDirectionChangeNotificationError( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                        (uint8)stSigDirection_en,  signalData_pst->tstdFlgs_u8 );
#endif
            }
            /*.......................................................................................................*/
            /* Hbr-Signal-Direction has been changed */
            else
            {
                retVal = update_TestedFlagsHbr( signalData_pst, extLibDevType_u16, deltaTime_u32 );
            }
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
            trcHbrDirectionChangeNotification( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                               (uint8)stSigDirection_en,  signalData_pst->tstdFlgs_u8 );
#endif
            /*.......................................................................................................*/
            /* update signal data */
            signalData_pst->timeStamp_u32                               = localTimeStamp_u32;
            signalData_pst->sigType_un.hbr_st.previousHbrSigDirState_en = stSigDirection_en;
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return (retVal);
}
#endif

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_tstdFlg_HbrDisableChangeNotification
 * rba_IoExtLib_tstdFlg_HbrDisableChangeNotification has to be called from a Hbr-Device-Driver directly after the
 * disable state of a H-Bridge has been changed.
 *
 * The function is called asynchronously and is only relevant for Hbr-Signals.
 *
 * \param  [in]  extLibDevType_u16  = device-type (rba_IoExtLib_Dev_DEVICENAME --> example: rba_IoExtLib_Dev_L9959)
 * \param  [in]  extLibSigId_u16    = signal-id (extLib-based)
 * \param  [in]  stHbrDisable_en    = disable state of the H-Bridge after the change
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_tstdFlg_HbrDisableChangeNotification(
     uint16                        extLibDevType_u16,
     uint16                        extLibSigId_u16,
     rba_IoExtLib_stHbrDisable_ten stHbrDisable_en
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    rba_IoExtLib_TstdFlg_Device_tst        * deviceData_pst;
    uint16                                   devTypeId_u16;
    uint16                                   devId_u16;
    uint16                                   sigId_u16;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    uint32                                   localTimeStamp_u32;
    uint32                                   deltaTime_u32;

    Std_ReturnType                           retVal;

    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_sigId( RBA_IOEXTLIB_SERVICE_TSTDFLG_HBR_DIS_CHNG_NOTIFIC,
                                      Pb_pcst, extLibDevType_u16, extLibSigId_u16 );
    if( E_OK == retVal )
    {
        /* get device data */
        devTypeId_u16  =  Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devId_cu16;
        deviceData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16];

        if(RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E == deviceData_pst->measurementState_en)
        {
            /*.......................................................................................................*/
            /* get signal */
            sigId_u16      =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devSigId_cu16;
            signalData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16].signals_past[sigId_u16];

            /*.......................................................................................................*/
            /* time calculations */
            localTimeStamp_u32 = Mcu_Rb_GetSysTicks();
            deltaTime_u32      = localTimeStamp_u32 - signalData_pst->timeStamp_u32;

            /*.......................................................................................................*/
            /* previous signal state is invalid */
            if( RBA_IOEXTLIB_INVALID_FLAGS == signalData_pst->tstdFlgs_u8 )
            {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcHbrDisableChangeNotificationError( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                     (uint8)stHbrDisable_en,  signalData_pst->tstdFlgs_u8 );
#endif
                signalData_pst->tstdFlgs_u8 = 0; // restart calculation
            }
            /*.......................................................................................................*/
            /* disable state was not changed */
            else if( signalData_pst->sigType_un.hbr_st.previousHbrDisableState_en == stHbrDisable_en )
            {
                retVal = update_TestedFlagsHbr( signalData_pst, extLibDevType_u16, deltaTime_u32 );
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcHbrDisableChangeNotificationError( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                      (uint8)stHbrDisable_en,  signalData_pst->tstdFlgs_u8 );
#endif
            }
            /*.......................................................................................................*/
            /* Hbr-Signal-Direction has been changed */
            else
            {
                retVal = update_TestedFlagsHbr( signalData_pst, extLibDevType_u16, deltaTime_u32 );
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcHbrDisableChangeNotification( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                 (uint8)stHbrDisable_en,  signalData_pst->tstdFlgs_u8 );
#endif
            }

            /*.......................................................................................................*/
            /* update signal data */
            signalData_pst->timeStamp_u32                                = localTimeStamp_u32;
            signalData_pst->sigType_un.hbr_st.previousHbrDisableState_en = stHbrDisable_en;
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return (retVal);
}
#endif

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_TstdFlg_MeasurementEnd
 * rba_IoExtLib_TstdFlg_MeasurementEnd has to be called from a device-driver after retrieving
 * the TestedFlags (calling rba_IoExtLib_tstdFlg_ReadFlags()) and before the transmission of the
 * next getDiag-Sequence towards a device.
 *
 * For the details about the time of calling the function, have a look at the FS-Documentation
 *
 * The function does the calculation of the Tested-Flags fo all signals, which are registered for the given device,
 * addressed by the parameters device-type and device-number. The calculation is different for DIO- and PWM-Signals.
 *
 * The calculated Tested-Flags can be gotten by calling the ReadFlags-Function below.
 *
 * \param  [in]  extLibDevType_u16  = device-type
 * \param  [in]  devNumb_u16        = device-number   ( 0 .. n )
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **********************************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_MeasurementEnd(
     uint16 extLibDevType_u16,
     uint16 devNumb_u16
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst       * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    uint16                                   devTypeId_u16;
    rba_IoExtLib_TstdFlg_Device_tst        * deviceData_pst;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    uint16                                   devId_u16;
    uint16                                   devBasedSigId_u16;
    uint32                                   deltaTime_u32;
#if( defined(RBA_IOEXTLIB_TESTEDFLAGS_PWM) || defined(RBA_IOEXTLIB_TESTEDFLAGS_HBR) )
    Pwm_SnapshotType                         pwmSnapshot_st;
    uint32                                   dt1_u32; /* delta time t1 in CPU-Ticks */
    uint32                                   dt2_u32; /* delta time t2 in CPU-Ticks */
    uint32                                   dt3_u32; /* delta time t3 in CPU-Ticks */
#endif
    uint8                                    sigLevel_u8; /* physical value (0/1)        */
    uint8                                    sigState_u8; /* logical value (active/idle) */

    Std_ReturnType                           retVal;

    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_devNumb( RBA_IOEXTLIB_SERVICE_TSTDFLG_MEASUREMENT_START,
                                        Pb_pcst, extLibDevType_u16, devNumb_u16);

    /*---------------------------------------------------------------------------------------------------------------*/
    if( E_OK == retVal )
    {
        devTypeId_u16  = Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16      = Pb_pcst->deviceType_pcast[devTypeId_u16].deviceIdMapping_pcast[devNumb_u16].devId_cu16;
        deviceData_pst = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16];

        /*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
        /* something went wrong, measurement is not active */
        if(RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E != deviceData_pst->measurementState_en)
        {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
            trcCallOfMeasurementEndError( extLibDevType_u16, devNumb_u16, (uint8)deviceData_pst->measurementState_en );
#endif
            deviceData_pst->measurementState_en = RBA_IOEXTLIB_TSTDFLG_MEAS_IDLE_E;

            for( devBasedSigId_u16 = 0; devBasedSigId_u16 < deviceData_pst->numbOfSignals_u16; devBasedSigId_u16++ )
            {
                signalData_pst = &deviceData_pst->signals_past[devBasedSigId_u16];
                signalData_pst->tstdFlgs_u8        = 0; // prepare for next measurement cycle
            }

            retVal = E_NOT_OK;
        }
        /*- - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -*/
        /* measurement is active, do the calculation for all registered signals */
        else
        {
            deviceData_pst->measurementState_en = RBA_IOEXTLIB_TSTDFLG_MEAS_IDLE_E;
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
            trcCallOfMeasurementEnd( extLibDevType_u16, devNumb_u16 );
#endif

            for( devBasedSigId_u16 = 0; devBasedSigId_u16 < deviceData_pst->numbOfSignals_u16; devBasedSigId_u16++ )
            {
                signalData_pst = &deviceData_pst->signals_past[devBasedSigId_u16];

                /* getting duration of measurement window */
                deltaTime_u32  = Mcu_Rb_GetSysTicks() - signalData_pst->timeStamp_u32;

                /*...................................................................................................*/
                /* DIO-Signal */
                if( signalData_pst->sigType_en == RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E )
                {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
                    if( RBA_IOEXTLIB_INVALID_FLAGS == signalData_pst->tstdFlgs_u8 )
                    {
                        /* previous signal state is invalid */
                        SchM_Enter_rba_IoExtLib_GlobalVariables();
                        signalData_pst->tstdFlgs_u8 = 0; // we can't do the calculation, because of unknown sig-state
                        SchM_Exit_rba_IoExtLib_GlobalVariables();
                    }
                    else
                    {
                        SchM_Enter_rba_IoExtLib_GlobalVariables();
                        calc_TestedFlagsDio( signalData_pst, deltaTime_u32,
                                             (uint8)signalData_pst->sigType_un.dio_st.previousOutputState_en );
                        SchM_Exit_rba_IoExtLib_GlobalVariables();
                    }
#endif
                }
                /*...................................................................................................*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
                /* PWM-Signal */
                else if( signalData_pst->sigType_en == RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E )
                {
                    if( E_OK == rba_IoMcuPwm_GetSnapshot( signalData_pst->sigType_un.pwm_st.mcuPwmSigId_u16, &pwmSnapshot_st ) )
                    {
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                        trcCallOfPwmSnapShot( extLibDevType_u16, signalData_pst->extLibSigId_u16, pwmSnapshot_st );
#endif
                        /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
                        // get correct signal state (active/idle) based on current level
                        sigLevel_u8 = pwmSnapshot_st.stLevel_u8;
                        if( 0 == signalData_pst->sigType_un.pwm_st.sigLevelActive_u8 )
                        {
                            /* we have negative logic, therefore toggle sig-state (XNOR-Operation) */
                            sigLevel_u8 = ( sigLevel_u8 == 0u ) ? 1u : 0u; /* toggle sig-state */
                        }
                        sigState_u8 = ( sigLevel_u8 == 0 ) ? STD_IDLE : STD_ACTIVE;

                        /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
                        // calculation of tested flags for PWM-Signals with usage of GetSnapshot function:
                        // (for details have a look to the design-specification or fs-docu)
                        //
                        //                                                       time at which GetSnapshot
                        //                                                         |           was called
                        //                                                         |
                        //                                                         |
                        //        +---------------------+               +----------V----------+               +-----
                        //        |                     |               |                     |               |
                        //        |<........dt3........>|<.....dt2.....>|<...dt1...>          |               |
                        //        |                     |               |                     |               |
                        //   -----+                     +---------------+                     +---------------+
                        //
                        //  <................. deltaTime ..........................>
                        //  deltaTime --> passed time since measurement has been started
                        //
                        dt1_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[0] );
                        dt2_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[1] );
                        dt3_u32 = MCU_RB_US_TO_TICKS( pwmSnapshot_st.tiEdge_u32[2] );

                        if( dt1_u32 >= deltaTime_u32 )
                        {
                            calc_TestedFlagsPwm( signalData_pst, deltaTime_u32, sigState_u8 );
                        }
                        else
                        {
                            calc_TestedFlagsPwm( signalData_pst, dt1_u32, sigState_u8 );

                            sigState_u8 = ( sigState_u8 == STD_IDLE ) ? STD_ACTIVE : STD_IDLE; /* toggle sig-state */
                            if( dt2_u32 >= ( deltaTime_u32 - dt1_u32 ) )
                            {
                                calc_TestedFlagsPwm( signalData_pst, ( deltaTime_u32 - dt1_u32 ), sigState_u8 );
                            }
                            else
                            {
                                calc_TestedFlagsPwm( signalData_pst, dt2_u32, sigState_u8 );

                                sigState_u8 = ( sigState_u8 == STD_IDLE ) ? STD_ACTIVE : STD_IDLE; /* toggle sig-state */
                                if( dt3_u32 >= ( deltaTime_u32 - ( dt1_u32 + dt2_u32 ) ) )
                                {
                                    calc_TestedFlagsPwm( signalData_pst, ( deltaTime_u32 - ( dt1_u32 + dt2_u32 ) ), sigState_u8 );
                                }
                                else
                                {
                                    calc_TestedFlagsPwm( signalData_pst, dt3_u32, sigState_u8 );
                                }
                            }
                        }
                    }
                    else
                    {
                        signalData_pst->tstdFlgs_u8 = 0; // we can't do the calculation, because of getSanpShot return
                    }
                }
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_PWM */

                /*...................................................................................................*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
                /* HBR-Signal */
                else if( signalData_pst->sigType_en == RBA_IOEXTLIB_TSTDFLG_SIGTYPE_HBR_E )
                {
                    retVal = update_TestedFlagsHbr( signalData_pst, extLibDevType_u16, deltaTime_u32 );
                }
#endif /* RBA_IOEXTLIB_TESTEDFLAGS_HBR */

                /*...................................................................................................*/
                /* default, should never be reached */
                else
                {
                    // do error-handling !!!!!! +=+=+
                    retVal = E_NOT_OK;
                }

                /*...................................................................................................*/
                /* store calculated tested-flags result */
                signalData_pst->tstdFlgsAccumulated_u8 |= signalData_pst->tstdFlgs_u8;
                signalData_pst->tstdFlgs_u8             = 0; // prepare for next measurement cycle
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
                trcCallOfMeasurementEndSignal( extLibDevType_u16, signalData_pst->extLibSigId_u16,
                                                                  signalData_pst->tstdFlgsAccumulated_u8 );
#endif
            } /* for( devBasedSigId_u16 = 0; ...; ... ) */

            retVal = E_OK;
        }
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return (retVal);
}

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtLib_tstdFlg_ReadFlags
 * rba_IoExtLib_tstdFlg_ReadFlags has to be called from a device-driver if the level
 * of a DIO-Signal has been changed.
 *
 * \param  [in]  extLibDevType_u16  = device-type
 * \param  [in]  extLibSigId_u16    = signal-id (extLib-based)
 *
 * \retval       flags_u8           = calculated tesedFlags
 *
 **********************************************************************************************************************
 */
FUNC(uint8, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_ReadFlags(
     uint16 extLibDevType_u16,
     uint16 extLibSigId_u16
)
{
    /*---------------------------------------------------------------------------------------------------------------*/
    const rba_IoExtLib_TstdFlg_Pb_tst      * Pb_pcst = rba_IoExtLib_TstdFlg_Pb_pcst;/* ptr to pb variant */

    uint16                                   devTypeId_u16;
    uint16                                   devId_u16;
    uint16                                   sigId_u16;
    rba_IoExtLib_TstdFlg_Signal_tst        * signalData_pst;
    Std_ReturnType                           retVal;

    uint8                                    flags_u8 = 0;

    /*---------------------------------------------------------------------------------------------------------------*/
    retVal = check_devType_and_sigId( RBA_IOEXTLIB_SERVICE_TSTDFLG_READ_FLAGS,
                                      Pb_pcst, extLibDevType_u16, extLibSigId_u16 );

    /*---------------------------------------------------------------------------------------------------------------*/
    if( E_OK == retVal )
    {
        /*...........................................................................................................*/
        /* get signal */
        devTypeId_u16   =  Pb_pcst->deviceTypeMapping_pcast[extLibDevType_u16].devTypeId_u16;
        devId_u16       =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devId_cu16;
        sigId_u16       =  Pb_pcst->deviceType_pcast[devTypeId_u16].signalIdMapping_pcast[extLibSigId_u16].devSigId_cu16;
        signalData_pst  = &Pb_pcst->deviceType_pcast[devTypeId_u16].device_past[devId_u16].signals_past[sigId_u16];

        flags_u8 = signalData_pst->tstdFlgsAccumulated_u8;
        signalData_pst->tstdFlgsAccumulated_u8 = 0;
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_TRACING
        trcCallOfReadFlags( devTypeId_u16, signalData_pst->extLibSigId_u16, flags_u8 );
#endif
    }

    /*---------------------------------------------------------------------------------------------------------------*/
    return flags_u8;
}


#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */
#endif /* RBA_IOEXTLIB_CFG_MODULE_ACTIVE */

