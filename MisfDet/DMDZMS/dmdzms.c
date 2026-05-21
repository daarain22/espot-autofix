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

#define     DMDZMS_ModId                /* module identifier */


/* Include Headerfiles                                                  */
/* ===================                                                  */


#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    "dsm.h"
#include   "misfdet.h"
#include   <dmdzms.d>


/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/

#ifndef SY_DMDCYLID
    #error >>>> 'SY_DMDCYLID' not defined!
#endif
#ifndef SY_DMDZAG
  #error >>>> 'SY_DMDZAG' not defined!
#endif
#ifndef SY_DMDZMS
  #error >>>> 'SY_DMDZMS' not defined!
#endif
#ifndef SY_HEV
    #error >>>> 'SY_HEV' not defined!
#endif
#ifndef ECUNUM_SY
    #error >>>> 'ECUNUM_SY' not defined!
#endif
#ifndef MISFDET_NUMCYLMAX_SC
    #error >>>> 'MISFDET_NUMCYLMAX_SC' not defined!
#endif
#ifndef ECUNUM_SY
	 #error >>>> 'ECUNUM_SY' not defined!
#endif
#ifndef MISFDET_CYLSELVDI_SC
	 #error >>>> 'MISFDET_CYLSELVDI_SC' not defined!
#endif
#if  ((SY_DMDCYLID > 0) && (ECUNUM_SY == 2) && (MISFDET_CYLSELVDI_SC > 0))
	#error >>> (SY_DMDCYLID > 0) && (ECUNUM_SY == 2) && (MISFDET_CYLSELVDI_SC > 0) not supported by DMDZMS. Ghostcounters mustn't be used on master ECU
#endif

/*{system_constant_check...}*/

/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

/* Define-Constants                                                     */
/* ================                                                     */
#if (SY_DMDZMS > 0)

#define ANZ_MED_ARRAY   3L
#define _1SEC           50L
#define _2SEC           100
#define LAMBDA_1p0_L    0x10000000UL
#define LAMBDA_1p0      0x1000


#define ST_PROLOG           0U
#define ST_PREPARECYL       1U
#define ST_WAITFORINJCUTOFF 2U
#define ST_TESTCYLPOSLUTS   3U
#define ST_WAITFORNEXTCYL   4U
#define ST_EPILOG           5U


/*{constant_definition...}*/

/* Macros Local To This Module                                          */
/* ===========================                                          */

#if (MISFDET_NUMCYLMAX_SC <= 8)
    #define _SETBIT    SETBIT_B
    #define _CLRBIT    CLRBIT_B
    #define _PUTBIT    PUTBIT_B
    #define _GETBIT    GETBIT_B
#else
    #define _SETBIT    SETBIT_W
    #define _CLRBIT    CLRBIT_W
    #define _PUTBIT    PUTBIT_W
    #define _GETBIT    GETBIT_W
#endif

#if (ECUNUM_SY == 2)
    #define CYL_ACTV(pos)           (!GETBIT_W(flgtiabmd_w, pos)) /* evz_austot not available at 2 ECU */
#else
    #define CYL_ACTV(pos)           (!GETBIT_B(evz_austot, pos))
#endif

#if(ECU_GENR_SY >= 6)
	#define lamsoni_w		UEGO_rLamS1B1
#endif

/*{macro_definition...}*/

/* Local Module RAM-Definitions (attribute static)                      */
/* ===============================================                      */

/* Definition of variables only local to this module. That is, not to   */
/* be exported to other modules and not relevant for calibration.       */

static sint16 min_arr[MISFDET_NUMCYLMAX_SC][ANZ_MED_ARRAY];
    #if (SY_DMDCYLID > 0)
static sint16 luts_arr[MISFDET_NUMCYLMAX_SC-1];
static uint8  widx;
static uint8  delaycnt_milstp;
static uint16 flgcyldeact_old;
    #endif
static uint8  med_idx;
/*{static_ram_section...}*/

/* Local Prototypes (attribute static)                                  */
/* ===================================                                  */

static sint16 fluts_filt(sint16 *ptr , sint16 in);
/* Declarations (Prototypes) of functions, only used in this module     */

#endif  /* #if (SY_DMDZMS > 0) */

/*{static_function_prototype...}*/
void dmdzms_ini(void);
void dmdzms_syn(void);
void dmdzms_10ms(void);
void dmdzms_20ms(void);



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
process: dmdzms_ini
purpose:
****************************************************************/

#define START_SECTION_Task_rini
#include "pragma.h"
void    dmdzms_ini(void)
{
#if (SY_DMDZMS > 0)
    zmslambdafil_l = LAMBDA_1p0_L;
#endif  /* #if (SY_DMDZMS > 0) */
}
#define STOP_SECTION_Task_rini
#include "pragma.h"

