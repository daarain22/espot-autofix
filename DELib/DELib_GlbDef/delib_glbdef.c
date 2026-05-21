/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 ***************************************************************************************************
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
 * $FDEF______:$
 *
 *************************************************************************
 * List of changes
 * $History$
 ***************************************************************************************************
</RBHead>*/

#define __DELIB_GLBDEF_C

/**************************************************************************************************/
/*                                                                                                */
/* INCLUDES:                                                                                      */
/*                                                                                                */
/**************************************************************************************************/
  #include "common.h"
  #include "delib_glbdef.h"
  #include "delib_glbsrvsnsrseln.h"
  #include "delib_glbdefac_pub.h"
  #include "delib_glbdef_dat.h"
#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
#include "elecactr.h"
#endif
#include "delib_stdactr_auto.h"
#include "delib_elecactr_auto.h"
#include "delib_stdsens_auto.h"

#include "delib_msg.h"

/**************************************************************************************************/
/* global variable defines -> due to DS GS compatibility problems                                                                       */
/**************************************************************************************************/

/**************************************************************************************************/
/* Static variable defines                                                                        */
/**************************************************************************************************/

#define SIZEOF_32BIT               32 /* Size of swtMSErrSelXXX_C                */

/**************************************************************************************************/
/* Function Name        : ActrLib_MSErr()                                                      */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
  uint8 ActrLib_MSErr(DELib_ElecActr_MSErrCal_t const *cal, uint32 DFCPos )
  {
     uint32 i;
     uint8 bitPos = MSERR_NO_BITPOS;

     for(i=0;i<=DFCPos;i++)
     {
         if(i<SIZEOF_32BIT)
         {
            if(SrvB_GetBit(cal->swtMSErrSel1_C, i))
            {
               /* used next bit position */
               bitPos++;
            }
            else
            {
               /* if not calibrated */
               if(i == DFCPos) {bitPos = MSERR_NO_BITPOS;}
            }
         }
         else
         {
            if((i-SIZEOF_32BIT) < SIZEOF_32BIT)
            {
                if (SrvB_GetBit(cal->swtMSErrSel2_C, i - SIZEOF_32BIT))
                {
                    /* used next bit position */
                    bitPos++;
                }
                else
                {
                    /* if not calibrated */
                    if(i == DFCPos) {bitPos = MSERR_NO_BITPOS;}
                }
            }
            else
            {
                if(SrvB_GetBit(cal->swtMSErrSel3_C, i - 2*(SIZEOF_32BIT)))
                {
                    /* used next bit position */
                    bitPos++;
                }
                else
                {
                    /* if not calibrated */
                    if(i == DFCPos) {bitPos = MSERR_NO_BITPOS;}
                }

            }
         }
     }

     if(bitPos >= SIZEOF_32BIT) {bitPos = MSERR_NO_BITPOS;}
     return(bitPos);
  }
#endif

/**************************************************************************************************/
/* Function Name        : ActrLib_Gradient()                                                      */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
  sint16 ActrLib_Gradient(sint32 Val,
                          sint32 ValOld,
                          sint32 Dt)
  {
     sint32 tmp;
     sint16 drVal;

     tmp   = SrvB_Mul_S32S32_S32((SrvB_Sub_S32S32_S16(Val,ValOld)),TIME_DT_1S);
     drVal = SrvB_Div_S32S32_S16(tmp,Dt);

     return(drVal);
  }

