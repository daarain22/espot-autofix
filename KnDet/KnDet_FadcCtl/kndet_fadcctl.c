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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/


/**
 ***************************************************************************************************
 * \moduledescription
 * Function for the API for dynamically controlling DS-converter for knock detection
 *
 * function for setting peripheral DS at measurment window end for next measurement window demands
 * \scope  INTERN
 ***************************************************************************************************
 */
/* History for reference - module name changed from KnDet_FadcCtl
 */

/*
 ***************************************************************************************************
 * change description:
 *
 *02.10.12 DGS-EC/ESG3 Kluth:
 *Support of DS-ADC IFX Dev3 based on BSW Support Delivery 09/2012
 ***************************************************************************************************
 */



/*
 ***************************************************************************************************
 * Includes (import needed interfaces)
 ***************************************************************************************************
 */
#include "common.h"
#include "Std_Types.h"  /*include Standard Types for BSW*/
#include "Mcu.h" /*include machine types*/
#include "rba_gtm.h" /*include BSW-header for GTM*/
#include "rba_dma.h" /*include BSW-header for DMA*/
#include "KnDet_conf.d" /*kndet system constants*/

#include "kndet_fadcctl.h" /*prototyp definition*/
#include "kndet_pubconf.h" /*project specific configuration*/




/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

static boolean KnDet_flgAdInvldIni;
#if NRADCKNKSIG_SC>1

#ifdef KNDET_WA_JDP_GATE  /*workaround JDP cut1for SDADC FIFO overrun*/
    static uint32 KnDet_DMA_Enable;
#endif

static boolean KnDet_flgAdInvldISR;

static rba_Dma_Id_ten KnDet_NrDMAChnConf;
rba_AdcDs_Cfg_UnitNumber_ten KnDet_NrDsChnEval;
rba_AdcDs_Cfg_UnitNumber_ten KnDet_NrDsChnConf;
rba_Dma_Id_ten KnDet_NrDMAChnEval;
static const rba_AdcDs_Cfg_UnitNumber_ten KnDet_DsChn_Arr[NRADCKNKSIG_SC]=
        {
                rba_AdcDs_KnDet_AdcDs_Chn1,
                rba_AdcDs_KnDet_AdcDs_Chn2,
                #if NRADCKNKSIG_SC>2
                rba_AdcDs_KnDet_AdcDs_Chn3,
                #endif
                #if NRADCKNKSIG_SC>3
                rba_AdcDs_KnDet_AdcDs_Chn4,
                #endif
        };
static const rba_Dma_Id_ten KnDet_DMAChn_Arr[NRADCKNKSIG_SC]=
         {
                 rba_Dma_KnDet_Dma_Chn1,
                 rba_Dma_KnDet_Dma_Chn2,
                 #if NRADCKNKSIG_SC>2
                 rba_Dma_KnDet_Dma_Chn3,
                 #endif
                 #if NRADCKNKSIG_SC>3
                 rba_Dma_KnDet_Dma_Chn4,
                 #endif
         };
static const uint8 KnDet_NrSensDsChn_Arr[NRKNKSNSRMAX_SC]=
        {
                    KNDET_NUMDSCHNTOKNKSENS1,
            #if NRKNKSNSRMAX_SC>1
                    KNDET_NUMDSCHNTOKNKSENS2,
            #endif
            #if NRKNKSNSRMAX_SC>2
                    KNDET_NUMDSCHNTOKNKSENS3,
            #endif
            #if NRKNKSNSRMAX_SC>3
                    KNDET_NUMDSCHNTOKNKSENS4,
            #endif

           };
#endif


/*makros*/

/*
 *******************************************************h********************************************
 * Type definitions
 ***************************************************************************************************
 */
static const uint8 KnDet_NrSensPort_Arr[NRKNKSNSRMAX_SC]=
{
        SY_KS1,
#if NRKNKSNSRMAX_SC>1
        SY_KS2,
#endif
#if NRKNKSNSRMAX_SC>2
        SY_KS3,
#endif
#if NRKNKSNSRMAX_SC>3
        SY_KS4,
#endif
};

/*
 ***************************************************************************************************
 * Variables (declaration of public variables)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Function declarations - static (hidden)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Function definitions - global
 ***************************************************************************************************
 */


