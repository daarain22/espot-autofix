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





#define     DMDFOF_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */


#include    "dsm.h"
#include    "syc.h"
#include   <services.h>
#include   "eep.h"         /* Include interface for EEP Interfaces             */

#include   "misfdet.h"
#include   <dmdfof.d>

/*AVS specific include*/
#if (MISFDET_NUMCYLMAX_SC > 2)
	#if (((MISFDET_VAR_SY == 3)||(MISFDET_VAR_SY == 5))&&(ECU_GENR_SY == 6))
		#ifndef _AVS_H
			/* AvsId_MisfDet_swtRstAdpn */
			#include "avs.h"
		#endif
	#endif
#endif
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */


/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/
#ifndef MISFDET_VAR_SY
	 #error >>>> 'MISFDET_VAR_SY' not defined!
#endif
#ifndef MISFDET_NUMCYLMAX_SC
    #error >>>> 'MISFDET_NUMCYLMAX_SC' undefined!
#endif
#ifndef NUMCYLCAL_SY
    #error >>>> 'NUMCYLCAL_SY' undefined!
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)

    #ifndef SY_CVT
        #error >>>> 'SY_CVT' undefined!
    #endif
    #ifndef SY_PTL
        #error >>>> 'SY_PTL' undefined!
    #endif
    #ifndef SY_DMDSEGV
        #error >>>> 'SY_DMDSEGV' undefined!
    #endif
    #ifndef SY_DMDZMS
        #error >>>> 'SY_DMDZMS' undefined!
    #endif
    #ifndef SY_FOFSMPN
        #error >>>> 'SY_FOFSMPN' undefined!
    #endif
    #ifndef SY_FOFHEV
        #error >>>> 'SY_FOFHEV' undefined!
    #endif
    #ifndef SY_HEV
        #error >>>> 'SY_HEV' undefined!
    #endif
    #ifndef MISFDET_ADPNDATAEEP_SC
        #error >>>> 'MISFDET_ADPNDATAEEP_SC' undefined!
    #endif

    #if ((SY_HEV > 0) && (SY_DMDZMS > 0))
        #ifndef SY_DMDSTQ
            #error >>>> 'SY_DMDSTQ' not defined!
        #endif
    #endif
    #if (SY_DMDSEGV > 0)
        #ifndef SY_STERVK
            #error >>>> 'SY_STERVK' undefined!
        #endif
    #endif
    #if ((SY_DMDSEGV > 0) && (SY_STERVK != 0))
        #ifndef EXH2BNKACTVNTYPSEL_SC 
            #error >>>> 'EXH2BNKACTVNTYPSEL_SC' undefined!
        #endif
    #endif
    #if ((SY_HEV > 0) && (SY_DMDSEGV > 0))
        #ifndef SY_DMDADAP
            #error >>>> 'SY_DMDADAP' undefined!
        #endif
    #endif
    #if (SY_DMDSEGV > 0)
        #ifndef STNETH_SY
            #error >>>> 'STNETH_SY' undefined!
        #endif
    #endif
    #if (SY_FOFSMPN<5)
        #error >>>> 'SY_FOFSMPN' too small; must be at least 5
    #endif
    /* Define-Constants                                                     */
    /* ================                                                     */

    #define ANZ_AVR     17
    #if(ANZ_AVR > 37)
        #error >>>> 'ANZ_AVR' too big
    #endif
    #define ZYL_DELAY   (ANZ_AVR >> 1)
    #define ZYL_CORR    (ZYL_DELAY % MISFDET_NUMCYLENG_SC)

    /* wc = 0.3333 */
    #define _C0      0.002745960375f,
    #define _C1      0.004511825277f,
    #define _C2      0.000000000000f,
    #define _C3     -0.019988703437f,
    #define _C4     -0.037070464802f,
    #define _C5      0.000000000000f,
    #define _C6      0.118799735369f,
    #define _C7      0.264980941899f,
    #define _C8      0.332041410301f
    #define _C9
    #define _C10
    #define _C11
    #define _C12
    #define _C13
    #define _C14
    #define _C15
    #define _C16
    #define _C17
    #define _C18
    #define _C19

    #define _1P0          0x8000UL
    #define _1P0L         0x80000000UL
    #define _20sec        20
    #define FLMXOFKH_DEL  2
    #define SPANDIVMAX    8
    #define FOFSTAT_READY 0
    #define FOFSTAT_BEGIN 2
    #define RESOL_REFINE  (720.0f / (5.0f * (real32)MISFDET_NUMCYLENG_SC))
    #define ANZ_ADAP_ZYL  (( MISFDET_NUMCYLENG_SC /( 2UL-(MISFDET_NUMCYLENG_SC & 1UL)) ) - 1UL)
    #define ANZ_UNADAP_ZYL (MISFDET_NUMCYLENG_SC - ANZ_ADAP_ZYL)

    #if ((SY_HEV > 0) && (SY_DMDZMS > 0))
    #define FACAVGNCALC   (uint32)(240.0e9f / ((real32)(SY_DMDSTQ * MISFDET_NUMCYLENG_SC * 256UL)))
    #endif

    #define DELAYARRAYSIZE 20
#else
    #define FOFSTAT_READY 0
#endif

     /*{constant_definition...}*/

     /* Macros Local To This Module                                          */
     /* ===========================                                          */
#if (MISFDET_NUMCYLMAX_SC > 2) 
	#if(ECU_GENR_SY >= 6)
	#define dwkrz		IKCtl_agKnkRtdt_as8
	#endif
#endif
     /*{macro_definition...}*/