sint16 DELib_PreCtlSel(sint16 const *PreCtlInArr , uint8 SelIndex)
{
 sint16 PrectlVal;
 switch(SelIndex)
 {
    case 0 :
        PrectlVal = PreCtlInArr[0];
        break;
    case 1 :
        PrectlVal = PreCtlInArr[1];
        break;
    case 2 :
        PrectlVal = PreCtlInArr[2];
        break;
    default :
        PrectlVal = PreCtlInArr[0];
        break;
 }
 return (PrectlVal);
}
/**************************************************************************************************/
/* Function Name        : ActrLib_DiaPWMIn()                                                            */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
#if ((COL_DELIB_ELECACTR_FMIN_FEAT == 1) || (COL_DELIB_ELECACTR_PWMIN_FEAT == 1))
  void ActrLib_DiaPWMIn( DELib_PWMFMIn_msg       msgPWMFMIn,
                         DELib_PWMIn_msg         msgPWMIn,
                         DELib_FMIn_msg          msgFMIn,
                         sint16                 *rSensmsg,
                         bool                    swtConf_PWM,
                         bool                    swtConf_FM,
#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
                    DELib_ElecActr_MSErrCal_t *MSErrCal,
					bool swtConf2_MSErrCom,
#endif
                         sint32 Dt
                       )
  {

     Pwmin_Result_t ResultPWMIn = {0,0,0,0};
     sint16 rTransfPWMInCUR[5];
     uint   i;
#if((HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1))
      uint8 bpMSErr_u8;
#endif
     rTransfPWMInCUR[0] = 2;
     rTransfPWMInCUR[1] = PRC_ZERO;
     rTransfPWMInCUR[2] = PRC_100;
     rTransfPWMInCUR[3] = PRC_ZERO;
     rTransfPWMInCUR[4] = PRC_100;

     #if (DELIB_DEBUGINFO == 0)
     Pwm_In(msgPWMFMIn.pwmIn, &ResultPWMIn);
     #else
     ResultPWMIn.Pwmin_rDutycycle = msgPWMIn.PWMInErrThresCal[4]->rMax2_C;
     msgPWMFMIn.pwmIn = 0; /* to avoid warning */
     #endif

     *msgPWMFMIn.rRaw = SrvB_MulDiv_S32S32S32_S16((sint32)ResultPWMIn.Pwmin_rDutycycle, FACT_RES_REV, FACT10000_RES_REV);

     /* Report SCB Error in actuator feedback line */
     (void)DSM_DebRepCheck(msgPWMFMIn.SCBErr
                           ,(((SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_TIMEROVERFLOW_POS)) &&
                              (SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_PINSTATE_POS)))
                             ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                           ,0
                           ,(uint32)Dt
                          );

     /* Report SCG Error in actuator feedback line */
     (void)DSM_DebRepCheck(msgPWMFMIn.SCGErr
                           ,((( SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_TIMEROVERFLOW_POS)) &&
                              (!SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_PINSTATE_POS)))
                             ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                           ,0
                           ,(uint32)Dt
                          );

     if(!SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_TIMEROVERFLOW_POS))
     {
         /* Report time period of the signal is outside the SRC range */
        (void)DSM_DebRepCheck(msgPWMFMIn.tiPerdOutdRng
                            ,(SrvB_IntervalClosed_U32_B((uint32)msgPWMFMIn.PWMFMInCal->tiPerdMin_C,
                              Pwmin_TicksToUs(ResultPWMIn.Pwmin_tiPeriod),
                              (uint32)msgPWMFMIn.PWMFMInCal->tiPerdMax_C))? DSM_CHECK_RESULT_OK :DSM_CHECK_RESULT_DEF
                            ,0
                            ,(uint32)Dt
                            );
     }
     else
     {
        DSM_ResetDebounce(msgPWMFMIn.tiPerdOutdRng);
     }



     if(swtConf_PWM != FALSE)
     {
        rTransfPWMInCUR[1] = msgPWMIn.PWMInCal->rSensMin_C;
        rTransfPWMInCUR[2] = msgPWMIn.PWMInCal->rSensMax_C;

        *msgPWMIn.stMonPWMIn = 0;

        if(SrvB_IntervalClosed_S32_B(msgPWMIn.PWMInCal->rSensMin_C, *msgPWMFMIn.rRaw, msgPWMIn.PWMInCal->rSensMax_C))
        {
           SrvB_SetBit(*msgPWMIn.stMonPWMIn, 0);
           *rSensmsg = SrvX_IpoCurveS16(*msgPWMFMIn.rRaw, rTransfPWMInCUR);
        }
        else if((*msgPWMFMIn.rRaw) > msgPWMIn.PWMInCal->rSRCMax_C)
        {
           SrvB_SetBit(*msgPWMIn.stMonPWMIn, 1);
        }
        else if((*msgPWMFMIn.rRaw) < msgPWMIn.PWMInCal->rSRCMin_C)
        {
           SrvB_SetBit(*msgPWMIn.stMonPWMIn, 2);
        }
        else
        {
           for(i = 0;((i < (uint)((msgPWMFMIn.PWMIn_SysConst)-1)) && (i < ACTR_PWMIN_NUMERRMAX));i++)
           {
              if(SrvB_IntervalClosed_S32_B(msgPWMIn.PWMInErrThresCal[i]->rMin1_C, *msgPWMFMIn.rRaw, msgPWMIn.PWMInErrThresCal[i]->rMax1_C))
              {
                 SrvB_SetBit(*msgPWMIn.stMonPWMIn, (2*i)+3);
                 break;
              }

              if(SrvB_IntervalClosed_S32_B(msgPWMIn.PWMInErrThresCal[i]->rMin2_C, *msgPWMFMIn.rRaw, msgPWMIn.PWMInErrThresCal[i]->rMax2_C))
              {
                 SrvB_SetBit(*msgPWMIn.stMonPWMIn, (2*i)+4);
                 break;
              }
           }
        }

        (void)DSM_DebRepCheck(msgPWMIn.PWMErr[0]
                              ,(((*msgPWMIn.stMonPWMIn)==0) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                              ,0
                              ,(uint32)Dt
                             );

        for(  i = 1;((i <= (uint)((((msgPWMFMIn.PWMIn_SysConst)-1)*2)+2)) && (i <= (uint)((ACTR_PWMIN_NUMERRMAX*2)+2)));i++)
        {
           (void)DSM_DebRepCheck(msgPWMIn.PWMErr[i]
                                 ,(SrvB_GetBit(*msgPWMIn.stMonPWMIn, i) ? DSM_CHECK_RESULT_DEF :
                                 DSM_CHECK_RESULT_OK)
                                 ,0
                                 ,(uint32)Dt
                                );
        }
     }

     if(swtConf_FM != FALSE)
     {
        /**fRaw = 1/Time_Period;*/
        /* MISRA RULE 12.4 VIOLATION: */
        *msgFMIn.fRaw = SrvB_MulDiv_S32S32S32_S16(NORM_SEC_US, 10,(sint32)Pwmin_TicksToUs(ResultPWMIn.Pwmin_tiPeriod));

        /* Check for a new pulse and no error in the feedback line */
        if ((!SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_NONEWPERIOD_POS)) &&
            (!SrvB_GetBit(ResultPWMIn.Pwmin_stSignal,PWMIN_TIMEROVERFLOW_POS)))
        {
            /* Check whether the feedback signal is within the valid range   */
            /* Signal Analysis is performed only if it is in the valid range */
            /* This check is importatnt to avoid sync pulse (if any)         */
            if(SrvB_IntervalClosed_S32_B(msgFMIn.FMInCal->fMin_C, *msgFMIn.fRaw, msgFMIn.FMInCal->fMax_C))
            {
                *msgFMIn.stMonFMIn = 1;

                /* Check whether the frequency is in any of the error band range */
                for(i = 0;((i < (uint)(msgPWMFMIn.FMIn_SysConst-1)) && (i < ACTR_PWMIN_NUMERRMAX));i++)
                {
                    if(SrvB_IntervalClosed_S32_B(msgFMIn.FMInErrThresCal[i]->fMin1_C, *msgFMIn.fRaw, msgFMIn.FMInErrThresCal[i]->fMax1_C))
                    {
                        SrvB_SetBit(*msgFMIn.stMonFMIn, (2*i)+1);
                        break;
                    }

                    if(SrvB_IntervalClosed_S32_B(msgFMIn.FMInErrThresCal[i]->fMin2_C, *msgFMIn.fRaw, msgFMIn.FMInErrThresCal[i]->fMax2_C))
                    {
                        SrvB_SetBit(*msgFMIn.stMonFMIn, (2*i)+2);
                        break;
                    }
                }

                (void)DSM_DebRepCheck(msgFMIn.FMErr[0]
                                  ,(((*msgFMIn.stMonFMIn)==1) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                                  ,0
                                  ,(uint32)Dt
                                 );

                for(  i = 1;((i <= (uint)(((msgPWMFMIn.FMIn_SysConst-1)*2))) && (i <= (uint)((ACTR_PWMIN_NUMERRMAX*2))));i++)
                {
                   (void)DSM_DebRepCheck(msgFMIn.FMErr[i]
                                         ,(SrvB_GetBit(*msgFMIn.stMonFMIn, i) ? DSM_CHECK_RESULT_DEF :
                                         DSM_CHECK_RESULT_OK)
                                         ,0
                                         ,(uint32)Dt
                                        );
                }
            }
            else
            {
                SrvB_ClrBit(*msgFMIn.stMonFMIn, 0);
            }
        }
     } /* End of Frequency Analysis */
/* Master Slave changes*/
#if (COL_DELIB_ELECACTR_PWMIN_FEAT == 1 || COL_DELIB_ELECACTR_FMIN_FEAT == 1)

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE) && (COL_DELIB_ELECACTR_MSERRCOM_FEAT == 1)
if(swtConf2_MSErrCom)
{
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINTIPERDOUTDRNG_BP);
            if(bpMSErr_u8 != MSERR_NO_BITPOS)
            {
                SrvB_PutBit(msgPWMFMIn.stMSErr,
                        bpMSErr_u8,
                        DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMFMIn.tiPerdOutdRng)));
            }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINSCB_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(msgPWMFMIn.stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMFMIn.SCBErr)));
    }
    bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINSCG_BP);
    if(bpMSErr_u8 != MSERR_NO_BITPOS)
    {
        SrvB_PutBit(msgPWMFMIn.stMSErr,
                bpMSErr_u8,
                DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMFMIn.SCGErr)));
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 0)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINSRC_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[0])));
        }
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 1)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR1_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[3])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR2_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[4])));
        }
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 2)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR3_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[5])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR4_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[6])));
        }
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 3)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR5_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[7])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR6_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[8])));
        }
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 4)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR7_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[9])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR8_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[10])));
        }
    }

    if((msgPWMFMIn.PWMIn_SysConst) > 5)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR9_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[11])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_PWMINERR10_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgPWMIn.PWMErr[12])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 0)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINSRC_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[0])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 1)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR1_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[1])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR2_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[2])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 2)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR3_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[3])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR4_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[4])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 3)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR5_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[5])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR6_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[6])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 4)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR7_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[7])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR8_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[8])));
        }
    }

    if((msgPWMFMIn.FMIn_SysConst) > 5)
    {
        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR9_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[9])));
        }

        bpMSErr_u8 = ActrLib_MSErr(MSErrCal,ACTR_DFC_FMINERR10_BP);
        if(bpMSErr_u8 != MSERR_NO_BITPOS)
        {
            SrvB_PutBit(msgPWMFMIn.stMSErr,
                    bpMSErr_u8,
                    DSM_GetSFCErD(DSM_GetCheckStatus(msgFMIn.FMErr[10])));
        }
    }
}
#endif
#endif
  }
#endif





/**************************************************************************************************/
/*  Function Name        : DELib_StdActr(DDSens)                                                   */
/*  Function description :                                                                         */
/*  Input parameters     : Name                 Description                                        */
/*                         None                                                                    */
/*  Return value         : Name                 Description                                        */
/*                         None                                                                    */
/**************************************************************************************************/
  void DELib_GlbAdp_DDSens( bool                            *stRawVal,
                            bool                             stInv,
                            DELib_DigIn_stat                 *stat,
                            DELib_DigInPar_t                DigInCal,
                            sint32 Dt)

