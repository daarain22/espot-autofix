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

#define     DMDADAP_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */

#include   "misfdet.h"
#include   <dmdadap.d>
                           /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */
#include   "dmdadap.h"

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef SY_DMDADAP
  #error >>>> 'SY_DMDADAP' not defined!
#endif

#if (SY_DMDADAP == 1)

#ifndef SY_DMDSEGV
  #error >>>> 'SY_DMDSEGV' undefined!
#endif
#ifndef SY_ZYLZG
    #error >>>> 'SY_ZYLZG' not defined!
#endif
#ifndef SY_FLUQ
  #error >>>> 'SY_FLUQ' not defined!
#endif
#if (SY_FLUQ < 20)
    #error >>>> 'SY_FLUQ' is smaller than 20!
#endif
#if (SY_FLUQ > 51)
    #error >>>> 'SY_FLUQ' is bigger than 51!
#endif
#ifndef SY_DMDSTQ
  #error >>>> 'SY_DMDSTQ' not defined!
#endif
#ifndef SY_MISAFON
  #error >>>> 'SY_MISAFON' undefined!
#endif
#ifndef SY_ADANZNM
    #error >>>> 'SY_ADANZNM' not defined!
#endif
#ifndef SY_ADANZMI
    #error >>>> 'SY_ADANZMI' not defined!
#endif
#if (SY_ZYLZG > 12)
    #error >>>> function not defined for more than 12 cylinders !
#endif
#if (SY_ADANZMI < 2)
    #error >>>> 'SY_ADANZMI' is smaller than 2!
#endif
#if (SY_ADANZMI > 8)
    #error >>>> 'SY_ADANZMI' is bigger than 8!
#endif
#if (SY_ADANZNM < 3)
    #error >>>> 'SY_ADANZNM' is smaller than 3!
#endif
#if (SY_ADANZNM > 32)
    #error >>>> 'SY_ADANZNM' is bigger than 32!
#endif
#ifndef SY_TEETH
    #error >>>> 'SY_TEETH' not defined!
#endif
#ifndef SY_DMDZAG
    #error >>>> 'SY_DMDZAG' not defined!
#endif
#ifndef SY_DMDZAGVAR
    #error >>>> 'SY_DMDZAGVAR' not defined!
#endif
#ifndef SY_DMDPAT
    #error >>>> 'SY_DMDPAT' not defined!
#endif
#ifndef SY_FLUTVAR
    #error >>>> 'SY_FLUTVAR' not defined!
#endif
#ifndef SY_HMB
    #error >>>> 'SY_HMB' not defined!
#endif
#ifndef SY_BDE
    #error >>>> 'SY_BDE' not defined!
#endif
#ifndef SY_HEV
    #error >>>> 'SY_HEV' not defined!
#endif
#ifndef SY_SCH
    #error >>>> 'SY_SCH' not defined!
#endif
#ifndef SY_DMDZMS
    #error >>>> 'SY_DMDZMS' not defined!
#endif
#ifndef SY_AFIMVAR
  #error >>>> 'SY_AFIMVAR' undefined!
#endif
#ifndef SY_TUMG
  #error >>>> 'SY_TUMG' undefined!
#endif
#ifndef TSKDELAY_SY
  #error >>>> 'TSKDELAY_SY' undefined!
#endif
#ifndef SY_DMDCYLID
  #error >>>> 'SY_DMDCYLID' undefined!
#endif
#ifndef STNETH_SY
  #error >>>> 'STNETH_SY' undefined!
#endif


/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
#if (SY_HMB > 0)
    #define HMB_OFFSET 1
#else
    #define HMB_OFFSET 0
#endif
#define ANZ_AVR_HALF (ANZ_AVR >> 1UL)
#define ZYL_DELAY   (ANZ_AVR_HALF + HMB_OFFSET)
#define ZAG_DELAY   (ZYL_DELAY + 1UL)      /* <+1> wegen (tsk(n+1)-tsk(n))/ tsk(n)^3 */
#define ZYL_CORR    (ZAG_DELAY % MISFDET_NUMCYLENG_SC)
#define TS_QUANTI_REFINEMENT_FACT   ((real32)1000000UL/((real32)SY_DMDSTQ*(real32)SY_DMDSTQ))
#define TSROH_MAX                   0xFFFFFFUL
#define FIL_DENOM                   16L
#define FIL_NUM                     (FIL_DENOM-1L)
#define ADAPIDXMAX                  (SY_ADANZNM * SY_ADANZMI - 1UL)
#define TS_CORR_FAKT_F (1048576.0f * (real32)(1UL<<(SY_FLUQ-20)) * 1.333f * (real32)TS_QUANTI_REFINEMENT_FACT)
#if(SY_ADANZNM<16)
    #define IDXFOB_SHFT (4UL)
#else
    #define IDXFOB_SHFT (8UL)
#endif
#define IDXFOB_MASK     ((1UL<<IDXFOB_SHFT)-1UL)
#define _500MSEC            (25UL)
#define _FAC_1P0_range_2    (128U)
#define SPIKE_ELIMIN        (1U)
#define NO_SPIKE_ELIMIN     (0U)
#define MISFDET_VEHLIM        500         /* vehicle speed >=5 km/h ( = 500dez) */

#if (NUMCYLCAL_SY == 0)
    #if (TSKDELAY_SY != ZYL_DELAY)
        #error >>>> definition 'TSKDELAY_SY' does not fit to filter size
    #endif
#endif
/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

/*{macro_definition...}*/

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

static sint16 flutskrtio_arr[MISFDET_NUMCYLMAX_SC][2];

#if (SY_DMDZAG > 0)
  static uint32 b_dmdzag_delay;
#endif

static sint16 * const fsrst_ptr[MISFDET_NUMCYLMAX_SC] =
{
  fsrst0_w
#if (MISFDET_NUMCYLMAX_SC >= 2)
  , fsrst1_w
#if (MISFDET_NUMCYLMAX_SC >= 3)
  , fsrst2_w
#if (MISFDET_NUMCYLMAX_SC >= 4)
  , fsrst3_w
#if (MISFDET_NUMCYLMAX_SC >= 5)
  , fsrst4_w
#if (MISFDET_NUMCYLMAX_SC >= 6)
  , fsrst5_w
#if (MISFDET_NUMCYLMAX_SC >= 8)
  , fsrst6_w
  , fsrst7_w
#if (MISFDET_NUMCYLMAX_SC >= 10)
  , fsrst8_w
  , fsrst9_w
#if (MISFDET_NUMCYLMAX_SC >= 12)
  , fsrst10_w
  , fsrst11_w
#endif
#endif
#endif
#endif
#endif
#endif
#endif
#endif
};

static sint32 avr_array1[2*ANZ_AVR_MAX];
static sint32 avr_array2[2*ANZ_AVR_MAX];
#if (NUMCYLCAL_SY == 0)
static sint32 * const ts_array = &avr_array1[ANZ_AVR_HALF];
static sint32 * const dts_array = &avr_array2[ANZ_AVR_HALF];
#else
static sint32 * ts_array;
static sint32 * dts_array;
#endif
static uint8  fluts_filt_idx;
/*{static_ram_section...}*/

/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

/* Declarations (Prototypes) of functions, only used in this module     */
static sint16  luts_calc(sint32 a, sint32 b);
static sint32  adap_filt(sint32 *ptr, real32 const *coeff, uint8 flag);
static uint16  lunw_calc(sint32 a, sint32 b);
static sint16 fluts_filt(sint16 *ptr , sint16 in);


#endif  /* #if (SY_DMDADAP == 1) */

/*{static_function_prototype...}*/
void dmdadap_ini(void);
void dmdadap_Proc_EngReStrt(void);
void dmdadap_1_syn(void);
void dmdadap_2_syn(void);
void dmdadap_20ms(void);
void dmdadap_Proc_DSM_Clear(void);



