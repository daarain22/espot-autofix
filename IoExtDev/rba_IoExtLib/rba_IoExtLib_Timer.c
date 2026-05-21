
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
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoExtLib.h"

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE

#include "rba_Gtm.h"
#if (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION) || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION) || (RBA_GTM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

 #include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

 #include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


#include "rba_IoExtLib_Cfg_SchM.h"

#include "rba_IoExtLib_Prv.h"


/*
**********************************************************************************************************************
* Variables
**********************************************************************************************************************
*/

#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_32
#include RBA_IOEXTLIB_MEMMAP_H
P2FUNC(void, AUTOMATIC, rba_IoExtLib_Timer_IntHandler_pfct)  (void) = NULL_PTR;
#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_32
#include RBA_IOEXTLIB_MEMMAP_H


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

/* Interface functions for timer */

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Timer_Fetch
 *
 * To use a timer rba_IoExtLib_Timer_Fetch has to be called
 * after this the timer can be used with rba_IoExtLib_Timer_Start, after use set the
 * timer free with rba_IoExtLib_Timer_Free. The timeOut_u32 value describs how long the timer should
 * be used.
 *
 * \param  [in]  idSignal_u32     = timer accessor, create from the configuration
 * \param  [in]  nrRequests_u32   = number of requests to use the timer
 * \param  [in]  timeOut_u32      = use time of the timer in us, after the time timeOut_u32
 *                                  the timer is set to free automatically, timeOut_u32
 *                                  has to be larger than the max use time of the timer
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Fetch(
     uint32 idSignal_u32,
     uint32 nrRequests_u32,
     uint32 timeOut_u32
)
{
    Std_ReturnType retVal_u8 = E_NOT_OK;

#if(RBA_IOEXTLIB_TIMER_CFG_CNT > 0)

    const rba_IoExtLib_Pb_tst * Pb_pcst = rba_IoExtLib_Pb_pcst;

    if(NULL_PTR != Pb_pcst )
    {
        if(RBA_IOEXTLIB_TIMER_MAXSIGNALID >= idSignal_u32 )
        {
            uint32 timeActual_ticks_u32 = Mcu_Rb_GetSysTicks();
            /* signal id in the priority list */
            uint32 prioSignalId_u32 = Pb_pcst->idxPrioLookUpTable_pcu32[idSignal_u32];

            /* check if signal id is valid */
            if(prioSignalId_u32 > 0u)
            {

                uint32   cntPriority_u32;
                uint32   ctrTimer_u32;
                uint32   ctrSignal_u32;
                uint32   timerToUse_u32          = 0;
                uint32   signalPriorityCount_u32 = 0;
                uint32   nrFreeTimer_u32         = 0;

                SchM_Enter_rba_IoExtLib_GlobalVariables();

                /* calculate new priority */
                cntPriority_u32 = Pb_pcst->PrioTable_pu32[prioSignalId_u32] + nrRequests_u32;

                /* detect how many signals have a higher priority */
                for (ctrSignal_u32 = 0; ctrSignal_u32 <= Pb_pcst->nrMaxSignals_u32; ctrSignal_u32++)
                {
                    if(cntPriority_u32 < Pb_pcst->PrioTable_pu32[ctrSignal_u32])
                    {
                        signalPriorityCount_u32++;
                    }
                }

                /* detect how many timer are free */
                for (ctrTimer_u32 = 0; ctrTimer_u32 < Pb_pcst->nrMaxTimer_u32; ctrTimer_u32++)
                {
                    /* Check if timeout occured: TimeNow - TimeFetch > Request timeout */
                    if(((timeActual_ticks_u32 - Pb_pcst->Timer_past[ctrTimer_u32].timeFetch_u32) > Pb_pcst->Timer_past[ctrTimer_u32].timeRequest_u32)
                    /* check if timer is free && IntHandler is set to NULL_PTR by interrupt */
                        || ((Pb_pcst->Timer_past[ctrTimer_u32].actualUser_u32 == 0u) && (rba_IoExtLib_Timer_IntHandler_pfct == NULL_PTR))
                      )
                    {
                        nrFreeTimer_u32++;
                        timerToUse_u32 = ctrTimer_u32;
                    }

                    /* check if timer is already used by the signal */
                    if(Pb_pcst->Timer_past[ctrTimer_u32].actualUser_u32 == prioSignalId_u32)
                    {
                        timerToUse_u32 = ctrTimer_u32;
                        retVal_u8 = E_OK;
                        break;
                    }
                }

                /* Timer can used by the signal if count of free timer are bigger than priority of the signal */
                if(nrFreeTimer_u32 > signalPriorityCount_u32)
                {
                    retVal_u8 = E_OK;
                }

                if(retVal_u8 == E_OK )
                {
                    /* timer can be used */
                    Pb_pcst->Timer_past[timerToUse_u32].actualUser_u32 = prioSignalId_u32;

                    Pb_pcst->Timer_past[timerToUse_u32].timeFetch_u32 = timeActual_ticks_u32;
                    Pb_pcst->Timer_past[timerToUse_u32].timeRequest_u32 = MCU_RB_US_TO_TIM0TICKS(timeOut_u32);

                    /* set the new priority to 0 */
                    cntPriority_u32 = 0;
                }

                Pb_pcst->PrioTable_pu32[prioSignalId_u32] = cntPriority_u32;

                SchM_Exit_rba_IoExtLib_GlobalVariables();
            }
            else
            {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FETCH,
                                      RBA_IOEXTLIB_E_TIMER_SIG_NOT_PRESENT);
# endif
            }
        }
        else
        {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FETCH,
                                  RBA_IOEXTLIB_E_TIMER_SIG_ID_OUT_OF_RANGE);
# endif
        }
    }
    else
    {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FETCH,
                              RBA_IOEXTLIB_E_PBNULLPTR);
