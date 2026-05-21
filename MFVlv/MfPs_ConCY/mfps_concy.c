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


#include "common.h"
#include "mfps_concy_dat.h"
#include "mfps_msg.h"

#include "fsc.h"
#if (ECU_GENR_SY < 6)   /* MX17 or VMx17 or EDC17 */
#include "mfdd_conf.h"
#endif  /* (ECU_GENR_SY < 6) */

#include "srvb.h"

#include "mfps_concy.h"

#include <cdrv_shared.h>

#include "syc.h"   /* Header file containing different ECU states */



#include "mfps_concy_conf.h"   /* MDG1 or Mx17 defines */

#ifndef SY_2HDP2
      #error >>>> 'SY_2HDP2' not defined!
#endif

#ifndef INJGDI_NUMPRESCIR_SY
      #error >>>> 'INJGDI_NUMPRESCIR_SY' not defined!
#endif

#ifndef MDG1MSGCNCPT_SC
#error >>>> 'MDG1MSGCNCPT_SC' undefined!
#else
# if ( (MDG1MSGCNCPT_SC != 0) && (MDG1MSGCNCPT_SC != 1))
#error >>>> 'MDG1MSGCNCPT_SC' invalid configuration !
#endif
#endif

#ifndef ECU_GENR_SY
    #error >>>> 'ECU_GENR_SY' not defined!
#endif

#ifndef MFVLV_NVHTYP_SC
    #error >>>> 'MFVLV_NVHTYP_SC' not defined!
#endif

#ifndef LOCAL_INLINE
#error  "inline makro LOCAL_INLINE not defined"
#endif

#define MFPS_NUMPOWERSTAGE ((SY_2HDP2+1)*INJGDI_NUMPRESCIR_SY)
#define MFPS_FIRST_CHIP 0
#define MFPS_SECOND_CHIP 1
/* only one pressure circuit is allowed - has to be replaced by a variable if development for two circuits is done */
#define MFDD_NUMCIR 0

LOCAL_INLINE sint32 MfPs_convertCurrent(uint8 current_in);
LOCAL_INLINE sint32 MfPs_convertTime(uint16 time_in);
LOCAL_INLINE sint32 MfPs_convertPWMTime1(uint16 time_pwm_in);
#if (MFVLV_NVHTYP_SC !=4)
LOCAL_INLINE sint32 MfPs_convertPWMTime2(uint16 time_pwm_in);
#endif
LOCAL_INLINE sint32 MfPs_convertPWMTimeDecl(uint16 time_pwm_in);

#if(CMBTYP_SY == CMBTYP_DS)
	#define MFPS_CURRENT_FAK_MUL     50
#else
	#define MFPS_CURRENT_FAK_MUL     40
#endif

#define MFPS_US2NS               1000
/* Limit TX-SPI value to 166,7ns * 16Bit is equivalent 10 ms */
#define MFPS_QCV_SDLNGTH_MAX     10000000
#define MFPS_QCV_FWLNGTH_MAX     10000000

#if(MDG1MSGCNCPT_SC==0)
#if(CMBTYP_SY == CMBTYP_DS)/* No TM1 step 2 */
  /* MfVlv_iHoldHigh_msg does not exist therefore define it as MfVlv_iHoldHighDsl */
  #define MfVlv_iHoldHighDsl_msg MfVlv_iHoldHighDsl
  /* MfVlv_iHoldLow_msg does not exist therefore define it as MfVlv_iHoldLowDsl */
  #define MfVlv_iHoldLowDsl_msg MfVlv_iHoldLowDsl
  /* MfVlv_iPickupLow_msg does not exist therefore define it as MfVlv_iPickupLowDsl*/
  #define MfVlv_iPickupLowDsl_msg MfVlv_iPickupLowDsl
  /* MfVlv_iPickupHigh_msg does not exist therefore define it as MfVlv_iPickupHighDsl */
  #define MfVlv_iPickupHighDsl_msg MfVlv_iPickupHighDsl
