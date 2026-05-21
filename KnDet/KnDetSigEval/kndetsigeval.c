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
 * Knock detection filter Calculation
 *
 * This file contains the initialization of knock control filter calculation and the knock detection
 * and anti aliasing filter calculation .
 * The functions are called by the interrupt handler function at the end of the measurement window.
 *
 * \scope  INTERN
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * change description:
 * 02.10.12 Kluth
 * Adaption to MDG1
 * 14.06.13 Kluth
 * new filter
 * new ds- result adaption
 *
 ***************************************************************************************************
 */


#define KNDETSIGEVAL_ModId


/*
 ***************************************************************************************************
 * Includes (import needed interfaces)
 ***************************************************************************************************
 */

//#include PROJECT_H

#include "common.h"         /* standard data type definitions, compiler & target specific */
                            /* symbol definitions */
#include "epm.h"            /* EPM services */
#include "srvx.h"
#include "srvb.h"
#include <KnDetSigEval.d>        /* DAMOS definitions and declarations:
                                 *  - definitions of local RAMs, exported
                                 *    RAMs and Application Parameters
                                 *  - declarations of imported RAMs and
                                 *    Application Parameters  */
#include "KnDet_prot.h"     /* protected data in there    */
#include "KnDetSigEval.h"   /* modul specific header file */
#include "kndet_fadcctl.h"   /*Fadc service routines */
#include "kndet_pubconf.h" /*project specific configuration*/
#include "kndet_pub.h" /*external declaration of kndet_sigevalmem*/

 /*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


#ifndef SY_KSENCHN
  #error >>>> 'SY_KSENCHN' undefined!
#endif
    #if ( (SY_KSENCHN < 1) || (SY_KSENCHN > 3) )
        #error >>>> 'SY_KSENCHN' out of range! Only 1, 2 and 3 allowed.
    #endif

#ifndef SY_KSENFLT
  #error >>>> 'SY_KSENFLT' undefined!
#endif

#if ( (SY_KSENFLT < 1) || (SY_KSENFLT > 10) )
   #error >>>> 'SY_KSENFLT' out of range! Only 1...10 allowed.
#endif

#ifndef SY_KRZMF
  #error >>>> 'SY_KRZMF' undefined!
#endif

void KnDetSigEval_Proc_FirstSync(void);


 /*
 ***************************************************************************************************
 * Variables: define globals and statics
 ***************************************************************************************************
 */

 /* Circular buffer configuration for DMA - For Signal Evaluation*/
#define     SIGEVALMEMCONF       0x9   /* Ciruclar Buffer(for DS data) length: 512 Bytes*/
#define     SIGEVALMEMLEN        (1<< (SIGEVALMEMCONF -1))   /* Circular Buffer configuration for Signal Evaluation*/
#define     SIGEVALMEMLEN_1      (SIGEVALMEMLEN -1)          /* Circular Buffer length mask*/
#define     LAENGE_RINGPUFFER   (SIGEVALMEMLEN*2)
#define FILTERBUFFERLENGTH 95 /*length buffer of filtered data = 85 dma block length + 10 latency*/
#define     KEKOEFFANZ          (0x1C)                      /* taps KE-Filter (28) */
#define     MASKFILSEL          (0x0F)        /* mask filter selection (lim num fil in data base) */
#define SHFILTERS   (0x04)                /* shift filter */



static uint32  keloops;                    /* number loops KE filter */
static uint16 KnDet_nrValDly;   /*number for delay values*/
static sint32 KnDet_GainCorrnFac; /*Gain correction factor*/
static sint32 KnDet_OffsCorrnFac;  /*Offset correction factor*/
static sint16 KnDet_MeanWinBgn;
static sint16 KnDet_MeanWinEnd;