/****************************************************************
process: dmdzms_syn
purpose:
****************************************************************/

#define START_SECTION_Task_rsyn
#include "pragma.h"
void    dmdzms_syn(void)
{
#if (SY_DMDZMS > 0)

    sint16 templutsk_w;
    sint32 templurs_l;
    uint32 anz_misf;
    uint32 i;

    if(GETBIT_W(KW_CWDMDZMS,1) && (!GET_B_autget || GETBIT_W(KW_CWDMDZMS,13)))
    {
        if(GET_B_zmsblocksus && (ActMod_trqCrSWoDstC < KW_ZMSTRQMN) && (fofstat==0))
        {
            templutsk_w = lutsk_w;

            /****************************************************************/
            /*** BLOCK  detection of permanent misfire **********************/
            /****************************************************************/

            zmsfluts_w = fluts_filt(min_arr[zzyllfb],templutsk_w);
            zmsflutszyl[zzyllfb] = zmsfluts_w;
            templurs_l = ((sint32)lursbas_w  * (sint32)KW_ZMSLURSSCAL)/128L;

            anz_misf=0;
            for (i=0; i<MISFDET_NUMCYLENG_SC; i++)
            {
                if((zmsflutsk_filt[i] / 65536L) > templurs_l)
                {
                    anz_misf++;
                }
            }
            if( ((anz_misf == 1UL) && (zmslambdafil_w > KW_ZMSLAMBDAPERM1)) ||
                ((anz_misf >= 2UL) && (zmslambdafil_w > KW_ZMSLAMBDAPERM2))   )
            {
                if(zmspermisdelc < KW_ZMSPERMISDEL)
                {
                    zmspermisdelc++;
                }
                else
                {
                    SET_B_zmspermmisf;
                }
            }
            else
            {
                CLR_B_zmspermmisf;
                zmspermisdelc = 0;
            }

            /*****************************************************************/
            /*** BLOCK  negative lutsk detection *****************************/
            /*****************************************************************/

            trqlimpos_w = (ActMod_trqCrSWoDstC > (sint16) 0) ? (uint16) ActMod_trqCrSWoDstC : 0u;

            zmslursneg_w = -SrvB_Div16( (sint32)lursbas_w * (sint32)KF_KFNEGLURS, 128L);

            zmslutsniv++;
            if(zmslutsniv > KW_ZMSDETECTIV)
            {
                zmslutsniv = 0;
                zmslutsnctr = 0;
            }

            if(templutsk_w < zmslursneg_w)
            {
                zmslutsnctr++;
            }
            if(zmslutsnctr >= KW_ZMSLUTSNLIM)
            {
                zmslutsndelc = KW_ZMSLUTSNDEL;
                zmslutsnctr = 0;
                zmslutsniv = 0;
                SET_B_zmslutsneg;
            }
            else
            {
                if(zmslutsndelc > 0)
                {
                    zmslutsndelc--;
                }
                else
                {
                    CLR_B_zmslutsneg;
                }
            }

            /*****************************************************************/
            /*** BLOCK  detection of ZMS oscillations ************************/
            /*****************************************************************/

            PUT_B_zmsdisturb(!GET_B_zmspermmisf && GET_B_zmslutsneg && !GET_B_mdmi);
        }
        else
        {
            CLR_B_zmsdisturb;
            CLR_B_zmslutsneg;
            CLR_B_zmspermmisf;
            zmslutsndelc = 0;
            zmslutsnctr = 0;
            zmslutsniv = 0;
            zmsflutsk_filt[zzyllfb] = 0L;
        }

        /*****************************************************************/
        /*** BLOCK  detection of critical ZMS oscillations ***************/
        /*****************************************************************/
#if (MISFDET_VAR_SY == 11)
        if(!(CodVar_stDMDZMS == 0 || CodVar_stDMDZMS > 4))  /* CodVar_stDMDZMS set by tester and function parts can be enabled or disabled */
        {
            PUT_B_zmsCritDeactMilSel(GETBIT_B(KW_CWZMSDIST,2) ? GETBIT_B(KW_CWZMSDIST,0) : GETBIT_B(CodVar_stDMDZMS-1,0));
            PUT_B_zmsCritDeactInjSel(GETBIT_B(KW_CWZMSDIST,3) ? GETBIT_B(KW_CWZMSDIST,1) : ((CodVar_stDMDZMS-1) == 2)   );
        }
        else /* CodVar_stDMDZMS not yet set by tester */
#endif
        {
            PUT_B_zmsCritDeactMilSel( GETBIT_B(KW_CWZMSDIST,0) );
            PUT_B_zmsCritDeactInjSel( GETBIT_B(KW_CWZMSDIST,1) );
        }

        if (!B_zmsCritDeactMilSel)
        {
            if (ivzkat_w == 0)
            {
                zmsfzkatcrit_w = 0;
            }
            if(GET_B_mderk && (!GET_B_milstp))
            {
                zmsfzkatcrit_w += (uint16)kswf;
            }
        }
        else
        {
            if(GET_B_zmsblocksus)
            {
                if (GET_B_mderk && (!GET_B_lustop) && (!GET_B_mdmi))
                {
                    zmsfzkatcrit_w = SrvB_AddU16(zmsfzkatcrit_w,(uint16)kswf);
                }
            }
            else
            {
                zmsfzkatcrit_w = 0;
            }
        }

        if (GET_B_zmsdisturb && (zmsfzkatcrit_w > KW_ZMSAHEKSACRIT))
        {
            SET_B_zmsdisturbcrit;
            zmsdisturbcritTurnOffCtr = KW_ZMSDISTCRITSWOFFDEL;
        }
        else
        {
            if(zmsdisturbcritTurnOffCtr > 0)
            {
                zmsdisturbcritTurnOffCtr--;
            }
            else
            {
                CLR_B_zmsdisturbcrit;
            }
        }
        /*****************************************************************/
        /*** BLOCK  cylinder deactivation at critical ZMS oscillations ***/
        /*****************************************************************/

        if( GET_B_zmsdisturbcrit && (zmsdistCylDeactDurCntWCy==0) && GET_B_zmsCritDeactInjSel &&
            (zmsdistCylDeactCntTry < KW_ZMSCYLDEACTNUMTRY) && (midmd < zmsdistCylDeactTrqLim))
        {
            zmsdistCylDeactDurCntWCy = KW_ZMSCYLDEACTDELWC;  /* start with cylinder deactivation  */
            zmsdistCylDeactCntTry++;                         /* and that is one more try */
        }

        if( zzyllfb==0)                        /* do this sequence only once per WCy */
        {
            if(zmsdistCylDeactDurCntWCy > 0)
            {
                if(zmsdistCylDeactDurCntWCy > SrvB_SubU16(KW_ZMSCYLDEACTDELWC , zmsdistCylDeactNumWCy) )
                {
                    zmscritflgstinj = 0xFF;   /* deactivating all cylinders for a number of zmsdistCylDeactNumWCy wcy */ 
                }
                else
                {
                    zmscritflgstinj = 0;      /* reactivate all cylinders after a few wcy */
                } 
                zmsdistCylDeactDurCntWCy--;
                if (zmsdistCylDeactDurCntWCy==0)
                {
                    if(!GET_B_zmsdisturb)       /* if we had an active deactivation and no disturbance furthermore */
                    {                               
                        CLR_B_zmsblocksus;          /* so we assume the DMF is */
                        CLR_B_zmsdisturbcrit;       /* not blocked any longer */
                        zmsdistCylDeactCntTry=0;    /* and we have some new trys */
                        zmsfzkatcrit_w = 0;
                    }
                }
            }
            else
            {
                zmscritflgstinj = 0; /*  just in case some stupid sets */  
            }                        /*  zmsdistCylDeactNumWCy >= ZMSCYLDEACTDELWC */
        }
    }

#if(SY_DMDCYLID > 0)
    if(GETBIT_W(KW_CWDMDZMS,2)
#if (ECUNUM_SY > 1)
	&& !GET_B_masterhw
#endif
	)
    {
		bool B_ApplBypassMisfcont;
        sint16 sumluts_temp;    
		sint16 temp_lurs;		
        sint16 zmstestlevel;
        sint32 cyl_idx;
		sint32 temp_fak;

        /* calculation of luts sum */
        sumlutsAS_w = luts_w;
        for(i=0 ; i<(MISFDET_NUMCYLENG_SC-1); i++)
        {
             sumlutsAS_w += luts_arr[i]; /*Summe aller letzten luts ueber ZYLZG, muss bei stabilen Verhaeltnissen nahe 0 sein*/
        }
        luts_arr[widx] = luts_w;
        widx++;
        if(widx >= (MISFDET_NUMCYLENG_SC-1))
        {
           widx = 0;
        }

        zmslutspeak_w = luts_w - zmsfsr[zzyllfb]; /*Zylinderindividuelle Peaks*/
        zmsfsr[zzyllfb] += (sint16)((luts_w - zmsfsr[zzyllfb]) / 4);

        if(GET_B_milstp)
        {
            delaycnt_milstp = (5*MISFDET_NUMCYLENG_SC);
        }
        else
        {
            if(delaycnt_milstp > 0)
            {
                delaycnt_milstp--;
            }
        }


        sumluts_temp = (GETBIT_W(KW_CWDMDZMS,7) ? zmslutspeak_w : sumlutsAS_w); /*Codeword waehlt, ob Mittelwert aller oder Spitzen einzelner verwendet werden*/
		
		
		temp_lurs = SrvB_Sub16(lursbas_w,flurmin_w);

		/* calculate tresholds to test positive fluts */
		temp_fak = (sint32)KW_FAKLUARCYLID;
		zmstestluar    = SrvB_MulDiv16((sint32)luar_w, temp_fak, 128L);
		/* calculate tresholds to test positive fluts lurs dependent */
		temp_fak = (sint32)KW_FAKLURSCYLID;
		zmstestlurs    = SrvB_MulDiv16((sint32)temp_lurs, temp_fak, 128L);
		/* calculate tresholds to test sumLutsAS noise */
		temp_fak = (sint32)(GET_B_kh ? KW_ZMSLURSNOISEKH : KW_ZMSLURSNOISE);
		zmslursnoise_w = SrvB_MulDiv16((sint32)temp_lurs, temp_fak, 256L);
		/* calculate tresholds to test sumLutsAS peak */
		temp_fak = (sint32)(GET_B_kh ? KW_ZMSLURSPEAKKH  : KW_ZMSLURSPEAK);
		zmslurspeak_w  = SrvB_MulDiv16((sint32)temp_lurs, temp_fak, 256L);
		zmstestlevel = (GETBIT_W(KW_CWDMDZMS,8) ? zmstestlurs : zmstestluar);

		/*Application support: Trigger active testing manually*/
		B_ApplBypassMisfcont = (bool)(GETBIT_B(KW_CWDMDZMSAPPL,2));
		
        if((GET_B_cylTstCond && GET_B_MisfCont) || B_ApplBypassMisfcont) /*Misfcont kommt aus DMDLAD und wird per Grenze mit DMDPATCONTMF bedatet*/
        {
            
            if(GET_B_calcsumlutsmx) /*Bit ist im jeweiligen Zustand der Statemachine aktiv und berechnet den Schleppzeiger */
            {
                /* calculate max of sumluts_temp */
                if(sumluts_temp > sumlutsASmx_w)
                {
                    sumLutsASmx_l = sumluts_temp * 65536L;
                }
                else
                {
                    LowPassK_S16(&sumLutsASmx_l, 0, 0x800);
                }
                sumlutsASmx_w = (sint16)(sumLutsASmx_l / 65536L);
            }
            else
            {
                sumLutsASmx_l = 0;
                sumlutsASmx_w = 0;
            }

            if(state_delay_ctr > 0)   /* check if next test state ist active */
            {
                state_delay_ctr--;
            }
            else
            {
                switch(zmsteststate)  /* test which state is active */
                {
                    case ST_PROLOG:
                        SET_B_calcsumlutsmx;
                        state_delay_ctr = (MISFDET_NUMCYLENG_SC * KW_ACTVTSTDELPROLOG); /* set initialisation time for avrg-filter and max */
                        zmsteststate = ST_PREPARECYL;
                        zmstestcylidx = 0;
                        TestCylReptCnt = 0;
                        break;
                    case ST_PREPARECYL:
                        while(zmstestcylidx < MISFDET_NUMCYLENG_SC)
                        {
                            if ((CYL_ACTV(zmstestcylidx)) && (   ((flutskzy_w[zmstestcylidx] > zmstestlevel) 
                                                                        || (GETBIT_W(KW_CWDMDZMS,4)  && GETBIT_W(flgcyldeact,zmstestcylidx))) 
#if (ECUNUM_SY == 1 || ((SY_HMBMBA == 0) && (SY_HMB == 0)))
                                                                    || GETBIT_W(KW_CWDMDZMS,11)
#endif
                                                                    )
								)
                            {
                                break;
                            }
                            zmstestcylidx++;
                        }
                        if(zmstestcylidx >= MISFDET_NUMCYLENG_SC)
                        {
                            zmsteststate = ST_EPILOG; /* end test cycle */
                        }
                        else
                        {
                            if( sumlutsASmx_w > zmslursnoise_w)
                            {
                                zmsteststate = ST_WAITFORNEXTCYL;
                            }
                            else
                            {
                            #if (MISFDET_NUMCYLMAX_SC <=8)
                                if(!GETBIT_W(KW_CWDMDZMS,10))
                                {
                                    _SETBIT(zmsflgstinj, zmstestcylidx);
                                     state_delay_ctr = MISFDET_NUMCYLENG_SC-1;
                                }
                                else
                            #endif
                                {
                                    SET_B_TstMisfDD;
                                }
								
								zmsteststate = ST_WAITFORINJCUTOFF;
                                testcylposluts_ctr = (KW_ACTVTSTDELIGNPOSLUTS); /* num syn */
                            }
                        }
                        sumlutsAsPeakMx = 0;
                        break;
                    case ST_WAITFORINJCUTOFF:
						if (GETBIT_W(flginjdiststdd,zmstestcylidx))
						{
							CLR_B_TstMisfDD;
						}
                        zmsflgstinj = 0;
                        if (sumlutsASmx_w > zmslursnoise_w)
                        {
                            zmsteststate = ST_WAITFORNEXTCYL;
                            CLR_B_calcsumlutsmx;
                            CLR_B_TstMisfDD;
                        }
                        if (!GET_B_TstMisfDD)
						{
                            if(testcylposluts_ctr > 0)
	                        {
	                            testcylposluts_ctr--;
	                        }
						else
                        {
                            testcylposluts_ctr = KW_ACTVTSTDURPOSLUTS*MISFDET_NUMCYLENG_SC; /* num CaS rev */
                            zmsteststate = ST_TESTCYLPOSLUTS;
                            }
                        }
						break;
                    case ST_TESTCYLPOSLUTS:
                        SET_B_stCylPosLuts;
                        testcylposluts_ctr--;

                        CLR_B_calcsumlutsmx;
                        if ((sumluts_temp > sumlutsAsPeakMx) && ((zzyllfb == zmstestcylidx) || (!GETBIT_W(KW_CWDMDZMS,7))))
                        {
                            sumlutsAsPeakMx = sumluts_temp;
                        }

                        if( ((sumluts_temp > zmslurspeak_w) && ((zzyllfb == zmstestcylidx) || (!GETBIT_W(KW_CWDMDZMS,7)))) || (testcylposluts_ctr==0))
                        {
                            if( (!GETBIT_W(KW_DETZYLKRIT,zmstestcylidx)) ||
                                (sumluts_temp > zmslurspeak_w) ||       /* standard case: cylinder is not critically OR  */
                                (sumlutsAsPeakMx < zmslursnoise_w) )    /* there was a strong peak OR no signal at all   */
                            {
                                PUTBIT_W(flgcyldeact, zmstestcylidx,(testcylposluts_ctr==0));
                                zmstestcylidx++;
                                TestCylReptCnt = 0;
                            }
                            else                                        /* exceptional case: cylinder is critically AND */
                            {                                           /* there is a weak, noisy signal                */
                                TestCylReptCnt++;
                                if (TestCylReptCnt >= KW_TESTCYLREPTMX) /* after a number of trials set test- */
                                {                                       /* result as defined per strategy     */
                                    PUTBIT_W(flgcyldeact, zmstestcylidx, KW_DETZYLKRITSTRAT>0);
                                    zmstestcylidx++;                    /* proceed with next cylinder */
                                    TestCylReptCnt = 0;
                                }
                            }

                            zmsteststate = ST_WAITFORNEXTCYL;
                            state_delay_ctr = (uint8)(testcylposluts_ctr + MISFDET_NUMCYLENG_SC);
                            CLR_B_stCylPosLuts;
                        }
                        break;
                    case ST_WAITFORNEXTCYL:
                        SET_B_calcsumlutsmx;
                        zmsteststate = ST_PREPARECYL;
                        state_delay_ctr = (MISFDET_NUMCYLENG_SC * KW_ACTVTSTDELNEXTCYL);
                        break;
                    case ST_EPILOG:
                        CLR_B_calcsumlutsmx;
                        zmsteststate = ST_PROLOG;
                        state_delay_ctr = (uint16)(MISFDET_NUMCYLENG_SC * ((flgcyldeact==0) ? 100U : KW_ACTVTSTDELEPILOG));
                        for(cyl_idx=0; (cyl_idx < MISFDET_NUMCYLENG_SC); cyl_idx++)
                        {
                            zmsfzabg_w[cyl_idx] = 0;
                            zmsfzkat_w[cyl_idx] = 0;
                        }
                        break;
                    default:
                        zmsteststate = ST_PROLOG;
                        state_delay_ctr = 0;
                        break;
                }
            }   /* if(state_delay_ctr > 0) */


        }     /* if(GET_B_cylTstCond && GET_B_MisfCont) */
        else
        {
            CLR_B_TstMisfDD;
            CLR_B_calcsumlutsmx;
            sumLutsASmx_l = 0;
            sumlutsASmx_w = 0;
            state_delay_ctr = 0;
            zmsteststate = ST_PROLOG;
            zmsflgstinj = 0;
            if(GETBIT_W(KW_CWDMDZMS,4) && (!GET_B_dmdActvTstEn || (delaycnt_milstp==0)))
            {
                flgcyldeact = 0;
            }
        }
        /* increment shadow counters for correcting fault counters in DMDMIL */
        if(!GET_B_milstp && !GETBIT_W(flgcyldeact,zzyllfb) && GET_B_MisfSuppr && CYL_ACTV(zzyllfb) && ((flutskzy_w[zzyllfb] > zmstestlevel)
            #if (((SY_HMBMBA == 0) && (SY_HMB == 0)) || (ECUNUM_SY == 1))
            || GETBIT_W(KW_CWDMDZMS,11)
            #endif
        ))
        {
            zmsfzabg_w[zzyllfb]++;
            zmsfzkat_w[zzyllfb] += kswf;
        }
        /* reset shadow counters at end of intervall or if */
        /* flgcyldeact bit is cleared for the respective cylinder */

		if(ivzabg_w == 0)
		{
			for(cyl_idx=0; (cyl_idx < MISFDET_NUMCYLENG_SC); cyl_idx++)
			{
				zmsfzabg_w[cyl_idx] = 0;
			}
		}
		if(ivzkat_w == 0)
		{
			for(cyl_idx=0; (cyl_idx < MISFDET_NUMCYLENG_SC); cyl_idx++)
			{
				zmsfzkat_w[cyl_idx] = 0;
			}
		}
		if(flgcyldeact != flgcyldeact_old)
		{
			for(cyl_idx=0; cyl_idx < MISFDET_NUMCYLENG_SC; cyl_idx++)
			{
				if(GETBIT_W( (flgcyldeact^flgcyldeact_old) & flgcyldeact_old ,cyl_idx))
				{
					zmsfzabg_w[cyl_idx] = 0;
					zmsfzkat_w[cyl_idx] = 0;
				}
			}
			flgcyldeact_old = flgcyldeact;
		}
    }       /* if(GETBIT_W(KW_CWDMDZMS,2)) */

    if(GETBIT_B(KW_CWDMDZMSAPPL,0))
    {
#if (SY_DMDZAG > 0)
        if( (flgst_w != flgst_old) || GETBIT_B(KW_CWDMDZMSAPPL,1) )
#else
        if(                           GETBIT_B(KW_CWDMDZMSAPPL,1) )
#endif
        {
            flgcyldeact = 0;
        }
#if (SY_DMDZAG > 0)
        flgst_old = flgst_w;
#endif
    }

#endif    /* #if(SY_DMDCYLID > 0) */
#endif  /* #if (SY_DMDZMS > 0) */
}
#define STOP_SECTION_Task_rsyn
#include "pragma.h"