sint8 KnDet_AdcSet(uint8 sensor, uint8 enInput, uint8 gain)
{
    sint8 temp;
    sint32 temp_polarity;

    rba_AdcDs_MuxChannel_ten muxChannel_en;
    rba_AdcDs_InputSignal_ten inputSignal_en;
    rba_AdcDs_Gain_ten gain_en;
    uint8 channel;

    channel=KnDet_NrSensPort_Arr[sensor];
#if NRADCKNKSIG_SC > 1
    KnDet_flgAdInvldISR=FALSE;
    /*set ds channel for configuration*/
    KnDet_NrDsChnConf = KnDet_DsChn_Arr[KnDet_NrSensDsChn_Arr[sensor]];
    /*Set DMA Destination Adress and activate correct DMA channel*/
    KnDet_ActivateDMAChn(KnDet_DMAChn_Arr[KnDet_NrSensDsChn_Arr[sensor]]);
#else
#ifdef KNDET_WA_JDP_GATE  /*workaround JDP cut1for SDADC FIFO overrun*/
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn1));
#endif
#endif

    /*Stop Ds-converter*/
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_DisableUnit(KNDET_DSCHN_SELECTION_CONF));
    /*switch single ende differtiell input and mux channal*/
    /*new interface for JDP and further BSW-Versions*/

    if (enInput == 1)
    {
        inputSignal_en = RBA_ADCDS_SINGLE_ENDED_SIGNAL_NEG;
        if (channel == 1)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_3;
        }
        else if (channel == 2)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_5;
        }
        else if (channel == 3)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_7;
        }
        else
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_1;
        }

    }
    else
    {
        if (enInput == 2)
        {
            inputSignal_en = RBA_ADCDS_SINGLE_ENDED_SIGNAL_POS;
        }
        else
        {
            inputSignal_en = RBA_ADCDS_DIFFERENTIAL_SIGNAL;
        }
        if (channel == 1)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_2;
        }
        else if (channel == 2)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_4;
        }
        else if (channel == 3)
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_6;
        }
        else
        {
            muxChannel_en = RBA_ADCDS_CHANNEL_0;
        }
    }
    /*input, mux configuration*/


    /*1. switch input configuration*/
    /*return value shows, if call vaues in allwoed range, BSW makros are used, therfore not necessary*/
#if (MCU_RB_MACHINE_FAM ==MCU_RB_IFX_UC1) /*use 2.2 V for IFX*/
    PARAM_UNUSED(rba_AdcDs_SetInputSignal(KNDET_DSCHN_SELECTION_CONF, inputSignal_en,
            RBA_ADCDS_REFERENCE_VCM_2V0));
#else                   /*use 2.5 V for JDP*/
    PARAM_UNUSED(rba_AdcDs_SetInputSignal(KNDET_DSCHN_SELECTION_CONF, inputSignal_en,
            RBA_ADCDS_REFERENCE_VCM));
#endif
    /*2. set mux, but ignore return value, caused by BSW, in case of DS wo mux BSW delivers a non i.o*/
    /*return value shows, if call vaues in allwoed range, BSW makros are used, therfore not necessary*/
    PARAM_UNUSED(rba_AdcDs_SetMuxChannel(KNDET_DSCHN_SELECTION_CONF, muxChannel_en));

    /*check polarity of input signal*/
    temp_polarity = rba_AdcDs_GetDifferentialSignalPolarity(KNDET_DSCHN_SELECTION_CONF);

    /* set gain*/
    if (gain == 1)
    {
        gain_en = RBA_ADCDS_GAIN_2;
    }
    else if (gain == 2)
    {
        gain_en = RBA_ADCDS_GAIN_4;
    }
    else if (gain == 3)
    {
        gain_en = RBA_ADCDS_GAIN_8;
    }
    else if (gain == 4)
    {
        gain_en = RBA_ADCDS_GAIN_16;
    }
    else
    {
        gain_en = RBA_ADCDS_GAIN_1;
    }
    /*return value shows, if call vaues in allwoed range, BSW makros are used, therfore not necessary*/
    PARAM_UNUSED(rba_AdcDs_SetGain(KNDET_DSCHN_SELECTION_CONF, gain_en));

    /*start DS converter*/
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_EnableUnit(KNDET_DSCHN_SELECTION_CONF));
    /*calculation of return value*/
