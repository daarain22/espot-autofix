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


//-----------------------------------------------------------------------------
//! \file Pwm_Irq.c
//! \brief Implementation of the AUTOSAR PWM driver interrupt functionality
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This file provides the interrupt
//! functionality related to the PWM.
//-----------------------------------------------------------------------------


//- Includes ------------------------------------------------------------------

// ARREF: AR 3.1 PWM075
// ARREF: AR 4.0 PWM075g
#include "Pwm.h"
#include "Pwm_Prv.h"



//- Macros --------------------------------------------------------------------
#define PWM_IRQ_DEBUG_ON 0

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define PWM_VENDOR_ID_IRQ_C   (6)   //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define PWM_AR_RELEASE_MAJOR_VERSION_IRQ_C      (4)   //!< AUTOSAR major version
#define PWM_AR_RELEASE_MINOR_VERSION_IRQ_C      (0)   //!< AUTOSAR minor version
#define PWM_AR_RELEASE_REVISION_VERSION_IRQ_C   (2)   //!< AUTOSAR revision version
//@}


//- File checks ---------------------------------------------------------------

// Module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: PWM029

#if (PWM_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and PWM header file
# if ((!defined(PWM_AR_RELEASE_MAJOR_VERSION)) || \
     (PWM_AR_RELEASE_MAJOR_VERSION_IRQ_C != PWM_AR_RELEASE_MAJOR_VERSION) || \
     (!defined(PWM_AR_RELEASE_MINOR_VERSION)) || \
     (PWM_AR_RELEASE_MINOR_VERSION_IRQ_C != PWM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR version numbers of Pwm.h undefined or numbers of Pwm_Irq.c and Pwm.h are different."
# endif
#endif // PWM_CFG_CHECK_AUTOSAR_VERSION


//- Typedefs ------------------------------------------------------------------



//- Variables -----------------------------------------------------------------
#define  PWM_START_SEC_VAR_FAST_CLEARED_16
#include PWM_MEMMAP_H
static volatile uint16 Pwm_Isr_cnt_u16;
#define  PWM_STOP_SEC_VAR_FAST_CLEARED_16
#include PWM_MEMMAP_H

#if (PWM_IRQ_DEBUG_ON > 0)

# define PWM_ISR_BUFSIZE  12

# define  PWM_START_SEC_VAR_FAST_CLEARED_32
# include PWM_MEMMAP_H
static uint32 Pwm_ISR_time[PWM_ISR_BUFSIZE]={0};
static uint32 Pwm_ISR_Systime_us[PWM_ISR_BUFSIZE]={0};
static uint32 Pwm_ISR_period_us[PWM_ISR_BUFSIZE]={0};
static uint32 Pwm_ISR_flags[PWM_ISR_BUFSIZE]={0};
static uint32 Pwm_ISR_stat[PWM_ISR_BUFSIZE]={0};
static uint32 Pwm_Isr_Cn0_Timestamp_u32;
static uint32 Pwm_ISR_max_delay=0;
static uint32 Pwm_ISR_max_delay_ns=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
//extern sint32 EpmHCrS_CnvAgCor( sint32 phiAbs, sint32 phiLimit );
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_ISR_TBU1cor=0;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_EpmNext720_u32=0xFFFFFFFF;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_GtmNextStartEdge_u32;
/* MISRA RULE 8.8 VIOLATION: external linkage, no declaration. For debugging only */
volatile uint32 Pwm_GtmNextPulseEdge_u32;
# define  PWM_STOP_SEC_VAR_FAST_CLEARED_32
# include PWM_MEMMAP_H

# define  PWM_START_SEC_VAR_FAST_CLEARED_16
# include PWM_MEMMAP_H
static uint16 Pwm_ISR_array_cnt=0;
# define  PWM_STOP_SEC_VAR_FAST_CLEARED_16
# include PWM_MEMMAP_H

# define  PWM_START_SEC_VAR_FAST_INIT_16
# include PWM_MEMMAP_H
static volatile uint16 Pwm_ISR_TrackingChannel=14;  // 3 = CJ950_1_100hz in BSW test environment, 14 = angle signal
# define  PWM_STOP_SEC_VAR_FAST_INIT_16
# include PWM_MEMMAP_H

# define  PWM_START_SEC_VAR_FAST_CLEARED_8
# include PWM_MEMMAP_H
static uint8 Pwm_ISR_Hi_cnt=0;
static uint8 Pwm_ISR_Lo_cnt=0;
# define  PWM_STOP_SEC_VAR_FAST_CLEARED_8
# include PWM_MEMMAP_H
#endif

//- Functions -----------------------------------------------------------------

#define  PWM_START_SEC_CODE_FAST
#include PWM_MEMMAP_H

void Pwm_Generic_Isr( Pwm_ChannelType ChannelNumber_uo )
{

    const Pwm_Prv_ChannelConfig_tst*    SignalTab_pcst;
    const Pwm_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Pwm_ChannelBufferType_tst*          SignalBuffer_pst;
    uint32                              Pwm_Irq_flags_u32=0;
#if (PWM_IRQ_DEBUG_ON > 0)
    uint32                              Pwm_Dummy_u32;
    Pwm_ChannelClassType                Pwm_Cfg_ChannelClassValue_cen;
    uint8                               GtmUnit_u8;
    uint8                               GtmChannel_u8;
#endif


    SignalTab_pcst    = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_Channels_cpcst)[ChannelNumber_uo];
    SignalTabGtm_pcst = &(Pwm_GtmUsedConfig_pcst->Pwm_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    SignalBuffer_pst  = &Pwm_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
    {
        (void)rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en,
                          RBA_GTM_TOM_CH_IRQ_NOTIFY,
                          &Pwm_Irq_flags_u32 );

#if (PWM_IRQ_DEBUG_ON > 0)
        (void)rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en,
                          RBA_GTM_TOM_CH_CN0,
                          &Pwm_Isr_Cn0_Timestamp_u32 );
#endif
    }
    else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
    {
        (void)rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en,
                           RBA_GTM_ATOM_CH_IRQ_NOTIFY,
                           &Pwm_Irq_flags_u32 );