/************************************************************************/
/*                 Global Definitions                                   */
/************************************************************************/

/* Exported RAM-Definitions                                             */
/* ========================                                             */

/* Definition of variables to be exported to other modules but not      */
/* relevant for application                                             */

/*{global_ram_definition...}*/

/* Imported RAM-Definitions                                             */
/* ========================                                             */

/* Declaration of variables to be imported from other modules but not   */
/* relevant for application                                             */

/*{extern_ram_definition...}*/

/************************************************************************/
/*                 Definitions for statemachine                         */
/************************************************************************/
/*{statemachine}*/

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

/****************************************************************
process: dmdadap_ini
purpose:
****************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
void    dmdadap_ini(void)
{
#if (SY_DMDADAP == 1)
    uint32 i;

    SET_B_stpadpst;

#if (NUMCYLCAL_SY == 1)
    filt_coeff = filt_coeff_arr[MISFDET_NUMCYLENG_SC-1];
    anz_avr = anz_avr_arr[MISFDET_NUMCYLENG_SC-1];
    ts_array = &avr_array1[ANZ_AVR_HALF];
    dts_array = &avr_array2[ANZ_AVR_HALF];
    tskdelay = ZYL_DELAY;
#endif

    for(i=0; i<(2U*ANZ_AVR); i++)
    {
        avr_array1[i] = (sint32)(KW_TSBSEGINI * dmdsegl_w * (((360UL/SY_TEETH) * (1000UL/SY_DMDSTQ) * 1000UL) / 360UL));
    }

    for(i=0; i<MISFDET_NUMCYLENG_SC; i++)
    {
        fsr_w[i] = fsrst_ptr[i][0];
        fsr_l[i] = (sint32)fsr_w[i] * 65536L;
    }
#endif  /* #if (SY_DMDADAP == 1) */
}
#define STOP_SECTION_Task_rini
#include "pragma.h"