/**************************************************************************************************/
{
    SrvX_DebounceParam_t  tiDebSens;

    if(stInv) *stRawVal = !*stRawVal;


    SrvX_DebounceSetparam( &tiDebSens,
                            DigInCal.tiDebNeg_C ,     /*  Debounce Parameter                 */
                            DigInCal.tiDebPos_C);     /*  Debounce Parameter                 */

    *stRawVal = SrvX_Debounce( *stRawVal,             /*  zu entprellende Wert               */
                               &stat->stDebDigIn,
                               &tiDebSens,
                               Dt);
}

#if ((COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT == 1) && (COL_POSGOVCAL_FEAT == 1))
void DELib_ElecActrDDReadNoiseRngTest(sint16 _uRaw, uint8 *_idxArr, sint16 *_uRawArr, uint8 _numArrSize, uint8 *_flgFirstRun)
{
  if (_numArrSize > (uint8)0)
  {
       (_uRawArr[(*_idxArr)] = _uRaw);
    if ((uint8)(*_idxArr) >= SrvB_Sub_U32U32_U8((uint32)_numArrSize, (uint32)1))
    {
      ((*_idxArr) = (uint8)0);
      ((*_flgFirstRun) = (uint8)FALSE);
    }
    else
    {
      ((*_idxArr) = SrvB_Add_U32U32_U8((uint32)(*_idxArr), (uint32)1));
    }                           /* end if */
  }                             /* end if */
}
#endif   /*(COL_DELIB_ELECACTR_AVRGUNFILTARYSIZE_FEAT == 1) && (COL_POSGOVCAL_FEAT == 1)*/

/**************************************************************************************************/
/* Function Name        : DELib_DGKDiag()                                                         */
/* Function description :                                                                         */
/* Input parameters     : Name                 Description                                        */
/*                        None                                                                    */
/* Return value         : Name                 Description                                        */
/*                        None                                                                    */
/**************************************************************************************************/
#if (COL_DELIB_ELECACTR_DIAGGRNDKEYCAL_FEAT == 1 || COL_DELIB_STDACTR_DGKCAL_FEAT ==1)

