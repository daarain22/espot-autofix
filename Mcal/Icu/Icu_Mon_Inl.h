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

#ifndef ICU_MON_INL_H
#define ICU_MON_INL_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

# ifndef PWM_H
#  ifndef ICU_H
#   error "pwm.h must be included before for MEDC17 legacy SW using Pwm_InMon() or icu.h must be included before for MDG1 SW using Icu_Rbxxx()"
#  endif
# endif

# include "Icu_Prv.h"
# include "rba_Gtm.h"
# include "rba_Gtm_Cfg_Prv.h"

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
typedef struct
{
    uint32      sumChk;                       /* check sum of all other elements (XOR)    */
    uint32      tiHighDur;                    /* last active pulse duration               */
    uint32      tiPer;                        /* period duration                          */
    uint8       stSig;                        /* signal status information                */
}   Icu_RbMonRslt_tst;

/**
 ***************************************************************************************************
 * Calculation of ASW signal id to Mcal Icu signal id.
 *
 * This macro renames ASW signal name like E_F_HFM into Mcal Icu name like IcuConf_IcuChannel_E_F_HFM.
 *
 * \param         uint    idx_shortname(iosigicu)
 * \return        uint    idx_icu(Mcal)
 ***************************************************************************************************
 */
# define Icu_RbMonCalcSigId(idx_shortname)    (IcuConf_IcuChannel_##idx_shortname)


/*
 ***************************************************************************************************
 * INL Section: include all inline functions of the atomic components which shall be exported
 ***************************************************************************************************
 */
LOCAL_INLINE void Icu_RbMonGtmGetSignalTimings ( Icu_ChannelType ChannelNumber_uo, Icu_RbMonRslt_tst* xResult_pst );

/**
 ***************************************************************************************************
 * Special monitoring interface for frequency input low level access
 *
 * This interface allows the monitoring relevant signals beeing sensed.
 *
 * \param         Icu_ChannelType ChannelNumber_uo
 * \param         Icu_RbMonRslt_t* xResult_pst
 * \return        -
 ***************************************************************************************************
 */