/****************************************************************
process: dmdzms_10ms
purpose: Algorithmus zur Vermeidung von Fehlerkennungen im Wiederstart
         die durch kurzzeitiges gegenphasiges Schwingen von EM zu VM im
         Niedriglastbereich verursacht werden koennen
****************************************************************/

#define START_SECTION_Task_r10ms
#include "pragma.h"
void    dmdzms_10ms(void)
{
#if ((SY_DMDZMS > 0) && (SY_HEV > 0))
    if(GETBIT_W(KW_CWDMDZMS,3)  &&  (fofstat == 0))
    {
        if( ctrsynaftrstp <= 2)
        {
            clthmonactlim = KW_CLTHMONACTMN;
            if(GETBIT_L((uint32) KW_LUCALCVARDISFLG, CoPOM_numStrt))
            {
                CLR_B_luCalcVar;
                clthmonactctr =  clthmonactlim;
            }
            else
            {
                SET_B_luCalcVar;
                clthmonactctr = 0;
            }
        }
        else
        {
            if (clthmonactctr < clthmonactlim)
            {
                if(ECl_trqAct > KW_ZMSECLTRQMN)
                {
                    /********** calc of zmsnVM_w, zmsnEM_w ************/
                    zmsnVM_w = Epm_nEng10ms;
                    zmsnEM_w = EMS_nActFast;
                    if ( KW_SHIFTNEMVM > 0)   /* use a delayed EMS_nActFast */
                    {
                        zmsnEM_w = MisfDet_nEMBuf[(uint32)(nBuf_ctr - KW_SHIFTNEMVM) & 1UL];
                    }
                    if ( KW_SHIFTNEMVM < 0)   /* use a delayed Epm_nEng10ms */
                    {
                        zmsnVM_w = MisfDet_nVMBuf[(uint32)(nBuf_ctr + KW_SHIFTNEMVM) & 1UL];
                    }
                    MisfDet_nVMBuf[nBuf_ctr & 1UL] = Epm_nEng10ms;
                    MisfDet_nEMBuf[nBuf_ctr & 1UL] = EMS_nActFast;
                    nBuf_ctr++;

                    /********** calc of Integral of Diff of zmsnVM_w and zmsnEM_w ************/
                    if ( zmsnVM_w > zmsnEM_w )
                    {
                        if ( nInt_ctr < INTEGRMXDUR )
                        {
                            nInt_ctr++;
                            zmstorsangl_l += (uint32)(zmsnVM_w - zmsnEM_w);
                            zmstorsangl_w = (uint16)((zmstorsangl_l * 77UL) / 256UL);
                        }
                    }
                    else
                    {
                        if (zmstorsangl_w > ZMSTORSANGMX)
                        {
                            clthmonactlim += KW_CLTHMONACTRE;   /* Condition true, luts-calculation disturbed */
                            if(clthmonactlim > KW_CLTHMONACTMX)
                            {
                                clthmonactlim = KW_CLTHMONACTMX;
                            }
                        }
                        zmstorsangl_l = 0UL;
                        zmstorsangl_w = 0U;
                        nInt_ctr = 0u;
                    }
                    clthmonactctr++;
                }
                else /*if(ECl_trqAct > KW_ZMSECLTRQMN)*/
                {
                    zmstorsangl_l = 0u;
                    nInt_ctr = 0u;
                    MisfDet_nVMBuf[0] = Epm_nEng10ms;
                    MisfDet_nVMBuf[1] = Epm_nEng10ms;
                    MisfDet_nEMBuf[0] = EMS_nActFast;
                    MisfDet_nEMBuf[1] = EMS_nActFast;
                }
            }
            else /*if (clthmonactctr < clthmonactlim)*/
            {
                CLR_B_luCalcVar;
            }
        }
    }
    else /*if(GETBIT_B(KW_CWDMDZMS,3)  &&  (fofstat == 0))*/
    {
        CLR_B_luCalcVar;
    }
#endif  /* #if (SY_DMDZMS > 0) && (SY_HEV > 0)*/
}
#define STOP_SECTION_Task_r10ms
#include "pragma.h"