#if (NRADCKNKSIG_SC> 1)
    if ((KnDet_flgAdInvldISR==TRUE)||(KnDet_flgAdInvldIni==TRUE))
    {
        temp = 2;
    }
    else
#elif defined(KNDET_WA_JDP_GATE)
    if (KnDet_flgAdInvldIni==TRUE)
    {
        temp = 2;
    }
    else
#endif
    if (temp_polarity == -1)
    {
        temp = -1;
    }
    else
    {
        temp = 1;
    }
    return temp;
}

/*Enable DS converter*/
void KnDet_EnaAdc(void)
{

    #ifdef KNDET_WA_JDP_GATE  /*workaround JDP cut1for SDADC FIFO overrun*/
    uint8 TimUnit_u8;
    uint8 TimChannel_u8;
    if(rba_Gtm_GetTimIdx(rba_Gtm_Tim_KnDet_Tim_WA, &TimUnit_u8, &TimChannel_u8) == E_OK)
    {
        /*return value not necessray: ensured by call of rba_Gtm_GetTimIdx, that channel exits */
        PARAM_UNUSED(rba_Gtm_SetTimReg(rba_Gtm_Tim_KnDet_Tim_WA, RBA_GTM_TIM_CH_IRQ_EN, 0x1));
        PARAM_UNUSED(rba_Gtm_SetTimReg(rba_Gtm_Tim_KnDet_Tim_WA, RBA_GTM_TIM_CH_CTRL, 0x2005));
    }
    else
    {
        KnDet_flgAdInvldIni = TRUE;
    }

#ifndef KNDET_WA_JDP_GTM14
	GTM.TIMx_AUX_IN_SRC[TimUnit_u8] |= (uint32)(0x1<<TimChannel_u8);
	GTM.TIM[TimUnit_u8].GC.IN_SRC = (uint32)(0x6<<(TimChannel_u8*4));
#endif
    if(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn1) == E_NOT_OK)
    {
        KnDet_flgAdInvldIni = TRUE;
    }
    #endif


    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_EnableUnit(rba_AdcDs_KnDet_AdcDs_Chn1));
#if NRADCKNKSIG_SC > 1
    if(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn1)==E_NOT_OK)
    {
       KnDet_flgAdInvldIni = TRUE;
    }
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_EnableUnit(rba_AdcDs_KnDet_AdcDs_Chn2));
    if(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn2)==E_NOT_OK)
    {
       KnDet_flgAdInvldIni = TRUE;
    }
    KnDet_NrDMAChnConf=rba_Dma_KnDet_Dma_Chn1;
    KnDet_NrDMAChnEval=rba_Dma_KnDet_Dma_Chn1;
    KnDet_NrDsChnEval=rba_AdcDs_KnDet_AdcDs_Chn1;
    KnDet_NrDsChnConf=rba_AdcDs_KnDet_AdcDs_Chn1;
#endif
#if NRADCKNKSIG_SC > 2
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_EnableUnit(rba_AdcDs_KnDet_AdcDs_Chn3));
    if(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn3)==E_NOT_OK)
    {
       KnDet_flgAdInvldIni = TRUE;
    }
#endif
#if NRADCKNKSIG_SC > 3
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_EnableUnit(rba_AdcDs_KnDet_AdcDs_Chn4));
    if(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn4)==E_NOT_OK)
    {
       KnDet_flgAdInvldIni = TRUE;
    }
#endif
}

/*start new DMA cylce after reset or initialization*/
void KnDet_StrtNewCyc(void)
{
    /*return value shows if DMA is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_StartNewCycle(rba_AdcDs_KnDet_AdcDs_Chn1));
#ifdef KNDET_WA_JDP_GATE  /*workaround JDP cut1for SDADC FIFO overrun*/
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn1));
#endif

#if NRADCKNKSIG_SC > 1
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn1));
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_StartNewCycle(rba_AdcDs_KnDet_AdcDs_Chn2));
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn2));
#endif
#if NRADCKNKSIG_SC > 2
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_StartNewCycle(rba_AdcDs_KnDet_AdcDs_Chn3));
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn3));
#endif
#if NRADCKNKSIG_SC > 3
    /*return value shows if modulator is enabled before or not, therfore not used*/
    PARAM_UNUSED(rba_AdcDs_StartNewCycle(rba_AdcDs_KnDet_AdcDs_Chn4));
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(rba_Dma_KnDet_Dma_Chn4));
#endif
}