/****************************************************************
process: dmdadap_Proc_EngReStrt
purpose:
****************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
void    dmdadap_Proc_EngReStrt(void)
{
#if (SY_DMDADAP == 1)
    uint32 i;

    CLR_B_adpstpmf;
    CLR_B_fsrst;
    SET_B_stpadpst;
    deladapst_cntr = 0;

    for(i=0; i<MISFDET_NUMCYLENG_SC; i++)
    {
        fsr_w[i] = fsrst_ptr[i][0];
        fsr_l[i] = (sint32)fsr_w[i] * 65536L;
    }
#endif  /* #if (SY_DMDADAP == 1) */
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/****************************************************************
process: dmdadap_syn1
purpose:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdadap_1_syn(void)
{
#if (SY_DMDADAP == 1)
    sint32 idx;
    sint32 segmtime_old_l;
    sint32 tsmodelnext_l;
    #if (SY_HMB > 0)
        sint32 tsmodavrg_tmp;
    #endif
    sint32 dtsmodelnext_l;

  /************************************/
  /* detection of restart condition   */
  /************************************/
    SET_B_synchro_alive;
    if(!GET_B_enginerunning)
    {
        ctrsynaftrstp=0;
        SET_B_enginerunning;
    }
    if(ctrsynaftrstp < MAXUINT8)
    {
        ctrsynaftrstp++;                  /* increment limited counter for synchros after restart */
    }

  /******************************************/
  /* delay zylinder index by ZYL_DELAY      */
  /******************************************/
    if(zzyldmd >= ZYL_CORR)
    {
        zzyllfb = (uint8)(zzyldmd            - ZYL_CORR);
    }
    else
    {
        zzyllfb = (uint8)(zzyldmd + (MISFDET_NUMCYLENG_SC - ZYL_CORR));
    }

  /******************************************/
  /* delay B_dmdzag bit by ZAG_DELAY        */
  /******************************************/
    #if (SY_DMDZAG > 0)
    b_dmdzag_delay = (b_dmdzag_delay << 1) | GET_B_mdzag;

    idx = ZAG_DELAY;
        #if (SY_DMDZAGVAR > 1)
        idx += MisfDet_cylCor;
        #endif
    PUT_B_mdstim((b_dmdzag_delay>>idx) & 1);
    #endif
  /**************************************************/
  /* nmotdelay_w and midmddelay_w calculation */
  /**************************************************/
    nmotdelay_w = nmotdelay_array[delay_write_idx];
    midmddelay_w = midmddelay_array[delay_write_idx];

    nmotdelay_array[delay_write_idx] = Epm_nEng;
    midmddelay_array[delay_write_idx] = midmd_w;
    delay_write_idx++;
    if(delay_write_idx >= ZYL_DELAY)
    {
        delay_write_idx = 0;
    }
    #if (SY_HMB >0)
    stInjHMB >>= 1u;
    PUTBIT_L(stInjHMB,MisfDet_cylCor+ZYL_DELAY, GET_IgnSys_bHEMNxtCmb);

    PUT_B_lutsHMBCalc(GETBIT_L(stInjHMB, 0));
    #endif

  /**************************************/
  /* tskdel_l and tsmodel_l calculation */
  /**************************************/
    segmtime_old_l = segmtime_l;

    segmtime_l = ((uint32)tsk_l > TSROH_MAX) ? (sint32)TSROH_MAX : tsk_l;
    dtsk_l = (segmtime_old_l == 0) ? 0 : SrvB_Sub32(segmtime_l,segmtime_old_l);

    ts_array[idx_write] = segmtime_l;
    dts_array[idx_write] = dtsk_l;


    /*************************************/
    /* dtsk_l and segmtime_l calculation */
    /*************************************/

    if(idx_write > (ANZ_AVR_HALF))
    {
        ts_array[idx_write-ANZ_AVR] = segmtime_l;
        dts_array[idx_write-ANZ_AVR] = dtsk_l;
    }
    else
    {
        ts_array[idx_write+ANZ_AVR] = segmtime_l;
        dts_array[idx_write+ANZ_AVR] = dtsk_l;
    }
    /* delay dtsk_l by ZYL_DELAY */
    dtskdel_l = dts_array[idx_read-HMB_OFFSET];

  /***********************************/
  /* calculate best fit for tskdel_l */
  /***********************************/
    tsmodelnext_l  = adap_filt(&ts_array[idx_read],  &filt_coeff[ANZ_AVR_HALF], NO_SPIKE_ELIMIN);
    dtsmodelnext_l = adap_filt(&dts_array[idx_read], &filt_coeff[ANZ_AVR_HALF], GETBIT_W(KW_CWDMDADAP,6) ? SPIKE_ELIMIN : NO_SPIKE_ELIMIN);
    dtskf_w[zzyldmd] = SrvB_Div16( dtsk_l + (5*(sint32)dtskf_w[zzyldmd]), 6);

    if(ctrsynaftrstp <= ANZ_AVR)
    {
        tsmodelnext_l = (ts_array[idx_read-2]+ts_array[idx_read-1]+ts_array[idx_read]+ts_array[idx_read+1]+ts_array[idx_read+2])/5;
        dtskf_w[zzyldmd] = 0;
    }

    #if (SY_HMB == 0)
    tsmodel_l = tsmodelnext_l;
    dtsmodel_l = dtsmodelnext_l;
    #endif
  /**********************/
  /* lunw_w calculation */
  /**********************/
    #if (NUMCYLCAL_SY == 0)
        #if (SY_ZYLZG > ZYL_DELAY)
            #error >>>> array access valid only for 'SY_ZYLZG' <= ZYL_DELAY!
        #endif
    #endif
    lunw_w = lunw_calc(ts_array[idx_write], ts_array[idx_write-MISFDET_NUMCYLENG_SC]);

  /**************************/
  /* calculation of lutsk   */
  /**************************/
    if(tskmod_old == 0)
    {
        tskmod_old = tsmodel_l;
    }
    #if (SY_HMB > 0)
    if((!GET_B_lutsHMBCalc) || (!GETBIT_L(SY_ZZHMB, zzyllfb)))
    #endif
    {
        dtskcomp_l = dtskdel_l - dtsmodel_l;

        #if (SY_HMB > 0)
        if(GET_B_lutsHMBCalc)
        {
            /* during HMB ts of operative and successive inoperative cylinder are averaged    */
            /* FIR filter: ts_HMB = [0.5 0.5] * ts (convolution)                              */
            /* FIR filter: tsmodavrg = [0.5 0.5] * ts_HMB                                     */
            /* dts are difference between ts_HMB[k] - ts_HMB[k-2]                             */
            /* FIR filter: dts_HMB = [0.5 0.5 -0.5 -0.5] * ts (convolution)                   */
            /*        or rather dts_HMB = [0.5 1 0.5] * dts                                   */
            dtskcomp_l += ((dts_array[idx_read-2] + dts_array[idx_read])
                           -(dtsmodelold_l + dtsmodelnext_l)) / 2;
            tsmodavrg_tmp = (tsmodelnext_l + tsmodel_l) / 2;
            tsmodavrg = (tsmodavrg_tmp + tskmod_old ) / 2;
            tskmod_old = tsmodavrg_tmp; /* during HMB to be done every second synchro */
        }
        else
        #endif
        {
            tsmodavrg = (tskmod_old + tsmodel_l) / 2;
            tskmod_old = tsmodel_l;
        }

        luts_w = luts_calc(dtskcomp_l, tsmodavrg);

        #if ((SY_HEV > 0) && (SY_DMDZMS > 0))
        lucalcvar_flg <<= 1;

        if(GET_B_luCalcVar && DSM_GetDscPermission(FID_CMILLUVAR))
        {
            lucalcvar_flg++;
        }
        if( GETBIT_W(lucalcvar_flg,(ZYL_DELAY)) )
        {
            lucalcvarf = KW_LUCALCVARFAK;
            luts_w = (sint16)((sint32)luts_w * (sint32)lucalcvarf / _FAC_1P0_range_2);
        }
        else
        {
            lucalcvarf = _FAC_1P0_range_2;
        }
        #endif

        if(GET_B_fokstp && (fonstat != 0))
        {
            lutsk_w = luts_w;
        }
        else
        {
            if(GETBIT_B(KW_CWADAPAPPL,2))               /* only for calibration reasons */
            {                                           /* correction always done with fsrst map */
                SET_B_fsrstused;                        /* only for calibration support */
                if(GETBIT_B(KW_CWADAPAPPL,1))           /* only for calibration reasons      */
                {                                       /* correction value not interpolated */
                    lutsk_w = sub_S16S16_S16(luts_w, fsrst_ptr[zzyllfb][adapidx]);
                }
                else
                {
                    lutsk_w = sub_S16S16_S16(luts_w, gkf_ipol_S16(fsrst_ptr[zzyllfb], SY_ADANZNM, esst_smi04aduw, esst_snm12aduw));
                }
            }
            else
            {
                CLR_B_fsrstused;                        /* only for calibration support */
                lutsk_w = sub_S16S16_S16(luts_w, fsr_w[zzyllfb]);
            }
        }

        #if ((SY_DMDPAT != 0) && (NUMCYL_CAL_OR_EQ_4))
        IF_NUMCYL_EQ_4
        {
            lutskP_w = lutsk_w;
        }
        #endif

  /**************************/
  /* calculation of dlutsk  */
  /**************************/
        #if NUMCYL_CAL_OR_EVEN
        IF_NUMCYL_EVEN
        {
            if(fofstat == 0)
            {
                dlutsk_w = 0;
                dlutsflut_w = sub_S16S16_S16(lutsk_w, lutskzyl_w[(zzyllfb+1) % MISFDET_NUMCYLENG_SC]);
            }
            else
            {
                dlutsk_w = sub_S16S16_S16(lutsk_w, lutskzyl_w[(zzyllfb+(MISFDET_NUMCYLENG_SC/2)) % MISFDET_NUMCYLENG_SC]);
                dlutsflut_w = dlutsk_w;
            }
        }
        #endif

        #if NUMCYL_CAL_OR_ODD
        IF_NUMCYL_ODD
        {
            dlutsk_w = 0;
            dlutsflut_w = sub_S16S16_S16(lutsk_w, lutskzyl_w[(zzyllfb+1) % MISFDET_NUMCYLENG_SC]);
        }
        #endif

  /**************************/
  /* calculation of flutsk  */
  /**************************/
        if(zzyllfb == 0)
        {
            fluts_filt_idx++;
            fluts_filt_idx &= 1;
        }

        #if (SY_MISAFON > 0)
        if(GET_B_lustop || (B_mdmi && B_misafon))
        #else
        if(GET_B_lustop || B_mdmi)
        #endif
        {
            flutsk_w = 0;
            flutskrtio_filt[zzyllfb] = 0;
            flutskrtio_arr[zzyllfb][0] = 0;
            flutskrtio_arr[zzyllfb][1] = 0;
        }
        else
        {
            sint16 temp_fluts_in = lutsk_w;

            #if (SY_FLUTVAR != 0)
            if((temp_fluts_in > SrvB_MulDiv16((sint32)lursbas_w, (sint32)((GET_B_ll && GET_B_misaLI) ? KW_LURSFAKMAXLULL : KW_LURSFAKMAXLU), 256L)) &&
               (fofstat==0) && (fonstat==0) && (dlutsflut_w > temp_fluts_in) && GETBIT_B(KW_CWDMDADAP2,0))
            {
                temp_fluts_in = dlutsflut_w;
            }
            #endif
            flutsk_w = fluts_filt(flutskrtio_arr[zzyllfb],temp_fluts_in);
        }

        #if ((SY_BDE > 0) && (SY_DMDZAG !=1) )
        /* reset fluts filter value for every temporary deactivated cylinder */
        flgNoInjReqDel_l >>= 1;
        if (GET_InjSys_flgNoInjReq)
        {
            SETBIT_L(flgNoInjReqDel_l, (TSKDELAY_SY + MisfDet_cylCor) + KW_INJ2TSDEL);
        }
        if (GETBIT_L(flgNoInjReqDel_l,0))
        {
            flutsk_w = 0;
            flutskrtio_filt[zzyllfb] = 0;
            flutskrtio_arr[zzyllfb][0] = 0;
            flutskrtio_arr[zzyllfb][1] = 0;
        }
        #endif


    }
    #if(SY_HMB > 0)
    else /* inoperative cylinders during HMB set to 0 */
    {
        luts_w = 0;
        lutsk_w = 0;
        flutsk_w = 0;
        flutskrtio_filt[zzyllfb] = 0;
        flutskrtio_arr[zzyllfb][0] = 0;
        flutskrtio_arr[zzyllfb][1] = 0;
        dlutsk_w = 0;
        dlutsflut_w=0;
        #if ((SY_DMDPAT != 0) && (NUMCYL_CAL_OR_EQ_4))
        IF_NUMCYL_EQ_4
        {
            lutskP_w=0;
        }
        #endif
    }
    dtsmodelold_l  = dtsmodel_l;
    dtsmodel_l = dtsmodelnext_l;
    tsmodel_l = tsmodelnext_l;
    #endif
    /*************************************/
    /* increment read index for next run */
  /*************************************/
    idx_read  = (idx_read + 1) % ANZ_AVR;
    idx_write = (idx_read + ANZ_AVR_HALF) % ANZ_AVR;
    
    lutszyl_w[zzyllfb] = luts_w;
    lutskzyl_w[zzyllfb] = lutsk_w;
    flutskzy_w[zzyllfb] = flutsk_w;
