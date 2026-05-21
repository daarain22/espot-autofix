/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Misc\rba_McalAdapt$
 * $Class_____:C$
 * $Name______:gpta_tog$
 * $Variant___:AR40.1.2.0$
 * $Revision__:1$
 **********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "gpta.h"
#include "Mfx.h"


#if ( GPTA_TOG_ENBL == TRUE )

#ifndef GPTA_TOGSEL_SC
#define GPTA_TOGSEL_SC FALSE
#endif

/* TOG evaluation external visible global variables                                               */
uint32 Gpta_tiTogHi_u32;                      /* filled by MCS                                    */
uint32 Gpta_tiTogLo_u32;                      /* filled by MCS                                    */


/* TOG evaluation internal global variables                                                       */
uint32 Gpta_tiRefTog_u32;
uint32 Gpta_tiTempTog_u32;
uint32 Gpta_tiHtgTog_u32;
uint32 Gpta_tiClgTog_u32;
uint32 Gpta_tiSymLst_u32;
uint32 Gpta_tiUpdLst_u32;                     /* timestamp of last received update from PCP       */
uint8  Gpta_ctTimeTemp_u8;                    /* temperature time counter                         */
uint8  Gpta_ctTimeRef_u8;                     /* reference time counter                           */
boolean   Gpta_swNewTogData_b = FALSE;
boolean   Gpta_swToutEvt_b    = FALSE;

static rba_Gtm_Gpta_TogEval_Func_tst* Gpta_xMcsData_pst;

#if ( GPTA_TOGSEL_SC != FALSE )
uint8  Gpta_ctTogConSym_u8;
#endif

/**
 ***************************************************************************************************
 * Interface function of TOG evaluation.
 *
 * This function returns latest TOG values.
 *
 * \param          xRslt_ps  - pointer to the result structure
 * \param          tiTout_u8 - timeout value in [s]
 * \return         void
 ***************************************************************************************************
 */
void Gpta_GetTog (Gpta_TogResult_t* xRslt_ps, uint8 tiTout_u8)
{
    uint32         stTogTmp_u32 = 0;
    Std_ReturnType stRet = E_OK;
    uint8          numTim_u8;
    uint8          numTimCh_u8;
    // get TIM indices
    stRet |= rba_Gtm_GetTimIdx(rba_Gtm_Tim_Gpta_GetTog, &numTim_u8, &numTimCh_u8);

    // check stRet
    if (stRet == E_OK)
    {
        /* first, check for timeout                                                               */
        if ( ( ( Cpu_GetSysTimePart(TIM4) - Gpta_tiUpdLst_u32 ) > CPU_S_TO_TIM4TICKS(tiTout_u8) ) ||
             ( Gpta_swToutEvt_b != FALSE )
           )
        {
            /* return current line level and set timeout status bit                               */
            stTogTmp_u32 |= ((GTM.TIM[numTim_u8].CH[numTimCh_u8].CNTS >> 24u) & 0x1u);
            stTogTmp_u32 |= 1u << GPTA_TOG_TIMEOUT_POS;
            /* set internal timeout marker                                                        */
            Gpta_swToutEvt_b = TRUE;
        }
        else
        {
            /* copy received data                                                                 */
            Cpu_SuspendInt();
            xRslt_ps->tiTempTog_u32 = rba_Gtm_Tbu0Ticks2Us(Gpta_tiTempTog_u32);
            xRslt_ps->tiRefTog_u32  = rba_Gtm_Tbu0Ticks2Us(Gpta_tiRefTog_u32);
            xRslt_ps->tiHtgTog_u32  = rba_Gtm_Tbu0Ticks2Us(Gpta_tiHtgTog_u32);
            xRslt_ps->tiClgTog_u32  = rba_Gtm_Tbu0Ticks2Us(Gpta_tiClgTog_u32);
            Cpu_ResumeInt();
            /* set new data flag if new data has been provided by LLD                             */
            if ( Gpta_swNewTogData_b != FALSE )
            {
                stTogTmp_u32 |= 1u << GPTA_TOG_NEWDATA_POS;
                /* reset internal timeout marker                                                  */
                Gpta_swNewTogData_b  = FALSE;
            }
        }

    }
    else
    {
        stTogTmp_u32 |= 1u << GPTA_TOG_TIMEOUT_POS;
        stTogTmp_u32 |= 1u << GPTA_TOG_INITERR_POS;
    }

    /* return status info                                                                         */
    xRslt_ps->stTog_u16 = (uint16)stTogTmp_u32;
}