#if (PWM_IRQ_DEBUG_ON > 0)
        (void)rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en,
                           RBA_GTM_ATOM_CH_CN0,
                           &Pwm_Isr_Cn0_Timestamp_u32 );
#endif
    }
    else
    {
        // not other Gtm cell possible
    }

    Pwm_Isr_cnt_u16++;

    if (Pwm_Irq_flags_u32 > 0u )  // Event happened on this channel to trigger an interrupt ?
    {

#if (PWM_IRQ_DEBUG_ON > 0)
        if ((ChannelNumber_uo == Pwm_ISR_TrackingChannel) || (Pwm_ISR_TrackingChannel == (uint16)255) )
        {
            uint32 Pwm_stat_flags_u32=0;

            Pwm_ISR_flags[Pwm_ISR_array_cnt] = Pwm_Irq_flags_u32;
            Pwm_ISR_time[Pwm_ISR_array_cnt] = Pwm_Isr_Cn0_Timestamp_u32;
            if (Pwm_Isr_Cn0_Timestamp_u32 > Pwm_ISR_max_delay)  // useful only for period edge
            {
                Pwm_ISR_max_delay = Pwm_Isr_Cn0_Timestamp_u32;
                Pwm_ISR_max_delay_ns = Pwm_ISR_max_delay * SignalTabGtm_pcst->Pwm_Prv_GtmClockRes_cu32;
            }

            Pwm_ISR_Systime_us[Pwm_ISR_array_cnt] = Mcu_Rb_GetSysTicks();
            Pwm_ISR_Systime_us[Pwm_ISR_array_cnt] = MCU_RB_TIM0TICKS_TO_US(Pwm_ISR_Systime_us[Pwm_ISR_array_cnt]);

            if(Pwm_ISR_array_cnt == 0)
            {
                Pwm_ISR_period_us[Pwm_ISR_array_cnt] = Pwm_ISR_Systime_us[Pwm_ISR_array_cnt]
                                                       - Pwm_ISR_Systime_us[PWM_ISR_BUFSIZE-1];
            }
            else
            {
                Pwm_ISR_period_us[Pwm_ISR_array_cnt] = Pwm_ISR_Systime_us[Pwm_ISR_array_cnt]
                                                       - Pwm_ISR_Systime_us[Pwm_ISR_array_cnt-1];
            }

            if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
            {
                rba_Gtm_GetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en,
                                  RBA_GTM_TOM_CH_STAT,
                                  &Pwm_stat_flags_u32 );
            }
            else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
            {
                rba_Gtm_GetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en,
                                   RBA_GTM_ATOM_CH_STAT,
                                   &Pwm_stat_flags_u32 );
            }
            else
            {
                // not other Gtm cell possible
            }

            Pwm_ISR_stat[Pwm_ISR_array_cnt] = Pwm_stat_flags_u32;
            if ((Pwm_stat_flags_u32 & 0x1) > 0)  //pinlevel
            {
                Pwm_ISR_Hi_cnt++;
            }
            else
            {
                Pwm_ISR_Lo_cnt++;
            }


            Pwm_ISR_array_cnt++;
            if(Pwm_ISR_array_cnt > (PWM_ISR_BUFSIZE-1))
            {
                Pwm_ISR_array_cnt = 0;
            }
        }