#endif   /* #if (SY_DMDADAP == 1) */
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/****************************************************************
process: dmdadap_syn2
purpose:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdadap_2_syn(void)
{
#if (SY_DMDADAP == 1)

    bit _b_low_speed;

    uint32 temp_idxmi;
    uint32 temp_idxnm;
    uint32 temp_bit;

    if(GET_B_ClrReq_dmdadap_2_syn)
    {
        fsmxplscntmx = 0;
        fsmaxplausrelmx = 0;
        CLR_B_ClrReq_dmdadap_2_syn;
    }

    /******************************************************/
    /* stop condition for adaption of luts_w during start */
    /******************************************************/
    if(GET_B_stpadpst)
    {
        if(deladapst_cntr >= KW_STPADPST)
        {
            CLR_B_stpadpst;
        }
        deladapst_cntr++;
    }

#if (SY_MISAFON > 0)
    PUT_B_misafon(midmd < misafon);
#else
    CLR_B_misafon;
#endif

  /*********************************************************/
  /* stop condition for adaption of luts_w due to missfire */
  /*********************************************************/

#if (SY_DMDCYLID > 0 )
    if( (GETBIT_B(KW_CWADAPAPPL,0) ? GET_B_mdstim : GET_B_mderk) || GET_B_fsmaxplaus || GET_B_fsrnp || GET_B_MisfCont)
#else
    if( (GETBIT_B(KW_CWADAPAPPL,0) ? GET_B_mdstim : GET_B_mderk) || GET_B_fsmaxplaus || GET_B_fsrnp)
#endif
    {
        if(GET_B_adpstpmf)
        {
    #if(MISFDET_VAR_SY == 11)
        #if ((ECUNUM_SY > 1) && (BUEK_SY > 0))
            if(GET_B_MisfDetMicroSlipAct)
            {
                SET_B_McroSlpMultiMisf;
                CLR_B_fsrst;
            }
            else
        #endif
    #endif
            {
                SET_B_fsrst;
            }
        }
        SET_B_adpstpmf;
        deladap_cntr = KL_KLDMDSTPADP;
        if(deladap_cntr < (uint32)(fanalun + MISFDET_NUMCYLENG_SC))
        {
            deladap_cntr = (uint32)(fanalun + MISFDET_NUMCYLENG_SC);
        }
    }
    else
    {
        if(GET_B_adpstpmf)
        {
            if(deladap_cntr > 0)
            {
                deladap_cntr--;
            }
            else
            {
                CLR_B_adpstpmf;
                CLR_B_fsrst;
        #if(MISFDET_VAR_SY == 11)
            #if ((ECUNUM_SY > 1) && (BUEK_SY > 0))
                CLR_B_McroSlpMultiMisf;
            #endif
        #endif
            }
        }
    }

  /**********************************************/
  /* calculate adaption index ( 0..ADAPIDXMAX ) */
  /**********************************************/
  /* calculation of adaption index as a combination of torque and rev index */
    temp_idxmi = (esst_smi04aduw+0x8000)>>16;
    temp_idxnm = (esst_snm12aduw+0x8000)>>16;
    adapidx = (uint8)((temp_idxmi*SY_ADANZNM) + temp_idxnm);

    idxfob = (((temp_idxnm & IDXFOB_MASK) + 1) << IDXFOB_SHFT) + (temp_idxmi & IDXFOB_MASK) + 1;
    if((Epm_nEng < KWB_SNM02ADUW(0)) || (Epm_nEng > KWB_SNM02ADUW(1)) )
    {
        idxfob &= IDXFOB_MASK;                  /* clear upper nibble */
    }

    if((GETBIT_W(KW_CWDMDADAP2,1))? (GET_B_mdmi):(GET_B_misafon))
    {
        idxfob &= (IDXFOB_MASK << IDXFOB_SHFT); /* clear lower nibble */
    }


  /*************************************/
  /* check change of adaptation range  */
  /*************************************/
    temp_bit = idxfob^idxfob_old;
    idxfob_old = idxfob;
    PUT_B_deltazwfsrst(((SrvB_AbsDiff_S32S32_S16(Ign_iacalc_s8 , Ign_iaBas_s8)) > KW_MAXDELTAZWFSRST)
                        && !(GET_B_ll && (VehV_v == 0)) 
                        && !(GET_B_kamfzkh && GET_B_kh));    
  /************************************************/
  /* set activation delay for longterm adaptation */
  /************************************************/

    if( ((temp_bit & IDXFOB_MASK) != 0) || GET_B_fonstp || GET_B_folunw || GET_B_fsrstnp || GET_B_fsrnp ||
    (GET_B_deltazwfsrst && (GETBIT_W(KW_CWDMDADAP2,3))) ||
#if(MISFDET_VAR_SY == 11)
    #if ((ECUNUM_SY > 1) && (BUEK_SY > 0))
            GET_B_MisfDetMicroSlipAct ||
    #endif
#endif
        (fofstat != 0) || (!GET_B_transmActTime) || (Epm_nEng < KWB_SNM02ADUW(0)) || (Epm_nEng > KWB_SNM02ADUW(1)) )
    {                                       /* set aktivation delay time for longterm adaptation at      */
        ctr_azstpfsrst = KW_AZSTPFSRST;     /* B_fonstp, Epm_nEngLRes outside range, dmdfof not ready,   */
    }                                       /* high engine roughtnes, bigger torque changes, unplausible */
    else                                    /* adaptation values or invalid transmission line conditions */
    {
        if(ctr_azstpfsrst != 0)
        {
            ctr_azstpfsrst--;
        }
    }

  /*******************************************************************/
  /* reset averaging sums on range change / computation deactivation */
  /*******************************************************************/
    if((temp_bit != 0) || (GET_B_fonr1st && (ctr_azstpfsrst > 0)))
    {
        sint32 i;

        for(i=0; i<MISFDET_NUMCYLENG_SC; i++)
        {
            sum_fsr[i] = 0;
            cnt_fsr[i] = 0;
        }
        CLR_B_fonr1st;
    }

  /*********************************************/
  /* reset plausibility status on range change */
  /*********************************************/
    if (temp_bit != 0)
    {
        CLR_B_fsrnp;
    	CLR_B_fsrstnp;
	}
  /**********************************************************************/
  /* calculation of adaptation status depending on B_fonr and bitsadapr */
  /**********************************************************************/
    PUT_B_fonr( GETBIT((uint32)bitsadapr[temp_idxmi],temp_idxnm));




  /*************************************/
  /* calculation of adaptation values  */
  /*************************************/
    CLR_B_adapfsr;    /* only for calibration support */
    CLR_B_adapfsrst;  /* only for calibration support */

#if ((ECUNUM_SY == 2) && (MISFDET_VAR_SY == 11))
    /* init fsr with fsrst after torque difference between engine banks */
    if (!GETBIT_B(stbabgl,5) && GET_B_stbabgl5_old && GETBIT_W(KW_CWDMDADAP,14))
    {
        uint8 zylIdx;
        if((fonstat != 1) || (!GETBIT_W(KW_CWDMDADAP,5)))
        {
            for (zylIdx = 0; zylIdx < SY_ZYLZG; zylIdx++)
            {
                fsr_l[zylIdx] = gkf_ipol_S16(fsrst_ptr[zylIdx], SY_ADANZNM, esst_smi04aduw, esst_snm12aduw)*65536L;
            }
        }
        else
        {
            for (zylIdx = 0; zylIdx < SY_ZYLZG; zylIdx++)
            {
                fsr_l[zylIdx] = fsrst_ptr[zylIdx][adapidx]*65536L;
            }
        }
    }
    PUT_B_stbabgl5_old(GETBIT_B(stbabgl,5));