#ifdef KNDET_WA_JDP_RAM /* workaround JDP Cut1 DMA-problem: transfer of 16 bit via dma not possible*/
    #define KNDET_MEMLAY_START_SEC_512_ALIGNED
    #include "kndetsigeval_privmemmap.h"
    static sint16 KnDet_SigEvalMem_tmp[SIGEVALMEMLEN];  /*buffer in core Ram*/
    #define KNDET_MEMLAY_STOP_SEC_512_ALIGNED
    #include "kndetsigeval_privmemmap.h"
    RBA_MEMLAY_USE_SYSRAM_A512(sint16, KnDet_SigEvalMem[SIGEVALMEMLEN]); /*buffer in systemram for dma transfer*/
#else
    #define KNDET_MEMLAY_START_SEC_512_ALIGNED
    #include "kndetsigeval_privmemmap.h"
    sint16 KnDet_SigEvalMem[SIGEVALMEMLEN];
    #define KNDET_MEMLAY_STOP_SEC_512_ALIGNED
    #include "kndetsigeval_privmemmap.h"
    #define KnDet_SigEvalMem_tmp KnDet_SigEvalMem
#endif

static uint32  KnDet_idxOldVal;             /* index old address in DMA circular buffer */
static uint32  KnDet_idxOldValTmp;             /* index old address in DMA circular buffer for copy*/

static uint16  KnDet_numNewVal;            /* number new measurement datas */

#define KNDET_MEMLAY_START_SEC_8_ALIGNED
#include "kndetsigeval_privmemmap.h"
/* ram array with KE filter coefficients */
static sint16  KnDet_SigEvalCoef[56 * SY_KSENCHN];
/*filter results*/
static sint16  KnDet_SigEvalMemFlt[FILTERBUFFERLENGTH + 25]; /*length:  85 Subblock length + 25 copy end + 10 latency*/
#define KNDET_MEMLAY_STOP_SEC_8_ALIGNED
#include "kndetsigeval_privmemmap.h"


/*values only for testing*/
#if (SY_KRZMF > 0)
static uint32 KnDet_temp_idx0;
static uint32 KnDet_temp_idx1;
#endif

/***************************/
/* function initialization */
/***************************/

#define START_SECTION_Fast_Codemem
#include "pragma.h"
void KnDetSigEval_Proc_FirstSync(void)
{
   uint16  i_cnt=0;                  /*counter for loops*/
   /********************/
   /* block initialize */
   /********************/
   SET_KnDet_bNewEval;
   KnDet_nrValDly = KnDet_GetNrValDly();
    for (i_cnt = 0; i_cnt < (56 * SY_KSENCHN); i_cnt++)
    {
        KnDet_SigEvalCoef[i_cnt] = NULL;
    }

}   /* end of KnDetSigEval_Ini */
#define STOP_SECTION_Fast_Codemem
#include "pragma.h"