/**
 ***************************************************************************************************
 * Internal inline functions.
 *
 * These functions need to be defined before being used.
 *
 * \param          uint32
 * \return         void
 ***************************************************************************************************
 */
static inline void Gpta_TogEvalTiSym (uint32 tiSym)
#if ( GPTA_TOGSEL_SC != FALSE )
{
    uint32 tiDiff_u32;
    /* calculate difference between last symmetrical time with present time                       */
    tiDiff_u32 = Mfx_AbsDiff_s32s32_u32((sint32)Gpta_tiSymLst_u32, (sint32)tiSym);

    /* check if last symmetrical time was a reference time */
    if((rba_Gtm_Tbu0Ticks2Us(tiDiff_u32) > 500) &&  (Gpta_tiSymLst_u32 < tiSym ))
    {
        /* set reference couter to 4                                                              */
        Gpta_ctTimeRef_u8 = 4;
        /* set current reference time to current symmetric time                                   */
        Gpta_tiRefTog_u32 = tiSym;

    }
    else
    {
        if( rba_Gtm_Tbu0Ticks2Us(tiDiff_u32) <= 500  )
        {
            /* check if a reference or a temperature time has been captured                       */
            if ( (Gpta_ctTimeTemp_u8 != 0) || (Gpta_ctTimeRef_u8 != 0) )
            {
                 /*  if yes, check what exactly has been captured                                 */
                 if (Gpta_ctTimeRef_u8 >= 2)
                 {
                     /* set temperature couter to 4                                               */
                     Gpta_ctTimeTemp_u8 = 4;
                     /* set current temperature time to current symmetric time                    */
                     Gpta_tiTempTog_u32 = tiSym;
                 }
                 else
                 {
                     /* set reference couter to 4                                                 */
                    Gpta_ctTimeRef_u8 = 4;
                    /* set current reference time to current symmetric time                       */
                    Gpta_tiRefTog_u32 = tiSym;

                 }
            }
       }
       else
       {
            /* set temperature couter to 4                                                      */
           Gpta_ctTimeTemp_u8 = 4;
           /* set current temperature time to current symmetric time                            */
           Gpta_tiTempTog_u32 = tiSym;

       }
   }

    /* set last symmetric time to current symmetric time                                          */
    Gpta_tiSymLst_u32 = tiSym;
}
#else
{
    /* check if last symmetrical time was a reference time                                        */
    /* formula is [t(sym; n-1) / t(sym; n)] < 0,9                                                 */
    if ( Mfx_Div_s32s32_s16((sint32)(10ul * Gpta_tiSymLst_u32), (sint32)tiSym) < 9 )
    {
        /* set reference couter to 4                                                              */
        Gpta_ctTimeRef_u8 = 4;
        /* set current reference time to current symmetric time                                   */
        Gpta_tiRefTog_u32 = tiSym;
    }
    else
    {
        /* set temperature couter to 4                                                            */
        Gpta_ctTimeTemp_u8 = 4;
        /* set current temperature time to current symmetric time                                 */
        Gpta_tiTempTog_u32 = tiSym;
    }
    /* set last symmetric time to current symmetric time                                          */
    Gpta_tiSymLst_u32 = tiSym;
}
#endif