/*calculate delay time of DS-Converter*/
 uint32 KnDet_GetGateTiExtn(void)
{
    uint32 temp;

    temp = (rba_AdcDs_GetOutputSettlingDelay(rba_AdcDs_KnDet_AdcDs_Chn1)) / 1000;
    return temp;
}

 /*calulate number of delayed values of the DS converter*/
 uint16  KnDet_GetNrValDly(void)
 {
     uint32 temp;
     /* IGNORE RULE 2834: rba_AdcDs_GetOutputSampleTime will only be zero in case of wrong  configuration*/
     temp = (rba_AdcDs_GetOutputSettlingDelay(rba_AdcDs_KnDet_AdcDs_Chn1))/ rba_AdcDs_GetOutputSampleTime(rba_AdcDs_KnDet_AdcDs_Chn1);
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
     temp = temp +1;
#endif

     return (uint16) temp;
 }

 /*Get gain correction factor of DS converter*/
 uint32 KnDet_GetGainCorrnFac(void)
 {
     return rba_AdcDs_GetGainCorrectionFactor(KNDET_DSCHN_SELECTION_EVAL);
 }

 /*Get offset correction factor of DS converter*/
  sint32 KnDet_GetOffsCorrnFac(void)
  {
      return rba_AdcDs_GetOffsetCorrection(KNDET_DSCHN_SELECTION_EVAL);
  }