# endif
    }


#else
    (void) idSignal_u32;
    (void) nrRequests_u32;
    (void) timeOut_u32;
#endif

    return retVal_u8;
}


/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Timer_Start
 *
 * Start the timer, after the specific time is elapsed the callback function will be called
 *
 * \param   [in]  idSignal_u32    = timer accessor, create from the configuration
 * \param   [in]  IntHandler_pfct  = pointer to the callback function
 * \param   [in]  tiValueUs_u32    = runtime of the timer, after this time the callback
 *                                   function will be called (min 1us, max 26000)
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 **************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Start(
     uint32 idSignal_u32,
     P2FUNC(void, AUTOMATIC, IntHandler_pfct) (void),
     uint32 tiValueUs_u32
)
{
     Std_ReturnType retVal_u8 = E_NOT_OK;

#if(RBA_IOEXTLIB_TIMER_CFG_CNT > 0)

     const rba_IoExtLib_Pb_tst      * Pb_pcst = rba_IoExtLib_Pb_pcst;

    if(NULL_PTR != Pb_pcst )
    {
        /* check if tiValueUs_u32 is in a valid range, if not raise the det error RBA_IOEXTLIB_E_PARAM_VALUE */
        if((tiValueUs_u32 > 0u) && (tiValueUs_u32 <= RBA_IOEXTLIB_TIMER_MAX_VALUE))
        {
            if(RBA_IOEXTLIB_TIMER_MAXSIGNALID >= idSignal_u32)
            {
                /* signal id in the priority list */
                uint32 prioSignalId_u32 = Pb_pcst->idxPrioLookUpTable_pcu32[idSignal_u32];

                /* check if signal id is valid */
                if(prioSignalId_u32 > 0u)
                {
                    uint32 timeActual_ticks_u32 = Mcu_Rb_GetSysTicks();
                    uint32 ctrTimer_u32;
                    /* find which timer is used by the signal */
                    for (ctrTimer_u32 = 0; ctrTimer_u32 < Pb_pcst->nrMaxTimer_u32; ctrTimer_u32++)
                    {
                        /* is device user of the timer */
                        if(Pb_pcst->Timer_past[ctrTimer_u32].actualUser_u32 == prioSignalId_u32)
                        {
                            /* Check that no timeout occured: TimeNow - TimeFetch < Request timeout */
                            if((timeActual_ticks_u32 - Pb_pcst->Timer_past[ctrTimer_u32].timeFetch_u32) < Pb_pcst->Timer_past[ctrTimer_u32].timeRequest_u32)
                            {

                                /* set callback function */
                                rba_IoExtLib_Timer_IntHandler_pfct = IntHandler_pfct;

                                /* start timer */
                                rba_IoExtLib_Start_Gtm_Timer(tiValueUs_u32);

                                retVal_u8 = E_OK;
                            }
                            else
                            {
                                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_START,
                                                      RBA_IOEXTLIB_E_TIMER_TIMEOUT_OCCURED);
                            }


                            break;
                        }
                    }
                }
                else
                {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_START,
                                          RBA_IOEXTLIB_E_TIMER_SIG_NOT_PRESENT);
# endif
                }
            }
            else
            {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                 (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_START,
                                       RBA_IOEXTLIB_E_TIMER_SIG_ID_OUT_OF_RANGE);
# endif
            }
        }
        else
        {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_START,
                                  RBA_IOEXTLIB_E_PARAM_TIMEVALUE);
# endif
        }

    }
    else
    {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_START,
                              RBA_IOEXTLIB_E_PBNULLPTR);
# endif
    }

#else
    (void) IntHandler_pfct;
    (void) idSignal_u32;
    (void) tiValueUs_u32;