static inline __attribute__ ((always_inline)) void Gpta_TogCalcTiCool (uint32 tiLowTime)
{
    /* check if a reference or a temperature time has been captured                               */
    if ( (Gpta_ctTimeTemp_u8 != 0) || (Gpta_ctTimeRef_u8 != 0) )
    {
        /*  if yes, check what exactly has been captured                                          */
        if (Gpta_ctTimeRef_u8 > 2)
        {
            /* calculate cooling time based on reference time                                     */
            Gpta_tiClgTog_u32 = Gpta_tiRefTog_u32 + tiLowTime;
        }
        else
        {
            /* calculate cooling time based on temperature time                                   */
            Gpta_tiClgTog_u32 = Gpta_tiTempTog_u32 + tiLowTime;
        }
    }
    else
    {
        /* if not, cooling time == low time                                                       */
        Gpta_tiClgTog_u32 = tiLowTime;
    }
    /* set new data flag if a new cooling time has been calculated                                */
    Gpta_swNewTogData_b = TRUE;
    /* shift counters to the right                                                                */
    Gpta_ctTimeTemp_u8 = Gpta_ctTimeTemp_u8 >> 1;
    Gpta_ctTimeRef_u8  = Gpta_ctTimeRef_u8 >> 1;
}

/**
 ***************************************************************************************************
 * Evaluation of captured TOG high/low time durations.
 *
 * This function evaluates captured TOG high and low time durations.
 *
 * \param          void
 * \return         void
 ***************************************************************************************************
 */
void Gpta_TogEval (void)
{
    uint32 tiDiffCrnt_u32;
    static uint8 Gpta_ctTogSym = 0;
    Std_ReturnType stRet = E_OK;
    uint8          numMcs_u8;
    uint8          numMcsCh_u8;

    /* set update time stamp                                                                      */
    Gpta_tiUpdLst_u32 = Cpu_GetSysTimePart(TIM4);

    // get MCS indices
    stRet |= rba_Gtm_GetMcsIdx(rba_Gtm_Mcs_Gpta_TogEval, &numMcs_u8, &numMcsCh_u8);
    // fill MCS data pointer
    stRet |= rba_Gtm_GetPtrToMcsVars(rba_Gtm_Mcs_Gpta_TogEval, (void*)&Gpta_xMcsData_pst);

    // do nothing if MCS resolving fails
    if ( stRet == E_OK )
    {
        // clear NOTIFY bit
        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].IRQ_NOTIFY = 1 << RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_POS;

        // read the two measured times from MCS
        Gpta_tiTogHi_u32 = Gpta_xMcsData_pst->tiHiTimeTicks;
        Gpta_tiTogLo_u32 = Gpta_xMcsData_pst->tiLoTimeTicks;

        /* calculate difference between last captured high- and low pulse                             */
        tiDiffCrnt_u32 = Mfx_AbsDiff_s32s32_u32((sint32)Gpta_tiTogHi_u32, (sint32)Gpta_tiTogLo_u32);

        /* check if last captured pulses are symmetrical                                              */
        /* formula (4) is: |t(low) - t(high)| < 0,5 ms                                                */
        if ( rba_Gtm_Tbu0Ticks2Us(tiDiffCrnt_u32) <= 500 )
        {
            /* signal is symmetric, raise counter                                                     */
            Gpta_ctTogSym++;
#if ( GPTA_TOGSEL_SC != FALSE )
            Gpta_ctTogConSym_u8++;
#endif

            /* check if more than two symmetrical times follow each other                             */
            if ( Gpta_ctTogSym >= 2 )
            {
                /* set TOG heating time to current high time duration                                 */
                Gpta_tiHtgTog_u32 = Gpta_tiTogHi_u32;
                /* reset Gpta_ctTogSym                                                                */
                Gpta_ctTogSym = 0;
                /* calculate cooling time (Kuehlzeit)                                                  */
                Gpta_TogCalcTiCool(Gpta_tiTogLo_u32);
            }
            else
            {
                /* evaluate symmetric time                                                            */
                Gpta_TogEvalTiSym(Gpta_tiTogLo_u32 + Gpta_tiTogHi_u32);
            }

#if ( GPTA_TOGSEL_SC != FALSE )
            /* Check for three Consecutive symmetric pulses                                           */
            if (Gpta_ctTogConSym_u8 >= 0x03)
            {
                /* Freeze counter to avoid overflow */
                Gpta_ctTogConSym_u8 = 0x03;
                Gpta_ctTimeTemp_u8  = 0x00;
                Gpta_ctTimeRef_u8   = 0x00;
            }
            else
            {
                /* nothing */
            }
#endif
        }
        else
        {
            /* set TOG heating time to current high time duration                                     */
            Gpta_tiHtgTog_u32 = Gpta_tiTogHi_u32;
            /* reset Gpta_ctTogSym                                                                    */
            Gpta_ctTogSym = 0;
            /* calculate cooling time (Kuehlzeit)                                                     */
            Gpta_TogCalcTiCool(Gpta_tiTogLo_u32);
#if ( GPTA_TOGSEL_SC != FALSE )
            /* Clear Consecutive sym error */
            Gpta_ctTogConSym_u8 = 0;
#endif
        }
        /* release internal timeout flag, must be last action of this function!                       */
        CPU_SET_SEQUENCE_POINT();
        Gpta_swToutEvt_b = FALSE;

        // clear notification bit (required for JDP, optional for IFX)
        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].IRQ_NOTIFY = 0x1;
    }
}