void DELib_DiagGrdKey(DELIB_DIAGGRDKEY_IMPL * self,
					  DELib_DGK_Msg_t msg,
					  bool stDi,
					  sint32 Dt
					  )
{
	uint8 	idx;			/*While loop counter.*/
	uint8	numWin;   /*number of detected window*/
	uint8	stDiMsk;		/*Static/dynamic disable status of SCG DFC.*/
	uint8 	stSCG;			/*SCG current status.*/
	uint16 	stMonDiagGrdKey;	/*Status bits showing the actually set window.*/
    sint32 tiMax = 0; /*Maximum time (pause, SCG).*/
    sint32 tmr; /*actual timer value*/
	
	stSCG = (uint8)( (msg.stPrevTstRslt > 0) ? 1 : 0 );	/*SCG status query*/
	stMonDiagGrdKey = *(msg.stWinDiagGrdKey);
	
	/*-----------Entry conditions-----------*/
    stDiMsk = (uint8) DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(msg.scg)); /*Disable mask status */
    stDiMsk = (uint8)( (stDiMsk & (DSM_ST_DFC_DYN_DISBL_MSK | DSM_ST_DFC_STAT_DISBL_MSK)) == 0 );
    
	if ( (stDiMsk != 0) && (stDi == 0) && (DSM_GetDscPermission(msg.CircErr) != FALSE))/*CircErr change: OL, OT, SCB (SCG NOT!). PsErr might be used???*/
    {
		/*1st entry check*/
		if (SrvB_GetBit(self->stBits, DELIB_DGKBITDIMASKOFFOLD) == 0)
		{
            self->stAliveBits = (uint8) 0;
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITDIMASKOFFOLD, TRUE); /*Update disable status*/
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGOLD, stSCG > 0);/*Set the old SCG status to the current to not have an SCG status change*/
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITWINDET, FALSE);
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITNOTFIRSTWIN, FALSE);
			
			/*Reset alive signal*/
			if ( SrvB_GetBit((msg.prm->swtDGK_C), DELIB_DGKALVRMN) == 0 )
            {
                SrvB_StartSWTmrS32(msg.tmrDebDGK);
				SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITMAXPAUSEXCDD, FALSE);
				SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITPAUSEXCDD, FALSE);
				SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGNOMATCH, FALSE);
            }
			
			/*Reset and clear DGK windows*/
            if ( SrvB_GetBit(msg.prm->swtDGK_C, DELIB_DGKWINRMN) == 0 )
            {
                idx = msg.numDiagGrdKeyWin;
                while (idx > 0)
                {
					idx = idx - 1;
                    DSM_ResetDebAndClearDFC(msg.DFCDiagGrdKey[idx]);
                }
            }
		
			/*Query of the DGK windows to update the alive status message*/
			idx = msg.numDiagGrdKeyWin;
			stMonDiagGrdKey = 0;
			while (idx > 0)
            {
				idx = idx - 1;
                if ( DSM_GetSFCErr(DSM_GetCheckStatus(msg.DFCDiagGrdKey[idx])) > 0 )
                {
                    SrvB_PutBitU16(&stMonDiagGrdKey, idx, TRUE);
                    idx = 0;
                }
            }
		
			/*Reset SWTimer*/
            /*Reset SWTimer*/SrvB_StartSWTmrS32(msg.tmrDiagGrdKey);

             /*SCG debounce freeze*/
            if ( SrvB_GetBit(msg.prm->swtDGK_C, DELIB_DGKSCGFRZ) == 1 )
            {
                msg.tmrDiagGrdKey->tiStrd = msg.tmrDiagGrdKey->tiStrd - self->tiDifSCGDisad;
            }
			self->tiDifSCGDisad = 0;
			
			/*SCG stat update*/
			if (  (DSM_GetSFCDeb(DSM_GetCheckStatus(msg.scg)) == DSM_DEBOUNCE_PERCENT_100)
			   && (DSM_GetSFCErr(DSM_GetCheckStatus(msg.scg)) > 0)
			   )
			{
				SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITREALSCG, TRUE);
			}
			
			/*Reset timers*/
			self->tiSCGDet = 0;
			self->tiPausDet = 0;
		} /*END OF 1st entry check*/
		
		tmr = SrvB_DiffSWTmrS32(msg.tmrDiagGrdKey);
		/*Real SCG check*/
		if (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) && (stSCG != 0) && (SrvB_GetBit(self->stBits, DELIB_DGKBITREALSCG) == 0)) 
		{
			DSM_ResetDebounce(msg.scg); /*DFC reset*/
			if (tmr > 0) /*if timer was already running*/
			{
				idx = msg.numDiagGrdKeyWin;
				while (idx > 0)
                {
                    idx = idx - 1;
					if (msg.prmWin[idx]->tiSCGMax_C > tiMax)
					{
						tiMax = (sint32) msg.prmWin[idx]->tiSCGMax_C;
					}
                }
				if (tmr > tiMax)
				{
					DSM_ResetDebRep( msg.scg
									,DSM_CHECK_RESULT_DEF
									,0
								   ); 
					SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITREALSCG, TRUE);
				}
			}
		}/*END OF real SCG check*/
		
		/*Real SCG ended*/
		if( SrvB_GetBit(self->stBits, DELIB_DGKBITREALSCG) && (stSCG == 0) )
		{
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITNOTFIRSTWIN, FALSE);
			SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITREALSCG, FALSE);
		}
		
		/*Real SCG is not detected*/
		if (SrvB_GetBit(self->stBits, DELIB_DGKBITREALSCG) == 0)
		{
            /*Set actual SCG state*/
            (void) DSM_DebRepCheck( msg.scg
                                    ,((stSCG != FALSE) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
                                    ,0
                                    ,(uint32) Dt
                                  );
			
			/*Check the TRANSITIONs from SCG to pause and vice versa*/
			if ( ((stSCG != 0) && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) == 0))
			   ||((stSCG == 0) && SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD))
			   )
			{
				if (SrvB_GetBit(self->stBits, DELIB_DGKBITNOTFIRSTWIN))/*Already after 1st window*/
				{
					if (stSCG != 0)
					{
						self->tiPausDet = tmr;
					}
					else
					{
						self->tiSCGDet = tmr;
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITWINDET, FALSE);
					}
				}
				else /*This is still the 1st window*/
				{
					if (stSCG != 0)/*1st window is over, prep for fully received windows*/
					{
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITNOTFIRSTWIN, TRUE);
					}
					self->tiPausDet = 0;
					self->tiSCGDet = 0;				
				}
				/*Reset SWTimer*/
                SrvB_StartSWTmrS32(msg.tmrDiagGrdKey);
				
			}/*END OF transitions*/
			
			/*Check for VALID WINDOW*/
			if ( (self->tiSCGDet > 0)
			   &&(SrvB_GetBit(self->stBits, DELIB_DGKBITWINDET) == 0)
			   &&(  ((stSCG != 0) && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) == 0)) 
			      ||((stSCG == 0) && (SrvB_GetBit(msg.prm->swtDGK_C,DELIB_DGKENASNGWIN) && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) == 0)))
				 )
			   )
			{
				idx = msg.numDiagGrdKeyWin;
				while (idx > 0)
                {
					idx = idx - 1;
					if (  ( self->tiSCGDet > msg.prmWin[idx]->tiSCGMin_C)
						&&( self->tiSCGDet < msg.prmWin[idx]->tiSCGMax_C)
                            && (tmr > msg.prmWin[idx]->tiPausPatMin_C)
							 && (tmr < msg.prmWin[idx]->tiPausPatMax_C)
					   )
					{
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITWINDET, TRUE);/*Set win detected bit*/
						stMonDiagGrdKey = 0;
						SrvB_PutBitU16(&stMonDiagGrdKey, idx, TRUE);/*set the found window*/
						numWin = idx;
				
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITPAUSEXCDD, FALSE);
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITMAXPAUSEXCDD, FALSE);
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGNOMATCH, FALSE);
				    
                        SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDFCTESTED, TRUE);
						idx = msg.numDiagGrdKeyWin;
						while (idx > 0)
						{
							idx = idx - 1;
							(void)DSM_DebRepCheck( msg.DFCDiagGrdKey[idx]
												 ,((numWin != idx) ? DSM_CHECK_RESULT_OK : DSM_CHECK_RESULT_DEF)
												 ,0
												 ,(uint32)Dt
												 );
						}
					}
				}
			}/*END OF valid window check*/
			
			/*Alive signal problems*/
			if (  (stSCG == 0) 
			   && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGNOMATCH) == 0)
			   && (SrvB_GetBit(self->stBits, DELIB_DGKBITPAUSEXCDD) == 0)
			   && (SrvB_GetBit(self->stBits, DELIB_DGKBITMAXPAUSEXCDD) == 0)
			   )
			{
				tiMax = 0;

				idx = msg.numDiagGrdKeyWin;
				while (idx > 0)/*Searching for the max Pause*/
				{
					idx = idx - 1;
					
					if (self->tiSCGDet > 0) /*Look for SCG time if a valid window SCG time can be found*/
					{
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGNOMATCH, TRUE);
						if (  ( self->tiSCGDet > msg.prmWin[idx]->tiSCGMin_C)
							&&( self->tiSCGDet < msg.prmWin[idx]->tiSCGMax_C)
							)
						{
                            tiMax = msg.prmWin[idx]->tiPausPatMax_C;
							SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGNOMATCH, FALSE);
							idx = 0;
						}
					}
                    else if (tiMax < msg.prmWin[idx]->tiPausPatMax_C)/*1st window, only sum max pause check possible*/
					{
                        tiMax = msg.prmWin[idx]->tiPausPatMax_C;
					}
					else
					{
						;/*MISRA*/
					}
				}
				
				if ( (tmr > tiMax)  && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) == 0) )
				{
					if ( self->tiSCGDet > 0 )
					{
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITPAUSEXCDD, TRUE); /*Max pause exceeded*/
					}
					else
					{
						SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITMAXPAUSEXCDD, TRUE); /*Overall max pause exceeded*/
					}
				}
			}
			if ( (stSCG != 0) && (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGOLD) == 0) && (SrvB_GetBit(self->stBits, DELIB_DGKBITWINDET) == 0) )/*Window is over, but none recognized*/
			{
				SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITMAXPAUSEXCDD, TRUE); /*Window is over, but none recognized*/
			}
			/*END OF Alive signal problems*/

			/*Alive signal error*/
			if (  (SrvB_GetBit(self->stBits, DELIB_DGKBITSCGNOMATCH) == 1)
			   || (SrvB_GetBit(self->stBits, DELIB_DGKBITPAUSEXCDD) == 1)
                    || (SrvB_GetBit(self->stBits, DELIB_DGKBITMAXPAUSEXCDD) == 1))
            {
                /*if DFC was already debounced, no need of debouncing again*/
                if (SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDEBDEF) == 1)
			{
                    (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                            DSM_CHECK_RESULT_DEF,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100
							, 0);

                    SrvB_StopSWTmrS32_inline(msg.tmrDebDGK);
                    SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
                    SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, FALSE);
                }
                else
                {
                    if (SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDEFTMRRUN) == 1)
                    { /*debouncing is already running*/
                        if ((uint32) (SrvB_DiffSWTmrS32_inline(msg.tmrDebDGK)) > msg.prm->tiDGKErrDebDef_C)
                        {
                            SrvB_StopSWTmrS32_inline(msg.tmrDebDGK);
                            (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                                    DSM_CHECK_RESULT_DEF,
                                    DSM_TST_READY,
                                    DSM_DEBOUNCE_PERCENT_100,
                                    0);
                            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDFCTESTED, TRUE);
                            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBDEF, TRUE);
                            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBOK, FALSE);
                            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, FALSE);
                        }
                        else
                        {
                            ;
                        }
                    }
                    else
                    {
                        /*start timer for debouncing*/
                        SrvB_StartSWTmrS32(msg.tmrDebDGK);
                        /*set DFC to debounce*/
                        (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                                DSM_CHECK_RESULT_DEF,
                                SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDFCTESTED) ? DSM_TST_READY : DSM_TST_NOT_READY,
                                DSM_DEBOUNCE_PERCENT_25,
                                0);
                        SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, TRUE);
                        SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
                    }
                }
				stMonDiagGrdKey = 0;
				
				if ( (SrvB_GetBit(msg.prm->swtDGK_C, DELIB_DGKALVNORST) == 0)/*Reset window DFCs?*/
				   ||(DSM_GetSFCDeb(DSM_GetCheckStatus(msg.DFCDiagGrdKeyErr)) == DSM_DEBOUNCE_PERCENT_100)/*Or alive error is already debounced*/
				   )
				{
					idx = msg.numDiagGrdKeyWin;
					while (idx > 0)
					{
						idx = idx - 1;
						DSM_ResetDebAndClearDFC(msg.DFCDiagGrdKey[idx]);
					}
				}
			
			}
			else
            {
                if (SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDEBOK) == 1)
                {
                    (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                            DSM_CHECK_RESULT_OK,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0);

                    SrvB_StopSWTmrS32_inline(msg.tmrDebDGK);
                    SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
                    SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, FALSE);

                }
                else
                {
                    /*check if debouncing allready running and if it changed from defect to ok*/
                    if (SrvB_GetBit(self->stAliveBits,DELIB_DGKBITOKTMRRUN) == 1)
                    {

                        /*if tested is ready*/
                        if (SrvB_GetBit(self->stAliveBits, DELIB_DGKBITDFCTESTED) )
                        {

                            if ((uint32) (SrvB_DiffSWTmrS32_inline(msg.tmrDebDGK)) > msg.prm->tiDGKErrDebOK_C)
                            {
                                SrvB_StopSWTmrS32_inline(msg.tmrDebDGK);

                                (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                                        DSM_CHECK_RESULT_OK,
                                        DSM_TST_READY,
                                        DSM_DEBOUNCE_PERCENT_00,
                                        0);

                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBDEF, FALSE);
                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBOK, TRUE);
                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
                            }
                            else
                            {
                                ;
                            }
                        }
                        else
                        {
                            /*start else if tested not ready compare with tiDGKErrDebDef_C*/
                            if ((uint32) (SrvB_DiffSWTmrS32_inline(msg.tmrDebDGK)) > msg.prm->tiDGKErrDebOK_C)
                            {
                                SrvB_StopSWTmrS32_inline(msg.tmrDebDGK);

                                (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                                        DSM_CHECK_RESULT_OK,
                                        DSM_TST_READY,
                                        DSM_DEBOUNCE_PERCENT_00,
                                        0);

                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDFCTESTED, TRUE);
                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBDEF, FALSE);
                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEBOK, TRUE);
                                SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
                            }
                            else
                            {
                                ;
                            }
                            /*end else if tested not ready compare with tiDGKErrDebDef_C*/
                        }
                    }
                    else
                    {
                        /*if not*/
                        /*start timer for debouncing*/
                        SrvB_StartSWTmrS32(msg.tmrDebDGK);
                        (void) DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                                DSM_CHECK_RESULT_OK,
                                SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDFCTESTED) ? DSM_TST_READY : DSM_TST_NOT_READY,
                                DSM_DEBOUNCE_PERCENT_75,
                                0);

                        SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, TRUE);
                        SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, FALSE);
                    }
                }

            }

        }/*END OF real SCG not detected*/
        else/*REAL SCG*/
        {
            /*Clear DFC*/
            DSM_RepCheck(msg.DFCDiagGrdKeyErr,
                    DSM_CHECK_RESULT_OK,
                    SrvB_GetBit(self->stAliveBits,DELIB_DGKBITDFCTESTED) ? DSM_TST_READY : DSM_TST_NOT_READY,
                    DSM_DEBOUNCE_PERCENT_00,
                    0);
            /*Reset Debouncing*/
            SrvB_StopSWTmrS32(msg.tmrDebDGK);
            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITOKTMRRUN, FALSE);
            SrvB_PutBitU8(&(self->stAliveBits), DELIB_DGKBITDEFTMRRUN, FALSE);
			stMonDiagGrdKey = 0;

			idx = msg.numDiagGrdKeyWin;
			while (idx > 0)
			{
				idx = idx - 1;
				DSM_ResetDebAndClearDFC(msg.DFCDiagGrdKey[idx]);
			}
		}
		SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITSCGOLD, stSCG > 0);
		*(msg.stWinDiagGrdKey) = stMonDiagGrdKey;
	}
	else /*Entry conditions not met.*/
	{
		if ((stSCG != FALSE) && SrvB_GetBit(self->stBits, DELIB_DGKBITDIMASKOFFOLD)) /*Store the already measured SCG time*/
		{
            self->tiDifSCGDisad = SrvB_DiffSWTmrS32(msg.tmrDiagGrdKey);
		}
		SrvB_PutBitU8(&(self->stBits), DELIB_DGKBITDIMASKOFFOLD, FALSE); /*Update disable status*/
	}
}