#else
  /* MfVlv_iHoldLow_msg does not exist therefore define it as MfVlv_iHoldLow */
  #define MfVlv_iHoldLow_msg MfVlv_iHoldLow
  /* MfVlv_iHoldHigh_msg does not exist therefore define it as MfVlv_iHoldHigh */
  #define MfVlv_iHoldHigh_msg MfVlv_iHoldHigh
  /* MfVlv_iPickupLow_msg does not exist therefore define it as MfVlv_iPickupLow */
  #define MfVlv_iPickupLow_msg MfVlv_iPickupLow
  /* MfVlv_iPickupHigh_msg does not exist therefore define it as MfVlv_iPickupHigh */
  #define MfVlv_iPickupHigh_msg MfVlv_iPickupHigh
#endif


#if(MFVLV_NVHTYP_SC == 2 ) /* for BIMP */
    /* MfVlv_DurDeclPls_msg does not exist therefore define it as MfVlv_DurDeclPls */
    #define MfVlv_DurDeclPls_msg MfVlv_DurDeclPls
    /* MfVlv_DurDeclPlsFreeWhl_msg does not exist therefore define it as MfVlv_DurDeclPlsFreeWhl */
    #define MfVlv_DurDeclPlsFreeWhl_msg MfVlv_DurDeclPlsFreeWhl
    /* MfVlv_DurDeclPlsPse_msg does not exist therefore define it as MfVlv_DurDeclPlsPse */
    #define MfVlv_DurDeclPlsPse_msg MfVlv_DurDeclPlsPse
#endif /* #if(MFVLV_NVHTYP_SC == 2 ) */
#if(MFVLV_NVHTYP_SC > 0)
    /* MfVlv_DtyCycl1_msg does not exist therefore define it as MfVlv_DtyCycl1 */
    #define MfVlv_DtyCycl1_msg MfVlv_DtyCycl1
    /* MfVlv_DtyCycl2_msg does not exist therefore define it as MfVlv_DtyCycl2 */
#if (MFVLV_NVHTYP_SC !=4)
    #define MfVlv_DtyCycl2_msg MfVlv_DtyCycl2
#endif
    /* MfVlv_DtyCycl3_msg does not exist therefore define it as MfVlv_DtyCycl3 */
    #define MfVlv_DtyCycl3_msg MfVlv_DtyCycl3
#endif  /* #if(MFVLV_NVHTYP_SC > 0) */
#endif  /* #if(MDG1MSGCNCPT_SC==0) */

/* Read back */
RAM_SBSS_FAST(static FscQcv_DSetNormalPhys_t MfPs_ConCY_dataSetBackNormal);

#if (MFVLV_NVHTYP_SC > 0)
RAM_SBSS_FAST(static FscQcv_DSetRecapPhys_t MfPs_ConCY_dataSetBackRecap);
#endif  /* #if (MFVLV_NVHTYP_SC > 0) */


#if (MFPS_NUMPOWERSTAGE>1)
RAM_SBSS_FAST(static FscQcv_DSetNormalPhys_t MfPs_ConCY2_dataSetBackNormal);
#if (MFVLV_NVHTYP_SC > 0)
RAM_SBSS_FAST(static FscQcv_DSetRecapPhys_t MfPs_ConCY2_dataSetBackRecap);
#endif  /* #if (MFVLV_NVHTYP_SC > 0) */
#endif  /* #if (MFPS_NUMPOWERSTAGE>1) */



/* dataset for core chip driver */
#if (MFVLV_NVHTYP_SC > 0)
RAM_SBSS_FAST(static FscQcv_DSetRecapPhys_t MfPs_ConCY_dataSetRecap);
#endif
RAM_SBSS_FAST(static FscQcv_DSetNormalPhys_t MfPs_ConCY_dataSetNormal);

/**
 ***************************************************************************************************
 * Send current parameters for state 1
 *
 * \param           - channel: number of channel for which the current parameter is send
 * \return          -
 * \retval          -
 * \seealso         -
 * \usedresources
 ***************************************************************************************************
 */
