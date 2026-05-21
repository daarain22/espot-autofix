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
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#ifndef _COMMON_H
#include "common.h"
#endif

#ifndef _APP_PREFILL_INF_H
#include "app_prefill_inf.h"
#include "app_prefill_priv.h"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define APP_ERROR_VALUE         0x7FFF  /* default value durring an error */
#define APP_CTCYCLE             2       /* 4ms = 2 * 2ms */
#define APP_CTCYCLE_CAN         5       /* 10ms = 5 * 2ms */
#define APP_SEND_SLOT           0       /* 0-4, slot for sending the message, can be optimized */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
#if APP_PREFILGENA_SY != FALSE
__PRAGMA_USE__vehdev__1_5ms__RAM__x16__START   /* Start Macro for resource optimisation          */
/* variable to store value of unjittered APP raw voltage */
static sint16 rAPPunJit1;
static sint16 rAPPunJit2;
static sint16 drAPPPrefilg;
static sint16 rAPPunJit2Old;         /* value of the last cycle */
static sint16 drAPPPrefilgOld;
__PRAGMA_USE__vehdev__1_5ms__RAM__x16__END     /* End  Macro for resource optimisation           */
#endif

__PRAGMA_USE__vehdev__1_5ms__RAM__x8__START     /* Start Macro for resource optimisation         */
#if APP_PREFILGENA_SY != FALSE
/* counter to enable each second time the calculation from the code (to calculate every 4ms) */
static uint8  ctAPPPre4ms;           /* proc. runs in 2ms task */
#endif

static uint8  ctAPPread;
__PRAGMA_USE__vehdev__1_5ms__RAM__x8__END       /* End  Macro for resource optimisation           */