void DELib_DiagGrdKey_Inin(DELIB_DIAGGRDKEY_IMPL * self)
{
	self->stBits = (uint8)0;
}
#if(COL_OBD_RHUSTD_FEAT == 1)

  DSM_DFCType DELib_DFCSel(DSM_DFCType DFC_normal,DSM_DFCType DFC_RHU,uint8 stObd)
{

    uint8 stMonDisblMsk;
    DSM_DFCType DFC_Out;

    
    stMonDisblMsk = (uint8)DSM_GetDFCDisblSt(DSM_DFCTypeToIdx(DFC_RHU));
    
    if(((stMonDisblMsk & DSM_ST_DFC_STAT_DISBL_MSK) == 0 ) && (stObd == 1)) 
    {
        DFC_Out = DFC_RHU;
    }
    else
    {
        DFC_Out = DFC_normal;
    }
    
    return(DFC_Out);
}

#endif

#endif




sint16 DELib_TransfCurveS16_S16_R32(sint16 volt_s16, real32 const *TransfCur_r32)
{
    real32 volt_r32;
    real32 pos_r32;
    sint32 pos_s32;
    volt_r32 = (real32)((real32)volt_s16/(real32)VOLT_ADC_RES_REV);
    pos_r32 = SrvF_IpoCurve_R32_R32(volt_r32, 2, &TransfCur_r32[0], &TransfCur_r32[2]);
    pos_s32 = (sint32)((pos_r32*(real32)PRC_100)/(real32)100);
    return(SrvB_TypeLimiter_S32_S16(pos_s32));
}
#if(COL_STDACTRDITHER_FEAT)
sint16 DELib_Dither(DELib_Dither_Struct *dither, DELib_Dither_Stat_Struct *dither_stat, sint32 Dt)
{
    SrvX_ParamRamp_t RampParam; // Ramp slope structure
    uint32 slpDither;            // Dither slope
    sint16 xDither=0;        // Init: dither to 0%
    if((dither->en) && (dither->xAmp>0) && (dither->tiPer > 0) )            // Dither enabled: Only postive amplitude supported.
    {
		slpDither = SrvB_MulDiv_U32U32U32_U32((4*(uint32)(dither->xAmp)), 65536uL, (dither->tiPer));//calculate dither slope and saturate to uint32
        SrvX_RampSetParam(&RampParam, slpDither, slpDither); // Set slope
        if(!SrvX_RampCheckActivity(&(dither_stat->RampState)))//Ramp completed
        {
			PARAM_UNUSED(SrvX_RampCalcSwitch_S32((dither->xAmp), (-dither->xAmp), !SrvX_RampGetSwitchPos(&(dither_stat->RampState)), &(dither_stat->RampState)));// switch ramp target
        }
        SrvX_RampCalc((SrvX_RampGetSwitchPos(&(dither_stat->RampState))?(dither->xAmp):(-dither->xAmp)), &(dither_stat->RampState), &RampParam, Dt);//Calculate ramp
        xDither = (sint16)SrvX_RampOut_S32(&(dither_stat->RampState));
    }
    else
    {
        SrvX_RampInitState(&(dither_stat->RampState), 0L);    //Init state
        
    }     
    return(xDither); // return old value
}
#endif

sint16 DELib_GlbDef_Avrg(sint16 * AvrgArr, uint8 numAvrgArrSize, uint8 numMdnAvrg)
{
    sint32 Avrg=0;
    uint8 numAvrgSamples;
    uint8 numAvrgStrtIdx;
    uint8 numAvrg;
    numMdnAvrg = SrvB_Min_U8(numMdnAvrg, ((numAvrgArrSize-1) / 2));
    SrvB_SortAscS16(AvrgArr, numAvrgArrSize);
    numAvrgSamples = (((2 * numMdnAvrg) + 2) - (numAvrgArrSize % 2));
    numAvrgStrtIdx = ((numAvrgArrSize-1) / 2) - numMdnAvrg;
    for (numAvrg=0; numAvrg<numAvrgSamples; numAvrg++)
    {
       Avrg +=(sint32)AvrgArr[numAvrgStrtIdx+numAvrg];
    }
	return(SrvB_Div_S32U32_S16(Avrg, (uint32)numAvrgSamples));
}