#if (MISFDET_NUMCYLMAX_SC > 2)
    static uint8 dmdfof_reset_timeout_ctr;
    static uint8 dmdfof_fcmclr_ctr;


    #if (SY_DMDSEGV>0)
    static uint8 flmxofkh_delctr;
    #endif

    #if ((SY_HEV > 0) && (SY_DMDZMS > 0) && (MISFDET_VAR_SY != 11))
    static uint8  nActFastDel_idx;
    static sint16 nActFastDelArr[DELAYARRAYSIZE];
    #endif


    static real32 avr_array[2*ANZ_AVR];
    static real32 * const ts_array = &avr_array[ZYL_DELAY];
    static const real32 filt_coef[ZYL_DELAY+1] = { _C0  _C1  _C2  _C3  _C4  _C5  _C6  _C7  _C8  _C9
                                                   _C10 _C11 _C12 _C13 _C14 _C15 _C16 _C17 _C18 _C19};

    /* Local Prototypes (attribute static)                                  */
    /* ===================================                                  */

    /* Declarations (Prototypes) of functions, only used in this module     */

    static void init_dmdfof (void);
    static void reset_dmdfof (void);
    #if (SY_DMDSEGV > 0)
      static void reset_kh_dmdfof(void);
    #endif
    static uint16 fsof_median (uint16 *ptr);
    static uint16 calc_xs (real32 const *ptr_ts, real32 const *coef);

#endif
/*{static_function_prototype...}*/


/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/
void dmdfof_syn(void);
#if (MISFDET_NUMCYLMAX_SC > 2)
    void dmdfof_ini(void);
    void dmdfof_2ms(void);
    void dmdfof_100ms(void);
    void dmdfof_1000ms(void);
    void dmdfof_Proc_DSM_Clear(void);
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
    /****************************************************************
    process: dmdfof_ini
    purpose:
    ****************************************************************/
    #define START_SECTION_Task_rini
    #include "pragma.h"
    void dmdfof_ini(void)
    {
        IF_NUMCYL_GT_2
        {
            uint32 i;
            uint16 *ptr1_u16;

        #if(MISFDET_ADPNDATAEEP_SC == 0)
            if(GET_B_pwf)
            {
                init_dmdfof();
            #if (SY_DMDSEGV > 0)
                fofreszkh=0;
            #endif
            }
        #else
            {
                uint8 temp_u8;        
    
                init_dmdfof();
    
                (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_EEPFIRSTWRITE_ST_U8, &temp_u8);
                PUT_EepFirstWrite_st(temp_u8 != 0);
        
                if(GET_EepFirstWrite_st)
                {
                    (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_B_FOFR_U8, &temp_u8);
                    PUT_B_fofr(temp_u8>0);
                    (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_B_FOFREOL_U8, &temp_u8);
                    PUT_B_fofreol(temp_u8>0);
                  #if(SY_DMDSEGV > 0)
                  	  (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_B_FOFRKH_U8, &temp_u8);
                      PUT_B_fofrkh(temp_u8>0);
                  #endif
                    (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_FOFRESZ_U8, &fofresz);
                  #if ((MISFDET_NUMCYLMAX_SC==4) && (NUMCYLCAL_SY==0))
                      (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_FSEOF1_U16, &fseof1[0]);
                    #if(SY_DMDSEGV > 0)
                      (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_FSEOF1KH_U16, &fseof1kh[0]);
                    #endif
                  #else
                      (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_FSEOF1_AU16, fseof1);
                    #if(SY_DMDSEGV > 0)
                      (void)Eep_ReadRam(EEP_DMDFOF_VERS_2_FSEOF1KH_AU16, fseof1kh);
                    #endif
                  #endif
                }
            }
        #endif

            idx_write = ZYL_DELAY;
            spanxsfof = _1P0;

            ptr1_u16 = xs;
            for(i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                *ptr1_u16 = _1P0;
                ptr1_u16++;
            }

            for(i=0; i<ANZ_ADAP_ZYL; i++)
            {
        #if (SY_DMDSEGV > 0)
                fsof1kh[i]     = (uint32)fseof1kh[i]<<16;
        #endif
                fsof1[i]       = (uint32)fseof1[i]<<16;
                fsofmedi_w[i]  = _1P0;
                dfsofmedi_w[i] = _1P0;
            }

            #if (SY_DMDSEGV > 0)
                #if (SY_STERVK != 0)
                    #if(EXH2BNKACTVNTYPSEL_SC == 1) 
                        if( (GET_B_gaeing) && (CONCW_stExh2Bnk ? (GET_B_gaeing2) : TRUE))
                    #else
                        if( (GET_B_gaeing) && (GET_B_gaeing2))
                    #endif
                #else
                    if(GET_B_gaeing)
                #endif
                        {
                            SET_B_gemadapr;
                        }
                flmxofkh_delctr = FLMXOFKH_DEL;
            #endif
        }
    }
    #define STOP_SECTION_Task_rini
    #include "pragma.h"

#endif

/****************************************************************
process: dmdfof_syn
purpose: calculates the factors for segmenttime-correction
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdfof_syn(void)
{
#if (NUMCYL_CAL_OR_LTEQ_2)
    IF_NUMCYL_LTEQ_2
    {
        tsk_l = tsroh_l;
        fofstat = FOFSTAT_READY;
        SET_B_fofr;
     #if (SY_DMDSEGV > 0)
        SET_B_fofrkh;
     #endif

      /* calculation of lunw_w done in %DMDLFB          */
      /* lunw_w = abs( tsk(x)-tsk(x-ZYLZA) ) / tsk(n)^3 */
        PUT_B_folunw(lunw_w >= KW_LURFOST);
    }

