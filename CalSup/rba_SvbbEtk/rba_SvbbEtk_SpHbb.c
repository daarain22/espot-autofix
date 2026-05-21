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

#if (RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)

#include "rba_Etks.h"
#include "rba_Distab.h"


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_SvbbEtk_HbbMeasure
 *
 * rba_SvbbEtk_HbbMeasure is a special SP-Function, which covers the measurment part for HBB
 * These actions are performed:
 * - Send measurments
 *
 * \param   const uint32 SpId_cu32      - SP_Number from A2L-File
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_HbbMeasure(const uint32 SpId_cu32)
{
    /* check if ETK is present and active */
    if (rba_Etks_IsActive() != 0uL)
    {
        /* valid Bypass config is existing ? */
        if (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
        {
            /* Check if ServicePoint is configured in Intecrio */
            uint32 ctRaster_u32 = rba_SvbbEtk_SrvPtResId_KWB[SpId_cu32];
            if (ctRaster_u32 != 0uL)
            {
                const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst; /* Pointer to current Service Point */

                /* ctRaster_u32-1, because Intecrio starts with 1, but the C-Code starts with 0    */
                ctRaster_u32 --;

                ThisServicePointDescriptor_pcst    = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_u32];


                /******************************************************************************************/
                /* call distab if configured                                                              */
                /******************************************************************************************/
                if (ThisServicePointDescriptor_pcst->AdrTabFromEcuPre_pst != NULL_PTR)
                {
                    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                    #if (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1)
                    if (    (SchM_CData_rba_SvbbEtk_rba_SvbbEtk_DisableTrigger_C() == 0u)
                         ||
                            (   (rba_SvbbEtk_stEnable >= (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                             &&(rba_SvbbEtk_stEnable <= (uint8)RBA_SVBBETK_DISABLE_PROCESS_E)
                            )
                       )
                    #endif                  /* (RBA_SVBB_ETK_DISABLE_WITH_RESET != 1) */
                    #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */
                    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                    if (   (rba_SvbbEtk_EtkBypState    != (uint8)RBA_SVBBETK_NO_CONFIGURATION_E)
                         &&(rba_SvbbEtk_EtkBypState    != (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E)
                         &&(rba_SvbbEtk_EtkBypState    != (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
                         &&(rba_SvbbEtk_EtkBypState    != (uint8)RBA_SVBBETK_ERROR_FROM_NO_WRITEBACK_E)
                       )
                    #endif                  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
                    {
                        (void)rba_Distab_WriteSvbbV17(ThisServicePointDescriptor_pcst->AdrTabFromEcuPre_pst,
                                                      ThisServicePointDescriptor_pcst->TrgFlagPre_pu8,
                                                      ThisServicePointDescriptor_pcst->RaIdPre_u8,
                                                      RBA_SVBB_ETK_DISTAB_TIMEOUT_TICKS // Ticks
                                                     );

                        /* Set timeout-flag --> Show, that stimdata is expected */
                        rba_SvbbEtk_ControlVar[ctRaster_u32].Control_u8
                            = (uint8) ( (uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].Control_u8 | RBA_SVBB_ETK_TIMEOUT_PRE );
                    }
                }
            }
        }
    }

    return;
}



/**
 ***************************************************************************************************
 * rba_SvbbEtk_HbbStim
 *
 * SvbbEtk_ServicePointPre is equivalent to SvbbEtk_ServicePointPost.
 * These actions are performed:
 * - Set error counter if no stimuli values were received
 * - Send measurments
 * - Wait for stimuli values and copy them from the stimulibuffer to the variables
 * - change rba_SvbbEtk_stEnable to SVBB_ETK_ST_DISABLE_PROCESSES_AND_USE_STIMULIDATA
 *
 * \param   const uint32 SpId_cu32      - P-number which called this function (starts with 1)
 * \return  no return value
 ***************************************************************************************************
 */
void rba_SvbbEtk_HbbStim(const uint32 SpId_cu32)
{

    /* check if ETK is present and active */
    if (rba_Etks_IsActive() != 0uL)
    {
        /* valid Bypass config is existing ? */
        if (rba_SvbbEtk_SrvPtResId_KWB[0] == RBA_SVBB_ETK_INTECRIO_ACTIVE_V3)
        {
            uint32 ctRaster_u32;
            /* Check if ServicePoint is configured in Intecrio */
            ctRaster_u32 = rba_SvbbEtk_SrvPtResId_KWB[SpId_cu32];
            if (ctRaster_u32 != 0uL)
            {
                const rba_SvbbEtk_ServicePointDescriptor_tst* ThisServicePointDescriptor_pcst; /* Pointer to current Service Point */
                rba_SvbbEtk_StimuliHeader_tst*                DatTabToEcuPre_pst;              /* Pointer to stimuli-values */

                /* ctRaster_u32-1, because Intecrio starts with 1, but the C-Code starts with 0    */
                ctRaster_u32 --;

                ThisServicePointDescriptor_pcst    = &rba_SvbbEtk_ServicePointDescriptor_cast[ctRaster_u32];
                DatTabToEcuPre_pst                 = ThisServicePointDescriptor_pcst->DatTabToEcuPre_pst;

                /* check if:                                          */
                /* - SP is activated by calibration label             */
                /* - SP is configured for receiving stimuli-data      */
                /* - Svbb is in the correct state                     */
                if (    (rba_SvbbEtk_SrvPtEnabled_KWB[ctRaster_u32] == 1u)
                     && (DatTabToEcuPre_pst != NULL_PTR)
                     #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                     && (rba_SvbbEtk_stEnable >= (uint8)RBA_SVBBETK_WAITING_FOR_DUMMY_SP_E)
                     #endif
                     #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                     && (rba_SvbbEtk_EtkBypState != (uint8)RBA_SVBBETK_NO_CONFIGURATION_E)
                     && (rba_SvbbEtk_EtkBypState != (uint8)RBA_SVBBETK_STATE_OFF_SAFE_E)
                     #endif
                   )
                {
                    uint32 ctStimPre_u32;
                    uint32 adStimCounterNonCached_u32;
                    volatile uint8* CurrentStimCounterNonCached_pvu8;

                    /* get uncached address of &DatTabToEcuPost_ps->Counter_u8 is not needed, because data access is always uncached */

                    /* MISRA RULE 11.3 VIOLATION: Casts are necessary due to Svbb protocoll. Code must be changed on 64-Bit controllers */
                    /* MR12 RULE 11.5,11.6 VIOLATION: cast cannot be avoided here */
                    adStimCounterNonCached_u32       = (uint32)&(DatTabToEcuPre_pst->Counter_u8);
                    CurrentStimCounterNonCached_pvu8 = (uint8*)((void*)(adStimCounterNonCached_u32));

                    /* Get current stimuli-counter */
                    ctStimPre_u32                  = (uint32) (*CurrentStimCounterNonCached_pvu8);

                    /* check if Stimuli-data was received meanwhile */
                    if ( (uint32) rba_SvbbEtk_State_st.Raster_ast[ctRaster_u32].ctStimPreLastStep_u8 == ctStimPre_u32)
                    {
                        /* No new values received -> increment error counter */
                        rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPre_u8 ++;

                        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                        /* change state of SVBB, if necessary, if RBA_SVBBETK_VARIANT_VOLKSWAGEN is configured.
                         * Otherwise this is done in rba_SvbbEtk_Statemachine() */
                        if ( rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPre_u8 > RBA_SVBB_ETK_MAX_LOST_RASTER)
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
                                    rba_SvbbEtk_TimeOutOccured            = (uint16) SpId_cu32;
                                    rba_SvbbEtk_EtkBypState               = (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E;
                                    rba_SvbbEtk_StateOffSafeAfterReset_u8 = 1u; /* set flag, that SVBB cannot be activated directly after next reset */
                                }
                                else
                                {
                                    if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_NO_WRITEBACK_E)
                                    {
                                        rba_SvbbEtk_TimeOutOccured  = (uint16) SpId_cu32;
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
                        /* New values received */

                        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                        /*************************************************************
                         * check, if unexpected stimdata was received in ERROR state *
                         *************************************************************/
                        if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
                        {
                            /* Stimdata is expected, because Trigger was set, before Statemachine changed to ERROR ?*/
                            if ((rba_SvbbEtk_ControlVar[ctRaster_u32].Control_u8 & RBA_SVBB_ETK_TIMEOUT_PRE) != RBA_SVBB_ETK_TIMEOUT_PRE)
                            {
                                /* Stimdata is NOT expected --> Perform Reset */
                                uint32 ResetValue_u32 = (RBA_SVBB_RESET_ETK<<24uL) | (RBA_SVBB_RESET_ETK_RP_RASTER_LOSS<<16uL) | (SpId_cu32<<0uL);
                                rba_Svbb_SWResetRequest(ResetValue_u32);
                            }
                        }
                        #endif

                        /* New values received -> reset error counter, received flag is set later, depending on statemachine */
                        rba_SvbbEtk_ControlVar[ctRaster_u32].ErrCntPre_u8   = 0u;

                        /* Clear the TimeOutFlag */
                        rba_SvbbEtk_ControlVar[ctRaster_u32].Control_u8
                            = (uint8) ( (uint32)rba_SvbbEtk_ControlVar[ctRaster_u32].Control_u8 & (~((uint32)RBA_SVBB_ETK_TIMEOUT_PRE)) );

                        /* Save Stimuli-counter for timeout-detection */
                        rba_SvbbEtk_State_st.Raster_ast[ctRaster_u32].ctStimPreLastStep_u8 = (uint8) ctStimPre_u32;

                        /* change state of SVBB, if necessary */
                        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
                        {
                            uint32 ctRasterSp1_u32 = rba_SvbbEtk_SrvPtResId_KWB[1] - 1u;

                            /* set received flag */
                            rba_SvbbEtk_State_st.stHbbReceived_u32       |= 1uL << (SpId_cu32-RBA_SVBB_ETK_FIRST_SP_HOOKED_ID);

                            SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */
                            if (    (rba_SvbbEtk_State_st.stHbbExpected_u32 == rba_SvbbEtk_State_st.stHbbReceived_u32)
                                  &&
                                    (
                                        /* Statemachine is in RBA_SVBBETK_WAITING_FOR_STIMDATA_E ? */
                                        (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_WAITING_FOR_STIMDATA_E )
                                     ||
                                        /* or function is called from SvbbDrv_DummyActivate_Proc_Ini
                                           and  Statemachine is in SVBB_ETK_ST_WAITING_FOR_DUMMY_STIMULI_SP ? */
                                        (    ( rba_SvbbEtk_StimDataReceived_au8[ctRasterSp1_u32] == 1u)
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
                        }
                        #endif  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD) */


                        /* change state of SVBB, if necessary */
                        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
                        /* set received flag */
                        rba_SvbbEtk_StimDataReceived_au8[ctRaster_u32]         = 1u;

                        SchM_Enter_rba_SvbbEtk_SetState();   /* Suspend interrupts */

                        /* --> HBB received StimData */
                        if (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_AFTER_IKG_CHANGE_STIMULI_VALUES_MISSING_E )
                        {
                            uint32 EtkBypEna_u32 = SchM_CData_rba_SvbbEtk_rba_SvbbEtk_EtkBypEna_C();
                            if (    (EtkBypEna_u32 == (uint8)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                                 || (EtkBypEna_u32 == (uint8)RBA_SVBBETK_AUTOMATIC_ENABLE_AFTER_IGK_CHANGE_E)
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
                                if (EtkBypEna_u32 == (uint8)RBA_SVBBETK_ENABLE_RIGHT_NOW_E)
                                {
                                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_ENABLED_E;
                                }
                                if (EtkBypEna_u32 == (uint8)RBA_SVBBETK_DISABLE_WRITEBACK_E)
                                {
                                    rba_SvbbEtk_EtkBypState = (uint8)RBA_SVBBETK_NO_WRITEBACK_E;
                                }
                            }
                        }
                        SchM_Exit_rba_SvbbEtk_SetState();    /* Resume interrupts */
                        #endif  /* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
                    }

                    /* set DCACHE invalidation flag,                                                            */
                    /* because all hooks must see modified stimuli-values, even if they are inside cached area  */
                    // RBA_SVBBETK_DCACHE_FLUSH();
                }
            }
        }
    }

    return;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB_ENABLE == 1) */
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
