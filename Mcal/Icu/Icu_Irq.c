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
//! \file Icu_Irq.c
//! \brief Implementation of the AUTOSAR ICU driver interrupt functionality
//!
//! \par Module Description
//! The ICU driver provides functions for initialization and control of the
//! microcontroller internal ICU (Pulse Width Modulation) stage. The ICU module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This file provides the interrupt
//! functionality related to the ICU.
//-----------------------------------------------------------------------------


//- Includes ------------------------------------------------------------------

// ARREF: AR 3.1 ICU075
// ARREF: AR 4.0 ICU075g
#include "Icu.h"
#include "Icu_Prv.h"

//- Macros --------------------------------------------------------------------
#define ICU_IRQ_DEBUG_ON 0

//! @name AUTOSAR IDs
//! ARREF: BSW00374, BSW00379
#define ICU_VENDOR_ID_IRQ_C   (6)   //!< AUTOSAR vendor ID
//@}

//! @name AUTOSAR version 4.02
//! ARREF: BSW00318
//@{
#define ICU_AR_RELEASE_MAJOR_VERSION_IRQ_C      (4)   //!< AUTOSAR major version
#define ICU_AR_RELEASE_MINOR_VERSION_IRQ_C      (0)   //!< AUTOSAR minor version
#define ICU_AR_RELEASE_REVISION_VERSION_IRQ_C   (2)   //!< AUTOSAR revision version
//@}


//- File checks ---------------------------------------------------------------

// Module checks to avoid integraton of incompatible files
// ARREF: BSW003, BSW004
// ARREF: ICU029

#if (ICU_CFG_CHECK_AUTOSAR_VERSION == STD_ON)
    // Check this file and ICU header file
# if ((!defined(ICU_AR_RELEASE_MAJOR_VERSION_CFG_H)) || \
         (ICU_AR_RELEASE_MAJOR_VERSION_IRQ_C != ICU_AR_RELEASE_MAJOR_VERSION_CFG_H) || \
         (!defined(ICU_AR_RELEASE_MINOR_VERSION_CFG_H)) || \
         (ICU_AR_RELEASE_MINOR_VERSION_IRQ_C != ICU_AR_RELEASE_MINOR_VERSION_CFG_H))
# error "AUTOSAR version numbers of Icu.h undefined or numbers of Icu_Irq.c and Icu.h are different."
# endif
#endif // ICU_CFG_CHECK_AUTOSAR_VERSION


//- Typedefs ------------------------------------------------------------------



//- Variables -----------------------------------------------------------------
#define  ICU_START_SEC_VAR_FAST_CLEARED_16
#include ICU_MEMMAP_H
static volatile uint16 Icu_Isr_cnt_u16;
#define  ICU_STOP_SEC_VAR_FAST_CLEARED_16
#include ICU_MEMMAP_H

#define  ICU_START_SEC_VAR_FAST_CLEARED_32
#include ICU_MEMMAP_H
static uint32 Icu_Isr_Gpr0_Timestamp_u32;
#define  ICU_STOP_SEC_VAR_FAST_CLEARED_32
#include ICU_MEMMAP_H

#if (ICU_IRQ_DEBUG_ON > 0)

# define ICU_MOK_BUFSIZE  12