#endif
#if (MISFDET_NUMCYLMAX_SC > 2)
    IF_NUMCYL_GT_2
    {
        uint32 zzylfof;
        uint32 xs_span_idx;
        uint8 temp_zzidx;
        sint32 tsk_temp;
	    if(GET_B_ClrReq_dmdfof_syn)
	    {
            uint32 i;
	        for (i = 0;i<(SY_FOFSMPN*NUMADAPCYLMAX) ; i++)
	        {
		        fsofsamp_w[i] = _1P0;
	        }
	    fofsampidx = 0;
	    CLR_B_ClrReq_dmdfof_syn;
	    }

        if(zzyldmd >= ZYL_CORR)    /* calculation of zzylfof */
        {
            zzylfof = zzyldmd - (uint8)ZYL_CORR;
        }
        else
        {
            zzylfof = zzyldmd + (uint8)(MISFDET_NUMCYLENG_SC - ZYL_CORR);
        }


/********************************/
/*  Function  FORM_TS           */
/********************************/

        temp_zzidx = zzyldmd % (uint8)(ANZ_ADAP_ZYL+1UL);

       /*************************************************/
       /*  calibration interface for tsroh modification */
       /*************************************************/

        if(GETBIT_B(KW_FOFAKT,5))
        {
           if( temp_zzidx == 0 )
           {
               tsmodif_l = tsroh_l;
           }
           else
           {
               uint16 modif_fak;
           #if (SY_DMDSEGV > 0)
               if(GET_B_kamfzkh)
               {
                   modif_fak = KWB_TSROHDEVKH(temp_zzidx-1);
               }
               else
           #endif
               {
                   modif_fak = KWB_TSROHDEV(temp_zzidx-1);
               }
               tsmodif_l = (uint32)(((real32)tsroh_l * ((real32)modif_fak + (32768.0f*(RESOL_REFINE -1.0f)))) / (RESOL_REFINE * 32768.0f) );
           }
        }
        else
        {
           tsmodif_l = tsroh_l;
        }

        ts_array[idx_write] = (real32)tsmodif_l;
        if(idx_write>ZYL_DELAY)
        {
           ts_array[idx_write-ANZ_AVR] = (real32)tsmodif_l;
        }
        else
        {
           ts_array[idx_write+ANZ_AVR] = (real32)tsmodif_l;
        }

/********************************/
/*  Function  STOP_CONDITIONS   */
/********************************/

        PUT_B_fofqckadpen(GETBIT_B(KW_CWDMDFOFEOL,0) && (!GET_B_fofreol) && (GET_B_fafonrm || (GETBIT_B(KW_CWDMDFOFEOL,1) && (!GET_B_fofr))));

     #if (SY_DMDSEGV>0)
        if(GET_B_kamfzkh)
        {
            PUT_B_fofadpen(!GET_B_mderk && !GET_B_lutsk && !GET_B_dlutsk &&
                          (GET_B_gemadapr || !GETBIT_B(KW_FOFAKT,7)) && DSM_GetDscPermission(FID_FOFSTP));
		    #if (MISFDET_VAR_SY == 11)
				if ( !GETBIT_B(SwSABMW_StDrvAvl,2) && (Epm_nEng < MisfDet_nMaxThresFirstSpdRng_C) && (GET_B_kh || GETBIT_B(KW_CWKAMFZKH,4))
			#else
				if ( (VehV_v == 0) && GET_B_ll && (GET_B_kh || GETBIT_B(KW_CWKAMFZKH,4))
			#endif
       #if (SY_HEV > 0)
         #if(SY_DMDADAP > 0)
                && (!GET_B_misafon)
         #endif
                && (!GET_B_ElmMisaLi)
       #endif
       #if (STNETH_SY > 1)
               && (!GET_B_ethnson)
       #endif
             )
            {
               SET_B_idxfof1;
            }
            else
            {
               CLR_B_idxfof1;
            }
        }
        else
     #endif /* #if (SY_DMDSEGV>0) */
        {
            sint32 mi_tmp;

     #if(SY_CVT>0)
            miofof_w = (sint32)(GET_B_cvt ? KL_KLMIOFOF3 : (GET_B_autget ? KL_KLMIOFOF2 : KL_KLMIOFOF1));
            miufof_w = (sint32)(GET_B_cvt ? KW_MIUFOF3   : (GET_B_autget ? KW_MIUFOF2   : KW_MIUFOF1));

            if((!GET_B_fofstp) && (miofof_w==0L))
            {
                nofof_w = (GET_B_cvt ? KW_NOFOFSA3 : (GET_B_autget ? KW_NOFOFSA2 : KW_NOFOFSA1));
                nufof_w = (GET_B_cvt ? KW_NUFOFSA3 : (GET_B_autget ? KW_NUFOFSA2 : KW_NUFOFSA1));
             }
            else
            {
                nofof_w = (GET_B_cvt ? KW_NOFOF3 : (GET_B_autget ? KW_NOFOF2 : KW_NOFOF1));
                nufof_w = (GET_B_cvt ? KW_NUFOF3 : (GET_B_autget ? KW_NUFOF2 : KW_NUFOF1));
            }

     #else
            miofof_w = (sint32)(GET_B_autget ? KL_KLMIOFOF2 : KL_KLMIOFOF1);
            miufof_w = (sint32)(GET_B_autget ? KW_MIUFOF2   : KW_MIUFOF1);

            if((!GET_B_fofstp) && (miofof_w==0L))
            {
                nofof_w = (GET_B_autget ? KW_NOFOFSA2 : KW_NOFOFSA1);
                nufof_w = (GET_B_autget ? KW_NUFOFSA2 : KW_NUFOFSA1);
            }
            else
            {
                nofof_w = (GET_B_autget ? KW_NOFOF2 : KW_NOFOF1);
                nufof_w = (GET_B_autget ? KW_NUFOF2 : KW_NUFOF1);
            }
     #endif
            if (GET_B_fofqckadpen)
            {
                miofof_w = KW_MIOFOFEOL;
                miufof_w = KW_MIUFOFEOL;
                nofof_w  = KW_NOFOFEOL;
                nufof_w  = KW_NUFOFEOL;
            }
           /*************************************************/
           /* check for active torque and engine speed range */
           /*************************************************/
        if(!GET_B_fofstp && (miofof_w==0L))
           {
            PUT_B_idxfof1((Epm_nEngLRes<=nofof_w) && (Epm_nEngLRes>=nufof_w));
           }
           else
           {
  #if ((SY_PTL == 0) && (MISFDET_VAR_SY != 11))
               mi_tmp = (sint32)(midmd_w - mdverf_w) / 256L;
     #else
               mi_tmp = ActMod_trqClthWoDstC / 16L;
     #endif

            PUT_B_idxfof1( (Epm_nEngLRes  <= nofof_w) && (Epm_nEngLRes  >= nufof_w) &&
                           (mi_tmp<=miofof_w) && (mi_tmp>=miufof_w)   );
           }

         /********************************************************/
         /* check for minimal ignition angle of knock detection  */
         /********************************************************/
           if(zzyldmd == 0)
           {
               zwkrmax = -dwkrz[0];
           }
           else
           {
               if(-dwkrz[zzyldmd] > zwkrmax)
               {
                   zwkrmax = -dwkrz[zzyldmd];
               }
           }
           PUT_B_fofadpen( (!GET_B_fonstp || !GET_B_fofstp) && (zwkrmax < KW_ZWKRMAXOF) && !GET_B_gsch);
       } /* if(GET_B_kamfzkh) */

       /* calculation of lunw_w done in %DMDLFB          */
       /* lunw_w = abs( tsk(x)-tsk(x-ZYLZA) ) / tsk(n)^3 */
       PUT_B_folunw(lunw_w >= KW_LURFOST);

       xs_span_idx = (zzylfof < (ANZ_ADAP_ZYL+1)) ? zzylfof : (zzylfof-(ANZ_ADAP_ZYL+1)) ;


       if( (!(GET_B_fofsamp && GET_B_fofqckadpen)) &&
           GET_B_idxfof1 && GET_B_fofadpen && (!GET_B_mdzgstp) &&
           (!GET_B_cdfo) && (!GET_B_folunw) && GETBIT_B(KW_FOFAKT,0) )
       {
           if(zzyldmd==0)
           {
               if(anwfofs != 0)
               {
                   anwfofs--;
               }
               else
               {
                   SET_B_fofrun;
               }
           }
       }
       else
       {
           uint32 i;

           CLR_B_fofrun;
           CLR_B_fofsamp;
           CLR_B_fofcalc;
           if(GET_B_fofqckadpen)
           {
               anwfofs = KW_ANWFOFSTEOL;
               fs1fof_w = KW_FS1FOFOEOL;
           }
           else
           {
               anwfofs = KW_ANWFOFST;
               fs1fof_w = KW_FS1FOFO;
           }
           for (i=0; i<(ANZ_ADAP_ZYL+1); i++)
           {
               xsmin[i] = 65535;
               xsmax[i] = 0;
               spandivmin[i] = 0;
               spandivmax[i] = 0;
           }
           spanxsfof = _1P0;
     #if (SY_DMDSEGV>0)
           flmxofkh_w = MAXUINT16;
           flmxofkh_delctr = FLMXOFKH_DEL;
     #endif
       }

       if(GET_B_fofrun)            /* global enable bit for adaption */
       {
           /***************************/
           /*   Calculation of xs_w   */
           /***************************/
           xs[zzylfof] = calc_xs(&ts_array[idx_read], filt_coef);

           /***************************/
           /*   Calculation of span   */
           /***************************/
     #if (SY_DMDSEGV>0)
           if(GET_B_fofcalc || GET_B_kamfzkh)
     #else
           if(GET_B_fofcalc)
     #endif
           {
               uint32 temp_xs_span;

               temp_xs_span = (uint32)xs[zzylfof];
               /* calc minimum of xs with spike suppression */
               if(temp_xs_span < (uint32)xsmin[xs_span_idx])
               {
                   if(spandivmin[xs_span_idx] < SPANDIVMAX)
                   {
                       spandivmin[xs_span_idx]++;
                   }
                   xsmin[xs_span_idx] -= (uint16)(((uint32)xsmin[xs_span_idx] - temp_xs_span) / spandivmin[xs_span_idx]);
               }

               /* calc maximum of xs with spike suppression */
               if(temp_xs_span > (uint32)xsmax[xs_span_idx])
               {
                   if(spandivmax[xs_span_idx] < SPANDIVMAX)
                   {
                       spandivmax[xs_span_idx]++;
                   }
                   xsmax[xs_span_idx] += (uint16)((temp_xs_span - (uint32)xsmax[xs_span_idx]) / spandivmax[xs_span_idx]);
               }

               /* calc span of xs */
               temp_xs_span = (uint32)_1P0 + ((uint32)xsmax[xs_span_idx] - (uint32)xsmin[xs_span_idx]);
               if(temp_xs_span > (uint32)MAXUINT16)
               {
                   spanxsfof = MAXUINT16;
               }
               else
               {
                   if(temp_xs_span > (uint32)spanxsfof)
                   {
                       spanxsfof = (uint16)temp_xs_span;
                   }
               }
           }


           /****************************/
           /*   Calculation of fsof_w  */
           /****************************/
           /* calculate filtered xs_w  */
           /****************************/

           if(zzylfof >= ANZ_UNADAP_ZYL)
           {
               uint16 temp_xs;
               real32 temp_xs_f;

     #if (NUMCYL_CAL_OR_ODD)
					IF_NUMCYL_ODD
					   	    {
							  temp_xs_f = ((real32)xs[zzylfof]+(32768.0f*(RESOL_REFINE-1.0f))) / ((real32)xs[0]+(32768.0f*(RESOL_REFINE-1.0f)));
							}
	 #endif
     #if (NUMCYL_CAL_OR_EVEN)
                    IF_NUMCYL_EVEN
					        {
					          temp_xs_f  = (real32)(xs[zzylfof]+xs[zzylfof-(MISFDET_NUMCYLENG_SC/2)]) + (2.0f*32768.0f*(RESOL_REFINE-1.0f));
                              temp_xs_f /= (real32)(xs[0]      +xs[         MISFDET_NUMCYLENG_SC/2 ]) + (2.0f*32768.0f*(RESOL_REFINE-1.0f));
                            }
     #endif
               temp_xs_f = (((temp_xs_f-1.0f) * RESOL_REFINE)+1.0f) * 32768.0f;
               if(temp_xs_f > 65535.0f)
               {
                   temp_xs = 65535;
               }
               else
               {
                   if(temp_xs_f < 0.0f)
                   {
                       temp_xs = 0;
                   }
                   else
                   {
                       temp_xs = (uint16)temp_xs_f;
                   }
               }

			   fsofidx_w = (sint16)(zzylfof-ANZ_UNADAP_ZYL);

     #if (SY_DMDSEGV>0)
               if(GET_B_kamfzkh)
               {
                   LowPassK_U16(&fsof1kh[zzylfof-ANZ_UNADAP_ZYL], temp_xs, KW_FS1FOFKH);
               }
               else
     #endif
               {
                   LowPassK_U16(&fsof1[zzylfof-ANZ_UNADAP_ZYL], temp_xs, fs1fof_w);
               }


     #if (SY_DMDSEGV>0)
               if(!GET_B_kamfzkh)
     #endif
               {
                   if(fofsampidx < FOFSMPN)
                   {
                       if(fs1fof_w <= (GET_B_fofqckadpen ? KW_FS1FOFUEOL : KW_FS1FOFU))
                       {
                           CLR_B_fofcalc;
                           if(!GET_B_fofsamp )
                           {
                               if (spanxsfof < KW_SPANXSMAX)
                               {
                                   uint32 idx;

                                   for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
                                   {
                                       fsofsamp_w[(idx*FOFSMPN) + fofsampidx] = (uint16)(fsof1[idx]>>16);
                                   }
                                   fofsampidx++;
                               }
                               SET_B_fofsamp; /* take only one sample per fuel-off cycle */
                           }
                       }
                       else
                       {
                           SET_B_fofcalc;
                           if(zzylfof == (MISFDET_NUMCYLENG_SC-1U))
                           {
                               fs1fof_w = (uint16)(((uint32)fs1fof_w * (GET_B_fofqckadpen ? KW_FS1FOFDECEOL : KW_FS1FOFDEC)) >> 16);
                           }
                       }
                   }   /* if(fofsampidx < FOFSMPN) */
               }   /* if(!GET_B_kamfzkh)             */
           }   /* if(zzylfof >= ANZ_UNADAP_ZYL))     */
		   else
		   {
			   fsofidx_w = -1;
		   }
       }   /* if(GET_B_fofrun)               */

       idx_read++;
       if(idx_read >= ANZ_AVR)
       {
           idx_read=0;
       }
       idx_write = idx_read+ZYL_DELAY;
       if(idx_write >= ANZ_AVR)
       {
           idx_write -= ANZ_AVR;
       }

       /*********************************/
       /* Function correction of tsroh  */
       /*********************************/
       if( temp_zzidx == 0 )
       {
           fseof_w = _1P0;
       }
       else
       {
     #if (SY_DMDSEGV > 0)
           if(GET_B_kamfzkh)
           {
               fseof_w = (GET_B_kh || GETBIT_B(KW_CWKAMFZKH,3)) ? fseof1kh[temp_zzidx-1] : (uint16)_1P0;
           }
           else
     #endif
           {
               fseof_w = fseof1[temp_zzidx-1];
           }
       }

       /*********************************/
       /* Function get adaptation state */
       /*********************************/
     #if (SY_DMDSEGV > 0)
       if(GET_B_kamfzkh)
       {
           if(GET_B_kh || GETBIT_B(KW_CWKAMFZKH,3))
           {
               fofstat = GET_B_fofrkh ? FOFSTAT_READY : FOFSTAT_BEGIN;
           }
           else
           {
               fofstat = FOFSTAT_READY;
           }
       }
       else
     #endif
       {
           fofstat = GET_B_fofr ? FOFSTAT_READY : FOFSTAT_BEGIN;
       }
       /* calculation of corrected segment time  */
       /* tsk = tsmodif_l * (fseof_w + C1) / C2  */
       /*       C1 = 32768 * (RESOL_REFINE - 1)  */
       /*       C2 = 32768 * RESOL_REFINE        */
       tsk_temp = (sint32) ((real32)tsmodif_l * (((real32)fseof_w + (32768.0f * (RESOL_REFINE - 1.0f))) / (32768.0f * RESOL_REFINE)));

     #if ((SY_HEV > 0) && (SY_DMDZMS > 0))
       if (GET_B_luCalcVar && DSM_GetDscPermission(FID_CMILLUVAR))
       {
           /* calculate tsk_l from average value of engine speeds */
           /* tsk_l = ( (EMS_nActFast + 1/tsk_l)/2 ) ^ (-1)           */
           tsk_l = (uint32) SrvB_MulDiv32(2L*(sint32)FACAVGNCALC, tsk_temp , ((sint32)FACAVGNCALC + SrvB_MulShRight32((sint32)MisfDet_nEMdel, tsk_temp, (uint8)8)));
       }
       else
     #endif
       {
           tsk_l = (uint32)tsk_temp;
       }
    }
#endif
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: dmdfof_1000ms
purpose:
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
void    dmdfof_1000ms(void)
{
	if(GET_B_ClrReq_dmdfof_1000ms)
	{
		IF_NUMCYL_GT_2
    	{
        	if (!GETBIT_B(KW_FOFAKT,4))
        	{
            	dmdfof_fcmclr_ctr++;
            	if(dmdfof_fcmclr_ctr >=3)
            	{
                	dmdfof_fcmclr_ctr = 0;
                	SET_B_clradfoffcmclr;
            	}
        	}
    	}
		CLR_B_ClrReq_dmdfof_1000ms;
	}
    IF_NUMCYL_GT_2
    {
        if (SyC_stSub == SYC_DRIVE)
        {
            uint32 idx;
            sint32 temp_s32;
			uint8 flgRstAvs = 0; /*temp variable for result of avs tester access*/

            CLR_B_fofrset;
        #if (SY_DMDSEGV > 0)
            CLR_B_fofreskh;
            if(GET_B_kamfzkh)
            {
                if(GET_B_fofrun && (spanxsfof < KW_SPANXSMXKH))
                {
                    flmxofkh_delctr--;
                    if(flmxofkh_delctr==0)
                    {
                        flmxofkh_delctr = FLMXOFKH_DEL;
                        flmxofkh_w = 0;
                        for(idx=0; idx<ANZ_ADAP_ZYL; idx++)
                        {
                            temp_s32 = SrvB_AbsDiff_S32S32_S32((sint32)(fsof1kh[idx]>>16), (sint32)fsof1oldkh[idx]);
                            temp_s32 += (sint32)_1P0;
                            if(temp_s32 > (sint32)MAXUINT16)
                            {
                                temp_s32 = (sint32)MAXUINT16;
                            }
                            if(flmxofkh_w < (uint16)temp_s32)
                            {
                                flmxofkh_w = (uint16)temp_s32;
                            }
                        }
                        for(idx=0; idx<ANZ_ADAP_ZYL; idx++)
                        {
                            fsof1oldkh[idx] = (uint16)(fsof1kh[idx]>>16);
                        }

                        if(flmxofkh_w < KW_FLMXOFMXKH )
                        {
                            for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
                            {
                                uint16 fsof1kh_tmp = (uint16)(fsof1kh[idx] >> 16);

                                if( (fsof1kh_tmp > KW_FSEOFPLAUSKH) || (fsof1kh_tmp < (uint16)((_1P0*2UL)-KW_FSEOFPLAUSKH)) )
                                {
                                    SET_B_fofreskh;
                                }

                                if(!GET_B_fofrkh)
                                {
                                    /************************/
                                    /* Function copy fseof  */
                                    /************************/
                                    fseof1kh[idx] = fsof1kh_tmp;
                                }
                                else
                                {
                                    /****************************/
                                    /*   plausibility check     */
                                    /****************************/
                                    temp_s32 = SrvB_AbsDiff_S32S32_S32((sint32) fsof1kh_tmp, (sint32)fseof1kh[idx]);
                                    if( temp_s32 > (sint32)(KW_FOFPLAUSKH - _1P0) ) /* if deviation is too big  */
                                    {                                               /* force a reset of fseof_w */
                                        SET_B_fofreskh;
                                    }
                                    else                                            /* ...if not, adjust the adaptation  */
                                    {
                                        fseof1kh[idx] = (uint16)(((7UL * (uint32)fseof1kh[idx]) + ((fsof1kh[idx]/65536UL) + 4UL)) / 8UL);
                                    }
                                }
                            }
                            SET_B_fofrkh;
                        }
                    }  /* if(flmxofkh_delctr==0) */
                }  /*  if(GET_B_fofrun && (spanxsfof < KW_SPANXSMXKH))  */
                /**********************/
                /* reset of Spancheck */
                /**********************/
                for(idx=0; idx < (ANZ_ADAP_ZYL+1); idx++)
                {
                    xsmin[idx] = 65535;
                    xsmax[idx] = 0;
                    spandivmin[idx] = 0;
                    spandivmax[idx] = 0;
                }
                spanxsfof = _1P0;
            } /* if(GET_B_kamfzkh) */
            else
        #endif /* #if (SY_DMDSEGV > 0) */
            {
                /*****************************/
                /* Function calc fsof median */
                /*****************************/
                if(fofsampidx >= FOFSMPN)
                {
                    CLR_B_dfsofmed;
					
                    for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
                    {
                        uint16 *ptr = &fsofsamp_w[idx*FOFSMPN];
                        fsofmedi_w[idx] = fsof_median(ptr);
						
						if(FOFSMPN >= 5)
						{
                            dfsofmedi_w[idx] = (uint16)(_1P0 + (ptr[(FOFSMPN/2)+2] - ptr[(FOFSMPN/2)-2]));
						}
						else
						{
						    dfsofmedi_w[idx] = (uint16)(_1P0 + (ptr[(FOFSMPN/2)+1] - ptr[(FOFSMPN/2)-1]));
						}
						
                        if(dfsofmedi_w[idx] > KW_DFSOFMEDMX)
                        {
                            SET_B_dfsofmed;
                        }
                    }
                    if(!GET_B_dfsofmed)  /* are samples valid? */
                    {
                        /************************/
                        /* Function copy fseof  */
                        /************************/
                        if(!GET_B_fofr)
                        {
                            for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
                            {
                                fseof1[idx] = fsofmedi_w[idx];
                            }
                            SET_B_fofr;
                            if (GET_B_fofqckadpen)
                            {
                                SET_B_fofreol;
                            }
                        }
                        else
                        {
                            /****************************/
                            /*   plausibility check     */
                            /****************************/
                            for(idx=0; idx < ANZ_ADAP_ZYL; idx++)
                            {
                                temp_s32 = (sint32)(fsofmedi_w[idx]-fseof1[idx]);
                                if(temp_s32   < 0L)
                                {
                                    temp_s32 = -temp_s32;
                                }
                                if( (uint32)temp_s32 > (uint32)(KW_FOFPLAUS - _1P0) )
                                {
                                    SET_B_fofrset;
                                }
                            }
                        }
                    }
                    if(!GET_B_fofrset)
                    {
                        fofsampidx = 0;
                    }
                } /* if(fofsampidx >= FOFSMPN) */
            } /* else of if(GET_B_kamfzkh) */
            /****************************/
            /* test on reset conditions */
            /****************************/
        #if (SY_DMDSEGV > 0)
            #if (SY_STERVK == 0)
            if(GET_B_eora || GET_B_efra )
            #else
            if(GET_B_eora || GET_B_efra || GET_B_eora2 || GET_B_efra2 )
            #endif
            {
                CLR_B_gemadapr;
                if(GETBIT_B(KW_FOFAKT,6) && GET_B_fofrkh)
                {
                    SET_B_fofreskh;
                }
            }
            if(GET_B_fvlra)
            {
                CLR_B_gemadapr;
            }
        #endif

            PUT_B_cdfoOld(GET_B_cdfo);
        #if (((MISFDET_VAR_SY == 3)||(MISFDET_VAR_SY == 5))&&(ECU_GENR_SY == 6))
			{	/*Communication with AVS tester for resetting of learning values*/
				AVS_SetReturn_t retVal;  /*AVS_SetReturn_t is defined in avs.h*/
				AVS_BufMSB_t AVSMSBdata; /*Buffer for AVS, AVS_BufMSB_t is defined in avs.h*/
				retVal = Avs_Get(AvsId_MisfDet_swtRstAdpn, &AVSMSBdata);
				if ((retVal == AVS_GET_SUCCEEDED) && (AVSMSBdata > 0))
				{   
					flgRstAvs = 1;
				}
			}
		#endif
			PUT_B_cdfo((KW_CDFO==0) || GET_B_clradfof || GET_B_clradfoffcmclr  || (flgRstAvs > 0));
            CLR_B_clradfoffcmclr;
			
			if( GET_B_fofrset || (GET_B_cdfo && !GET_B_cdfoOld))
            {
                if(GET_B_fofrset)
                {
                    fofresz++;
                }
                else
                {
                    SET_B_fofrset;
        #if (SY_DMDSEGV > 0)
                    SET_B_fofreskh;
        #endif
                    fofresz=0;
                }
                if(!GET_B_fonresf) /* if not allready done, request a */
                {                  /* reset for DMDFON */
                    SET_B_fonresd;
                }
                reset_dmdfof();    /* a complete data reset is performed */
            }
            else
            {
                if(GET_B_fonresf)  /* clear reset request if no reset request  */
                {                  /* is pending(B_fonresf == TRUE means reset */
                    CLR_B_fonresd;   /* request in DMDFON performed)             */
                }
            } /* if( GET_B_fofrset || KW_CDFO==0 || ... */

        #if (SY_DMDSEGV > 0)
            if(GET_B_fofreskh)
            {
                if(!GET_B_cdfo)
                {
                    fofreszkh++;
                }
                else
                {
                    fofreszkh=0;
                }
                reset_kh_dmdfof();    /* a reset of fseofkh is performed */
            }
        #endif

          /*****************************************/
          /* time out for reset request per fcmclr */
          /*****************************************/
            if(dmdfof_fcmclr_ctr != 0)
            {
                dmdfof_reset_timeout_ctr++;
                if(dmdfof_reset_timeout_ctr >= _20sec)
                {
                    dmdfof_reset_timeout_ctr = 0;
                    dmdfof_fcmclr_ctr = 0;
                }
            }
            else
            {
                dmdfof_reset_timeout_ctr = 0;
            }
        }
    }

#if(MISFDET_ADPNDATAEEP_SC > 0)
    {
        uint8 temp_u8;

        temp_u8 = GET_B_fofr;
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_B_FOFR_U8, &temp_u8);
      #if(SY_DMDSEGV > 0)
        temp_u8 = GET_B_fofrkh;
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_B_FOFRKH_U8, &temp_u8);
      #endif
        temp_u8 = GET_B_fofreol;
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_B_FOFREOL_U8, &temp_u8);
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_FOFRESZ_U8, &fofresz);

      #if ((MISFDET_NUMCYLMAX_SC==4) && (NUMCYLCAL_SY==0))
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_FSEOF1_U16, &fseof1[0]);
        #if(SY_DMDSEGV > 0)
          (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_FSEOF1KH_U16, &fseof1kh[0]);
        #endif
      #else
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_FSEOF1_AU16, fseof1);
        #if(SY_DMDSEGV > 0)
          (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_FSEOF1KH_AU16, fseof1kh);
        #endif
      #endif

        SET_EepFirstWrite_st;
        temp_u8 = 1;
        (void)Eep_WriteRam(EEP_DMDFOF_VERS_2_EEPFIRSTWRITE_ST_U8, &temp_u8);
    }