LOCAL_INLINE void Icu_RbMonGtmGetSignalTimings (Icu_ChannelType ChannelNumber_uo, Icu_RbMonRslt_tst* xResult_pst)
{
    uint32 tiPeriod_u32;         // local result for period
    uint32 tiPulseDur_u32;       // local result for highdur
    uint32 tiGpr1_u32=0;         // local storage for period time
    uint32 tiGpr0_u32=0;         // local storage for pulse time
    uint32 stCnts_u32;           // edge count ECNT and pulse shadow register
    uint32 stCnt_u32;            // actual duration of Icu signal
    uint32 stChannel_u32;        // signal status (newval, overflow) before reading capture values
    uint32 stNewVal_u32;         // new value detected
    uint32 stTimerOfl_u32;       // timer overflow detected
    uint16 ClockRes_u16;         // signal base clock [ns]
    uint8  stSignal_u8 = 0;      // signal state bitfield
    uint8  ctEdge_u8;            // edge counter, starts with rising 1
    uint8  GtmUnit_u8;           // Tim Unit
    uint8  GtmChannel_u8;        // Tim channel number
    const Icu_Prv_ChannelConfig_tst*      SignalTab_pcst;     // pointer to signal table, timing info
    const Icu_Prv_GtmChannelConfig_tst*   SignalTabGtm_pcst;  // pointer to signal table, Gtm info
    rba_Gtm_TimId_ten idChan_cen;

    // check status UnInit and valid Icu channel number
    if ( (Icu_UsedConfig_pcst != NULL_PTR)
         && (ChannelNumber_uo < Icu_UsedConfig_pcst->Icu_Cfg_NumberOfChannels_uo) )
    {
        // accessable only after Icu_Init()
        SignalTabGtm_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
        // get Gtm signal name from table
        idChan_cen = SignalTabGtm_pcst->Icu_Prv_GtmChanId_en;
    }
    else
    {
        // UnInit state, set idChan to invalid to skip following if condition
        SignalTabGtm_pcst = NULL_PTR;
        idChan_cen = RBA_GTM_TIM_INVALID_E;
    }

    // valid Gtm channel name ?
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        GtmUnit_u8    = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        GtmChannel_u8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid Gtm ressources (unused = 0xFF)
        if ((GtmUnit_u8 < RBA_GTM_NUM_TIM_MODULES) && (GtmChannel_u8 < RBA_GTM_NUM_TIM_CHANS))
        {
            // Read always GPR1 before GPR0, because GPR0 triggers read out acknowledge
            stChannel_u32 = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].IRQ_NOTIFY; // read status register
            tiGpr1_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].GPR1;       // read ECNT + Period
            tiGpr0_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].GPR0;       // read ECNT + Pulse
            stCnts_u32    = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].CNTS;       // read ECNT + Pulse shadow
            stCnt_u32     = GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].CNT & 0x00FFFFFF;        // read actual duration of Icu signal
            stNewVal_u32   = (stChannel_u32 & (1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS;
            stTimerOfl_u32 = (stChannel_u32 & (1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS)) >> RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS;
            // Do not interfere NewVal status (NONEWPERIOD) of default signal API
            // unless TimerOfl is set, because otherwise Monitoring will never get a valid value when called alone
            if ((stTimerOfl_u32 != 0) && (stNewVal_u32 != 0))
            {
                // reset TimerOfl and NewVal, even for default signal API
                GTM.TIM[GtmUnit_u8].CH[GtmChannel_u8].IRQ_NOTIFY =   ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                                                  + ((uint32)1 << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_CNTOFL_POS);
            }
            // get rid of ECNT from upper part
            tiPeriod_u32   = tiGpr1_u32 & 0x00FFFFFF;
            tiPulseDur_u32 = tiGpr0_u32 & 0x00FFFFFF;
            ctEdge_u8 = (uint8)((stCnts_u32 & 0xFF000000) >> RBA_REG_GTM_TIMx_CHy_CNTS_ECNT_POS);

            // check old TIM values, if still 0 there was no edge at all, CNT is not incrementing, OFL bit is not set.
            // For (period > register range) there are sporadic valid false values, check for period < pulse
            if (((tiPeriod_u32 == 0) && (tiPulseDur_u32 == 0)) || (tiPeriod_u32 < tiPulseDur_u32))
            {
                stSignal_u8 |= (uint8)(1 << ICU_MAX_PERIOD_VIOLATION_POS);
                // pinlevel represented by ECNT (DSL dependend)
            }

            SignalTab_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst)[ChannelNumber_uo];

            // check measured period value against configured MaxPeriod [ticks]
            // and for a missing signal check actual duration CNT against configured MaxPeriod
            if ( (SignalTab_pcst->Icu_MaxPeriod_u32 < tiPeriod_u32 )
              || (SignalTab_pcst->Icu_MaxPeriod_u32 < stCnt_u32) )
            {
                // max period violation happens normally without timer overflow
                stSignal_u8 |= (uint8)(1 << ICU_MAX_PERIOD_VIOLATION_POS);
            }

            if (stTimerOfl_u32)
            {
                // timer overflow means also max period violation
                stSignal_u8 |= (uint8)(1 << ICU_TIMEROVERFLOW_POS);
                stSignal_u8 |= (uint8)(1 << ICU_MAX_PERIOD_VIOLATION_POS);
            }

            // ecnt is updated in all 3 registers simultanously, no need for special algorithm
            // even without any edge event ECNT (0,1) represents pin state
            stSignal_u8 |= (uint8)((ctEdge_u8 & ICU_ECNT_RISINGEDGE_MASK) << ICU_PINSTATE_POS);

            if ( (stSignal_u8 & (uint8)(1 << ICU_MAX_PERIOD_VIOLATION_POS)) == 0)  // no ICU_MAX_PERIOD_VIOLATION ?
            {
                // even without error status there can be an incomplete measurement after ini
                // no period edge available ?
                if (tiPeriod_u32 == 0ul)
                {
                    // only (ini) pulse edge detected but tiPeriod_u32=0, set tiPulseDur_u32=0 also
                    tiPulseDur_u32 = 0;
                }
            }
            else
            {   // ICU_MAX_PERIOD_VIOLATION
                tiPeriod_u32   = 0;
                tiPulseDur_u32 = 0;
            }
            /**************************************************/
            /* writing data to output structure, ticks to us  */
            /**************************************************/
            ClockRes_u16 = SignalTabGtm_pcst->Icu_Prv_GtmClockRes_cu16;
            // time [us] = ticks * clockres [ns] / 1000
            // range 32bit [us] = 24bit [ticks] * 9bit [400] : check for values 0xFFFFFFFF / 400
            if ((ClockRes_u16 == (uint16)25) || (tiPeriod_u32 < (uint32)10737419))
            {
                tiPeriod_u32 = (tiPeriod_u32 * ClockRes_u16) / 1000;
                tiPulseDur_u32  = (tiPulseDur_u32  * ClockRes_u16) / 1000;
            }
            else
            {
                tiPeriod_u32 = (tiPeriod_u32/1000) * ClockRes_u16;
                tiPulseDur_u32  = (tiPulseDur_u32 /1000)  * ClockRes_u16;
            }
            /************************************/
            /* writing data to output structure */
            /************************************/
            xResult_pst->tiPer     = tiPeriod_u32;  /* period          */
            xResult_pst->tiHighDur = tiPulseDur_u32; /* pulse duration  */
            xResult_pst->stSig     = stSignal_u8;  /* status bitfield */
            xResult_pst->sumChk    = (tiPeriod_u32 ^ tiPulseDur_u32 ^ (uint32)stSignal_u8);
        }
        else
        {
            // unknown rba_Gtm identifier, shall never happen
            /************************************/
            /* writing data to output structure */
            /************************************/
            xResult_pst->tiPer     = 0;      // period  [ticks]
            xResult_pst->tiHighDur = 0;    // pulse duration [ticks]
            xResult_pst->stSig     = (uint8)( (1 << ICU_TIMEROVERFLOW_POS)
                                            | (1 << ICU_MAX_PERIOD_VIOLATION_POS) );
            xResult_pst->sumChk    = (0 ^ 0 ^ (uint32)stSignal_u8);
        }
    }
    else
    {
        // rba_Gtm identifier invalid
        /************************************/
        /* writing data to output structure */
        /************************************/
        xResult_pst->tiPer     = 0;      // period  [ticks]
        xResult_pst->tiHighDur = 0;    // pulse duration [ticks]
        xResult_pst->stSig     = (uint8)( (1 << ICU_TIMEROVERFLOW_POS)
                                        | (1 << ICU_MAX_PERIOD_VIOLATION_POS) );
        xResult_pst->sumChk    = (0 ^ 0 ^ (uint32)stSignal_u8);
    }
}

#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
