/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_Svbb
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"
#include "rba_Svbb_Cfg_SchM.h"

/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */

#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)

#include "rba_Distab.h"
#include "Mcu.h"


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"
/**
 ***************************************************************************************************
 * SvbbEtk_ServicePointPost
 *
 * SvbbEtk_ServicePointPost is equivalent to SvbbEtk_ServicePointPre.
 * These actions are performed:
 * - Set error counter if no stimuli values were received
 * - Send measurments
 * - Wait for stimuli values and copy them from the stimulibuffer to the variables
 * - change rba_SvbbEtk_stEnable to SVBB_ETK_ST_DISABLE_PROCESSES_AND_USE_STIMULIDATA
 *
 * \param   const uint32 ctRaster_cu32      - current Rasternumber (starts with 0)
 * \param   const uint32 ctSP_cu32          - SP-number which called this function (starts with 1)
 * \param   const uint32 stDisableStim_cu32 - only available in special configuration:
 *                                            0: Stimulivalues are copied to ecu-variables
 *                                            1: Stimulivalues are NOT copied to ecu-variables
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_ServicePointPost(  const uint32 ctRaster_cu32,
                                    const uint32 ctSP_cu32
                                    #if (RBA_SVBB_DISABLE_STIM == 1)
                                    , const uint32 stDisableStim_cu32
                                    #endif
)
{

    const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst; /* Pointer to current Service Point */
    rba_SvbbEtk_ExtDistabHeader_tst*              AdrTabToEcuPost_pst;             /* Pointertable of variables which are stimulated*/
    volatile uint8*                               CurrentStimCounterNonCached_pvu8 = NULL_PTR;
    uint32                                        ctStimPost_u32 = 0uL;
    uint32                                        adStimCounterNonCached_u32;
    uint32                                        stProcessStimuli_u32;            /* internal state variable -> Stimulidata is */
                                                                                   /* processed, if stProcessStimuli_u32 == 1 */

    ThisServicePointDescriptor_pcst = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_cu32];
    AdrTabToEcuPost_pst             = ThisServicePointDescriptor_pcst->AdrTabToEcuPost_pst;


    stProcessStimuli_u32            = 0;                            /* Stimuli is disabled */

    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
    #if (RBA_SVBB_DISABLE_STIM == 1)
    (void) stDisableStim_cu32; /* Avoid compiler warning, because parameter is not used */
    #endif          /* (RBA_SVBB_DISABLE_STIM == 1) */
    #endif          /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */


    /* check if:                                          */
    /* - SP is activated by calibration label             */
    /* - SP is configured for receiving stimuli-data      */
    /* - Svbb is in the correct state                     */
    if (    (rba_SvbbEtk_SrvPtEnabled_KWB[ctRaster_cu32] == 1)
         && (AdrTabToEcuPost_pst != NULL_PTR)
         #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
         && (rba_SvbbEtk_stEnable >= (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
         #endif
         #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
         && (rba_SvbbEtk_EtkBypState != (uint8)RBA_SVBBETK_NO_CONFIGURATION_E)
         && (rba_SvbbEtk_EtkBypState != (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E)
         #endif
       )
    {
        rba_SvbbEtk_StimuliHeader_tst*          DatTabToEcuPost_pst;            /* Pointer to stimuli-values */

        /* MISRA RULE 11.3 VIOLATION: Cast is necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
        DatTabToEcuPost_pst              = (rba_SvbbEtk_StimuliHeader_tst*) AdrTabToEcuPost_pst->adStimDat_u32;

        /********************************************************************************************/
        /* Set stProcessStimuli_u32 and some other variables                                        */
        /********************************************************************************************/
        /* set local state variable -> Stimuli is enabled */
        stProcessStimuli_u32            = 1uL;

        /* get uncached address of &DatTabToEcuPost_ps->Counter_u8 is not needed, because data access is always uncached */

        /* MISRA RULE 11.3 VIOLATION: Casts are necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
        /* MR12 RULE 11.4,11.6 VIOLATION: Cast is necessary */
        adStimCounterNonCached_u32       = (uint32) &(DatTabToEcuPost_pst->Counter_u8);
        CurrentStimCounterNonCached_pvu8 = (uint8*) adStimCounterNonCached_u32;

        /* Get current stimuli-counter */
        ctStimPost_u32                  = (uint32) (*CurrentStimCounterNonCached_pvu8);

        /******************************************************************************************/
        /* check if Stimuli-data was not received the last time -> Set error counter              */
        /******************************************************************************************/
        if ((rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8 & RBA_SVBB_ETK_TIMEOUT_POST) == RBA_SVBB_ETK_TIMEOUT_POST)
        {
            /* check if Stimuli-data was received meanwhile */
            if ( (uint32) rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8 ==  ctStimPost_u32)
            {
                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                /* No new values received -> increment error counter */
                rba_SvbbEtk_ControlVar[ctRaster_cu32].ErrCntPost_u8 ++;
                #endif
            }
            else
            {
                /* New values received */

                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                /*************************************************************
                 * check, if unexpected stimdata was received in ERROR state *
                 *************************************************************/
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
                {
                    /* Stimdata is expected, because Trigger was set, before Statemachine changed to ERROR. --> Clear the TimeOutFlag*/
                    rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8
                        = (uint8) ( (uint32)rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8 & (~((uint32)RBA_SVBB_ETK_TIMEOUT_POST)) );
                }
                #endif

                /* New values received -> Set received flag and reset error counter */
                rba_SvbbEtk_StimDataReceived_au8[ctRaster_cu32]      = 1;                   /* set received flag */
                rba_SvbbEtk_ControlVar[ctRaster_cu32].ErrCntPost_u8  = 0;

                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                /* change state of SVBB, if necessary */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (    (rba_SvbbEtk_State_st.stHbbExpected_u32 == rba_SvbbEtk_State_st.stHbbReceived_u32)
                      &&
                        (
                            /* Statemachine is in RBA_SVBBETK_WAITING_FOR_STIMDATA_E ? */
                            (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E )
                         ||
                            /* or function is called from SvbbDrv_DummyActivate_Proc_Ini
                               and  Statemachine is in SVBB_ETK_ST_WAITING_FOR_DUMMY_STIMULI_SP ? */
                            (    ( ctSP_cu32 == 1uL)
                              && ( rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                            )
                        )
                    )
                {
                    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
                    if( SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableStimulation_C() != 0u)
                    {
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_E;
                    }
                    else
                    #endif
                    {
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E;
                    }
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */

                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

                /* change state of SVBB, if necessary */
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E )
                {
                    uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
                    if (    (EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                         || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
                       )
                    {
                        /* StimData received within MaxWaitTime ? */
                        if ( (Mcu_Rb_GetSysTimePart(TIM3)-rba_SvbbEtk_StartTicks_u32) < MCU_RB_MS_TO_TIM3TICKS( (uint32) rba_SvbbEtk_BypWaitTime_C*100uL) )
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                        }
                    }
                }
                else
                {
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E )
                    {
                        uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
                        if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                        }
                        if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_DISABLE_WRITEBACK_E)
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_WRITEBACK_E;
                        }
                    }
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
            }
        }
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        else
        {
            /* Timeout not set */

            /* ECU in ERROR_FROM_ENABLED-State ? */
            if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
            {
                /* Stimdata received ? */
                if (rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8 != (uint8) ctStimPost_u32)
                {
                    /* Stimdata is NOT expected --> Perform Reset */
                    uint32 ResetValue_u32 = (RBA_SVBB_RESET_ETK<<24uL) | (RBA_SVBB_RESET_ETK_RP_RASTER_LOSS<<16uL) | (ctSP_cu32<<0uL);
                    rba_Svbb_SWResetRequest(ResetValue_u32);
                }
            }
        }
        /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
        #endif

        /* Save Stimuli-counter for timeout-detection */
        rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8 = (uint8) ctStimPost_u32;
    }


    /******************************************************************************************/
    /* call distab if configured                                                              */
    /******************************************************************************************/
    if (ThisServicePointDescriptor_pcst->AdrTabFromEcuPost_pst != NULL_PTR)
    {
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
        #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)

        if (   (SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableTrigger_C() == 0u)
             ||
               (   (rba_SvbbEtk_stEnable >= (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                 &&(rba_SvbbEtk_stEnable <= (uint8)RBA_SVBBETK_DISABLE_PROCESS_E)
               )
           )
        #endif                  /* (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1) */
        #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        if (   (rba_SvbbEtk_EtkBypState     != (uint8)RBA_SVBBETK_NO_CONFIGURATION_E)
             &&(rba_SvbbEtk_EtkBypState     != (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E)
             &&(rba_SvbbEtk_EtkBypState     != (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
             &&(rba_SvbbEtk_EtkBypState     != (uint8)RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E)
           )
        #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
        {
            (void)rba_Distab_WriteSvbbV17(ThisServicePointDescriptor_pcst->AdrTabFromEcuPost_pst,
                                          ThisServicePointDescriptor_pcst->TrgFlagPost_pu8,
                                          ThisServicePointDescriptor_pcst->RaIdPost_u8,
                                          RBA_SVBB_ETK_DISTAB_TIMEOUT_TICKS // Ticks
                                         );
        }
    }

    /******************************************************************************************/
    /* Wait for stimuli-data, if configured and svbb is in the defined state                  */
    /******************************************************************************************/
    if (stProcessStimuli_u32 == 1uL)
    {
        uint32 StartTime_u32;
        uint32 CurrentTime_u32;
        uint32 TimeOutPost_u32;

        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        if (    (rba_SvbbEtk_EtkBypState  != (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
             && (rba_SvbbEtk_EtkBypState  != (uint8)RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E)
           )
        #endif /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
        {
            /* get configured max timeout for getting stimuli-values */
            TimeOutPost_u32 = (uint32) rba_SvbbEtk_TimeOutPost_KWB[ctRaster_cu32];

            /* Clear the TimeOutFlag */
            rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8
                = (uint8) ( (uint32)rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8 & (~((uint32)RBA_SVBB_ETK_TIMEOUT_POST)) );

            /* start timeout-measuring */
            StartTime_u32   = (uint32) Mcu_Rb_GetSysTicks();

            /* wait until new stimuli data available or until timeout occurs */
            do
            {
                CurrentTime_u32 = (uint32) Mcu_Rb_GetSysTicks();                  /* Get current Time */
                /* IGNORE RULE 505: It is ensured, that CurrentStimCounterNonCached_pu8 is unequal to NULL */
                ctStimPost_u32  = (uint32) (*CurrentStimCounterNonCached_pvu8);  /* Get current stimuli-counter */
            }
            while (    ( ((uint32) rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8) == ctStimPost_u32 )
                    && ( (CurrentTime_u32 - StartTime_u32) < TimeOutPost_u32 )
                  );

            /* set DCACHE invalidation flag,                                                            */
            /* because all hooks must see modified stimuli-values, even if they are inside cached area  */
            // RBA_SVBBETK_DCACHE_FLUSH();

            /* check if new data received */
            if ( ((uint32) rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8) == ctStimPost_u32 )
            {
                /* No new Data received -> set Error Flag */
                rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8
                    = (uint8) ( (uint32)rba_SvbbEtk_ControlVar[ctRaster_cu32].Control_u8 | RBA_SVBB_ETK_TIMEOUT_POST );

                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                /* No new values received -> increment error counter */
                rba_SvbbEtk_ControlVar[ctRaster_cu32].ErrCntPost_u8 ++;

                if ( rba_SvbbEtk_ControlVar[ctRaster_cu32].ErrCntPost_u8 > ThisServicePointDescriptor_pcst->MaxValPost_u8)
                {
                    if (  (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
                        ||(rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_NO_WRITEBACK_E)
                       )
                    {
                        /* change state of SVBB, if necessary */
                        SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                        /* check state under lock, once again, to ensure it was not changed by somebody else meanwhile */
                        if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
                        {
                            rba_SvbbEtk_TimeOutOccured              = (uint16) ctSP_cu32;
                            rba_SvbbEtk_EtkBypState                 = (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E;
                            rba_SvbbEtk_StateOffSafeAfterReset_u8   = 1u; /* set flag, that SVBB cannot be activated directly after next reset */
                        }
                        else
                        {
                            if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_NO_WRITEBACK_E)
                            {
                                rba_SvbbEtk_TimeOutOccured  = (uint16) ctSP_cu32;
                                rba_SvbbEtk_EtkBypState     = (uint8)RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E;
                            }
                        }

                        SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                    }
                }
                #endif
            }
            else
            {
                /* New Data received */

                rba_SvbbEtk_ControlVar[ctRaster_cu32].ErrCntPost_u8  = 0u;                    /* Reset error counter */
                rba_SvbbEtk_StimDataReceived_au8[ctRaster_cu32]      = 1u;                     /* set received flag */

                /* save counter of stimuli data. This is used for error-counter calculation in the next function call */
                rba_SvbbEtk_State_st.Raster_ast[ctRaster_cu32].ctStimPostLastStep_u8 = (uint8) ctStimPost_u32;

                /* change state of SVBB, if necessary */
                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                if (    (rba_SvbbEtk_State_st.stHbbExpected_u32 == rba_SvbbEtk_State_st.stHbbReceived_u32)
                      &&
                        (
                            /* Statemachine is in RBA_SVBBETK_WAITING_FOR_STIMDATA_E ? */
                            (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E )
                         ||
                            /* or function is called from SvbbDrv_DummyActivate_Proc_Ini
                               and  Statemachine is in SVBB_ETK_ST_WAITING_FOR_DUMMY_STIMULI_SP ? */
                            (    ( ctSP_cu32 == 1uL)
                              && ( rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                            )
                        )
                    )
                {
                    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
                    if( SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableStimulation_C() != 0u )
                    {
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_E;
                    }
                    else
                    #endif
                    {
                        rba_SvbbEtk_stEnable = (uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E;
                    }
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */
                #endif

                #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                /* --> SP received StimData */
                if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E )
                {
                    uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
                    if (    (EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                         || (EtkBypEna_u32 == (uint32)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
                       )
                    {
                        /* StimData received within MaxWaitTime ? */
                        if ( (Mcu_Rb_GetSysTimePart(TIM3)-rba_SvbbEtk_StartTicks_u32) < MCU_RB_MS_TO_TIM3TICKS( (uint32) rba_SvbbEtk_BypWaitTime_C*100uL) )
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                        }
                    }
                }
                else
                {
                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_STIMULI_VALUES_MISSING_E )
                    {
                        uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
                        if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                        }
                        if (EtkBypEna_u32 == (uint32)RBA_SVBBETK_DISABLE_WRITEBACK_E)
                        {
                            rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_WRITEBACK_E;
                        }
                    }
                }
                SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                #endif  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */

            }
        }

        /************************************************************************************/
        /* Copy stimuli values depending on bypass state and depending on calibration label */
        /* Buffer offset is calculated in SvbbEtk_RevExtDistabReadV13                      */
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
        if (   (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E)
        #if (RBA_SVBB_DISABLE_STIM == 1)
            && (stDisableStim_cu32 != RBA_SVBB_STIMULATION_DISABLED)
        #endif
           )
        #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        if ( (   (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
              || (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
             )
             && (rba_SvbbEtk_StimDataReceived_au8[ctRaster_cu32] != 0uL)
           )
        #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
        {
            /* MISRA RULE 9.1 VIOLATION: ctStimPost_u32 is definitely set: --> ctStimPost_u32 = (uint32) (*CurrentStimCounterNonCached_pvu8); */
            /* MR12 RULE 9.1 VIOLATION: ctStimPost_u32 is definitely set: --> ctStimPost_u32 = (uint32) (*CurrentStimCounterNonCached_pvu8); */
            rba_SvbbEtk_RevExtDistabReadV17 ( AdrTabToEcuPost_pst,
                                              ctStimPost_u32,
                                              (uint32) rba_SvbbEtk_StimDataReceived_au8[ctRaster_cu32]
                                            );

            #if (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1)
            /* Set CPU time-stamp: time when RPU value is taken into account by ECU */
            rba_SvbbEtk_StimValuesReplaceTime[ctRaster_cu32] = (uint32) Mcu_Rb_GetSysTicks();
            #endif
        }
    }

    return;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/* (SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB__ENABLE == 1) */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