#endif

}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: dmdfof_100ms
purpose:
****************************************************************/
#define START_SECTION_Task_r100ms
#include "pragma.h"
void dmdfof_100ms(void)
{
    IF_NUMCYL_GT_2
    {
        if (SyC_stSub == SYC_DRIVE)
        {
        #if ((SY_HEV > 0) && (SY_FOFHEV > 0))

            if(GET_B_fofadpen)
            {
                fofadpenSwOffCnt = KW_FOFADPENSWOFFDEL;
                SET_B_fofadpendel;
            }
            else
            {
                if(fofadpenSwOffCnt > 0)
                {
                    fofadpenSwOffCnt--;
                }
                else
                {
                    CLR_B_fofadpendel;
                }
            }
            if (!GET_B_fofr && GET_B_fofadpendel && (Epm_nEngLRes > nufof_w) && (Epm_nEngLRes < nofof_w) &&
                #if (SY_DMDSEGV > 0)
                                    !GET_B_kamfzkh &&
                #endif
                     (VehV_v > KW_VSPEEDPRIOBBFOF) )
            {
            #if ((SY_PTL == 0) && (MISFDET_VAR_SY != 11))
                mimxfof_w = (uint16)(miofof_w * 256L);
                mimnfof_w = (uint16)(miufof_w * 256L);
            #else
                mimxfof_w = (uint16)((miofof_w * 10486L) / KW_MDNORM);
                mimnfof_w = (uint16)((miufof_w * 10486L) / KW_MDNORM);
            #endif
                nmxfof_w  = (sint16)(nofof_w * 80U);
                nmnfof_w  = (sint16)(nufof_w * 80U);
                if (miofof_w > 0)
                {
                    priobbfof_cnt += GET_B_priobbfof_cntup ? 1 : (-1);
                    if(priobbfof_cnt > (sint16)KW_DEBTIMPRIOBBFOF)
                    {
                        priobbfof = GET_B_priobbfof_cntup ? 255 : 0;

                        if (priobbfof_cnt > (sint16)(KW_MAXTIMPRIOBBFOF + KW_DEBTIMPRIOBBFOF) )
                        {
                            CLR_B_priobbfof_cntup;
                        }

                    }
                    else
                    {
                        SET_B_priobbfof_cntup;
                    }
                }
                else
                {
                    priobbfof = 255;
                }
            }
            else
            {
                priobbfof = 0;
                priobbfof_cnt = 0;
                SET_B_priobbfof_cntup;
            }
        #endif
        }
    }
}
#define STOP_SECTION_Task_r100ms
#include "pragma.h"
#endif