/**************************************************************************************************/
/*  Function Name        : DELib_GlbDef_CldStrt()                                                */
/*  Function description : 			                         */
/*  Input parameters     : Name                 Description                                      */                       
/*  Return value         : Name                 Description                                      */
/*                         				                     */
/**************************************************************************************************/
#if (COL_STDACTRCLDSTRT_FEAT == 1 || COL_ELECACTRCLDSTRT_FEAT == 1)
bool DELib_GlbDef_CldStrt (DELib_CldStrt_t CldStrt,
						   DELib_CldStrtParam_Struct const *CldStrtParam,
						   sint16 tEngCld,
						   sint16 tiAftStrt )
{	 
	 bool stCldStrt;
	 bool stEngDa;
	 bool stExh;
	 bool stAirSys;
	 bool stCoEng;
	 sint32 CoEng_tiNormal_loc;
	 DELib_Snsr_Info Engtemp_Snsrinfo;
	 DELib_Snsr_Info Exhtemp_Snsrinfo;
	 DELib_Snsr_Info Airtemp_Snsrinfo;
	 
	 if(CldStrtParam->CoEng_tiNormal_loc > (uint32)MAXSINT32)
	 {
		CoEng_tiNormal_loc = MAXSINT32;
	 }
	 else
	 {
		CoEng_tiNormal_loc = (sint32)CldStrtParam->CoEng_tiNormal_loc;
	 }
		DELib_Snsr_Read(CldStrt.numEngTSel_C, &Engtemp_Snsrinfo);
		DELib_Snsr_Read(CldStrt.numExhTSel_C, &Exhtemp_Snsrinfo);
		DELib_Snsr_Read(CldStrt.numAirTSel_C, &Airtemp_Snsrinfo);
		
		stEngDa		= (bool)(Engtemp_Snsrinfo.phyval < tEngCld);
		stExh   	= (bool)(Exhtemp_Snsrinfo.phyval < CldStrt.tExhCld_C);
		stAirSys 	= (bool)(Airtemp_Snsrinfo.phyval < CldStrt.tAirCld_C);
		stCoEng 	= (bool)(SrvB_Mul_S32S32_S32(CoEng_tiNormal_loc,10) < SrvB_Mul_S32S32_S32((sint32)tiAftStrt,1000));
		
		stCldStrt =	(bool)(((tEngCld == 32767) || stEngDa) &&
						  ((CldStrt.tExhCld_C == 32767) || stExh) &&
						  ((CldStrt.tAirCld_C == 32767) || stAirSys) &&
						  ((tiAftStrt == 32767) || stCoEng ));
	 
	 return (stCldStrt);
}
#endif
						   
/**************************************************************************************************/
/*  Function Name        : DELib_GlbDef_ATSRls()                                                */
/*  Function description : 			                         									*/
/*  Input parameters     : Name                 Description                                      */                
/*  Return value         : Name                 Description                                      */
/*                         				                     									*/
/**************************************************************************************************/

#if (COL_STDACTRATSRLS_FEAT == 1 || COL_ELECACTRATSRLS_FEAT == 1)					   	
bool DELib_GlbDef_ATSRls (DELib_ATSCal_t ATSCal, 
						  DELib_ATSParam_Struct const *ATSParam,
						  bool stActrActv,
						  bool stCldStrt )						  
{
	 bool stATSRls;

	 if(!stCldStrt && stActrActv && 
	  	SrvB_IntervalOpen_S32_B(ATSCal.nEngMin_C,ATSParam->Epm_nEng_loc,ATSCal.nEngMax_C) &&
	 	SrvB_IntervalOpen_S32_B(ATSCal.tEngMin_C,ATSParam->EngDa_tEng_loc,ATSCal.tEngMax_C) &&
		SrvB_IntervalOpen_S32_B(ATSCal.vMin_C,ATSParam->VehV_v_loc,ATSCal.vMax_C) &&
		SrvB_IntervalOpen_S32_B(ATSCal.uMin_C,ATSParam->BattU_u_loc,ATSCal.uMax_C) &&
		SrvB_IntervalOpen_S32_B(ATSCal.tECUMin_C,ATSParam->TECU_t_loc,ATSCal.tECUMax_C) &&
		SrvB_IntervalOpen_S32_B(ATSCal.pOilMin_C,ATSParam->OilP_p_loc,ATSCal.pOilMax_C) && 
		DSM_GetDscPermission(ATSParam->FidATSRls))
	 {
		 stATSRls = TRUE;
	 }
	 else
	 {
		 stATSRls = FALSE;
	 }
			
	 return(stATSRls);		 
}
#endif
#if (DELIB_RQONE00422998_SC == 1)
	void	DELib_TmpErrDetn(DELib_TmpErr_stat		*stat
							,DELib_TmpErr_msg		msg
							,DELib_TmpErrPar		cal
							,bool					*stTmpErr
							)
	{
		if((!DSM_GetDscPermission(msg.FIdTmpErrCnt)) && (!(*stTmpErr)))
		{
			stat->ctTempErr++;
			SrvB_StartSWTmrS16(&stat->tmrTempErrOk);
		}
		if(DSM_GetDscPermission(msg.FIdTmpErrCnt))
		{
			if(!SrvB_TestSWTmrS16(&stat->tmrTempErrOk))
			{
				if(SrvB_DiffSWTmrS16(&stat->tmrTempErrOk) >= cal.tiTempErrOk_C)
				{
					stat->ctTempErr = 0;
					SrvB_StopSWTmrS16(&stat->tmrTempErrOk);
				}
			}
		}
		DSM_RepCheck( msg.DFCTmpErr
					,((stat->ctTempErr >= cal.numTempErrDef_C) ? DSM_CHECK_RESULT_DEF : DSM_CHECK_RESULT_OK)
					,DSM_TST_READY
					,((stat->ctTempErr >= cal.numTempErrDef_C) ? DSM_DEBOUNCE_PERCENT_100 : DSM_DEBOUNCE_PERCENT_00)
					,0 );
		*stTmpErr = !DSM_GetDscPermission(msg.FIdTmpErrCnt);
	}
#endif //(DELIB_RQONE00422998_SC == 1)
#if(COL_FLOAT_FEAT==1)