#endif

    if(!GET_B_stpadpst && !GET_B_adpstpmf && !GET_B_lustop &&
       !GET_B_fsmxplsc && !GET_B_fsrstnp  && !GET_B_misafon
#if (SY_AFIMVAR == 5)
         && !GET_CILCN_bAdapActv
#endif
         && (flgtiabmd_w == 0)
#if (STNETH_SY > 1)
         && !GET_B_ethnson
#endif
      )
    {
        if((fofstat < 2) || (Epm_nEngLRes < KW_NMFSRMX))
        {
            uint16 tmpFsrFil;
#if ((ECUNUM_SY == 2) && (MISFDET_VAR_SY == 11))
            tmpFsrFil = GETBIT_B(stbabgl, 5) ? KW_FSRFILFAST : KW_FSRFIL;
#else
            tmpFsrFil = KW_FSRFIL;
#endif
            SET_B_adapfsr;  /* only for calibration support */
            LowPassK_S16(&fsr_l[zzyllfb], luts_w, tmpFsrFil);
            fsr_w[zzyllfb] = (sint16)(fsr_l[zzyllfb] / 65536L);
            if(!GETBIT_B(KW_CWADAPAPPL,2))
            {
                if(cntr_fonstatDly < (MisfDet_cntrfonstatDly_C * MISFDET_NUMCYLENG_SC))
                {
                    cntr_fonstatDly = cntr_fonstatDly + 1;
                }
                else
                {
                    fonstat = 0;
                }
            }
        }
        else
        {
            fsr_w[zzyllfb] = 0;
            fsr_l[zzyllfb] = 0;
            fonstat = 2;
            cntr_fonstatDly = 0;
        }

        /*************************************/
        /* longterm adaptation values fsrst  */
        /*************************************/
        if((ctr_azstpfsrst == 0) && !(GETBIT_W(KW_CWDMDADAP2,1)&& GET_B_mdmi))
        {
            SET_B_adapfsrst; /* only for calibration support */
            if(!GET_B_fonr)
            {
                SET_B_fonr1st;
            }
            if(cnt_fsr[zzyllfb] < MAXUINT16)
            {
                sum_fsr[zzyllfb] += fsr_w[zzyllfb];
                cnt_fsr[zzyllfb]++;
            }
            if(GET_B_fonr1st)
            {
                if(cnt_fsr[zzyllfb] > KL_KLADAPSMPLMN)
                {
                    if(!GET_B_fonr)
                    {
                        uint i;

                        SET_B_fonr;
                        SETBIT(bitsadapr[temp_idxmi], temp_idxnm);

                        for(i = 0; i < MISFDET_NUMCYLENG_SC; i++)
                        {
                            fsrst_ptr[i][adapidx] = (sint16)(sum_fsr[i] / (sint32)cnt_fsr[i]);
                        }
                    }
                    else
                    {
                        fsrst_ptr[zzyllfb][adapidx] = (sint16)(sum_fsr[zzyllfb] / (sint32)cnt_fsr[zzyllfb]);
                    }
                } /* END (cnt_fsr[zzyllfb] > KLADAPSMPLMN) */
            } /* END (GET_B_fonr1st) */
            else
            {
                if(cnt_fsr[zzyllfb] >= KW_ANZFSRSAMP)
                {
                    sint32 temp_fsr = sum_fsr[zzyllfb] / (sint32)cnt_fsr[zzyllfb];
                    sum_fsr[zzyllfb] = 0;
                    cnt_fsr[zzyllfb] = 0;
                    /* take over the filtered fsr_w into longterm adaptation array for the actual range */
                    fsrst_ptr[zzyllfb][adapidx] = (sint16)(((FIL_NUM*fsrst_ptr[zzyllfb][adapidx]) + (temp_fsr + (FIL_DENOM/2L))) / FIL_DENOM);
                }
            }
        }
    }
    else  /* branch taken at B_stpadpst or B_adpstpmf or B_lustop or B_fsmxplsc */
    {
        if(GET_B_fokstp)
        {
            fsr_w[zzyllfb] = 0;
            fsr_l[zzyllfb] = 0L; 
            CLR_B_fsrstused;
            #if (SY_SCH > 0)
            fonstat = GET_B_zgst ? 0 : 2;
            #else
            fonstat = 2;
            #endif            
        }
        else
        {
            if( (GET_B_adpstpmf && !GET_B_fsrst) || (Epm_nEng < KWB_SNM02ADUW(0)) )
            {                                               /* if single misfire or engine speed out of range */
            #if(MISFDET_VAR_SY == 11)
                #if ((ECUNUM_SY > 1) && (BUEK_SY > 0))
                    if(GET_B_McroSlpWpOutOfFreeze)
                    {
                        fsr_w[zzyllfb] = 0;
                        fsr_l[zzyllfb] = 0L;
                        fonstat = 2;
                    }
                    else
                #endif
            #endif
                    {
                        fonstat = GET_B_fsrnp ? (GET_B_fonr ? 1 : 2) : 0;
                    }
            }     
            else
            {                                               /* if plausibility check or low torque */
            #if(SY_HMB>0)
                if(GET_B_lutsHMBCalc)
                {
                    if(! GETBIT_W(KW_CWDMDADAP,2))
                    {
                        fsr_w[zzyllfb] = 0;
                    }
                    fonstat = KW_FONSTATHMB;
                }
                else
            #endif
                {        
                    if( !GET_B_fonr)  /* if adaptation is not ready */
                    {                                 /* fonstat is 2 (or 0 depending on ZGST) */
                        fonstat = 2;
                    }
                    else
                    {
                        uint32 loc_idxmi;
                        uint32 loc_idxnm;

                        loc_idxmi = esst_smi04aduw >> 16;  /* caution: here loc_idxmi and loc_idxnm     */
                        loc_idxnm = esst_snm12aduw >> 16;  /* are calculated without rounding (+0x8000) */

                        temp_bit = bitsadapr[loc_idxmi];
                        if( (loc_idxmi < (SY_ADANZMI - 1UL)) && (esst_smi04aduw != 0))
                        {
                            temp_bit &= bitsadapr[loc_idxmi+1UL];
                        }

                        if( (loc_idxnm < (SY_ADANZNM - 1UL)) && (esst_snm12aduw != 0))
                        {
                            fonstat = (uint8)((((temp_bit >> loc_idxnm) & 3UL) != 3UL) ? 1 : 0);
                        }
                        else
                        {
                            fonstat = (uint8)((((temp_bit >> loc_idxnm) & 1UL) != 1UL) ? 1 : 0);
                        }
                    }
                    SET_B_fsrstused;    /* only for calibration support */
                    if((fonstat != 1) || (!GETBIT_W(KW_CWDMDADAP,5)))
                    {
                        fsr_w[zzyllfb] = gkf_ipol_S16(fsrst_ptr[zzyllfb], SY_ADANZNM, esst_smi04aduw, esst_snm12aduw);
                    }
                    else
                    {
                        fsr_w[zzyllfb] = fsrst_ptr[zzyllfb][adapidx];
                    }
                }
                fsr_l[zzyllfb] = (sint32)fsr_w[zzyllfb] * 65536L;
            }
        }
        ctr_azstpfsrst = KW_AZSTPFSRST; /* adaptation if fsr_w is not calculated  */
        cntr_fonstatDly = 0;
    }  /* if(!GET_B_stpadpst && !GET_B_adpstpmf && !GET_B_lustop && !GET_B_fsmxplsc ) */

  /***************************/
  /* plaus check for fsr_w[] */
  /***************************/

    _b_low_speed = (bit)(Epm_nEng < KWB_SNM02ADUW(0));

    if( (!GET_B_stpadpst) && (!GETBIT_W(KW_CWDMDADAP,4) || GET_B_transmActTime) &&
#if (SY_HMB>0)
         (!GET_B_lutsHMBCalc) &&
#endif
    ((!GET_B_deltazwfsrst) || (!GETBIT_W(KW_CWDMDADAP2,5))) &&
#if(MISFDET_VAR_SY == 11)
    #if (ECUNUM_SY > 1)
         (!GETBIT_B(stbabgl, 5)) &&
        #if (BUEK_SY > 0)
         (!GET_B_MisfDetMicroSlipAct) &&
        #endif
    #endif
    #if (CVOCFG_SC > 0)
        ((!GET_B_cvoz) || (!GETBIT_W(KW_CWDMDADAP,15))) &&
    #endif
    ((!GET_MisfDet_stMixImbalExt) || (!GETBIT_W(KW_CWDMDADAP,11))) &&
    ( (!GET_B_fanwscl) || (!GETBIT_W(KW_CWDMDADAP,12)))&&
#endif
#if(SY_DMDZMS>0)
         (!GET_B_zmsdisturb) &&
#endif
         (_b_low_speed || (GET_B_fonr && (Epm_nEng < KWB_SNM02ADUW(1)) && !GET_B_misafon && !GET_B_fokstp)) )
    {
        sint32 temp_fsr;
        sint32 temp_lursplaus;

        if(_b_low_speed)
        {
            temp_fsr = (sint32)fsr_w[zzyllfb];
        }
        else
        {
            temp_fsr = (sint32)fsr_w[zzyllfb] - (sint32)fsrst_ptr[zzyllfb][adapidx];
        }

        if(temp_fsr < 0L)
        {
            temp_fsr = -temp_fsr;
        }
        if(temp_fsr > MAXSINT16)
        {
            temp_fsr = MAXSINT16;
        }
        if(zzyllfb == 0)
        {
            fsmaxplaus_w    = fsmaxplaus_temp;
            fsmaxplaus_temp = (sint16)temp_fsr;
        }
        else
        {
            if(fsmaxplaus_temp < temp_fsr)
            {
                fsmaxplaus_temp = (sint16)temp_fsr;
            }
        }

#if (SY_DMDSEGV>0)
        if(GET_B_kamfzkh && GET_B_kh)
        {
            temp_lursplaus = (sint32)KW_LURSFAKPLSKH;
        }
        else
#endif
        {
            temp_lursplaus = (GET_B_ll && (VehV_v == 0)) ? (sint32)KW_LURSFAKPLSLL : (sint32)KF_KFLURSFAKPLS;
        }
        fsmaxplslurs_w = SrvB_MulDiv16((sint32)lursbas_w, (sint32)temp_lursplaus, 128L);
        fsmaxplausrel = SrvB_Add8( (128L * (sint32)fsmaxplaus_w) / (sint32)fsmaxplslurs_w , 0);
        if(fsmaxplaus_w > fsmaxplslurs_w)
        {
            uint32 i;
            for(i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                if(_b_low_speed)
                {
                    fsr_w[i] = 0;
                    fsr_l[i] = 0;
                }
                else
                {
                    fsr_w[i] = fsrst_ptr[i][adapidx];
                    fsr_l[i] = (sint32)fsr_w[i] * 65536L;
                }
            }
            if((fsmxplscnt < MAXUINT8) && (!GET_B_fsmaxplaus))
            {
                fsmxplscnt++;
                if(fsmxplscnt > KW_FSMXPLCNT)
                {
                    SET_B_fsmxplsc;
                }
            }
            fsmaxplaus_w    = 0;
            fsmaxplaus_temp = 0;
            SET_B_fsmaxplaus;
        }
        else
        {
            CLR_B_fsmaxplaus;
        }
    }
    else
    {
        fsmaxplausrel = 0;
        fsmaxplaus_w = 0;
        fsmaxplaus_temp = 0;
        CLR_B_fsmaxplaus;
    }

    /*****************************************/
    /* functionality for calibration support */
    /*****************************************/
    if(fsmxplscnt > fsmxplscntmx)
    {
        fsmxplscntmx = fsmxplscnt;
    }

    if(fsmaxplausrel > fsmaxplausrelmx)
    {
        fsmaxplausrelmx = fsmaxplausrel;
        if(fsrstmxsumc == 0)
        {
            fsrstmxsumidx = adapidx;
        }
    }

    if((KW_CWADAPAPPL != 0) && !GETBIT(KW_CWADAPAPPL,5))
    {
        fsrst_w[zzyllfb] = GETBIT(KW_CWADAPAPPL,4) ?
        gkf_ipol_S16(fsrst_ptr[zzyllfb], SY_ADANZNM, esst_smi04aduw, esst_snm12aduw) : fsrst_ptr[zzyllfb][adapidx];
    }
    if(GETBIT_B(KW_CWADAPAPPL,3)) /* only for calibration reasons */
    {                             /* fonstat is always 0         */
        fonstat = 0;
    }