#endif // DEBUG ON

#if (PWM_CFG_NOTIFICATION_SUPPORTED == STD_ON)
        if ( (SignalBuffer_pst->NotificationEnable) )
        {
            // callback function
            if (SignalTab_pcst->Pwm_Cfg_ChannelNotification_cpfct != NULL_PTR)
            {
                SignalTab_pcst->Pwm_Cfg_ChannelNotification_cpfct();
            }
        }
#endif // PWM_CFG_NOTIFICATION_SUPPORTED

        if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_TOM)
        {
            (void)rba_Gtm_SetTomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_TomId_en, RBA_GTM_TOM_CH_IRQ_NOTIFY, Pwm_Irq_flags_u32 );
        }
        else if (SignalTabGtm_pcst->Pwm_Cfg_TimerFeature_cen == GTM_ATOM)
        {
#if (PWM_IRQ_DEBUG_ON > 0)
            if (rba_Gtm_GetAtomIdx(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en, &GtmUnit_u8, &GtmChannel_u8) != E_NOT_OK)
            {
                Pwm_Cfg_ChannelClassValue_cen = SignalTab_pcst->Pwm_Cfg_ChannelClassValue_cen;

                // angle signal for test purpose only
                if (Pwm_Cfg_ChannelClassValue_cen == PWM_RB_PERIOD_ANGLE)
                {
                    // Setup next angle period (CM0, CM1 compare values)
                    //uint32 Pwm_GtmNextStartEdge_u32;
                    //uint32 Pwm_GtmNextPulseEdge_u32;

                    if (1 /*no period change*/)
                    {
                        Pwm_GtmNextStartEdge_u32 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 + SignalBuffer_pst->period;
                        Pwm_GtmNextPulseEdge_u32 = Pwm_GtmNextStartEdge_u32 + SignalBuffer_pst->pulse;

                        // correction necessary to avoid 720 degree mismatch
                        // condition: new start edge is within 0 degree--period interval
                        // condition: startedge < 720 degree but next pulse edge is within 0 degree--period interval
                        if ( (((Pwm_GtmNextStartEdge_u32 - Pwm_EpmNext720_u32) & 0xFFFFFF) < SignalBuffer_pst->period)
                          || (((Pwm_GtmNextPulseEdge_u32 - Pwm_EpmNext720_u32) & 0xFFFFFF) < SignalBuffer_pst->period) )
                        {
                            Pwm_ISR_TBU1cor = Pwm_GtmNextStartEdge_u32 - Pwm_EpmNext720_u32;
                            Pwm_GtmNextStartEdge_u32 = Pwm_EpmNext720_u32; //
                            Pwm_GtmNextPulseEdge_u32 = Pwm_EpmNext720_u32 + SignalBuffer_pst->pulse;
                            // A new calculation does not work, because it is still the very next 720 degree edge,
                            // but we need the next 720 degree after NextStartEdge.
                            //Pwm_EpmNext720_u32 = (uint32)EpmHCrS_CnvAgCor(0x1000000L, (0x7fffffffl));
                            Pwm_EpmNext720_u32 += 0x8000u;   // do it simple, re-sync will need to calculate matching 720 degree
                        }
                        Pwm_Dummy_u32 = GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].SR0; // dummy read to enable next compare
                        (void)Pwm_Dummy_u32;
                        GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM0 = Pwm_GtmNextStartEdge_u32;  // write start edge
                        GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CM1 = Pwm_GtmNextPulseEdge_u32;  // write pulse edge
                        GTM.ATOM[GtmUnit_u8].CH[GtmChannel_u8].CTRL += 0x10000u;                 // WR_REQ = 1
                    }
                    else
                    {
                        // TODO: what about immediate change or period change ?!
                    }
                }
            }
#endif
            // clear CCUTxTC
            (void)rba_Gtm_SetAtomReg(SignalTabGtm_pcst->Pwm_Prv_GtmChanId_cun.Pwm_Prv_AtomId_en,
                               RBA_GTM_ATOM_CH_IRQ_NOTIFY,
                               Pwm_Irq_flags_u32 );
        }
        else
        {
            // not possible
        }

    }
}

#define  PWM_STOP_SEC_CODE_FAST
#include PWM_MEMMAP_H

//-------------------- End of Code -------------------------------------------



//-------------------- End of File -------------------------------------------

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