/******************************/
/* function signal evaluation */
/******************************/
void KnDetSigEval(uint32 KnDet_idxNewVal, boolean KnDet_bWinEnd)
/* destination_pointer: pointer to actual FADC-datas */
{
    uint32  temp_u32;
    uint32  temp1_u32 = 0;
    uint32 temp2_u32 = 0;
    uint32  temp_currbgn = 0;
    sint32  temp_s32;
    sint32  temp1_s32;
    sint16 temp_s16;
    uint16  i_cnt;                  /*counter for loops*/
    uint16  i_tmp=0;
    uint8   i_tb;
    SrvX_FirCircubuf_t data_source;
    SrvX_FirCircubuf_t data_destination;

    #if (SY_KRZMF > 0)
		uint32 temp_val_s1;
		uint32 temp_val_s2;
		uint32 temp_cnt_s1;
		uint32 temp_cnt_s2;
		uint8 temp_idx0;
		uint8 temp_idx1;
        bit b_tempstate;

	#endif


    /* - 1 because of post increment after writing convertion results thru DMA */
    /* underflow detection*/
    if (KnDet_idxNewVal == 0)
    {
        KnDet_idxNewVal = SIGEVALMEMLEN_1;
    }
    else
    {
        KnDet_idxNewVal = KnDet_idxNewVal - 1;
    }


    /************************************/
    /* block initialize-new-calculation */
    /************************************/

    /* calculation of filter address of channel 1...3 */
    if (GET_KnDet_bNewEval)
    {
        KnDet_GainCorrnFac = (sint32) (KnDet_GetGainCorrnFac());
        KnDet_OffsCorrnFac = KnDet_GetOffsCorrnFac();
        for (i_tb=NULL; i_tb < SY_KSENCHN ; i_tb++)
        {
            /* reset integration value at MWE */
            KnDet_vNewIntegWinEnd[i_tb] = NULL;
            /*copy filter coefficients*/
            temp_u32 = SrvB_RangeLimiter_U32( (((uint32)KnDet_numFltNew >>  (i_tb * SHFILTERS)) & MASKFILSEL),
                    (uint32)NULL, (uint32)(SY_KSENFLT - 1) )  * KEKOEFFANZ ;
            temp1_u32 =6 + ( i_tb *56);
            i_tmp=(uint16) (49 + temp1_u32);
            for (i_cnt = 0; i_cnt <  25; i_cnt++)
            {
                /* IGNORE RULE 2814: counter allways greater zero */
                KnDet_SigEvalCoef[i_cnt + temp1_u32]=(sint16)KWB_KnDet_CoefFlt_CA(temp_u32 + i_cnt);
                /* IGNORE RULE 2814: counter allways greater zero */
                KnDet_SigEvalCoef[i_tmp]=(sint16)KWB_KnDet_CoefFlt_CA(temp_u32 + i_cnt);
                i_tmp--;
            }
        }

        KnDet_stSigEval     = NULL;
        KnDet_numValMeasWin = NULL;

      /* Block calc ind within block ini_indicies_amw */
      #if (SY_KRZMF > 0)
        KnDet_ctInctmp = (sint32)  EpmHCrS_ctInc;
        KnDet_ctIncErr = -1;
        b_tempstate = TRUE;

        while (b_tempstate && (KnDet_ctIncErr < 3))
        {
            KnDet_phiCurrPos = EpmSrv_CnvInc2AgAbs(KnDet_ctInctmp);
            /* 2730 ink = 60 Grad KW */
            if ((EpmHCrS_GetBufSegRaw(KnDet_phiCurrPos, 2730, &KnDet_tiSeg)) == 1)
            {
                b_tempstate = TRUE;

                /* first if-condition not neccessary since already in that case */
                if (KnDet_ctInctmp == 0)
                {
                    KnDet_ctInctmp= (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY_SY);
                }
                KnDet_ctInctmp = KnDet_ctInctmp - 1;
            }
            else
            {
                b_tempstate = FALSE;
            }

            KnDet_ctIncErr = KnDet_ctIncErr + 1;
        }

        if (b_tempstate == TRUE)
        {
            SETBIT_B(KnDet_stSigEval, 7);
        }
        else
        {
            /* 2730 ink = 60 Grad KW */
            /*KnDet_tiSeg and KnDet_phiAddMeasWinEnd could not be negativ, therfore cast to uint32 */
            KnDet_idxIntegVal[0] = (uint32)(((KnDet_tiSeg /200)  * (KnDet_phiAddMeasWinEnd)) / 2730);

            if (KnDet_idxIntegVal[0] < 31)
            {
                SETBIT_B(KnDet_stSigEval, 4);
            }
            /*KnDet_tiSeg and KnDet_phiKnMeasWinBgn could not be negativ, therfore cast to uint32 */
            KnDet_idxIntegVal[1] = (uint32)(((KnDet_tiSeg / 200)  * (KnDet_phiKnMeasWinBgn)) /2730);
        }

        KnDet_ctNumValAddWin = NULL;
        for (i_tb = NULL; i_tb < SY_KSENCHN; i_tb++)
        {
            KnDet_vNewAddIntegWinEndArr[i_tb] = NULL;
            KnDet_vNewIntegTmp[i_tb] = NULL;
        }

      #endif

    }  /* end of (GET_KnDet_bNewEval == TRUE) */


    /****************************/
    /* block ini_integ_progress */
    /****************************/

    /* calculation number of new measurement data */
    if (KnDet_idxNewVal < KnDet_idxOldVal)
    {
        /* IGNORE RULE 2911: No wrap around, all values smaller than uint16 */
        temp_u32 =  (KnDet_idxNewVal + SIGEVALMEMLEN) - KnDet_idxOldVal;
    }
    else
    {
        temp_u32 =  KnDet_idxNewVal - KnDet_idxOldVal;
    }
    KnDet_numNewVal =  (uint16) temp_u32;


    /**********************/
    /* block verification */
    /**********************/

    /* verification number of data within block */

    KnDet_numValMeasWin = KnDet_numNewVal + KnDet_numValMeasWin;

    /* first TB < 51 + number of delay  values */
    if( (KnDet_numNewVal < (51 + KnDet_nrValDly)) && GET_KnDet_bNewEval )
    {
        KnDet_numNewVal = 0;
        SETBIT_B(KnDet_stSigEval,0);
    }


    /* number of values to be evaluated is greater than buffer length for storage if result */
    if (KnDet_numNewVal >= FILTERBUFFERLENGTH)
    {
        KnDet_numNewVal = 0;
        SETBIT_B(KnDet_stSigEval,1);
    }


    /* diagnosis evaluation */
    if(KnDet_ReqSigEvalMode == 1)
    {
       SETBIT_B(KnDet_stSigEval,2);
    }

    /**************************************/
    /* block initialize block calculation */
    /**************************************/
    KnDet_idxOldValTmp = KnDet_idxOldVal;             /* index old address in DMA circular buffer  for copy*/

    /* store old index of data */
    KnDet_idxOldVal = KnDet_idxNewVal;

    /* MISRA RULE 12.4 VIOLATION: The right hand operand of '&amp;&amp;' or '||' has side effects.  MISRA-C:2004 Rule 12.4;no side effects only get bit   */
    if( ((KnDet_numNewVal == 0) && !KnDet_bWinEnd) || ((KnDet_ReqSigEvalMode ==1) && !GET_KnDet_bNewEval )
        || GETBIT_B(KnDet_stSigEval,0) || GETBIT_B(KnDet_stSigEval,1)
         #if (SY_KRZMF > 0)
            || GETBIT_B(KnDet_stSigEval, 7)
        #endif
      )
    {
      if (KnDet_bWinEnd == 0)
      {
         CLR_KnDet_bNewEval;
      }
      else
      {
         SET_KnDet_bNewEval;
         KnDet_numValTmpMeasWin = KnDet_numValMeasWin;
         if (KnDet_numValMeasWin > KnDet_nrValDly)
         {
             KnDet_numValMeasWin = (uint32) (KnDet_numValMeasWin - KnDet_nrValDly);
         }
      }
      /* break */
    }
    else
    {

       /*******************/
       /* block frac-calc */
       /*******************/

       /* copy and shift of data   */
       if ( !((KnDet_numNewVal == 0) && KnDet_bWinEnd) )
       {
            SET_KnDet_bEnaSigEval;
            temp_s32 = (sint32)(KnDet_idxOldValTmp) - 24; /*shift of data by 25*/
            if (temp_s32 < 0)
            {
                temp_s32 = temp_s32 + SIGEVALMEMLEN;
            }
            temp_currbgn= (uint32) temp_s32; /*current begin of new data after correction and shift*/
            temp2_u32 = (KnDet_idxOldValTmp +1) & (SIGEVALMEMLEN_1);
            /*correction of sampled data with offset and gain*/
			if (KnDet_OffsCorrnFac==NULL)
			{
				for (i_tb = NULL; i_tb < KnDet_numNewVal; i_tb++)
				{
					temp_u32 = (temp2_u32  + i_tb)& (SIGEVALMEMLEN_1); /*index read data*/
					temp1_u32 =  (temp_currbgn + i_tb) & (SIGEVALMEMLEN_1); /*index store data*/
					temp_s32 = ((sint32)(KnDet_SigEvalMem[temp_u32])*KnDet_GainCorrnFac)/1000;
					KnDet_SigEvalMem_tmp[temp1_u32]=  SrvB_TypeLimiter_S32_S16(temp_s32);
				}
			}
			else
			{
				for (i_tb = NULL; i_tb < KnDet_numNewVal; i_tb++)
				{
					temp_u32 = (temp2_u32  + i_tb)& (SIGEVALMEMLEN_1); /*index read data*/
					temp1_u32 =  (temp_currbgn + i_tb) & (SIGEVALMEMLEN_1); /*index store data*/
					temp_s32 = (((sint32)KnDet_SigEvalMem[temp_u32]+KnDet_OffsCorrnFac)*KnDet_GainCorrnFac)/1000;
					KnDet_SigEvalMem_tmp[temp1_u32]=  SrvB_TypeLimiter_S32_S16(temp_s32);
				}
            }
        }

        else
        {
            CLR_KnDet_bEnaSigEval;
        }


       /*************************************/
       /* block copy-at-begin-and-diagnosis */
       /*************************************/
       if (GET_KnDet_bNewEval) /* measurement window begin */
       {
           /* source */
           temp_s32=0;
           temp_u32 = (temp_currbgn + KnDet_nrValDly) & (SIGEVALMEMLEN_1); /*first 8 values can not be used*/
           /*calculation of diagnosis result, average of first 50 values*/
           if (KnDet_ReqSigEvalMode == 1)
           {
               for (i_tb = 0; i_tb < 50; i_tb++)
               {
                   temp_s32 = temp_s32 + KnDet_SigEvalMem_tmp[(i_tb + temp_u32) & (SIGEVALMEMLEN_1)];
               }
               temp_s32 = temp_s32/50;
               KnDet_NewDiagRes = SrvB_TypeLimiter_S32_S16 (temp_s32);
           }
           /*calculation of initialize value for data, average of first 20 values*/
           else
           {
               for (i_tb = 0; i_tb < 20; i_tb++)
               {
                   temp_s32 = temp_s32 + KnDet_SigEvalMem_tmp[(i_tb + temp_u32) & (SIGEVALMEMLEN_1)];
               }
               temp_s32 = temp_s32/20;
               temp_s16 = SrvB_TypeLimiter_S32_S16 (temp_s32);
               KnDet_MeanWinBgn = temp_s16;
               /*copy initiliazation value before current data*/
               temp1_s32 =(sint32)( temp_currbgn  + KnDet_nrValDly) - 24; /* 18 = first 8 values can not be used; 24 = ini values*/
               if (temp1_s32 < 0)
               {
                   temp1_s32 = temp1_s32 + SIGEVALMEMLEN;
               }
               for (i_tb = 0; i_tb < 24; i_tb++)
               {
                   /* MISRA RULE 12.7 VIOLATION: Bitwise operations on signed data will give implementation defined results. ; REFERENCE - ISO:C90-6.3 MISRA-C:2004 Rule 12.7; temp1_s32 contains only positiv values */
                   KnDet_SigEvalMem_tmp[(i_tb + temp1_s32) & (SIGEVALMEMLEN_1)] = temp_s16;
               }
           }
       } /* end if(KnDet_bNewEval) */


       if (KnDet_ReqSigEvalMode == 1)
       {
           PUT_KnDet_bNewEval(KnDet_bWinEnd);
       }
       /*********************/
       /* block copy-at-end */
       /*********************/
       else /* of (KnDet_ReqSigEvalMode == 1) */
       {

           if (KnDet_bWinEnd) /* measurement window end */
           {
                /* base address base/destination */
               if ( (KnDet_numNewVal == 0) && KnDet_bWinEnd )
               {
                   temp_s32 = (sint32)(KnDet_idxOldValTmp) - 24; /*shift of data by 25*/
                   if (temp_s32 < 0)
                   {
                       temp_s32 = temp_s32 + SIGEVALMEMLEN;
                   }
                   temp_currbgn= (uint32) temp_s32; /*current begin of new data after correction and shift*/
               }
               /*calculation of initialize value for data, average of last 20 values*/
               temp_s32=(sint32)(temp_currbgn)-20;
               if (temp_s32 < 0)
               {
                   temp_s32 = temp_s32 + SIGEVALMEMLEN;
               }
               temp_u32 = ((uint32)(temp_s32) + KnDet_numNewVal) & (SIGEVALMEMLEN_1); /*begin off last 20 values*/
               temp_s32=0;
               for (i_tb = 0; i_tb < 20; i_tb++)
               {
                   temp_s32 = temp_s32 + KnDet_SigEvalMem_tmp[(i_tb + temp_u32) & (SIGEVALMEMLEN_1)];
               }
               temp_s32 = temp_s32/20;
               temp_s16 = SrvB_TypeLimiter_S32_S16 (temp_s32);
               KnDet_MeanWinEnd = temp_s16;
               /*copy initiliazation value behind current data*/
               temp_u32 = (temp_currbgn + KnDet_numNewVal) & (SIGEVALMEMLEN_1); /*first value at end of block*/
               for (i_tb = 0; i_tb < 25; i_tb++)
               {
                   KnDet_SigEvalMem_tmp[(i_tb + temp_u32) & (SIGEVALMEMLEN_1)] = temp_s16;
               }

           } /* end of if (KnDet_bWinEnd) */

           /*******************/
           /* block KE-filter */
           /*******************/

           if(GET_KnDet_bEnaSigEval)
           {
               if(GET_KnDet_bNewEval)
               {

                   if(KnDet_bWinEnd)
                   {
                       keloops = KnDet_numNewVal - KnDet_nrValDly;
                   }
                   else
                   {
                       keloops = (uint32)((sint16)KnDet_numNewVal - (sint16)KnDet_nrValDly-25);
                   }
               }
               else
               {
                   if(KnDet_bWinEnd)
                   {
                       keloops = KnDet_numNewVal + 25;
                   }
                   else
                   {
                       keloops = KnDet_numNewVal;
                   }
               }
           }
           else  /* of GET_B_KnDet_bEnaSigEval */
           {
               keloops = 25;
           }

           if(GET_KnDet_bNewEval)
           {
               temp_u32 = (temp_currbgn + 25 + KnDet_nrValDly) & (SIGEVALMEMLEN_1);
           }
           else
           {
               temp_u32 =  (temp_currbgn);
           }
#if (SY_KRZMF > 0)
		   /*calculation of indices for storage of intermediate values*/
           temp_s32 = ((sint32)KnDet_idxIntegVal[0] - (sint32)KnDet_ctNumValAddWin) +1;
		   if ((temp_s32 > (sint32) keloops)||(temp_s32 <= 0))
		   {
				temp_idx0 = 0;
				temp_cnt_s1 = 0;
		   }
		   else
		   {
				temp_idx0 = 1;
				temp_cnt_s1 = (uint32) temp_s32;
		   }
		   temp_s32 = ((sint32)KnDet_idxIntegVal[1] - (sint32)KnDet_ctNumValAddWin) +1;
		   if ((temp_s32 > (sint32) keloops)||(temp_s32 <= 0))
		   {
				temp_idx1 = 0;
				temp_cnt_s2 = 0;
		   }
		   else
		   {
				temp_idx1 = 2;
				temp_cnt_s2 = (uint32) temp_s32;
		   }
           if (temp_cnt_s1 > temp_cnt_s2)
           {
                temp1_u32 = temp_cnt_s1;
                temp_cnt_s1 = temp_cnt_s2;
                temp_cnt_s2 = temp1_u32;
                temp_idx0 = 2;
                if (temp_idx1 == 2)
                {
                    temp_idx1 = 1;
                }
           }

		   #endif


           for (i_tb = NULL; i_tb < SY_KSENCHN; i_tb++)
           {
               data_source.Bufx = &KnDet_SigEvalMem_tmp[0];
               data_source.offs = (sint16) (temp_u32);
               data_source.bufSize = SIGEVALMEMLEN;
               data_destination.Bufx = &KnDet_SigEvalMemFlt[0];
               data_destination.offs= 0;
               data_destination.bufSize=120;
                SrvX_FirFilterCalc_S16(&data_source, &data_destination, (uint16)keloops, &KnDet_SigEvalCoef[i_tb*56], 56);
                temp2_u32 =  KnDet_vNewIntegWinEnd[i_tb];
#if (SY_KRZMF > 0)
				for (i_cnt = 0; i_cnt < temp_cnt_s1; i_cnt++)
                {
                    temp2_u32 = temp2_u32 + (uint32)(SrvB_Abs16((sint32)KnDet_SigEvalMemFlt[i_cnt]));
                }
				temp_val_s1 = temp2_u32;
				for (i_cnt = (uint16) temp_cnt_s1; i_cnt < temp_cnt_s2; i_cnt++)
                {
                    temp2_u32 = temp2_u32 + (uint32)(SrvB_Abs16((sint32)KnDet_SigEvalMemFlt[i_cnt]));
                }
				temp_val_s2 = temp2_u32;
#endif
#if (SY_KRZMF > 0)
				for (i_cnt = (uint16) temp_cnt_s2; i_cnt < keloops; i_cnt++)
#else
				for (i_cnt = 0; i_cnt < keloops; i_cnt++)
#endif
                {
                    temp2_u32 = temp2_u32 + (uint32)(SrvB_Abs16((sint32)KnDet_SigEvalMemFlt[i_cnt]));
                }
               KnDet_vNewIntegWinEnd[i_tb] = temp2_u32;
#if (SY_KRZMF > 0)
				if (temp_idx0 == 1)
				{
				   KnDet_vNewAddIntegWinEndArr[i_tb] =  temp_val_s1;
				   KnDet_temp_idx0 = KnDet_ctNumValAddWin + temp_cnt_s1;
				}
				else if (temp_idx0 == 2)
				{
				   KnDet_vNewAddIntegWinEndArr[i_tb] =  temp_val_s2;
				   KnDet_temp_idx0 = KnDet_ctNumValAddWin + temp_cnt_s2;
				}
				else
				{
				}
			    if (temp_idx1 == 1)
				{
					KnDet_vNewIntegTmp[i_tb] =  temp_val_s1;
					KnDet_temp_idx1 = KnDet_ctNumValAddWin + temp_cnt_s1;
				}
			    else if (temp_idx1 == 2)
				{
					KnDet_vNewIntegTmp[i_tb] =  temp_val_s2;
					KnDet_temp_idx1 = KnDet_ctNumValAddWin + temp_cnt_s2;
				}
				else
				{
				}
#endif
           }
           #if (SY_KRZMF >0)
           KnDet_ctNumValAddWin = KnDet_ctNumValAddWin + keloops;
           #endif

          if (KnDet_bWinEnd)
          {
            SET_KnDet_bNewEval;
            KnDet_vValOffs = (KnDet_MeanWinBgn + KnDet_MeanWinEnd)/2;
            KnDet_numValTmpMeasWin = KnDet_numValMeasWin;
            if (KnDet_numValMeasWin > KnDet_nrValDly)
            {
                KnDet_numValMeasWin = (uint32) (KnDet_numValMeasWin - KnDet_nrValDly);
            }

            #if (SY_KRZMF > 0)

           /******************/
           /* calc_integ_amw */
           /******************/
           /* Calcualtion of integrator values at mw end */
            if (!(KnDet_idxIntegVal[0] < KnDet_ctNumValAddWin))
            {
                SETBIT_B(KnDet_stSigEval, 6);
            }

            if (KnDet_idxIntegVal[1] < KnDet_ctNumValAddWin)
            {
                for (i_tb=0; i_tb < SY_KSENCHN; i_tb++)
                {
                   KnDet_vNewIntegWinEnd[i_tb] = KnDet_vNewIntegWinEnd[i_tb] - KnDet_vNewIntegTmp[i_tb];
                }

            }
            else
            {
                SETBIT_B(KnDet_stSigEval, 5);
            }
          #endif
          }
          else
          {
            CLR_KnDet_bNewEval;
          }
       } /* of (KnDet_ReqSigEvalMode == 1) */
   } /* end of (KnDet_numNewVal == 0) */
}