/****************************************************************
process: dmdzms_20ms
purpose:
****************************************************************/

#define START_SECTION_Task_r20ms
#include "pragma.h"
void    dmdzms_20ms(void)
{
#if (SY_DMDZMS > 0)
    uint32 i;
    sint32 nmotavr_l;
    sint16 nmotavr_temp;

    if(GETBIT_W(KW_CWDMDZMS,1) && (!GET_B_autget || GETBIT_W(KW_CWDMDZMS,13)))
    {
        char temp_cond;

        /* calculation of filtered gradient of engine speed */
        nmotavr_l = nmot_buff[nmotbuff_idx];
        nmot_buff[nmotbuff_idx] = Epm_nEng;
        nmotbuff_idx = (nmotbuff_idx+1) & 3;

        for(i=0; i<4; i++)
        {
            nmotavr_l += nmot_buff[i];
        }
        nmotavr_temp = SrvB_MulDiv16( (nmotavr_l-nmotavr_old), 256L*_1SEC, 4L*100L*5L );
        nmotavr_old = nmotavr_l;

        LowPassK_S16(&ngfilzms_l, nmotavr_temp, KW_ZMSNGFIL);
        ngfilzms_w = (sint16)(ngfilzms_l / 65536L);

        /* detection of large positive engine speed gradient */
        if(ngfilzms_w > KW_ZMSNGFMX)
        {
            SET_B_ngfilpos;
            ngfilbig_cnt = KW_NGFILHOLDTIME;
        }
        else
        {
            if (ngfilbig_cnt > 0)
            {
                ngfilbig_cnt--;
            }
            else
            {
                CLR_B_ngfilpos;
            }
        }

        if(GETBIT_W(KW_CWDMDZMS,12))
        {
            temp_cond = gangi < gangiOld;
            gangiOld = gangi;
        }
        else
        {
            bool temp_kupp;
#if (MISFDET_VAR_SY == 11)
            temp_kupp = (SrvB_GetBitU8_B(Clth_st,0) && GET_B_kupp1);
#else
            temp_kupp = SrvB_GetBitU8_B(Clth_st,0);
#endif            
            temp_cond = (temp_kupp != GET_B_kupplold);
            PUT_B_kupplold(temp_kupp != FALSE);
        }

        /* detection of clutch activation */
        if(temp_cond)
        {
            SET_B_gearchanged;
            gearchange_cnt = KW_GEARCHNGHOLDTIME;
        }
        else
        {
            if (gearchange_cnt > 0)
            {
                gearchange_cnt--;
            }
            else
            {
                CLR_B_gearchanged;
            }
        }

        if ( ((sint32)ActMod_trqCrSWoDstC > (sint32)KL_KLZMSTRQMX) && GET_B_zmsblocksus_del)
        {
            CLR_B_zmsblocksus;
            zmsdistCylDeactCntTry=0;
        }

        if (GET_B_ngfilpos && GET_B_gearchanged)
        {
            SET_B_zmsblocksus;
        }

        if (GET_B_zmsblocksus)
        {
            if (zmssusdel_cnt >= _2SEC)
            {
                SET_B_zmsblocksus_del;
            }
            else
            {
                zmssusdel_cnt ++;
            }
        }
        else
        {
            CLR_B_zmsblocksus_del;
            zmssusdel_cnt = 0;
        }

        if(GET_B_lr || GETBIT_W(KW_CWDMDZMS,0))
        {
            LowPassK_U16(&zmslambdafil_l, ((lamsoni_w + (frm_w>>3)) - lamsons_w), KW_ZMSLAMBDAFIL);
            zmslambdafil_w = (uint16)(zmslambdafil_l / 65536UL);
        }
        else
        {
            zmslambdafil_l = LAMBDA_1p0_L;
            zmslambdafil_w = LAMBDA_1p0;
        }

        zmsdistCylDeactNumWCy = KF_KFZMSCYLDEACTCNTWC;
        zmsdistCylDeactTrqLim = KL_KLZMSDISTCYLDEACTTRQLIM;
    }

#if(SY_DMDCYLID > 0)
    if(GETBIT_W(KW_CWDMDZMS,2))
    {
        if( (!GET_B_milstp) && GET_B_dmdActvTstEn && ((!GETBIT_W(KW_CWDMDZMS,9)) || (fofstat==0)) &&
    #if (ECUNUM_SY == 2)
            (GETBIT_W(KW_CWDMDZMS,4) ||  (flgtiabmd_w > 0u)) &&
    #else
            (GETBIT_W(KW_CWDMDZMS,4) ||  (flgtiab > 0u))     &&
    #endif
            (!GET_B_autget || !((GETBIT_W(KW_CWDMDZMS,5) && GET_B_wkauf) ||
                                (GETBIT_W(KW_CWDMDZMS,6) && GET_B_wkr)     )) &&
            (!(GETBIT_W(KW_CWDMDZMS, 14)) || (DSM_GetSFCErr(DSM_GetCheckStatus(DFC_MD) ) == DSM_FAULT_PERCENT_100)))
        {
            SET_B_cylTstCond;
        }
        else
        {
            CLR_B_cylTstCond;
        }
    }
#endif  /* #if(SY_DMDCYLID > 0) */

#endif  /* #if (SY_DMDZMS > 0) */
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"


#if (SY_DMDZMS > 0)
/****************************************************************
process: fluts_filt
purpose: calculation of cylinder individually filtered luts values
         filter is a combination of sliding average and pt1 lowpass filter.
         only positive amplitudes of luts will be used for filtering.
input:   ptr: pointer of 2D-array for avearage calculation
         in : new input value for filtering
output:  filtered positive luts value for actual cylinder
****************************************************************/
    #define START_SECTION_Task_rsyn
    #include "pragma.h"
    static sint16 fluts_filt(sint16 *ptr , sint16 in)
    {
        sint32 i;
        sint32 temp_val;

        if(zzyllfb == 0)
        {
          med_idx++;
          if(med_idx >= ANZ_MED_ARRAY)
          {
            med_idx = 0;
          }
        }

        temp_val = ptr[med_idx];
        ptr[med_idx] = in;

        for(i=0; i<ANZ_MED_ARRAY; i++)
        {
            temp_val += *ptr;
            ptr++;
        }

        if(temp_val < 0)
        {
            temp_val = 0;
        }
        else
        {
            temp_val /= (ANZ_MED_ARRAY+1L);
        }

        LowPassK_S16(&zmsflutsk_filt[zzyllfb], (sint16)temp_val, KW_ZMSFLUTSFIL);

        return((sint16)(zmsflutsk_filt[zzyllfb] / 65536L));
    }
    #define STOP_SECTION_Task_rsyn
    #include "pragma.h"

#endif  /* #if (SY_DMDZMS > 0) */
/*{processes...}*/