# define  ICU_START_SEC_VAR_FAST_CLEARED_32
# include ICU_MEMMAP_H
static uint32 Icu_Isr_Gpr1_Timestamp_u32;
static uint32 Icu_ISR_ecntGpr0[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_ecntGpr1[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_Gpr0[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_Gpr1[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_time[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_diffecnt[ICU_MOK_BUFSIZE]={0};
static uint32 Icu_ISR_diffGpr[ICU_MOK_BUFSIZE]={0};
# define  ICU_STOP_SEC_VAR_FAST_CLEARED_32
# include ICU_MEMMAP_H

# define  ICU_START_SEC_VAR_FAST_CLEARED_16
# include ICU_MEMMAP_H
static uint16 Icu_ISR_array_cnt=0;
# define  ICU_STOP_SEC_VAR_FAST_CLEARED_16
# include ICU_MEMMAP_H

# define  ICU_START_SEC_VAR_FAST_INIT_16
# include ICU_MEMMAP_H
static uint16 Icu_ISR_TrackingChannel=3;  // E_F_OST in BSW test environment
# define  ICU_STOP_SEC_VAR_FAST_INIT_16
# include ICU_MEMMAP_H

#endif

//- Functions -----------------------------------------------------------------

#define  ICU_START_SEC_CODE_FAST
#include ICU_MEMMAP_H

void Icu_Generic_Isr( Icu_ChannelType ChannelNumber_uo )
{

    const Icu_Prv_ChannelConfig_tst*    SignalTab_pcst;
    const Icu_Prv_GtmChannelConfig_tst* SignalTabGtm_pcst;
    Icu_ChannelBufferType_tst*          SignalBuffer_pst;

    SignalTab_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_Channels_cpcst)[ChannelNumber_uo];
    SignalTabGtm_pcst = &(Icu_UsedConfig_pcst->Icu_Cfg_GtmChannel_cpcst)[ChannelNumber_uo];
    SignalBuffer_pst  = &Icu_PBcfg_ChannelBuffer_ast[ChannelNumber_uo];    // get buffer structure from global array

    switch (SignalTab_pcst->Icu_Cfg_MeasurementMode_cen){
        case ICU_MODE_TIMESTAMP:
#if (ICU_IRQ_DEBUG_ON > 0)
            (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_GPR1, &Icu_Isr_Gpr1_Timestamp_u32 );
#endif
            (void)rba_Gtm_GetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_GPR0, &Icu_Isr_Gpr0_Timestamp_u32 );
            //
            SignalBuffer_pst->BufferPtr[SignalBuffer_pst->MeasurementIndex] = Icu_Isr_Gpr0_Timestamp_u32 & 0x00FFFFFFuL;

            SignalBuffer_pst->MeasurementIndex++;
            if (SignalBuffer_pst->MeasurementIndex == SignalBuffer_pst->BufferSize)
            {
                if (SignalTab_pcst->Icu_Cfg_TimestampMeasurement_pcst->Icu_Cfg_TimestampBuffer_en == ICU_CIRCULAR_BUFFER)
                {
                    SignalBuffer_pst->MeasurementIndex = 0; //
                }
                else
                {
                    SignalBuffer_pst->MeasurementEnable = FALSE;
                    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_EN, 0x0 ); // disable NEWVAL IRQ
                }
            }

            // Treat NotifyInterval not as one time compare value,
            // after each NotifyInterval numbers of new values activate Notification
            // TODO: works only for buffer sizes = x * NotifyInterval at the moment
            // example: notification every 3rd value means buffersize = 3,6,9,...
            if ( ((SignalBuffer_pst->MeasurementIndex % SignalBuffer_pst->NotifyInterval) == 0)
                    && (SignalBuffer_pst->NotificationEnable) )
            {
                // callback function
                if (SignalTab_pcst->Icu_Cfg_TimestampMeasurement_pcst->Icu_Cfg_TimestampNotification_pfct != NULL_PTR)
                {
                    SignalTab_pcst->Icu_Cfg_TimestampMeasurement_pcst->Icu_Cfg_TimestampNotification_pfct();
                }
            }
            break;
        default:
            break;
    }

    Icu_Isr_cnt_u16++;
    (void)rba_Gtm_SetTimReg(SignalTabGtm_pcst->Icu_Prv_GtmChanId_en, RBA_GTM_TIM_CH_IRQ_NOTIFY, 0x1 ); // clear NEWVAL

#if (ICU_IRQ_DEBUG_ON > 0)
    if ((ChannelNumber_uo == Icu_ISR_TrackingChannel) || (Icu_ISR_TrackingChannel == (uint16)255) )
    {
        Icu_ISR_ecntGpr0[Icu_ISR_array_cnt] = (Icu_Isr_Gpr0_Timestamp_u32 & 0xFF000000) >> RBA_REG_GTM_TIMx_CHy_GPR0_ECNT_POS;
        Icu_ISR_ecntGpr1[Icu_ISR_array_cnt] = (Icu_Isr_Gpr1_Timestamp_u32 & 0xFF000000) >> RBA_REG_GTM_TIMx_CHy_GPR1_ECNT_POS;
        Icu_ISR_Gpr1[Icu_ISR_array_cnt] = Icu_Isr_Gpr1_Timestamp_u32 & 0x00FFFFFF;
        Icu_ISR_Gpr0[Icu_ISR_array_cnt] = Icu_Isr_Gpr0_Timestamp_u32 & 0x00FFFFFF;
        Icu_ISR_diffecnt[Icu_ISR_array_cnt] = Icu_ISR_ecntGpr0[Icu_ISR_array_cnt] - Icu_ISR_ecntGpr1[Icu_ISR_array_cnt];
        Icu_ISR_diffGpr[Icu_ISR_array_cnt] = Icu_ISR_Gpr0[Icu_ISR_array_cnt] - Icu_ISR_Gpr1[Icu_ISR_array_cnt];
        if(Icu_ISR_array_cnt == 0)
        {
            Icu_ISR_time[Icu_ISR_array_cnt] = (Icu_ISR_Gpr0[Icu_ISR_array_cnt] - Icu_ISR_Gpr0[ICU_MOK_BUFSIZE-1]) & 0xFFFFFF;
        }
        else
        {
            Icu_ISR_time[Icu_ISR_array_cnt] = (Icu_ISR_Gpr0[Icu_ISR_array_cnt] - Icu_ISR_Gpr0[Icu_ISR_array_cnt-1]) & 0xFFFFFF;
        }

        if (Icu_ISR_time[Icu_ISR_array_cnt] > 1110000)
        {
            if (Icu_ISR_TrackingChannel == 222)
            {
                Icu_ISR_TrackingChannel++;
            }
        }

        Icu_ISR_array_cnt++;
        if(Icu_ISR_array_cnt > (ICU_MOK_BUFSIZE-1))
        {
            Icu_ISR_array_cnt = 0;
        }
    }
#endif
}

#define  ICU_STOP_SEC_CODE_FAST
#include ICU_MEMMAP_H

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