real32 DELib_TransStage( DELib_TransStageState       *State
                         ,DELib_TransStageInput       *InStruct
                         ,const DELib_TransStagePar   *ParStruct
                         ,const SrvF_RampParam_t       *RampStruct
                         ,real32                        T0
                       )
{
    /* temporary variable to hold the replacement value, whether it is fixed or model */
    real32 ReplVal;

    /*  temp variable for the return value */
    real32 RetVal;

    /*  temp variable for ramp direction */
    sint8 RampDir;

    /* Temp variable to determine if model or default value is to be used for substitution*/
    uint8 ModelSwt ;

    /* initialise the ramp direction as zero */

    /* Initialise the selection to default value*/
    ModelSwt = FALSE ;

    if(InStruct->stSig == DSM_QUAL_MODEL)
    {
        ModelSwt = TRUE ;
    }
    else
    {
        if((InStruct->stSig == DSM_QUAL_ALL_OK) && !( SrvF_IsEqual_R32_R32_B(InStruct->ModVal, (real32)0,0.1)))
        {
            ModelSwt = TRUE ;
        }
    }

    InStruct->stSig = DSM_QUAL_ALL_OK;


    /* if it is the first time */
    /* Hint: first time, Bit6 will not be set */
    if(!SrvB_GetBit(State->StateVal, DELIB_FIRST_CALL_BP))
    {
        /* if there isn't any temp defect right from start */
        if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
        {
            /* initialize old value same as input value */
            State->OldVal = InStruct->InVal;
        }
        /* there is already an error */
        else
        {

            /* check whether the replacement value is a fixed value or is it a model */
            if(ModelSwt == FALSE)
            {
                /* initialize old value same as default value */
                State->OldVal = ParStruct->Dfl_C;

            }
            else
            {
                /* initialize the old value as the calculated model value */
                State->OldVal = InStruct->ModVal;
            }
        }

        /* set this bit */
        SrvB_SetBit(State->StateVal, DELIB_FIRST_CALL_BP);
    }

    /* initialize RetVal */
    RetVal = State->OldVal;

    /* if Raw Value is desired as output */
    if(ParStruct->stSensId_C == DELIB_SENSVAL_MODE)
    {
        /* Set output value = raw value */
        RetVal = InStruct->InVal;

        /* If there is a permanent defect */
        if(SrvB_GetBit(InStruct->stErr,FINAL_DEFECT) != FALSE)
        {
            /* Then the signal quality is INVALID - the defect was there for more time */
            InStruct->stSig = DSM_SIGNAL_INVALID;
        }
        else
        {
            /* check if there is a temporary error */
            if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
            {
                /* there is no error, set the signal quality as OK */
                InStruct->stSig = DSM_QUAL_ALL_OK;
            }
            else
            {
                /* there is an error, update the signal quality as REDUCED */
                InStruct->stSig = DSM_QUAL_REDUCED;
            }
        }
    }
    else
    {
        /* ************************************************************************* */
        /*         retrive and update ramp direction info from previous cycle        */
        /* ************************************************************************* */

        /* get the 2 bit ramp direction information from the previous cycle */
        RampDir = (sint8)SrvB_GetBitField( State->StateVal
                                           ,DELIB_RAMP_DIR_INFO_BITS_START
                                           ,DELIB_RAMP_DIR_INFO_LEN
                                          );

        /* if the previous ramp direction was falling */
        if(RampDir == DELIB_FALLING_RAMP)
        {
            /* update the info */
            RampDir = RAMP_FALLING;
        }

        /*****************************************************************************/
        /* if there is a final defect or temporary healed state */
        if(SrvB_GetBit(InStruct->stErr,FINAL_DEFECT) != FALSE)
        {
            if(ParStruct->stSensId_C != DELIB_FRZVAL_MODE)
            {
                if((ParStruct->stSensId_C == DELIB_RMPVAL_MODE) ||
                   (ParStruct->stSensId_C == DELIB_JMPVAL_MODE))
                {
                    /* set healing ramp desired bit */
                    SrvB_SetBit(State->StateVal, DELIB_HEALING_RAMP_DESIRED_BP);
                }


                if(ModelSwt == FALSE)
                {
                    /* fixed replacement value */
                    ReplVal = ParStruct->Dfl_C;

                    InStruct->stSig = DSM_QUAL_DEFAULT;
                }
                else
                {
                    /* modeled replacement value */
                    ReplVal = InStruct->ModVal;

                    InStruct->stSig = DSM_QUAL_MODEL;
                }

                /* check if the transition is desired in the form of ramp */
                if(ParStruct->stSensId_C == DELIB_RMPVAL_MODE)
                {
                    /* if healing ramp is still active, reset ramp state */
                    if(SrvB_GetBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = RAMP_END;

                        /* Clear the ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP);
                    }

                    if(SrvB_GetBit(State->StateVal, DELIB_DEFECT_RAMP_COMPLETED_BP) == FALSE)
                    {
                        /* Defect ramp not yet completed. Use RAMP function till replacement value is reached */
						(void)SrvF_Ramp(ReplVal, RampStruct,&RetVal, &RampDir, T0);

                        /* Replacement value not yet reached by ramp function */
                        if (RampDir != RAMP_END)
                        {
                            /* Set the defect ramp active info bit */
                            SrvB_SetBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP);
                        }
                        else
                        {
                            /* Clear the defect ramp active info bit */
                            /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                            SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP);
                            /* Set the defect ramp completed bit */
                            SrvB_SetBit(State->StateVal, DELIB_DEFECT_RAMP_COMPLETED_BP);
                        }
                    }
                    else
                    {
                        /* Defect ramp already completed. Set output value equal to the replacement value */
                        RetVal = ReplVal;
                    }
                }
                else
                {
                    /* a jump to the replacement value is desired, clear all the bits in StateVal, except healing
                        ramp desired bit */
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                    SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_COMPLETED_BP);
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                    SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP);
                    /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                    SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP);
                    /* reset the ramp direction information */
                    RampDir = RAMP_END;
					
                    /* set the fixed replacement value as the return value */
                    RetVal = ReplVal;
                }
            }
            
            else
            {
                /* set the signal quality as frozen */
                InStruct->stSig = DSM_QUAL_FROZEN;
            }
        }
        /* if it is not a final defect */
        else
        {
            /* final healed or no defect */
            if(!SrvB_GetBit(InStruct->stErr,TEMP_DEFECT))
            {
                /* clear the defect ramp completed bit so that the defect ramp will start again 
                   when the fault becomes permanent next time */
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_COMPLETED_BP);
                
                /* if stSensId_C != 1 && finally healed, healing ramp desired */
                if((ParStruct->stSensId_C != DELIB_FRZVAL_MODE) &&
                    SrvB_GetBit(State->StateVal,DELIB_HEALING_RAMP_DESIRED_BP)
                  )
                {
                    /* if defect ramp is still active, reset ramp state */
                    if(SrvB_GetBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP) != FALSE)
                    {
                        /* reset the (2 bit) ramp direction information */
                        RampDir = RAMP_END;

                        /* Clear the defect ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                        SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP);
                    }

                    /* use RAMP function till sensed value(input value) is reached */
					(void)SrvF_Ramp(InStruct->InVal, RampStruct,&RetVal, &RampDir, T0);

                    /* Sensed value(input value) is still not reached by ramp function */
                    if (RampDir != RAMP_END)
                    {
                        /* Set the healing ramp active info bit */
                        SrvB_SetBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP);
                    }
                    /* Sensed value(input value) is reached by ramp function */
                    else
                    {
                        /* Clear the healing ramp active info bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP);

                        /* clear the healing ramp desired bit */
                        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                        SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_DESIRED_BP);
                    }
                }
                else
                {
                    RetVal = InStruct->InVal;
                }
            }/* endif there for final healed state */
            else
            {
                /* temporary defect state is active, the signal state is frozen */
                InStruct->stSig = DSM_QUAL_PREMFROZEN;
                
                /* Clear all the ramp information bits in StateVal */
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_COMPLETED_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DELIB_DEFECT_RAMP_ACTIVE_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored */
                SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_DESIRED_BP);
                /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
                SrvB_ClrBit(State->StateVal, DELIB_HEALING_RAMP_ACTIVE_BP);
                /* reset the ramp direction information */
                RampDir = RAMP_END;
            }
        }


        /* ************************************************************************* */
        /*              save the ramp direction of the current cycle                 */
        /* ************************************************************************* */

        /* update the current ramp direction info */
        /* if ramp direction is falling */
        if (RampDir == RAMP_FALLING)
        {
            RampDir = DELIB_FALLING_RAMP;
        }

        /* update the 2 bit information */
        /* MISRA RULE 43 VIOLATION: Implementation specific and can be ignored*/
        SrvB_SetBitField( (State->StateVal)
                         ,DELIB_RAMP_DIR_INFO_BITS_START
                         ,DELIB_RAMP_DIR_INFO_LEN
                         ,RampDir
                        );

        /* ************************************************************************* */

    }/* endif Raw Value as output desired... */

    /* save the last valid value */
    State->OldVal = RetVal;

    return (RetVal);

}/* end of function TransStage */

void DELib_PhysRngChk(
     const real32                PhysVal
   , const DELib_PhysRng_t     *PhysValRng
   , const DSM_DFCType           DFC_PhysRngHi
   , const DSM_DFCType           DFC_PhysRngLo
   , const DSM_FIdType           FId_PhysRngChk
   , const bool                  stPhysRngChkDis
   , const sint32                dT
  )
{   

	uint16 tmp_misra; /* Dummy variable used to remove MISRA warning */
	tmp_misra = 0;
    /* Check if the Physical range check is not inhibited due to errors in the lower layer */
    if ((DSM_GetDscPermission(FId_PhysRngChk) && (stPhysRngChkDis == FALSE)) != FALSE)
    {
        /* Check and Debounce the Physical Range High error */
        /* MISRA RULE 43 VIOLATION: In DSM DT is defined as uint32 it should be used as sint32
        as per guidelines - sint32 in recommended in DE and Return value is not required */
        tmp_misra = (uint16)DSM_DebRepCheck(DFC_PhysRngHi
                   ,((PhysVal > PhysValRng->Max_C) ? DSM_CHECK_RESULT_DEF:DSM_CHECK_RESULT_OK)
                   ,0
                   ,dT);

        /* Check and Debounce the Physical Range Low error */
        /* MISRA RULE 43 VIOLATION: In DSM DT is defined as uint32 it should be used as sint32
        as per guidelines - sint32 in recommended in DE and Return value is not required */
        tmp_misra = (uint16)DSM_DebRepCheck(DFC_PhysRngLo
                   ,((PhysVal < PhysValRng->Min_C) ? DSM_CHECK_RESULT_DEF:DSM_CHECK_RESULT_OK)
                   ,0
                   ,dT);

    }
    else
    {   /* Reset the debounce in the DFC for the Physical range check */
        DSM_ResetDebounce(DFC_PhysRngHi);
        DSM_ResetDebounce(DFC_PhysRngLo);
    }

    /* This function is called to avoid the MISRA warning that the local variable is
       never used. This function does nothing. */
    PARAM_UNUSED(tmp_misra);


}
#endif