#endif

    return retVal_u8;
}

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Timer_Free
 * Give the time free, after usage.
 *
 * \param [in]  idSignal_u32    = timer accessor, create from the configuration
 *
 * \retval          E_OK            No error occured
 * \retval          E_NOT_OK        Error occured, e.g. function called with invalid parameters
 *
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Free(
     uint32 idSignal_u32
)
{
    Std_ReturnType retVal_u8 = E_NOT_OK;

#if(RBA_IOEXTLIB_TIMER_CFG_CNT > 0)

    uint32 ctrTimer_u32;
    const rba_IoExtLib_Pb_tst      * Pb_pcst                   = rba_IoExtLib_Pb_pcst;

    if(NULL_PTR != Pb_pcst)
    {
        if(RBA_IOEXTLIB_TIMER_MAXSIGNALID >= idSignal_u32)
        {
            /* signal id in the priority list */
            uint32 prioSignalId_u32 = Pb_pcst->idxPrioLookUpTable_pcu32[idSignal_u32];

            /* check if signal id is valid */
            if(prioSignalId_u32 > 0u)
            {
                for (ctrTimer_u32 = 0; ctrTimer_u32 < Pb_pcst->nrMaxTimer_u32; ctrTimer_u32++)
                {
                    if(Pb_pcst->Timer_past[ctrTimer_u32].actualUser_u32 == prioSignalId_u32)
                    {
                        Pb_pcst->Timer_past[ctrTimer_u32].actualUser_u32 = 0;

                        retVal_u8 = E_OK;
                        break;
                    }
                }
            }
            else
            {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FREE,
                                      RBA_IOEXTLIB_E_TIMER_SIG_NOT_PRESENT);
# endif
            }
        }
        else
        {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FREE,
                                  RBA_IOEXTLIB_E_TIMER_SIG_ID_OUT_OF_RANGE);
# endif
        }
    }
    else
    {
# if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_FREE,
                              RBA_IOEXTLIB_E_PBNULLPTR);
# endif
    }

#else
    (void) idSignal_u32;
#endif

    return retVal_u8;
}


/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_Start_Gtm_Timer
 *
 * \param   [in] tiValueUs_u32    = runtime for the timer in us,  min time 1us, max time 26214us
 *
 * \return  void
 *
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Start_Gtm_Timer(
          uint32 tiValueUs_u32
)
{
    uint32 rba_IoExtLib_timevalue_u32;
    Std_ReturnType retVal_u8 = E_OK;

    /* Calculate time value for Tom module, Tom clk period is 0.4us */
    /* timeLoad = 2.5 * tiValueUs_u32 => timeLoad = (tiValueUs_u32 * 2) + (timeValue / 2) */
    rba_IoExtLib_timevalue_u32 = tiValueUs_u32 * 2u;
    rba_IoExtLib_timevalue_u32 += tiValueUs_u32 >> 1u; /* timeLoad = timeLoad + (timeValue / 2) */

    if(rba_IoExtLib_timevalue_u32 > 0xFFFFu)
    {
        rba_IoExtLib_timevalue_u32 = 0xFFFF;
    }

    /* enable interrupt*/
    retVal_u8 |= rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_IRQ_EN, 0x01 );

    /* clear notify bit */
    retVal_u8 |= rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_IRQ_NOTIFY, 0x01 );

    /* enable channel */
    retVal_u8 |= rba_Gtm_SetTomEndisStat(rba_Gtm_Tom_IoExtLibTom, 0x02);

    /* load time values to tom */
    retVal_u8 |= rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_CN0, (uint16)0);
    retVal_u8 |= rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_CM0, (uint16)rba_IoExtLib_timevalue_u32);
    retVal_u8 |= rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_CM1, (uint16)0xFFFF );

    if( retVal_u8 != E_OK )
    {
#if (RBA_IOEXTLIB_CFG_DEV_ERROR_DETECT == STD_ON)
         (void)Det_ReportError(RBA_IOEXTLIB_MODULE_ID, RBA_IOEXTLIB_INSTANCE_ID, RBA_IOEXTLIB_SERVICE_ID_TIMER_STARTGTM,
                 RBA_IOEXTLIB_E_TIMER_SETGTM_ENOTOK);
#endif
    }

}

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_CODE_FAST
#include RBA_IOEXTLIB_MEMMAP_H

/**
 ***************************************************************************************************
 * \brief   rba_IoExtLib_ISR_Proc
 * Interrupt Service Routine to start the callback function
 *
 *
 * \return  void
 *
 ***************************************************************************************************
 */
FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_ISR_Proc(
     void
)
{
    uint32 rba_IoExtLib_IrqNotify_u32;

    (void)rba_Gtm_GetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_IRQ_NOTIFY, &rba_IoExtLib_IrqNotify_u32);

    if((rba_IoExtLib_IrqNotify_u32 & 0x01UL) == 0x01UL)
    {
        /* interrupt occurred for the used Tom module */

        /* disable interrupt */
        (void)rba_Gtm_SetTomReg(rba_Gtm_Tom_IoExtLibTom, RBA_GTM_TOM_CH_IRQ_EN, 0x00 );

        /* call the callback function */
        if(rba_IoExtLib_Timer_IntHandler_pfct != NULL_PTR)
        {
            void (*TimerIntHandler_pfct)(void) = rba_IoExtLib_Timer_IntHandler_pfct;
            rba_IoExtLib_Timer_IntHandler_pfct = NULL_PTR; // prevent further calls

            (*TimerIntHandler_pfct)();
        }
    }
}

#define  RBA_IOEXTLIB_STOP_SEC_CODE_FAST
#include RBA_IOEXTLIB_MEMMAP_H

#endif