#endif  /* #if (SY_DMDADAP == 1) */
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/****************************************************************
process: dmdadap_20ms
purpose:
****************************************************************/

#define START_SECTION_Task_r20ms
#include "pragma.h"
void    dmdadap_20ms(void)
{
#if (SY_DMDADAP == 1)
    if(GET_B_ClrReq_dmdadap_20ms)
    {
        fsrnpcnt = 0;
        fsrstnpcnt = 0;
        CLR_B_ClrReq_dmdadap_20ms;
    }
#endif
    if (SyC_stSub == SYC_DRIVE)
    {
#if (SY_DMDADAP == 1)
        uint32 temp1_u32;
        uint32 temp2_u32;
        sint32 idx;
        uint32 adapidx_tmp;

        esst_snm12aduw = SNM12ADUW((uint16)Epm_nEng);

#if (SY_MISAFON > 0)
        mimxfon = KL_KLMIMXFON;

        if(GETBIT_W(KW_CWDMDADAP,0))
        {
            uint32 mimin_temp = ((GETBIT_W(KW_CWDMDADAP2,1))? ((uint32)misa<<8):((uint32)misafon<<8));
            uint32 mimax_temp = (uint32)mimxfon<<8;
            midmdrel_w = SrvB_DivU16((sint32)(SrvB_SubU16(midmd_w,    mimin_temp)<<15),
                                     (sint32)(SrvB_SubU16(mimax_temp, mimin_temp)>>1 ));
        }
        else
        {
            midmdrel_w = midmd_w;
        }
        esst_smi04aduw = SMI04ADUW(midmdrel_w);
#else
        esst_smi04aduw = SST_SMI04ADUW;
#endif

        if(GETBIT(KW_CWADAPAPPL,5))
        {
            uint32 i;
            fsrstindex = (fsrstindex+1) % (ADAPIDXMAX+1);
            for ( i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                   fsrst_w[i] = fsrst_ptr[i][fsrstindex];
            }
        }

  /****************************************/
  /* plauscheck to prevent unexpected     */
  /* write access from external functions */
  /****************************************/
        CLR_B_fsrstmxsum;
        plschckctr_100MS--;
        if(plschckctr_100MS == 0)
        {
            plschckctr_100MS = 5;

            fsrstmxsum_w = 0;
            for(temp1_u32 = 0; temp1_u32 < (SY_ADANZNM * SY_ADANZMI); temp1_u32++)
            {
                sint32 sum_fsrst = 0;
                for(temp2_u32 = 0; temp2_u32 < MISFDET_NUMCYLENG_SC; temp2_u32++)
                {
                    sum_fsrst += fsrst_ptr[temp2_u32][temp1_u32];
                }
                if(sum_fsrst < 0L)
                {
                    sum_fsrst = SrvB_Sub16(0L,sum_fsrst);
                }
                else
                {
                    sum_fsrst = SrvB_Add16(0L,sum_fsrst);   /* call service for limitation to sint16 */
                }

                if(sum_fsrst > (sint32)KW_FSRSTMXSUM)
                {
                    CLRBIT(bitsadapr[temp1_u32/SY_ADANZNM], (uint8)(temp1_u32%SY_ADANZNM));
                    for (temp2_u32 = 0; temp2_u32 < MISFDET_NUMCYLENG_SC; temp2_u32++)
                    {
                        fsrst_ptr[temp2_u32][temp1_u32] = 0;
                    }
                    SET_B_fsrstmxsum;
                    fsrstmxsumidx = (uint8)temp1_u32;
                    if (fsrstmxsumc < MAXUINT8)
                    {
                        fsrstmxsumc++;
                    }
                }
                if((sint32)fsrstmxsum_w < sum_fsrst)
                {
                    fsrstmxsum_w = (sint16)sum_fsrst;
                }
            }
        }

  /*****************************************/
  /* plauscheck to detect extreme big      */
  /* adaptation values in fsrst due to     */
  /* bad or incomplete combustions         */
  /*****************************************/

        adapidx_tmp = adapidx;
        fsrmx_w = 0;
        fsrstmx_w = 0;

        for (idx = 0; idx<MISFDET_NUMCYLENG_SC; idx++)    /* calculated max value of fsr and fsrst */
        {
            sint16 temp_mx;
                                          /* special case of fsrst = -32768 intentionally ignored because it's not relevant */
            temp_mx = fsrst_ptr[idx][adapidx_tmp];
            if(temp_mx < 0 )                                /* special case of fsrst = -32768      */
            {                                               /* intentionally ignored, not relevant */
                temp_mx = -temp_mx;
            }
            if(temp_mx > fsrstmx_w)
            {
                fsrstmx_w = temp_mx;
            }
                                          /* special case of fsr = -32768 intentionally ignored because it's not relevant */
            temp_mx = fsr_w[idx];
            if(temp_mx < 0 )                                /* special case of fsr = -32768        */
            {                                               /* intentionally ignored, not relevant */
                temp_mx = -temp_mx;
            }
            if(temp_mx > fsrmx_w)
            {
                fsrmx_w   = temp_mx;
            }
        }

        fsrstnplvl_w = SrvB_Add16(KL_FSRPLSLVL, flurktm_w) ;
        if(GET_B_kh)
        {
            fsrstnplvl_w = SrvB_Add16(fsrstnplvl_w, KW_FSRPLSLVLOFFSKH);
        }
#if (SY_HMB>0)
        fsrnplvlhmb_w = (sint16)KL_FSRPLSLVLHMB;
#endif

        if( (!GET_B_stpadpst)
#if (SY_DMDSEGV>0)
               && ((fofstat==0) || (!GET_B_kamfzkh))
#endif
               && (!GET_B_misafon) )
        {
            if((!GET_B_fokstp) && GET_B_adapfsrst && (fsrstmx_w > fsrstnplvl_w))
            {
                CLRBIT(bitsadapr[adapidx_tmp/SY_ADANZNM], (uint8)(adapidx_tmp%SY_ADANZNM));
                for (idx = 0; idx<MISFDET_NUMCYLENG_SC; idx++)
                {
                    fsrst_ptr[idx][adapidx_tmp] = 0;
                }

                fsrstnpcnt = SrvB_Add8(fsrstnpcnt,1);
                SET_B_fsrstnp;
            }

            if (GET_B_adapfsr &&
#if(SY_DMDZMS>0)
               (!GET_B_zmsdisturb) &&
#endif
#if (SY_HMB>0)
                        (fsrmx_w > (GET_B_lutsHMBCalc ? fsrnplvlhmb_w : fsrstnplvl_w)) &&
#else
                        (fsrmx_w > fsrstnplvl_w) &&
#endif
#if (MISFDET_VAR_SY == 11)
    #if (CVOCFG_SC > 0)
                        ((!GET_B_cvoz) || (!GETBIT_W(KW_CWDMDADAP,15))) &&
    #endif
    #if (ECUNUM_SY >1)
                        (!GETBIT_B(stbabgl,5)) &&
    #endif
                    ((!GET_MisfDet_stMixImbalExt) || (!GETBIT_W(KW_CWDMDADAP,11))) &&
                    ( (!GET_B_fanwscl) || (!GETBIT_W(KW_CWDMDADAP,12))) &&
#endif
                                    (!GETBIT_W(KW_CWDMDADAP,3) || !GET_B_gsch))
            {
                for (idx = 0; idx<MISFDET_NUMCYLENG_SC; idx++)
                {
#if (SY_HMB>0)
                    fsr_w[idx] = GET_B_lutsHMBCalc ? 0 : fsrst_ptr[idx][adapidx_tmp];
#else
                    fsr_w[idx] = fsrst_ptr[idx][adapidx_tmp];
#endif
                    fsr_l[idx] = (sint32)fsr_w[idx] * 65536L;
                }
                fsrnpcnt = SrvB_Add8(fsrnpcnt,1);
                SET_B_fsrnp;
#if (SY_HMB>0)
                if(GET_B_lutsHMBCalc)
                {
                    fonstat = 2;
                }
                else
#endif
                {
                    fonstat = GETBIT(bitsadapr[adapidx_tmp/SY_ADANZNM], (uint8)(adapidx_tmp%SY_ADANZNM)) ? 1 : 2 ;
                }
            }
        }
  /********************************/
  /* reset functionality          */
  /* triggert by tester or DMDFOF */
  /********************************/
        PUT_B_fonrset((GET_B_fonresd && !GET_B_fonresf) || (GET_B_fa && GET_B_dfonrst && !GET_B_dfonrst_old));
        PUT_B_dfonrst_old(GET_B_dfonrst);
        if(GET_B_fonrset)
        {
            SET_B_fonresf;
            fonstat = 2;
            for(temp1_u32 = 0; temp1_u32 < MISFDET_NUMCYLENG_SC; temp1_u32++)
            {
                fsr_w[temp1_u32] = 0;
                fsr_l[temp1_u32] = 0;
                for(temp2_u32 = 0; temp2_u32 <= ADAPIDXMAX; temp2_u32++)
                {
                    fsrst_ptr[temp1_u32][temp2_u32] = 0;
                }
            }
            for(temp1_u32 = 0; temp1_u32 < SY_ADANZMI; temp1_u32++)
            {
                bitsadapr[temp1_u32] = 0;
            }
            CLR_B_fonr;
            fsrstmxsumidx = 0;
            fsrstmxsumc = 0;
        }
        if(!GET_B_fonresd && GET_B_fonresf)
        {
            CLR_B_fonresf;
        }

    /**********************************/
    /* detection of restart condition */
    /**********************************/
        if (timeout_cntr == 0)
        {
            timeout_cntr = _500MSEC;
            if(!GET_B_synchro_alive)
            {
                CLR_B_enginerunning;
            }
            CLR_B_synchro_alive;
        }
        else
        {
            timeout_cntr--;
        }

    /************************************/
    /* modell of cold transmission line */
    /************************************/
        if(VehV_v >= MISFDET_VEHLIM)      /* vehicle speed >= 5 km/h  */
        {
            if (midmd > KW_TRANSMACTTRQ)
            {
                if(vfzg_cntr >= _500MSEC)
                {
                    vfzg_cntr = 0;
                    transmActTime = SrvB_AddU16(transmActTime,1);
                }
                else
                {
                    vfzg_cntr++;
                }
            }
        }
        else
        {
            if(vfzg_cntr <= 1)
            {
                vfzg_cntr = (10*_500MSEC);
                transmActTime = SrvB_SubU16(transmActTime,1);
            }
            else
            {
                vfzg_cntr--;
            }
        }

    /*************************************************/
    /* condition for micro slip adaptation of clutch */
    /*************************************************/
#if(MISFDET_VAR_SY == 11)
    #if ((ECUNUM_SY > 1) && (BUEK_SY > 0))
        if( GETBIT_B(stdkgkupp,2) && (Epm_nEng > KW_MCROSLPENGSPDMN ) && (midmd_w < KL_MCROSLPENGTRQMX ))
        {
            SET_B_MisfDetMicroSlipAct;
        }
        else
        {
            CLR_B_MisfDetMicroSlipAct;
            CLR_B_McroSlpWpOutOfFreeze;
            CLR_B_McroSlpMultiMisf;
        }

        if(GET_B_McroSlpMultiMisf)
        {
            if(!GET_B_McroSlpMultiMisfOld)
            {
                McroSlpEngSpdFreeze = Epm_nEng;
                McroSlpEngTrqFreeze = midmd_w;
            }
            if((SrvB_AbsDiff16(Epm_nEng,  McroSlpEngSpdFreeze) > KW_MCROSLPENGSPDDEV) ||
               (SrvB_AbsDiff16(midmd_w, McroSlpEngTrqFreeze) > KW_MCROSLPENGTRQDEV)   )
            {
                McroSlpEngSpdFreeze = 0;
                McroSlpEngTrqFreeze = 0;
                SET_B_McroSlpWpOutOfFreeze;
            }
        }
        PUT_B_McroSlpMultiMisfOld(GET_B_McroSlpMultiMisf);
    #endif
#endif

#if (SY_TUMG > 0)
        PUT_B_transmActTime(transmActTime >= KL_KLTRANSMACTTIMEMN);
#else
        PUT_B_transmActTime(transmActTime >= KW_TRANSMACTTIMEMN);
#endif

#endif  /* #if (SY_DMDADAP == 1) */
    }
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"


/****************************************************************
process: dmdadap_Proc_DSM_Clear
purpose:
****************************************************************/

#define START_SECTION_Task_rfcmclr
#include "pragma.h"
void    dmdadap_Proc_DSM_Clear(void)
{
#if (SY_DMDADAP == 1)
    SET_B_ClrReq_dmdadap_20ms;
    SET_B_ClrReq_dmdadap_2_syn;
#endif
}
#define STOP_SECTION_Task_rfcmclr
#include "pragma.h"


#if (SY_DMDADAP == 1)

/***************************************************/
/* function adap_filt                              */
/***************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static sint32 adap_filt(sint32 *ptr, real32 const *coeff, uint8 flag)
{
    uint32 i;
    real32 result;

    if(flag == SPIKE_ELIMIN)
    {
        static sint32 temp_array[ANZ_AVR_MAX];
        sint32 min      =  0x40000000L;
        sint32 max      = -0x40000000L;
        uint32 idx_min  = 0;
        uint32 idx_max  = 0;
        sint32 zyl_idx  = (zzyldmd + (MISFDET_NUMCYLENG_SC - ((ANZ_AVR-1) % MISFDET_NUMCYLENG_SC))) % MISFDET_NUMCYLENG_SC;

        /* find minimum and maximum, replace it by the average of values from previous */
        /* and next working cycle to eliminate spikes due to misfires or engine start  */
        ptr = &ptr[-(sint32)ANZ_AVR_HALF];
        for(i=0; i < ANZ_AVR; i++)
        {
            sint32 temp_val = ptr[i];

            temp_array[i] = temp_val;
            temp_val -= dtskf_w[zyl_idx];
            zyl_idx++;
            if(zyl_idx >= MISFDET_NUMCYLENG_SC)
            {
                zyl_idx = 0;
            }
            if(temp_val > max)
            {
                max = temp_val;
                idx_max = i;
            }
            if(temp_val < min)
            {
                min = temp_val;
                idx_min = i;
            }
        }

        /*  do substitution of min and max */
        min = (idx_min >= MISFDET_NUMCYLENG_SC) ? temp_array[idx_min-MISFDET_NUMCYLENG_SC] : temp_array[idx_min+MISFDET_NUMCYLENG_SC];
        max = (idx_max >= MISFDET_NUMCYLENG_SC) ? temp_array[idx_max-MISFDET_NUMCYLENG_SC] : temp_array[idx_max+MISFDET_NUMCYLENG_SC];
        if(idx_min < (uint32)(ANZ_AVR-MISFDET_NUMCYLENG_SC))
        {
            min = (min + temp_array[idx_min+MISFDET_NUMCYLENG_SC]) / 2 ;
        }
        if(idx_max < (uint32)(ANZ_AVR-MISFDET_NUMCYLENG_SC))
        {
            max = (max + temp_array[idx_max+MISFDET_NUMCYLENG_SC]) / 2 ;
        }
        temp_array[idx_min] = min;  /* do substitution as very last action in this sequence    */
        temp_array[idx_max] = max;  /* to avoid recursive effects when calculating the average */
        ptr = &temp_array[ANZ_AVR_HALF];
    }

    /* calculate filter value */
    result = (*coeff) * (real32)ptr[0];
    coeff--;
    for(i=1; i<=ANZ_AVR_HALF; i++)
    {
        result += (*coeff) * (real32)(ptr[i] + ptr[0-i]);
        coeff--;
    }
    return((sint32)result);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/***************************************************/