void MfVPs_sendNormParameter(uint8 channel)
{
      uint8 mfdd_numckt_u8;
      MfPs_Normcounter++;
      #if (INJGDI_NUMPRESCIR_SY == 2)
         mfdd_numckt_u8 = channel;
      #else
         mfdd_numckt_u8 = 0;
      #endif


  #if(CMBTYP_SY == CMBTYP_DS)
    /*DS system , Current max range 12A*/
    MfPs_ConCY_dataSetNormal.pcurl_s32 = MfPs_convertCurrent( MfVlv_iPickupLowDsl_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.pcurh_s32 = MfPs_convertCurrent( MfVlv_iPickupHighDsl_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.hcurl_s32 = MfPs_convertCurrent( MfVlv_iHoldLowDsl_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.hcurh_s32 = MfPs_convertCurrent( MfVlv_iHoldHighDsl_msg[mfdd_numckt_u8] );
  #else
    /*GS System, current max range 10A*/
    MfPs_ConCY_dataSetNormal.pcurl_s32 = MfPs_convertCurrent( MfVlv_iPickupLow_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.pcurh_s32 = MfPs_convertCurrent( MfVlv_iPickupHigh_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.hcurl_s32 = MfPs_convertCurrent( MfVlv_iHoldLow_msg[mfdd_numckt_u8] );
    MfPs_ConCY_dataSetNormal.hcurh_s32 = MfPs_convertCurrent( MfVlv_iHoldHigh_msg[mfdd_numckt_u8] );
  #endif



       #if (MFPS_NUMPOWERSTAGE>1)
        if( channel == MFPS_SECOND_CHIP )
       {
           if( ! Fsc_CmplxSetDSet(QCV_1_DSET_NORM, &MfPs_ConCY_dataSetNormal ) )
           {
              MfPs_spiErrorCounterNorm[channel]++;
           }
       }
       else
       #else
       if( channel == MFPS_FIRST_CHIP )
       #endif
       {
       /* data set for normal mode QCV 1 */
        if( ! Fsc_CmplxSetDSet(QCV_0_DSET_NORM, &MfPs_ConCY_dataSetNormal ) )
        {
           MfPs_spiErrorCounterNorm[channel]++;
        }
       }

}   /* end of void MfVPs_sendNormParameter(uint8 channel) */


/**
 ***************************************************************************************************
 *
 *
 * \param           -
 * \return          -
 * \retval          -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void mfps_concy_Proc_100ms(void)
{


    /* Error Flags independent from MFVLV_NVHTYP_SC */
    bool locErrRxNorm0 = TRUE;
#if (MFPS_NUMPOWERSTAGE>1)
    bool locErrRxNorm1 = TRUE;
#endif  /* #if (MFPS_NUMPOWERSTAGE>1) */


    /* Error Flags for MFVLV_NVHTYP_SC >0 */
#if (MFVLV_NVHTYP_SC > 0)
    bool locErrRxRecap0 = TRUE;
#if (MFPS_NUMPOWERSTAGE>1)
    bool locErrRxRecap1 = TRUE;
#endif  /* #if (MFPS_NUMPOWERSTAGE>1) */
#endif  /* #if (MFVLV_NVHTYP_SC > 0) */


    /* Error Flags for MFVLV_NVHTYP_SC =2 */
#if(MFVLV_NVHTYP_SC == 2 )
    bool locErrTxFWLNGTH = TRUE;
    bool locErrTxSDLNGTH = TRUE;
    bool locErrRxFWLNGTH = TRUE;
    bool locErrRxSDLNGTH = TRUE;
    bool locReadBackError1 = FALSE;
    bool locReadBackError2 = FALSE;
#endif  /* #if(MFVLV_NVHTYP_SC == 2 ) */



    /* mfps_concy_Proc_100ms is only enabled during SY_DRIVE, not in SYC_PREDRIVE or SYC_POSTDRIVE */
    if (SyC_stSub == SYC_DRIVE)
    {

#if (MFVLV_NVHTYP_SC > 0)
        switch (MfPs_moduloCounter)
        {
            case 0:
                /* read up to date parameters of Recap data */
    #if(MFVLV_NVHTYP_SC ==4)
        locErrRxRecap0 = Fsc_CmplxGetDSet(QCV_0_DSET_RECAP_NVH, &MfPs_ConCY_dataSetBackRecap );
    #else
    	locErrRxRecap0 = Fsc_CmplxGetDSet(QCV_0_DSET_RECAP, &MfPs_ConCY_dataSetBackRecap );
    #endif
                if (!locErrRxRecap0)
                {
                    MfPs_spiErrorCounterAsync[0]++;
                }
    #if (MFPS_NUMPOWERSTAGE>1)
    #if(MFVLV_NVHTYP_SC == 4)
      locErrRxRecap1 = Fsc_CmplxGetDSet(QCV_1_DSET_RECAP_NVH, &MfPs_ConCY2_dataSetBackRecap );
    #else
      locErrRxRecap1 = Fsc_CmplxGetDSet(QCV_1_DSET_RECAP, &MfPs_ConCY2_dataSetBackRecap );
    #endif

                if (!locErrRxRecap1)
                {
                    MfPs_spiErrorCounterAsync[1]++;
                }

    #endif

#if (MFVLV_NVHTYP_SC == 2)
                /* Get up to date value of deceleration impulse time */
                MfPs_tiCurrDurDeclPls = MfPs_convertTime(MfVlv_DurDeclPls_msg[MFDD_NUMCIR]);
                /* set limit 10 ms for reason of register limit in DGDI-S */
                MfPs_tiCurrDurDeclPls = SrvB_Min_S32(MfPs_tiCurrDurDeclPls, MFPS_QCV_SDLNGTH_MAX);
                /* transmit calculated value */
                locErrTxSDLNGTH = Fsc_CmplxSetVar(QCV_SDLNGTH, MfPs_tiCurrDurDeclPls);
#endif  /* #if (MFVLV_NVHTYP_SC == 2)  */
                break;

            case 1:
#if (MFVLV_NVHTYP_SC == 2)
                /* read in preceeding 100 ms cycle of deceleration impulse time transmitted value */
                locErrRxSDLNGTH = Fsc_CmplxGetVar(QCV_SDLNGTH, &MfPs_DeclLength);

                /* get up to date length of freewheel deceleration impulse time */
                MfPs_tiCurrDurDeclPlsFw = MfPs_convertTime(MfVlv_DurDeclPlsFreeWhl_msg[MFDD_NUMCIR]);
                /* set limit 10 ms for reason of register limit in DGDI-S */
                MfPs_tiCurrDurDeclPlsFw = SrvB_Min_S32(MfPs_tiCurrDurDeclPlsFw, MFPS_QCV_FWLNGTH_MAX);
                /* transmit calculated value */
                locErrTxFWLNGTH = Fsc_CmplxSetVar(QCV_FWLNGTH, MfPs_tiCurrDurDeclPlsFw);
#endif  /* #if (MFVLV_NVHTYP_SC == 2)  */
                break;

            case 2:
#if (MFVLV_NVHTYP_SC == 2)
                /* read in preceeding 100 ms cycle transmitted value of deceleration freewheel */
                locErrRxFWLNGTH = Fsc_CmplxGetVar(QCV_FWLNGTH, &MfPs_DeclFree);
#endif  /* #if (MFVLV_NVHTYP_SC == 2)  */
                break;

            case 3:
                /* read up to date parameters of normal data set */
                locErrRxNorm0 = Fsc_CmplxGetDSet(QCV_0_DSET_NORM, &MfPs_ConCY_dataSetBackNormal );
#if (MFPS_NUMPOWERSTAGE>1)
                locErrRxNorm1 = Fsc_CmplxGetDSet(QCV_1_DSET_NORM, &MfPs_ConCY2_dataSetBackNormal );
#endif  /* #if (MFPS_NUMPOWERSTAGE>1) */

#if (MFVLV_NVHTYP_SC == 2)
                /* Comparison transmitted and received values for slowdown phase and freewheel phase */
                locReadBackError1 = (bool) (SrvB_AbsDiff_S32S32_U32(MfPs_DeclLength, MfPs_tiCurrDurDeclPls)
                        > Fsc_CmplxGetConfig(QCV_SDLNGTH_TOLR));
                locReadBackError2 = (bool) (SrvB_AbsDiff_S32S32_U32(MfPs_DeclFree, MfPs_tiCurrDurDeclPlsFw)
                        > Fsc_CmplxGetConfig(QCV_FWLNGTH_TOLR));
                if ((locReadBackError1 || locReadBackError2))
                {
                    MfPs_cntrSpiErrDeclPls++;
                }
#endif  /* #if (MFVLV_NVHTYP_SC == 2)  */
                break;

            default:
                /* Can not happen because of modulo operation
                 * If value is out of bounds next modulo operation will limit to valid value */
                break;
        }  /*  end of switch (MfPs_moduloCounter) */
        MfPs_moduloCounter = (MfPs_moduloCounter + 1) % 4;
#else   /* #if (MFVLV_NVHTYP_SC > 0) */
        locErrRxNorm0 = Fsc_CmplxGetDSet(QCV_0_DSET_NORM, &MfPs_ConCY_dataSetBackNormal );
#if (MFPS_NUMPOWERSTAGE>1)
        locErrRxNorm1 = Fsc_CmplxGetDSet(QCV_1_DSET_NORM, &MfPs_ConCY2_dataSetBackNormal );
#endif   /* #if (MFPS_NUMPOWERSTAGE>1) */
#endif   /* #if (MFVLV_NVHTYP_SC > 0) */


        /* Error Flags independent from MFVLV_NVHTYP_SC */
        if (!locErrRxNorm0)
        {
            MfPs_spiErrorCounterNorm[0]++;
        }
#if (MFPS_NUMPOWERSTAGE>1)
        if (!locErrRxNorm1)
        {
            MfPs_spiErrorCounterNorm[1]++;
        }
#endif   /* #if (MFPS_NUMPOWERSTAGE>1) */

        /* Error Flags for MFVLV_NVHTYP_SC=2 */
#if (MFVLV_NVHTYP_SC == 2 )
        if (!locErrTxFWLNGTH && !locErrTxSDLNGTH && !locErrRxFWLNGTH && !locErrRxSDLNGTH)
        {
            MfPs_cntrSpiErrDeclPls++;
        }
#endif  /* #if (MFVLV_NVHTYP_SC == 2 ) */
    }  /* if (SyC_stSub == SYC_DRIVE)  */
}   /* end of void mfps_concy_Proc_100ms(void) */

/**
 ***************************************************************************************************
 * Send ReCur current parameters
 *
 *
 * \param          channel: number of channel for which the current parameter is send
 * \return          -
 * \retval          -
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

 void MfVPs_sendSyncParameter(uint8 channel)
{
#if (MFVLV_NVHTYP_SC == 0)
    PARAM_UNUSED(channel);
#endif
#if (MFVLV_NVHTYP_SC > 0)
      uint8 mfdd_numckt_u8;
      #if (INJGDI_NUMPRESCIR_SY == 2)
         mfdd_numckt_u8 = channel;
      #else
         mfdd_numckt_u8 = 0;
      #endif
   MfPs_synccounter++;

#if (MFVLV_NVHTYP_SC == 2)
   MfPs_ConCY_dataSetRecap.pslngth_s32  = MfPs_convertTime(MfVlv_DurDeclPlsPse_msg[mfdd_numckt_u8]);
#endif  /* #if (MFVLV_NVHTYP_SC == 2)  */
   MfPs_ConCY_dataSetRecap.pwm1ht_s32   = MfPs_convertPWMTime1( MfVlv_DtyCycl1_msg[mfdd_numckt_u8]);
#if(MFVLV_NVHTYP_SC == 4)
   MfPs_ConCY_dataSetRecap.nvhhcurh_s32 =  MfPs_convertCurrent( MfVlv_iHoldHigh_msg[mfdd_numckt_u8] );
   MfPs_ConCY_dataSetRecap.nvhhcurl_s32 =  MfPs_convertCurrent( MfVlv_iHoldLow_msg[mfdd_numckt_u8] );
#endif
#if (MFVLV_NVHTYP_SC !=4)
   MfPs_ConCY_dataSetRecap.pwm2ht_s32   = MfPs_convertPWMTime2( MfVlv_DtyCycl2_msg[mfdd_numckt_u8]);
#endif
#if (MFVLV_NVHTYP_SC != 1)
   MfPs_ConCY_dataSetRecap.pwm3ht_s32   = MfPs_convertPWMTimeDecl( MfVlv_DtyCycl3_msg[mfdd_numckt_u8]);
#else
   MfPs_ConCY_dataSetRecap.pwm3ht_s32   = 0;
#endif

#if (MFPS_NUMPOWERSTAGE>1)
   if( channel == MFPS_SECOND_CHIP )
   {
      if(! Fsc_CmplxSetDSet((
                #if(MFVLV_NVHTYP_SC ==4)
                QCV_1_DSET_RECAP_NVH
                #else
                QCV_1_DSET_RECAP
                #endif
				),
                &MfPs_ConCY_dataSetRecap ) )
      {
         MfPs_spiErrorCounterAsync[channel]++;
      }
   }
   else
#else  /* #if (MFPS_NUMPOWERSTAGE>1) */
   if( channel == MFPS_FIRST_CHIP )
#endif  /* #if (MFPS_NUMPOWERSTAGE>1) */
   {
      if( ! Fsc_CmplxSetDSet((
                #if(MFVLV_NVHTYP_SC ==4)
                QCV_0_DSET_RECAP_NVH
                #else
                QCV_0_DSET_RECAP
                #endif
				),
                &MfPs_ConCY_dataSetRecap ) )
      {
         MfPs_spiErrorCounterAsync[channel]++;
      }
   }
#endif   /* #if (MFVLV_NVHTYP_SC > 0) */
}   /* end of void MfVPs_sendSyncParameter(uint8 channel) */


/* converts current  */
LOCAL_INLINE sint32 MfPs_convertCurrent(uint8 current_in)
{
  return (current_in * MFPS_CURRENT_FAK_MUL);
}

/* converts pwm duty cycle to on time in ns */
LOCAL_INLINE sint32 MfPs_convertPWMTime1(uint16 time_pwm_in)
{
  return ((time_pwm_in * (MFPS_PWM1PER_NS/MFPS_CALCDIFFAK)) / (MFPS_DTYCYCLMAX/MFPS_CALCDIFFAK));
}

/* converts pwm duty cycle to on time in ns */
#if (MFVLV_NVHTYP_SC !=4)
LOCAL_INLINE sint32 MfPs_convertPWMTime2(uint16 time_pwm_in)
{
    return ((time_pwm_in * (MFPS_PWM2PER_NS/MFPS_CALCDIFFAK)) / (MFPS_DTYCYCLMAX/MFPS_CALCDIFFAK));
}
#endif

/* converts pwm duty cycle to on time in ns (for deceleration impulse)*/
LOCAL_INLINE sint32 MfPs_convertPWMTimeDecl(uint16 time_pwm_in)
{
  return ((time_pwm_in * (MFPS_PWM3PER_NS/MFPS_CALCDIFFAK)) / (MFPS_DTYCYCLMAX/MFPS_CALCDIFFAK));
}

/* converts time in us to ns for the Fsc interface */
LOCAL_INLINE sint32 MfPs_convertTime(uint16 time_in)
{
  return (time_in * MFPS_US2NS);
}