#if NRADCKNKSIG_SC > 1
void KnDet_ActivateDMAChn(rba_Dma_Id_ten KnDet_newDMAChn)
{
    uint8 dmaUnitget_u8;
    uint8 dmaChannelget_u8;
    uint8 dmaUnitset_u8;
    uint8 dmaChannelset_u8;
    uint32 pointerIndex_u32;

    /*disable currently used DMA channel*/
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_DsblCh(KnDet_NrDMAChnConf));
    /*Get DMA destination adress from current DMA channel and
     set destination adress of next DMA channel*/

    /* Get DMA destination adress.*/
    if (rba_Dma_GetIdx(KnDet_NrDMAChnConf, &dmaUnitget_u8, &dmaChannelget_u8) == E_OK)
    {
        /* QAC: Suppress WARNING: <=4=(306) [I] Cast between a pointer to object and an integral type. MISRA-C:2004 Rule 11.3*/
        /* QAC: Reason: DMA address must be converted for correct offset calculation.*/
        /* PRQA S 306 L_rba_AdcDsIfx_GetWritePointerOffset*/
        /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted for correct offset calculation. */
    #if (MCU_RB_MACHINE_FAM ==MCU_RB_IFX_UC1)
         #if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
            pointerIndex_u32 = (uint32)((rba_AdcDs_AdcValue_tuo*)DMA.SB[dmaUnitget_u8].CH[dmaChannelget_u8].DADR);
         #else
            pointerIndex_u32 = (uint32)((rba_AdcDs_AdcValue_tuo*)DMA.CH[dmaChannelget_u8].DADR);
            (void)dmaUnitget_u8;  /* DMA unit not used*/
        #endif
    #endif
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        pointerIndex_u32 = (uint32)((rba_AdcDs_AdcValue_tuo*)eDMA[dmaUnitget_u8].TCD[dmaChannelget_u8].DADDR);
#endif
    }
    else
    {
        KnDet_flgAdInvldISR=TRUE;
    }
    KnDet_NrDMAChnConf=KnDet_newDMAChn;
    /* Set DMA destination adress.*/

    if ((rba_Dma_GetIdx(KnDet_NrDMAChnConf, &dmaUnitset_u8, &dmaChannelset_u8) == E_OK) && (KnDet_flgAdInvldISR==FALSE))
    {
        /* QAC: Suppress WARNING: <=4=(306) [I] Cast between a pointer to object and an integral type. MISRA-C:2004 Rule 11.3*/
        /* QAC: Reason: DMA address must be converted for correct offset calculation.*/
        /* PRQA S 306 L_rba_AdcDsIfx_GetWritePointerOffset*/
        /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted for correct offset calculation. */
        /* IGNORE RULE 2962: Reason: pointer is allways calculated before*/
        /* MISRA RULE 9.1 VIOLATION: Reason: pointer is allways calculated before */
    #if (MCU_RB_MACHINE_FAM ==MCU_RB_IFX_UC1)
        #if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
            DMA.SB[dmaUnitset_u8].CH[dmaChannelset_u8].DADR = pointerIndex_u32;
        #else
            DMA.CH[dmaChannelset_u8].DADR = pointerIndex_u32;
            (void)dmaUnitset_u8;  /* DMA unit not used*/
        #endif
    #endif
    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
            eDMA[dmaUnitset_u8].TCD[dmaChannelset_u8].DADDR = pointerIndex_u32;
    #endif
    }
    else
    {
        KnDet_flgAdInvldISR=TRUE;
    }
    /*enable next DMA-channel*/

    #ifdef KNDET_WA_JDP_GATE  /*workaround JDP cut1for SDADC FIFO overrun*/
    /*set source Adress for dma workaround 1*/
    if(rba_Dma_GetIdx(rba_Dma_KnDet_Dma_Chn1_WA1, &dmaUnitset_u8, &dmaChannelset_u8) == E_OK)
    {
        if(rba_AdcDs_GetUnit(KnDet_NrDsChnConf, &dmaUnitget_u8) == E_OK)
        {
            /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted. */
            eDMA[dmaUnitset_u8].TCD[dmaChannelset_u8].SADDR = (uint32)&SDADC.UNIT[dmaUnitget_u8]->CDRODA0;
        }
        else
        {
            KnDet_flgAdInvldISR=TRUE;
        }
    }
    else
    {
        KnDet_flgAdInvldISR=TRUE;
    }
    /*set destination Adress for dma workaround 2*/
    if(rba_Dma_GetIdx(rba_Dma_KnDet_Dma_Chn1_WA2, &dmaUnitset_u8, &dmaChannelset_u8) == E_OK)
    {
        /* Destination is buffer.*/
        /* QAC: Suppress WARNING: <=4=(306) [I] Cast between a pointer to object and an integral type. MISRA-C:2004 Rule 11.3*/
        /* QAC: Reason: If cast is missing compiler gives warning: [12499] assignment makes integer from pointer without a cast.*/
        /* PRQA S 306 1*/
        /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted */
        eDMA[dmaUnitset_u8].TCD[dmaChannelset_u8].DADDR = (uint32)&SDADC.UNIT[dmaUnitget_u8]->SFR;
    }
    else
    {
        KnDet_flgAdInvldISR=TRUE;
    }
    if(rba_Dma_GetIdx(KnDet_NrDMAChnConf, &dmaUnitget_u8, &dmaChannelget_u8)  == E_OK)
    {
        if(rba_Dma_GetIdx(rba_Dma_KnDet_Dma_Chn1_WA3, &dmaUnitset_u8, &dmaChannelset_u8) == E_OK)
        {
            /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted */
            eDMA[dmaUnitset_u8].TCD[dmaChannelset_u8].DADDR = (uint32)&eDMA[dmaUnitget_u8].SERQ;
            KnDet_DMA_Enable=  ((uint32)dmaChannelget_u8 << 24) | 0x00808080u;
           /* MISRA RULE 11.3 VIOLATION: Reason: DMA address must be converted  */
           eDMA[dmaUnitset_u8].TCD[dmaChannelset_u8].SADDR = (uint32)&KnDet_DMA_Enable;
        }
        else
        {
            KnDet_flgAdInvldISR=TRUE;
        }
    }
    else
    {
        KnDet_flgAdInvldISR=TRUE;
    }
#else
    /*return value shows only if ID is unknown, therfor not used, will checked in Ini*/
    PARAM_UNUSED(rba_Dma_EnblCh(KnDet_NrDMAChnConf));
#endif
}
#endif

#if NRADCKNKSIG_SC > 1
void KnDet_SetDsChnEval(void)
{
    KnDet_NrDsChnEval = KnDet_NrDsChnConf;
}
#endif
#if NRADCKNKSIG_SC > 1
void KnDet_SetDmaChnEval(void)
{
    KnDet_NrDMAChnEval = KnDet_NrDMAChnConf;
}
#endif