void GlbDefDDReadFil(DELib_GlbDef_DDReadFil_msg * msg,
					  DELib_GlbDef_DDReadFil_cal * const cal,
					  DELib_GlbDef_DDReadFil_mp * mp,
					  sint16 valRaw
					  )
{

      uint32 tiBtwCalls;
	  #if(COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)
      DELIB_PLSTCMP_READMSG_T_IMPL PlstCmpRead;
      #endif
      sint16 valTmpRaw;
     #if DELIB_DBG_SC > 0
      sint16 tmpByp;
      real32 degByp;
      uint16 numCallsByp;
     #endif


          /*If timer is used the 1st time, then a small value is used*/
          if (*msg->detiCallback == 0)
          {
              *msg->detiCallback = Cpu_GetSysTicks() - CPU_MS_TO_TIM0TICKS(1);
          }

          /* Calculate time b/w 2 calls of this function */
          tiBtwCalls = DELib_GlbDef_DTIMPL(msg->detiCallback);
         #if DELIB_DBG_SC > 0
          msg->tiMicro[(uint8)(*msg->numBypIdx%10)] = tiBtwCalls;
          mp->tiTicks = *msg->detiCallback;

          /*Bypass*/
          if ( cal->uSensBypBase < 32700) /*Byp turned off above 32700*/
          {
             /*uRaw Bypass*/
             degByp = 1000000 / cal->uSensBypFrq / tiBtwCalls; /*2Pi radians, how many times will be the function called*/
             numCallsByp = (uint16)(degByp < 1 ? 1 : degByp);
             degByp = 628/100 / degByp; /*How many radinas must be considered for 1 function call*/
             degByp = SrvF_Sin_R32(degByp * (*msg->numBypIdx % numCallsByp)) * cal->uSensBypAmp;/*Actual sinus value*/
             tmpByp = (sint16)(degByp > 32700 ? 32700 : (degByp < -32700 ? -32700 : degByp));
             valRaw = (sint16)(tmpByp + cal->uSensBypBase);
          }
          if (*msg->numBypIdx > 65534)
          {
             *msg->numBypIdx = 0;
          }
          else
          {
             *msg->numBypIdx = *msg->numBypIdx + 1;
          }
        #endif
          *msg->uRawUnFltd = valRaw;


          if (*msg->tmpStateIni==0)
          {
             SrvX_PT1SetState(msg->uRawPT1State, (sint32) valRaw);
             *msg->tmpStateIni = 1;
          }
		  
		 if (cal->stFilEna == 1)
		 {

           /* Call  buffer filling function if filter other than PLL required */
         #if(COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)
          if (!cal->stPLLEna)
          {
         #endif
		    if ((!cal->stPTAfterFir) && (cal->tiRawVoltPT1 != MAXSINT32))
			{
             /*PT1*/
             valTmpRaw = SrvX_PT1S16(valRaw,msg->uRawPT1State,cal->tiRawVoltPT1,(sint32)tiBtwCalls);
             *msg->uRawPT1Fltd = valTmpRaw;
			}
			else
			{
			   valTmpRaw = valRaw;
			   *msg->uRawPT1Fltd = valRaw;
			}

             DELib_GlbDef_FirDDReadIMPL(
                      valTmpRaw,
                      msg->uRawFilAry,
                      (uint8) msg->numFltrSize,
                      msg->flgRdDne,
					  msg->FirRead
                      );
         #if (COL_PLSTCMPSENS_FEAT == 1 || COL_PLSTCMP_FEAT == 1)
          }
          else   /*******Pulsation compensation*******/
          {
             /*Re-init 1st harmonic*/
             if ((*msg->stHEMOld != msg->CoEng_bHEM_loc) && (cal->stPLLHemEna) )
             {
                *msg->stHEMOld = 3;
                DELIB_PLSTCMP_IMPL_PlstCmp_Ini(msg->PlstCmp1, valRaw);
             }
			 
			 PlstCmpRead.nrInst = (cal->stPLLHemEna & (bool)msg->CoEng_bHEM_loc) ? 1 : 2;
             mp->numEngMod1_mp = PlstCmpRead.nrInst;
			 PlstCmpRead.uRawUnfltd = valRaw;
			 PlstCmpRead.nEng = msg->Epm_nEng_loc;
			 PlstCmpRead.deltaTi = tiBtwCalls;
			 PlstCmpRead.numCyl = msg->numCyl;
             /*1st harmonic*/
             *msg->uRawPlst = DELIB_PLSTCMP_IMPL_PlstCmp(msg->PlstCmp1,
                                                                         msg->PlstCmpCal->nOff_C,
                                                                         msg->PlstCmpCal->tiOff_C,
                                                                         msg->PlstCmpCal1->tiHipFil_C,
                                                                         msg->PlstCmpCal1->tiAmpFilUp_C,
                                                                         msg->PlstCmpCal1->tiAmpFilDwn_C,
                                                                         msg->PlstCmpCal1->tiAmpFilMovmt_C,
                                                                         msg->PlstCmpCal1->facPhaGain_C, msg->PlstCmpCal1->tiPhaFil_C,
                                                                         msg->PlstCmpCal1->facOscGain_C,
																		 &PlstCmpRead);
            /*Re-init 2nd harmonic*/
            if (*msg->stHEMOld == 3)
            {
               *msg->stHEMOld = msg->CoEng_bHEM_loc;
               DELIB_PLSTCMP_IMPL_PlstCmp_Ini(msg->PlstCmp2, *msg->uRawPlst);
            }
			

			PlstCmpRead.nrInst = (uint8)((cal->stPLLHemEna & (bool)msg->CoEng_bHEM_loc) ? 2 : 4);
			mp->numEngMod2_mp = PlstCmpRead.nrInst;
			PlstCmpRead.uRawUnfltd = *msg->uRawPlst;
            /*2nd harmonic*/
            *msg->uRawPlst = DELIB_PLSTCMP_IMPL_PlstCmp(msg->PlstCmp2,
																		 msg->PlstCmpCal->nOff_C,
                                                                         msg->PlstCmpCal->tiOff_C,
                                                                         msg->PlstCmpCal2->tiHipFil_C,
                                                                         msg->PlstCmpCal2->tiAmpFilUp_C,
                                                                         msg->PlstCmpCal2->tiAmpFilDwn_C,
                                                                         msg->PlstCmpCal2->tiAmpFilMovmt_C,
                                                                         msg->PlstCmpCal2->facPhaGain_C, msg->PlstCmpCal2->tiPhaFil_C,
                                                                         msg->PlstCmpCal2->facOscGain_C,
																		 &PlstCmpRead);

            *msg->uRawPT1Fltd = SrvX_PT1S16(*msg->uRawPlst,msg->uRawPT1State,cal->tiRawVoltPT1,(sint32)(tiBtwCalls));
			
			mp->uRawPlstCmpFltd = *msg->uRawPlst;
			
			}
           #endif /*END OF (PLSTCMPSENS_FEAT == 1)*/

      }
      else
      {   if (cal->tiRawVoltPT1 == MAXSINT32)
	      {
		      *msg->uRawPT1Fltd = valRaw;
		  }
		  else
		  {
              *msg->uRawPT1Fltd = SrvX_PT1S16(valRaw,msg->uRawPT1State,cal->tiRawVoltPT1,(sint32)(tiBtwCalls));
		  }
      }
	  
}


						  