/*
 ***************************************************************************************************
 * Initpart of APP - APP_Prefill_Proc
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__vehdev__HighSpeed__START            /*Start  Macro for resource optimisation */
void APP_Prefill_Proc_Ini(void)
{

  #if APP_PREFILGENA_SY != FALSE
    rAPPunJit1    = 0;
    rAPPunJit2    = 0;
    drAPPPrefilg   = 0;
    ctAPPPre4ms   = 0;
    rAPPunJit2Old = 0;
  #endif

    ctAPPread     = 0;

   #if APP_PREFILGENA_SY != FALSE
    drAPPPrefilgOld = 0;
   #endif

   #if APP_PREFILGENA_SY != FALSE
    APP_swtPrefilgEna = APP_swtPrefilgEna_C;
   #else
   APP_swtPrefilgEna = FALSE;
   #endif

   #if APP_PREFILGENA_SY != FALSE
     if (APP_swtPrefilgEna_C == TRUE)
     {
      /* Initialize DSQ status */
      DSM_RepSignalQuality(DSQ_APPPrefilg,
                           DSM_QUAL_1
                          );
     }
   #endif
   #if APP_PREFILGENA_SY != FALSE
   App_stSigQlyAppdrPrefill = APP_QUALINIT;
   #else
   App_stSigQlyAppdrPrefill = APP_SIGDSBLD;
   #endif

}
__PRAGMA_USE__CODE__vehdev__HighSpeed__END               /* End  Macro for resource optimisation */
/*
 ***************************************************************************************************
 * Bodypart of APP - APP_Prefill_Proc
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__vehdev__HighSpeed__START          /*Start  Macro for resource optimisation */
void APP_Prefill_Proc(void)
{
   #if APP_PREFILGENA_SY != FALSE
    sint16 uRawAPPPre;              /* raw value of the APP1 */
    sint16 rLinAPPPre;              /* APP1 lin. value */
    sint16 rDiffJit1;               /* input voltage differenz for unjittering */
    sint16 rDiffJit2;               /* input voltage differenz for unjittering */
    sint16 drAPPPre;                /* value of the gradient */
   #endif

    uint   stPrefilg;               /* Fid is set or reset */

   #if APP_PREFILGENA_SY != FALSE
    /* switch for activating of the prefill funktion */
    if(APP_swtPrefilgEna)
    {
       ctAPPPre4ms++;   /* increase counter */

       /* the code should only be calculated each second cycle */
       if(ctAPPPre4ms >= APP_CTCYCLE)
       {
            ctAPPPre4ms = 0;   /* reset counter */

			#if ((APP_SIGREADINGSRC_SC == 0) || (APP_SIGREADINGSRC_SC == 2))		/* ADC */
			
				#if (APP_SIGREADINGSRC_SC == 2)
					uRawAPPPre = 0; /*avoid unplausible values if App_swtSigReadingSrc_C is set wrong*/
					if (App_swtSigReadingSrc_C == (uint8)0)						/*ADC*/
				#endif	
					{
						/* assignment of APP1 return values */
						/* Read ADC-voltage for acceleration pedal sensor 1 */
						uRawAPPPre = Adc_Get(APP1_I_A);                             /* Raw Value */
					}
			#endif
			
			#if ((APP_SIGREADINGSRC_SC == 1) || (APP_SIGREADINGSRC_SC == 2))		/* SENT */
				#if (APP_SIGREADINGSRC_SC == 2)
					if (App_swtSigReadingSrc_C == (uint8)1)						/*SENT*/
				#endif	
				{
					if (SENT_GET_STAT_NEWFRMRCV((uint16)APP1_I_S_E) != (uint8)0)
					{
					  (App_stSentDataPre = Sent_GetData((uint16)APP1_I_S_E));
					  
					  if (BITWISEAND_U16_calc(SENT_GET_MSGSTATUS(App_stSentDataPre), APP_SENTSIGDEF_MSK) == (uint16)0)
					  {
						(App_uRawSentPre = Mul_limit_u16u8_s16(create_valuePreIMPL((uint8)SENT_GET_DATANIBBLE(App_stSentDataPre, (uint8)0), (uint8)SENT_GET_DATANIBBLE(App_stSentDataPre, (uint8)1), (uint8)SENT_GET_DATANIBBLE(App_stSentDataPre, (uint8)2)), (uint8)5));
					  }                         /* end if */
					  else
					  {
						/* To avoid MISRA warning */
					  }
					}
					else
					{
						/* To avoid MISRA warning */
					}
					
					(uRawAPPPre = App_uRawSentPre);
				}	
			#endif
			
            /* liniarisation and normalisation */
            rLinAPPPre = SrvX_IpoCurveS16(uRawAPPPre, APP_rLinAPP_CUR);     /* Lin Value */

            /* calculation of the raw value of the APP */
            /* if unjitter is enabled */
            if(APP_swtEnaUnJitPre1_C)
            {
                rDiffJit1 = SrvB_Abs16(SrvB_Sub16(rLinAPPPre,rAPPunJit1));
                /* if input difference is less then threshold keep outputvalue */
                if( rDiffJit1 <= APP_rAPPJit1_C )
                {
                    /* freeze value of uAPPunJit,so there is nothing to do */
                }
                /* else if input difference is greater the 2 times threshold copy input to output */
                else if( rDiffJit1 > (2L * APP_rAPPJit1_C) )
                {
                    rAPPunJit1 = rLinAPPPre;
                }
                /* else input difference is between threshold and 2*threshold*/
                /* 'add' threshold to output*/
                else
                {
                    /* input is less then output -> subtract threshold */
                    if(rLinAPPPre < rAPPunJit1)
                    {
                        rAPPunJit1 = SrvB_Sub16(rAPPunJit1,APP_rAPPJit1_C);
                    }
                    /* input is greater then output -> add threshold */
                    else
                    {
                        rAPPunJit1 = SrvB_Add16(rAPPunJit1,APP_rAPPJit1_C);
                    }
                }
            }
            /* else unjitter is disabled -> copy input to output */
            else
            {
                rAPPunJit1 = rLinAPPPre;
            }

            /* calculation of the gradientvalue */
            /* if unjitter is enabled */
            if(APP_swtEnaUnJitPre2_C)
            {
                rDiffJit2 = SrvB_Abs16(SrvB_Sub16(rLinAPPPre,rAPPunJit2));
                /* if input difference is less then threshold keep outputvalue */
                if( rDiffJit2 <= APP_rAPPJit2_C )
                {
                    /* freeze value of uAPPunJit,so there is nothing to do */
                }
                /* else if input difference is greater the 2 times threshold copy input to output */
                else if( rDiffJit2 > (2L * APP_rAPPJit2_C) )
                {
                    rAPPunJit2 = rLinAPPPre;
                }
                /* else input difference is between threshold and 2*threshold*/
                /* 'add' threshold to output*/
                else
                {
                    /* input is less then output -> subtract threshold */
                    if(rLinAPPPre < rAPPunJit2)
                    {
                        rAPPunJit2 = SrvB_Sub16(rAPPunJit2,APP_rAPPJit2_C);
                    }
                    /* input is greater then output -> add threshold */
                    else
                    {
                        rAPPunJit2 = SrvB_Add16(rAPPunJit2,APP_rAPPJit2_C);
                    }
                }
            }
            /* else unjitter is disabled -> copy input to output */
            else
            {
                rAPPunJit2 = rLinAPPPre;
            }

            /* calculate the diference between old and new value */
            drAPPPre = SrvB_Sub16( rAPPunJit2, rAPPunJit2Old );
            /* save actual value as old value */
            rAPPunJit2Old = rAPPunJit2;

            /* all mp send on one point */
            APP_uRawAPPPre_mp = uRawAPPPre;
            APP_rLinAPPPre_mp = rLinAPPPre;
            APP_drAPPPre_mp = drAPPPre;

            /* the real value will be sent, if there is no error on the APP, */
            /* else an error value will be sent */
            if (DSM_GetDscPermission(FId_APPPrefilg) && (MoFAPP_stLimpMsg == 0))
            {
                if ( (drAPPPre >= 0) && (drAPPPrefilgOld >= 0) )
                {
					drAPPPre = SrvB_Max_S16(drAPPPre, drAPPPrefilgOld);
                }
                else
                {
					drAPPPre = SrvB_Min_S16(drAPPPre, drAPPPrefilgOld);
                }

                drAPPPrefilg = drAPPPre;
                drAPPPrefilgOld = drAPPPre;
                stPrefilg = DSM_QUAL_ALL_OK;
				App_stSigQlyAppdrPrefill = APP_ALLOK;
            }
            else
            {
                rAPPunJit1 = APP_ERROR_VALUE;
                drAPPPrefilg = APP_ERROR_VALUE;
                /* reset period */
                drAPPPrefilgOld = 0;
                rAPPunJit2Old = 0;
                stPrefilg = DSM_QUAL_DEFAULT;
				App_stSigQlyAppdrPrefill = APP_DBLSNSRDEF;
            }
            DSM_RepSignalQuality(DSQ_APPPrefilg, stPrefilg);
       }

       /* send value at slot APP_SEND_SLOT 2ms within 10ms, start new period */
       if (ctAPPread == APP_SEND_SLOT)
       {
           APP_rAPPPrefilg = rAPPunJit1;
           APP_drAPPPrefilg = drAPPPrefilg;
           drAPPPrefilgOld = 0;
       }
    }
    else
    {
        /* if the prefill function is deactive an error value will be sent */
        /* and the DSQ set to defect */
        APP_rAPPPrefilg = APP_ERROR_VALUE;
        APP_drAPPPrefilg = APP_ERROR_VALUE;
        stPrefilg = DSM_QUAL_DEFAULT;
		App_stSigQlyAppdrPrefill = APP_SIGDSBLD;
        DSM_RepSignalQuality(DSQ_APPPrefilg, stPrefilg);
    }
   #else

    /* if the prefill function is deactive an error value will be sent */
    /* and the DSQ set to defect */
    APP_rAPPPrefilg = APP_ERROR_VALUE;
    APP_drAPPPrefilg = APP_ERROR_VALUE;
    stPrefilg = DSM_QUAL_DEFAULT;
    DSM_RepSignalQuality(DSQ_APPPrefilg, stPrefilg);
   #endif

    ctAPPread++;
    if (ctAPPread >= APP_CTCYCLE_CAN)
    {
        ctAPPread = 0;
    }
}

__PRAGMA_USE__CODE__vehdev__HighSpeed__END               /* End  Macro for resource optimisation */
/* begin of code for CREATE_VALUEPre_IMPL */
#if ((APP_SIGREADINGSRC_SC == 1) || (APP_SIGREADINGSRC_SC == 2))

static uint16 create_valuePreIMPL(uint8 nib_0, uint8 nib_1, uint8 nib_2)
{
  /* create_valuePre: sequence call #1  */
  /* return with expr from create_valuePre: min=0, max=65535, hex=1phys+0, limit=(maxBitLength: true, assign: true), zero incl.=true  */
  return Add_NOLIMIT_u32u16_u16(Add_NOLIMIT_u32u32_u32(Mul_NOLIMIT_u8u16_u32(nib_1, (uint16)2500), Mul_NOLIMIT_u8u16_u32(nib_0, (uint16)40000)) >> 7, MulShRight_NOLIMIT_u8u16_u16(nib_2, (uint16)625, 9));
}

#endif

/* end of code for CREATE_VALUEPre_IMPL */