#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: dmdfof_2ms
purpose:
****************************************************************/
#define START_SECTION_Task_r2ms
#include "pragma.h"
void dmdfof_2ms(void)
{
   #if ((SY_HEV > 0) && (SY_DMDZMS > 0) && (MISFDET_VAR_SY != 11))
    IF_NUMCYL_GT_2
    {
        if (SyC_stSub == SYC_DRIVE)
        {

            if(KW_NACTFASTNUMDEL == 0)
            {
                MisfDet_nEMdel = EMS_nActFast;
            }
            else
            {
                MisfDet_nEMdel = nActFastDelArr[nActFastDel_idx];
            }

            nActFastDelArr[nActFastDel_idx] = EMS_nActFast;
            nActFastDel_idx++;
            if((nActFastDel_idx >= KW_NACTFASTNUMDEL) || (nActFastDel_idx >= DELAYARRAYSIZE))
            {
                nActFastDel_idx = 0;
            }
        }
    }
   #endif
}
#define STOP_SECTION_Task_r2ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: dmdfof_Proc_DSM_Clear
purpose:
****************************************************************/

#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void    dmdfof_Proc_DSM_Clear(void)
{
	SET_B_ClrReq_dmdfof_1000ms;
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: init_dmdfof()
purpose: initialisation of all nonvolatiles
input: none
output: none
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
static void init_dmdfof(void)
{
	reset_dmdfof();
    fofresz=0;
#if (SY_DMDSEGV > 0)
    reset_kh_dmdfof();
#endif
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: reset_dmdfof()
purpose: initialisation of all nonvolatiles
input: none
output: none
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
static void reset_dmdfof(void)
{
    uint32 i;
	if(Epm_nEng == 0)
	{
	    for (i = 0;i < (SY_FOFSMPN*NUMADAPCYLMAX); i++)
	    {
		    fsofsamp_w[i] = _1P0;
	    }
	fofsampidx = 0;
	CLR_B_ClrReq_dmdfof_syn;
	}
	
    if (GET_B_fofqckadpen)
    {
        anwfofs = KW_ANWFOFSTEOL;
        fs1fof_w = KW_FS1FOFOEOL;
    }
    else
    {
        anwfofs = KW_ANWFOFST;
        fs1fof_w = KW_FS1FOFO;
    }

    if(GET_B_fofreol && (fofsampidx >= FOFSMPN))
    {
        for(i=0; i<ANZ_ADAP_ZYL; i++)
        {
            fseof1[i] = fsofmedi_w[i];
            fsof1[i]  = (uint32)fsofmedi_w[i] << 16;
        }
        SET_B_fofr;
    }
    else
    {
        CLR_B_fofr;
        for(i=0; i<ANZ_ADAP_ZYL; i++)
        {
            fseof1[i] = _1P0;
            fsof1[i]  = _1P0L;
        }
    }
    CLR_B_fofreol;
    fofsampidx=0;
    fofstat = GET_B_fofr ? FOFSTAT_READY : FOFSTAT_BEGIN;
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: reset_kh_dmdfof()
purpose: initialisation of all nonvolatiles
input: none
output: none
****************************************************************/
#define START_SECTION_Task_r1000ms
#include "pragma.h"
#if (SY_DMDSEGV > 0)
static void reset_kh_dmdfof(void)
{
    uint32 i;

    fofstat = FOFSTAT_BEGIN;
    anwfofs = KW_ANWFOFST;
    for(i=0; i<ANZ_ADAP_ZYL; i++)
    {
        fsof1oldkh[i] = 0;
    }

    CLR_B_fofrkh;
    for(i=0; i<ANZ_ADAP_ZYL; i++)
    {
        fseof1kh[i] = _1P0;
        fsof1kh[i]  = _1P0L;
    }
}
#endif
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: fsof_median
purpose:
input:
output:
****************************************************************/

#define START_SECTION_Task_r1000ms
#include "pragma.h"
static uint16 fsof_median (uint16 *ptr)
{
    uint32 idx;
    uint32 i;
    uint32 swap;

    for( idx=(FOFSMPN-1); idx>0; idx--)
    {
        for(i=0; i<idx; i++)
        {
            if(ptr[i] > ptr[i+1])
            {
                swap = ptr[i+1];
                ptr[i+1] = ptr[i];
                ptr[i] = (uint16)swap;
            }
        }
    }
    return(ptr[FOFSMPN/2]);
}
#define STOP_SECTION_Task_r1000ms
#include "pragma.h"
#endif

#if (MISFDET_NUMCYLMAX_SC > 2)
/****************************************************************
process: calc_xs
purpose:
input:
output:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static uint16 calc_xs (real32 const *ptr_ts, real32 const *coef)
{
    sint32 i;
    sint32 temp_xs;
    real32 temp_fts;

    temp_fts = coef[ZYL_DELAY] * ptr_ts[0];
    for(i=ZYL_DELAY; i>0; i--)
    {
        temp_fts += ((*coef) * (ptr_ts[-i] + ptr_ts[i]));
        coef++;
    }

    test_bri1 = (uint32)ptr_ts[0];
    test_bri2 = (uint32)temp_fts;

    temp_xs = (sint32)(32768.0f + (((32768.0f * RESOL_REFINE) * (temp_fts - (*ptr_ts))) / (*ptr_ts)) );

    if(temp_xs < 0L)
    {
        temp_xs = 0L;
    }
    else
    {
        if(temp_xs > (sint32)MAXUINT16)
        {
            temp_xs = (sint32)MAXUINT16;
        }
    }
    return((uint16)temp_xs);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
#endif

/*{processes...}*/