/* GPTA_TOG_EVAL */
//#endif


/**
 ***************************************************************************************************
 * TOG evaluation initialisation function.
 *
 * Prepares all service request nodes for proper work.
 *
 * \param          void
 * \return         void
 ***************************************************************************************************
 */
void Gpta_Tog_Ini(void)
{
    Std_ReturnType stRet = E_OK;
    uint8          numTim_u8;
    uint8          numTimCh_u8;
    uint8          numMcs_u8;
    uint8          numMcsCh_u8;

    // get TIM indices
    stRet |= rba_Gtm_GetTimIdx(rba_Gtm_Tim_Gpta_GetTog, &numTim_u8, &numTimCh_u8);
    // get MCS indices
    stRet |= rba_Gtm_GetMcsIdx(rba_Gtm_Mcs_Gpta_TogEval, &numMcs_u8, &numMcsCh_u8);

    if ( stRet == E_OK )
    {
        // enable TIM channel (with enabled ARU routing)
        GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = 0xF16025;
        /* configure TOG hardware IRQ SRN                                                           */
        // TOG hardware SRN (GTC triggering PCP) is replaced by TIM-MCS connection which needs no SRN
        // clear notification bit first
        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].IRQ_NOTIFY = 1 << RBA_REG_GTM_MCSx_CHx_IRQ_NOTIFY_MCS_IRQ_POS;
        // enable MCS channel
        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL = 0x1;

        /* configure TOG software IRQ SRN                                                             */
        // MCS channel now triggers Gpta_TogEval just like PCP did previously
        // enable MCS channel interrupt to Gpta_TogEval()
        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].IRQ_EN = 1 << RBA_REG_GTM_MCSx_CHx_IRQ_EN_MCS_IRQ_EN_POS;
    }

#if ( GPTA_TOGSEL_SC != FALSE )
    Gpta_ctTimeTemp_u8 = 0x0;                    /* temperature time counter                      */
    Gpta_ctTimeRef_u8  = 0x0;
#endif
}

#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.1.2.0; 1     07.11.2013 GS72FE
 *   AR40.1.2.0
 * 
 * AR40.1.2.0; 0     25.10.2013 GS72FE
 *   AR40.1.2.0
 * 
 * AR40.1.0.0; 0     11.07.2013 WIP2FE
 *   release
 * 
 * AR40.0.6.0; 0     28.02.2013 WIP2FE
 *   P_AR40.0.6.0
 * 
 * AR40.0.5.0; 0     29.11.2012 GS72FE
 *   MCAL 0.5.0
 * 
 * AR40.0.4.0; 0     03.09.2012 GS72FE
 *   
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/