/* function luts_calc                              */
/***************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static sint16 luts_calc(sint32 a, sint32 b)
{
    real32 temp_f;
    sint16 return_val;

    if(b == 0)
    {
        return_val = 0;
    }
    else
    {
        temp_f = ((real32)a * TS_CORR_FAKT_F ) / ((real32)b * (real32)b * (real32)b);
        if(temp_f < -32768.0f)
        {
            return_val = MINSINT16;
        }
        else
        {
            if(temp_f > 32767.0f)
            {
                return_val = MAXSINT16;
            }
            else
            {
                return_val = (sint16)temp_f;
            }
        }
    }
    return(return_val);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"

/***************************************************/
/* function lunw_calc                              */
/***************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static uint16 lunw_calc(sint32 a, sint32 b)
{
    real32 temp_a;
    uint16 return_val;

    if(a == 0)
    {
         return_val = 0;
    }
    else
    {
        if(a > b)
        {
            b = a - b;
        }
        else
        {
            b = b - a;
        }

        temp_a = (real32)a;
        temp_a = (TS_CORR_FAKT_F * (real32)b) / (temp_a*temp_a*temp_a);

        if(temp_a > 32767.0f)
        {
            return_val = 32767;
        }
        else
        {
            return_val = (uint16)temp_a;
        }
    }
    return(return_val);
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


/******************************************/
/*  function fluts_filt                   */
/******************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
static sint16 fluts_filt (sint16 *ptr , sint16 in)
{

    sint32 temp1 = ptr[0];
    sint32 temp2 = ptr[1];
    sint32 temp3 = in;
    if ( GETBIT_W(CWDMDADAP,8))
    {
        sint32 temp_sum = (temp1+temp2+temp3) / 3;

        if(temp3 > temp1)
        {
            if(temp3 > temp2)
            {
                temp3 = (temp1 > temp2) ? temp1 : temp2;
            }
        }
        else
        {
            if(temp3 < temp2)
            {
                temp3 = (temp1 < temp2) ? temp1 : temp2;
            }
        }
        ptr[fluts_filt_idx] = in;

        if(temp_sum >= 0)
        {
            if( (temp_sum < temp3) || (temp_sum < (-temp3)) )
            {
                temp3 = temp_sum;
            }
        }
        else
        {
            if( (temp3 < temp_sum) || ((-temp3) < temp_sum) )
            {
                temp3 = temp_sum;
            }
        }
    }
    if(!GETBIT_W(KW_CWDMDADAP,7) || GET_B_stpadpst)
    {
        LowPassK_S16(&flutskrtio_filt[zzyllfb],(sint16)temp3,KW_FLUTSRTIOF);
    }
    else
    {
        temp1 = (flutskrtio_filt[zzyllfb] / 65536L) - (sint32)temp3;

        LowPassK_S16(&flutskrtio_filt[zzyllfb], temp3, flutsfiltfak[zzyllfb]);

        if(temp1 < 0)
        {
            temp1 = -temp1;
        }
        temp1 = (43691L * temp1) / (sint32)lursbas_w;     /* 43691 = 65536 / 1.5 */
        if(temp1 > (sint32)KW_FLUTSFILTMX)
        {
            temp1 = (sint32)KW_FLUTSFILTMX;
        }
        flutsfiltfak[zzyllfb] = (uint16)temp1;
    }
    return ((sint16)(flutskrtio_filt[zzyllfb] / 65536L));
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"
#endif  /* #if (SY_DMDADAP == 1) */

/*{processes...}*/
