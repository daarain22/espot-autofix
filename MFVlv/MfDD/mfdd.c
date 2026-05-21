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
#define     MFDD_ModId         /* Module Identifier                     */

/* Include Headerfiles */
/* =================== */
#include "common.h"
#include "epm.h"

#include "mfdd_dat.h"
#include "mfdd_msg.h"
#include "mfh.h"
#include "mfdd.h"
#include "mfdd_priv.h"
#include "mfdd_conf.h"
#include "mfps_concy.h"
#include "syc.h"  /* Header file containing different ECU states */
#include "Bfx.h"

/*  Module Internal Definitions */
/************************************************************************/
/*                             Module Internal Definitions              */
/************************************************************************/

/* externals */
/* ========= */

#ifndef SY_2HDP2
#error >>>> 'SY_2HDP2' undefined!
#else
# if ( (SY_2HDP2 != 0) && (SY_2HDP2 != 1))
#error >>>> 'SY_2HDP2' invalid configuration !
#endif
#endif

#ifndef INJGDI_NUMPRESCIR_SY
#error >>>> 'INJGDI_NUMPRESCIR_SY' undefined!
#else
# if ( (INJGDI_NUMPRESCIR_SY != 1) && (INJGDI_NUMPRESCIR_SY != 2))
#error >>>> 'INJGDI_NUMPRESCIR_SY' invalid configuration !
#endif
#endif

/* Two HDPs in two control loops in a system is not supported*/
#if ((SY_2HDP2 > 0) && (INJGDI_NUMPRESCIR_SY == 2))
#error >>>>  'INJGDI_NUMPRESCIR_SY'= 2 and 'SY_2HDP2 '> 0 not supported configuration !
#endif

#ifndef SY_2SG
#error >>>> 'SY_2SG' undefined!
#endif

#ifndef MFVLV_NVHTYP_SC
#error >>>> 'MFVLV_NVHTYP_SC' undefined!
#endif

#ifndef SY_CAMNMSV
#error >>>> 'SY_CAMNMSV' undefined!
#else
#if ((SY_CAMNMSV < 2) || (SY_CAMNMSV > 9))
#error >>>> 'SY_CAMNMSV' invalid configuration !
#endif
#endif

#ifndef MFVLV_NRCAMSFTCTRLHDP_SC
#error >>>> 'MFVLV_NRCAMSFTCTRLHDP_SC' undefined!
#else
#if ((MFVLV_NRCAMSFTCTRLHDP_SC != 0) && (MFVLV_NRCAMSFTCTRLHDP_SC != 1))
#error >>>> 'MFVLV_NRCAMSFTCTRLHDP_SC' invalid configuration !
#endif
#endif

#ifndef SY_MSVKOMP
#error >>>> 'SY_MSVKOMP' undefined!
#else
#if (( SY_MSVKOMP != 2 ) && ( SY_MSVKOMP != 7 ))
#error >>>> 'SY_MSVKOMP'!=2 not supported configuration !
#endif
#endif

#ifndef SY_NWMSV
#error >>>> 'SY_NWMSV' undefined!
#else
#if ((SY_NWMSV != 0) && (SY_NWMSV != 1) && (SY_NWMSV != 2) && (SY_NWMSV != 3) && (SY_NWMSV != 4) && (SY_NWMSV != 5))
#error >>>> 'SY_NWMSV' invalid configuration !
#endif
#endif

#ifndef SY_TMMSV
#error >>>> 'SY_TMMSV' undefined!
#else
#if ( (SY_TMMSV != 0) && (SY_TMMSV != 1))
#error >>>> 'SY_TMMSV' invalid configuration !
#endif
#endif

#ifndef MFVLV_TSTRIFMOD_SY
#error >>>> 'MFVLV_TSTRIFMOD_SY' undefined!
#else
#if ( (MFVLV_TSTRIFMOD_SY != 0) && (MFVLV_TSTRIFMOD_SY != 1) && (MFVLV_TSTRIFMOD_SY != 2))
#error >>>> 'MFVLV_TSTRIFMOD_SY' invalid configuration !
#endif
#endif

#ifndef MFVLV_VAR_SY
#error >>>> 'MFVLV_VAR_SY' undefined!
#endif

#if (((SY_2HDP2 > 0)||(INJGDI_NUMPRESCIR_SY == 2)) && (SY_NWMSV >3))
#error >>>>  'SY_NWMSV'== 4 or  'SY_NWMSV'==5 with 2 MSV is an invalid configuration !
#endif


/* define-Constants */
/* ================ */
#define MFDD_ENGINEPERIOD 7200

/* change angle quantization from 1.0 Degr to 0.1 Degr */
#define MFDD_CONVQ1P0_TO_Q0P1   10
#define MFDD_1S_UNIT1US         1000000

#if(MDG1MSGCNCPT_SC==0) /* No TM1 step 2 */
#define MfVlv_stActrTest_msg MfVlv_stActrTest
#define MfVlv_stTstrSwtOff_msg MfVlv_stTstrSwtOff
#define GET_B_cononmsv_msg GET_B_cononmsv
#define GET_B_cononmsv2_msg GET_B_cononmsv2
#define GET_MfVlv_bRedNumMsv_msg GET_MfVlv_bRedNumMsv
#define GET_MfVlv_bDeclPlsOn_msg GET_MfVlv_bDeclPlsOn
#define GET_MfVlv_bDeclPlsOn2_msg GET_MfVlv_bDeclPlsOn2
#define GET_B_msvrecur_msg GET_B_msvrecur
#define GET_B_msvrecur2_msg GET_B_msvrecur2
#define GET_B_masterhw_msg GET_B_masterhw
#define GET_B_msvact_msg GET_B_msvact
#define GET_B_msvact2_msg GET_B_msvact2
#define dwmsvd_w_msg dwmsvd_w
#define dwmsvo_w_msg dwmsvo_w
#define mfpsdia_efMsv_u8_msg mfpsdia_efMsv_u8
#define MfVlv_tvzmsv_msg MfVlv_tvzmsv
#define MfVlv_tiDlyMfvOpn_msg MfVlv_tiDlyMfvOpn
#define MfVlv_DurDeclPls_msg MfVlv_DurDeclPls
#define MfVlv_DurDeclPlsFreeWhl_msg MfVlv_DurDeclPlsFreeWhl
#define MfVlv_DurDeclPlsPse_msg MfVlv_DurDeclPlsPse
#define MfVlv_tDelayOffset_msg MfVlv_tDelayOffset
#define MfVlv_tDelayOffset2_msg MfVlv_tDelayOffset2
#define wnwmsv2_w_msg wnwmsv2_w
#define wnwmsv_w_msg wnwmsv_w
#define GEVlv_agExtrpnOutlB2 wnwvfa2_w
#define GEVlv_agExtrpnOutlB1 wnwvfa_w
#define GEVlv_agExtrpnIntkB2 wnwvfe2_w
#define GEVlv_agExtrpnIntkB1 wnwvfe_w
#define resdhdp_msg resdhdp
#define GET_B_rqthdp_msg GET_B_rqthdp
#define GET_B_fa_msg GET_B_fa
#define GET_B_famfdd_msg GET_B_famfdd
#define GET_B_famfdd2_msg GET_B_famfdd2
#define dwmsvd2_w_msg dwmsvd2_w
#define dwmsvo2_w_msg dwmsvo2_w
#endif

/* Local Module RAM-Definitions (Attribute static) */
/* =============================================== */
/* Definition of variables only local to this module */
/* that is, not to be exported to other modules. */
static MfDD_DrvState_t MfDD_DrvState[MFDD_NUM_MSV];
uint16 MfDD_pumpTDCs[MFDD_NUM_MSV][SY_CAMNMSV];

static void mfdd_resetDriver(void);

#if(MFVLV_VAR_SY == 22)
static sint16 * mfdd_dwmsvd_sha_s16[MFH_NUM_MSV];
#endif


LOCAL_INLINE void mfdd_calc(void);
LOCAL_INLINE void mfdd_synchronizedMode(uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8, sint16 *mfdd_dwmsvd_s16,
                                  sint16 *mfdd_dwmsvo_s16
#if( MFVLV_NVHTYP_SC > 0 )
								  , uint8 *mfdd_msvrecurloc
								  , uint16 *mfdd_tdelayoffset
#if( MFVLV_NVHTYP_SC == 3 )
								  , uint8* mfdd_msvrecurcss
#endif
#endif
                                                                   );
LOCAL_INLINE void mfdd_sendSpiData(uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8, uint8 *mfdd_msvrecurloc);
LOCAL_INLINE void mfdd_timeBasedMode( uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8 );
static void mfdd_calcTDC(uint16 pumpTDCs[MFDD_NUM_MSV][SY_CAMNMSV]);

#if( MFVLV_NVHTYP_SC > 0 )
enum MFDD_TOGGLESTATE_E
{
    MFDD_TOGGLECURRENT = 0,
    MFDD_TOGGLESYNC
};
/* toggle variable to alternate SPI transmission every time raster (CURRENTdata...RECAPdata...CURRENTdata... */
static enum MFDD_TOGGLESTATE_E mfdd_toggleSPIdata[MFDD_NUM_MSV];
#endif

/*************************************************************************/
/*  process: mfdd_BSW_ini                                               */
/*  purpose: Initialization of the HW driver.                       .*/
/*************************************************************************/
void mfdd_BSW_ini(void)
{
   /* Initialization of hardware driver */
   Mfh_init();
}

/*************************************************************************/
/*  process: mfdd_proc_ini                                               */
/*  purpose: Initialization of MSV device driver.                       .*/
/*************************************************************************/
void mfdd_proc_ini(void)
{
    uint8 mfdd_numchl_u8; /* number of High Pressure Pumps */

#if(MFVLV_VAR_SY == 22)
    mfdd_dwmsvd_sha_s16[0] = &dwmsvd_sha_w;
#if (MFH_NUM_MSV==2)
    mfdd_dwmsvd_sha_s16[1] = &dwmsvd_sha2_w;
#endif
#endif

#if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 )
    mfdd_numCamReal = (uint8)((MfVlv_CamNMsv_C <= SY_CAMNMSV) ? MfVlv_CamNMsv_C : SY_CAMNMSV);
#else
    mfdd_numCamReal = SY_CAMNMSV;
#endif  /* #if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 ) */

#if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 )
    /* mfdd_numCamReal is defined in PaVaSt and initialized in mfdd_proc_ini */
    /* with calibration value MfVlv_CamNMsv_C or system constant SY_CAMNMSV  */
    mfdd_msvperiod = ((uint16)(7200/mfdd_numCamReal));
    /* Half of the MSV period */
    mfdd_msvperiodhalf = (mfdd_msvperiod/2);
    /* MSV period Offset = 1.0degree CA */
    mfdd_msvperiod_offs = (uint16)(((360+720) / mfdd_numCamReal));
#else
    mfdd_msvperiod = ((uint16)(7200/SY_CAMNMSV));
    /* Half of the MSV period */
    mfdd_msvperiodhalf = (mfdd_msvperiod/2);
    /* MSV period Offset = 1.0degree CA */
    mfdd_msvperiod_offs  = (uint16)(((360 /SY_CAMNMSV) + (720 /SY_CAMNMSV)));
#endif  /* #if( MFVLV_NRCAMSFTCTRLHDP_SC > 0 ) */

#if (MFVLV_TSTRIFMOD_SY > 0)
    /* Reset Tester Active Flag */
    MfVlv_flgTstr = 0;
#endif
#if (MFVLV_TSTRIFMOD_SY == 2)
    /* Mass Flow Valve Normal functionality - No Tester Request*/
    MfVlv_stTstrSwtOff_msg = 0;
#endif
    for (mfdd_numchl_u8 = 0; mfdd_numchl_u8 < MFDD_NUM_MSV; mfdd_numchl_u8++)
    {
        MfDD_DrvState[mfdd_numchl_u8] = MFDD_S_STOPPED;
#if( MFVLV_NVHTYP_SC > 0 )
       /* initialize toggle variable for SPI transmissions */
       mfdd_toggleSPIdata[mfdd_numchl_u8] = MFDD_TOGGLECURRENT;
 #if (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0))
        MFDD_stopState[mfdd_numchl_u8] = MFDD_ON;
 #endif
#endif
#if(MFVLV_VAR_SY == 22)
       (*mfdd_dwmsvd_sha_s16[mfdd_numchl_u8]) = (sint16)0;
       MfH_resetPulseCounters(mfdd_numchl_u8);
#endif
    }
}

/************************************************************************
 process: mfdd_proc_inisyn
 purpose: Process to resynchronise MSV with EPM driver               .
 *************************************************************************/
void mfdd_proc_inisyn(void)
{
    mfdd_resetDriver();
}

void mfdd_resetRequestAsync(void)
{
    SET_MfDD_bResetRequest;
}

#if(MFVLV_VAR_SY == 22)
void mfdd_setBackVal(uint8 chl, uint32 deliveryAngleTicks, uint16 cntStart, uint16 cntEnd)
{
    (*mfdd_dwmsvd_sha_s16[chl]) = (sint16)MFDD_HWE2ANG(deliveryAngleTicks);
    mfdd_cntStrt_u16[chl]       = cntStart;
    mfdd_cntEnd_u16[chl]        = cntEnd;
}
#endif

static void mfdd_resetDriver(void)
{
    uint8 mfdd_nummsv_u8;
    CLR_MfDD_bResetRequest;
    for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++)
    {
        Mfh_stopChannelHard(mfdd_nummsv_u8);
    }
}

/************************************************************************
 process: mfdd_proc_20ms
 purpose: Main process to co-ordinate different operating mode of MSV.
 Interface function to MSV Pulse Low Level Driver.
 ************************************************************************/
#if (SY_HDRFREQ == 0)
void mfdd_proc_20ms(void)
{
    mfdd_calc();
}
#else
void mfdd_proc_10ms(void)
{
    mfdd_calc();
}
#endif


LOCAL_INLINE void mfdd_calc(void)
{
    uint8 mfdd_msvactloc[INJGDI_NUMPRESCIR_SY];
    uint8 mfdd_msvrecurloc[INJGDI_NUMPRESCIR_SY];
#if( MFVLV_NVHTYP_SC == 3)
    uint8 mfdd_msvrecurcss[INJGDI_NUMPRESCIR_SY];
#endif
    uint8 mfdd_cononmsvloc[INJGDI_NUMPRESCIR_SY];
    sint16 mfdd_dwmsvd_s16[INJGDI_NUMPRESCIR_SY];
    sint16 mfdd_dwmsvo_s16[INJGDI_NUMPRESCIR_SY];
#if( MFVLV_NVHTYP_SC > 0)
    uint16 mfdd_tdelayoffset[INJGDI_NUMPRESCIR_SY];
#endif

#if (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0))
    boolean mfdd_startstopDelayed;
#endif

#if(MFVLV_TIDLYPULLINCFG_SC == 0)
    mfdd_dwmsvd_s16[0] = dwmsvd_w_msg;
#else
    mfdd_dwmsvd_s16[0] = MfVDTypC_AgIswitch[0];
#endif
    mfdd_dwmsvo_s16[0] = dwmsvo_w_msg;
    mfdd_msvactloc[0] = GET_B_msvact_msg;
    mfdd_cononmsvloc[0] = GET_B_cononmsv_msg;
#if( MFVLV_NVHTYP_SC > 0)
    mfdd_msvrecurloc[0] = GET_B_msvrecur_msg;
    mfdd_tdelayoffset[0] = MfVlv_tDelayOffset_msg;
#else
    mfdd_msvrecurloc[0] = FALSE;
#endif
#if( MFVLV_NVHTYP_SC == 3)
    mfdd_msvrecurcss[0] = GET_MfVlv_bCSSOn;
#endif

#if (INJGDI_NUMPRESCIR_SY>1)
#if(MFVLV_TIDLYPULLINCFG_SC == 0)
    mfdd_dwmsvd_s16[1] = dwmsvd2_w_msg;
#else
    mfdd_dwmsvd_s16[1] = MfVDTypC_AgIswitch[1];
#endif  /* #if(MFVLV_TIDLYPULLINCFG_SC == 0) */
    mfdd_dwmsvo_s16[1] = dwmsvo2_w_msg;
    mfdd_msvactloc[1] = GET_B_msvact2_msg;
    mfdd_cononmsvloc[1] = GET_B_cononmsv2_msg;
	
#if( MFVLV_NVHTYP_SC > 0)
    mfdd_msvrecurloc[1] = GET_B_msvrecur_msg;
    mfdd_tdelayoffset[1] = MfVlv_tDelayOffset2_msg;
#else
    mfdd_msvrecurloc[1] = FALSE;
#endif
#if( MFVLV_NVHTYP_SC == 3)
    mfdd_msvrecurcss[1] = GET_MfVlv_bCSSOn2;
#endif
#endif  /* #if (INJGDI_NUMPRESCIR_SY>1) */


    if( GET_MfDD_bResetRequest )
    {
        mfdd_resetDriver();
    }

    /* calculate the TDCs of the pump in the range [0 deg, 720 deg)  */
    mfdd_calcTDC(MfDD_pumpTDCs);

    if (SyC_stSub == SYC_DRIVE)
    {
        uint8 mfdd_nummsv_u8; /* Index for MSV number in a pressure regulation circuit */
        /* Loop for the number MSV in the fuel system */
        for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++)
        {
            uint8 mfdd_numckt_u8;
#if (MFVLV_TSTRIFMOD_SY == 2)
            uint8 mfdd_testerEnablesControl;
#endif   /* #if (MFVLV_TSTRIFMOD_SY == 2) */

#if (INJGDI_NUMPRESCIR_SY == 2)
            mfdd_numckt_u8 = mfdd_nummsv_u8;
#else
            mfdd_numckt_u8 = 0;
#endif

            /* Trigger transmission of SPI data */
            mfdd_sendSpiData(mfdd_nummsv_u8, mfdd_numckt_u8, mfdd_msvrecurloc);
#if (MFVLV_TSTRIFMOD_SY == 2)
            mfdd_testerEnablesControl = (!((GET_B_rqthdp_msg)&&(Bfx_GetBit_u8u8_u8(resdhdp_msg, mfdd_nummsv_u8))));
            if(!mfdd_testerEnablesControl)
            {
                Bfx_SetBit_u8u8(&MfVlv_stTstrSwtOff_msg, mfdd_nummsv_u8);
            }
#endif

            /******************************************************************************/
            /* In the case of backup crankshaft mode , in order to detect the correct phase , Epm_stSync is
             made EPM_FULL_SYNC. So, MSV will be synchronised with EPM even though the phase is incorrect.
             Until the correct phase is detected by the EPM driver , Epm_stOpMode = EPM_MODE_BACKUP_CAS.
             Once the phase is detected & corrected , Epm_stOpMode becomes EPM_MODE_SYNC */
            /* In the case of backup camshaft mode , in order to detect the correct phase ,Epm_stSync is
             made EPM_FULL_SYNC to simulate a miss fire . During this period the Epm_stOpMode  is
             EPM_MODE_BACKUP_CRS. If the correct cylinder is detected (synchronisation) ,
             Epm_stOpMode becomes EPM_MODE_SYNC */
            /* Better condition for Camshaft failure detection */
            if ( mfdd_msvactloc[mfdd_numckt_u8] 
#if(CMBTYP_SY == CMBTYP_GS)	
			/*GS System*/
			/*EPM phase is incorrect*/
			&& (Epm_stOpMode != EPM_MODE_BACKUP_CAS)
#endif				
#if (MFVLV_TSTRIFMOD_SY > 0)
                 /* Klacker-Tester not running */
                && (MfVlv_flgTstr == 0)
#endif
#if (MFVLV_TSTRIFMOD_SY == 2)
                 /* tester does not disable pump */
                 && mfdd_testerEnablesControl
#endif
                    )
            {
                /**********************************************************************************/

                /* Check whether the normal operating mode or high pressure mode is active   */
                if (mfdd_cononmsvloc[mfdd_numckt_u8])
                {
                    mfdd_timeBasedMode(mfdd_nummsv_u8, mfdd_numckt_u8);
                }
                else
                {
                    mfdd_synchronizedMode(mfdd_nummsv_u8, mfdd_numckt_u8, mfdd_dwmsvd_s16, mfdd_dwmsvo_s16
#if( MFVLV_NVHTYP_SC > 0 )
								  , mfdd_msvrecurloc
								  , mfdd_tdelayoffset
#if( MFVLV_NVHTYP_SC == 3 )
								  , mfdd_msvrecurcss
#endif
#endif
                                                          );
                }
            }
            else
            {
                MfDD_DrvState[mfdd_nummsv_u8] = MFDD_S_STOPPED;
                Mfh_stopChannelHard(mfdd_nummsv_u8); /* Stop a running channel by deinitialising it */
            }
        }
    } /* System state DRIVE */
    else /* Syc_stSub != DRIVE */
    {
        uint8 mfdd_nummsv_u8; /* Index for number of MSV channels*/
        /* Switch off all channels */
        for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++)
        {
            /* Stop channel */
            Mfh_stopChannelHard(mfdd_nummsv_u8);
            MfDD_DrvState[mfdd_nummsv_u8] = MFDD_S_STOPPED;
#if( MFVLV_NVHTYP_SC > 0 )
            /* initialize toggle variable for SPI transmissions */
            mfdd_toggleSPIdata[mfdd_nummsv_u8] = MFDD_TOGGLECURRENT;
#if (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0))
                MFDD_stopState[mfdd_nummsv_u8] = MFDD_ON;
#endif
#endif

#if(MFVLV_VAR_SY == 22)
            (*mfdd_dwmsvd_sha_s16[mfdd_nummsv_u8]) = (sint16)0;
            MfH_resetPulseCounters(mfdd_nummsv_u8);
#endif
        }

#if (MFVLV_TSTRIFMOD_SY == 1)
        /* Stop the actuator Test */
        ATS_UpdActrVal8(MFVLV_ACTRTST_SUCCESS , ACTR_TST_MFVLV1_ACT);
#if ((SY_2HDP2 > 0) || (INJGDI_NUMPRESCIR_SY == 2))
        ATS_UpdActrVal8(MFVLV_ACTRTST_SUCCESS , ACTR_TST_MFVLV2_ACT);
#endif
#endif
    }
} /* End of mfdd_calc */



/* **********************************************************************************************************
 * mfdd_calcTDC
 *
 * calculates the TDCs of the pumps
 * **********************************************************************************************************/
static void mfdd_calcTDC(uint16 pumpTDCs[MFDD_NUM_MSV][SY_CAMNMSV])
{
    uint8 mfdd_nummsv_u8;
    sint16 mfdd_phiOTZ2OTO_s16;
    uint16 mfdd_phitemp_u16;
    uint16 mfdd_phiBdcHdp;
    uint16 mfdd_phiTdcHdp;
    uint32 mfdd_pumpTDC;

#if (SY_NWMSV == 0)
/* Nothing has to be done here */
#elif (SY_NWMSV == 1)
sint16 * mfdd_wnwmsv_s16[] =
{
    & wnwmsv_w_msg
#if ((INJGDI_NUMPRESCIR_SY == 2) || (SY_2HDP2 > 0) )
    , & wnwmsv2_w_msg
#endif
};
#elif (SY_NWMSV == 2)
sint16 * mfdd_wnwvfe_s16[] =
{
    & GEVlv_agExtrpnIntkB1
#if ((INJGDI_NUMPRESCIR_SY == 2) || (SY_2HDP2 > 0) )
    , & GEVlv_agExtrpnIntkB2
#endif
};
#elif (SY_NWMSV == 3)
sint16 * mfdd_wnwvfa_s16[] =
{
    & GEVlv_agExtrpnOutlB1
#if ((INJGDI_NUMPRESCIR_SY == 2) || (SY_2HDP2 > 0) )
    , & GEVlv_agExtrpnOutlB2
#endif
};
#endif

#if (SY_NWMSV >= 2)
    sint16 mfdd_phiCaS_s16;
#endif

    /* Loop for all msv */
    for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++)
    {
        uint8 mfdd_numckt_u8;
        uint8 period;

#if (INJGDI_NUMPRESCIR_SY == 2)
        mfdd_numckt_u8 = mfdd_nummsv_u8;
#else
        mfdd_numckt_u8 = 0;
#endif
        /* Calculation of BDC and the TDC points of the High pressure pump */
#if (SY_2SG == 1)
        if(!GET_B_masterhw_msg)
        {
            mfdd_phiOTZ2OTO_s16 = KW_MFDD_phiOTZ1OTP2_C;
        }
        else
#endif
        {
            mfdd_phiOTZ2OTO_s16 = MFDD_phiOTZ1OTP_CA[mfdd_numckt_u8];
        }

        /* It is possible that differential angle from the TDC of cylinder 1 to the TDC of
         the pump be negative. To take care of these negative values , MSV period offset
         is added .  Modulo operator is used to calculate the start angle to get it within
         MSV period */
        mfdd_phitemp_u16 = Mfx_Add_u16s16_u16(mfdd_msvperiod_offs, mfdd_phiOTZ2OTO_s16);

        /* Change of quantization from 1.0Degr KW to 0.1Degr KW*/
        /* Distance from TR0 to the BDC of the pump */
        mfdd_phiBdcHdp = mfdd_phitemp_u16 * MFDD_CONVQ1P0_TO_Q0P1;

        /* Distance from TR0 to the TDC of the pump */
        mfdd_phiTdcHdp = mfdd_phiBdcHdp + mfdd_msvperiodhalf + mfdd_msvperiod;
        /*******************************************************************/
        /* Block : calculations for Camshaft phasing                       */
        /*******************************************************************/

        /***************************************************************/
        /* Static / fixed camshaft                                     */
        /***************************************************************/
#if (SY_NWMSV == 0)
        /*HDP mounted on fixed camshaft , no correction */
        mfdd_pumpTDC = mfdd_phiTdcHdp;
#endif

        /***************************************************************/
        /* Customer defined camshaft control                           */
        /***************************************************************/
#if (SY_NWMSV == 1)
        /*HDP mounted on variable camshaft. */
        /* correction with wnwmsv_w necessary*/
        /* wnwmsv_w   sint16   0.1GradKW/Inc  -3276,8...+3276,7*/
        /* wnwmsv2_w  sint16   0.1GradKW/Inc  -3276,8...+3276,7*/
        mfdd_pumpTDC = Mfx_Sub_u16s16_u16(mfdd_phiTdcHdp , (* mfdd_wnwmsv_s16[mfdd_nummsv_u8]));
#endif

        /***************************************************************/
        /* Inlet valve camshaft control                                */
        /***************************************************************/
#if (SY_NWMSV == 2)
        /* HDP mounted on variable inlet valve camshaft */
        /* correction with wnwvfe_w necessary           */
        /* wnwvfe_w   sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/
        /* wnwvfe2_w  sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/
        /* WNWREO     sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/


#if(MDG1MSGCNCPT_SC==0)
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(KW_WNWREO , ( * mfdd_wnwvfe_s16[mfdd_nummsv_u8]));
#else
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(GEVCtl_agRefPosnIntk_C , ( * mfdd_wnwvfe_s16[mfdd_nummsv_u8]))*2;
#endif
        /* change in quantization from 0,007813 to 0,1/Inc*/
        /* 0,007813 * k = 0,1 => k = 0,07813 . The factor is 1/0,07813*/
        /* i,e 5/64*/
        mfdd_phiCaS_s16 = (sint16)(((sint32)mfdd_phiCaS_s16 * 5)>>6);
        mfdd_pumpTDC = Mfx_Sub_u16s16_u16(mfdd_phiTdcHdp , mfdd_phiCaS_s16);
#endif

        /*In systems with two cylinder banks, two connected rails and one high pressure pump
         (typical 6 cylinder engines, e.g. GM HFV6) the high pressure pump could be mounted on
         a camshaft of bank1 or bank2. Dependant on the postion of the HDP different camshaft
         angles have to be considered in the HDP control. (SY_NWMSV = 4 or 5)*/

#if (SY_NWMSV == 4)
        /* HDP mounted on variable inlet valve camshaft bank 2,    */
        /* correction with wnwvfe2_w (sint16) neccessary   */
        /* WNWREO  KwSw    kw_sw_q0p0078               */
        /* wnwvfe_w    sw      kw_q0p0078                  */
#if(MDG1MSGCNCPT_SC==0)
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(KW_WNWREO, wnwvfe2_w);
#else
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(GEVCtl_agRefPosnIntk_C, GEVlv_agExtrpnIntkB2)*2;
#endif

        /* change in quantization */
        /* mfdd_phiCaS_s16    sw      kw_q0p0078      */
        mfdd_phiCaS_s16 = (sint16)(((sint32)mfdd_phiCaS_s16 * 5) >> 6);
        /* in proper engine operation no overflow possible */
        /* mfdd_phiCaS_s16    sw      kw_q0p1         */
        mfdd_pumpTDC = (uint32)Mfx_Sub_u16s16_u16(mfdd_phiTdcHdp, mfdd_phiCaS_s16);
#endif
        /***************************************************************/
        /* outlet valve camshaft control                                */
        /***************************************************************/
#if (SY_NWMSV == 3)
        /* HDP mounted on variable outlet valve camshaft */
        /* correction with wnwvfa_w necessary           */
        /* wnwvfa_w   sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/
        /* wnwvfa2_w  sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/
        /* WNWRAS     sint16   0.007813 GradKW/Inc  -256,0...+255,9921875*/


#if(MDG1MSGCNCPT_SC==0)
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(KW_WNWRAS , ( * mfdd_wnwvfa_s16[mfdd_nummsv_u8]));
#else
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(GEVCtl_agRefPosnOutl_C , ( * mfdd_wnwvfa_s16[mfdd_nummsv_u8]))*2;
#endif
        /* change in quantization from 0,007813 to 0,1/Inc*/
        /* 0,007813 * k = 0,1 => k = 0,07813 . The factor is 1/0,07813*/
        /* i,e 5/64*/
        mfdd_phiCaS_s16 = (sint16)(((sint32)mfdd_phiCaS_s16 * 5)>>6);
        mfdd_pumpTDC = Mfx_Sub_u16s16_u16(mfdd_phiTdcHdp , mfdd_phiCaS_s16);
#endif

#if (SY_NWMSV == 5)
        /* HDP mounted on variable outlet valve camshaft   bank 2*/
        /* correction with wnwvfa2_w (sint16) neccessary   */
        /* WNWRAS  KwSw    kw_sw_q0p0078   */
        /* wnwvfa2_w   sw      kw_q0p0078      */
#if(MDG1MSGCNCPT_SC==0)
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(KW_WNWRAS, wnwvfa2_w);
#else
        mfdd_phiCaS_s16 = Mfx_Sub_s16s16_s16(GEVCtl_agRefPosnOutl_C, GEVlv_agExtrpnOutlB2)*2;
#endif

        /* change in quantization          */
        /* mfdd_phiCaS_s16    sw      kw_q0p0078      */
        mfdd_phiCaS_s16 = (sint16)(((sint32)mfdd_phiCaS_s16 * 5) >> 6);
        /* in proper engine operation no overflow possible */
        /* mfdd_phiCaS_s16    sw      kw_q0p1   */
        mfdd_pumpTDC = Mfx_Sub_u16s16_u16(mfdd_phiTdcHdp, mfdd_phiCaS_s16);
#endif

        /* Calculate the TDC of the first period */
#if (SY_2HDP2 > 0)
        if( mfdd_nummsv_u8 == 1 )
        {
            pumpTDCs[mfdd_nummsv_u8][0] = (MFDD_0P1DEG2TICK((mfdd_pumpTDC + KW_MFDD_phiHDP2_C)) + Epm_phiTdc1_C) & 0x7FFF;
        }
        else
#endif
        {
            pumpTDCs[mfdd_nummsv_u8][0] = (MFDD_0P1DEG2TICK( mfdd_pumpTDC ) + Epm_phiTdc1_C) & 0x7FFF;
        }
        /* Calculate following TDCs */
        for (period = 1; period < mfdd_numCamReal; period++)
        {
            pumpTDCs[mfdd_nummsv_u8][period] =((pumpTDCs[mfdd_nummsv_u8][period - 1] + MFDD_0P1DEG2TICK(mfdd_msvperiod)) & 0x7FFF);
        }
    }
}

/* MISRA RULE 16.7 VIOLATION: const pointer is not needed */
LOCAL_INLINE void mfdd_sendSpiData(uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8, uint8 *mfdd_msvrecurloc)
{
#if ( MFVLV_NVHTYP_SC==2 )
    uint8 mfdd_msvactloc[INJGDI_NUMPRESCIR_SY];
    mfdd_msvactloc[0] = GET_B_msvact_msg;
#if (INJGDI_NUMPRESCIR_SY>1)
    mfdd_msvactloc[1] = GET_B_msvact2_msg;
#endif
#endif
#if( MFVLV_NVHTYP_SC > 0 )
    if (mfdd_msvrecurloc[mfdd_numckt_u8])
    {
#if ( MFVLV_NVHTYP_SC==2 )
        if (!mfdd_msvactloc[mfdd_numckt_u8])
        /* If the MSV is disabled in ReCur mode the SPI parameters  are send in 10ms task to ensure that
         * after reenabling valid parameters are available */
        /* If CSS is used the parameters are always set when ReCur mode is enabled */
#endif
        {

            MfVPs_sendSyncParameter(mfdd_nummsv_u8);
        }
        /* After switching back to current control mode first SPI message should be current */
        mfdd_toggleSPIdata[mfdd_nummsv_u8] = MFDD_TOGGLECURRENT;
    }
    else
    {
        if (mfdd_toggleSPIdata[mfdd_nummsv_u8] == MFDD_TOGGLECURRENT)
        {
            MfVPs_sendNormParameter(mfdd_nummsv_u8);
        }
        else
        {
            /* If the ReCur mode is not active send ReCur/ReCap data nevertheless by SPI to ensure
             * that after enabling recur/recap mode valid parameters are available from first pulse on*/
            MfVPs_sendSyncParameter(mfdd_nummsv_u8);
        }
        /* toggle variable to alternate SPI transmission every time raster (CURRENTdata...RECAPdata...CURRENTdata... */
        mfdd_toggleSPIdata[mfdd_nummsv_u8] = (mfdd_toggleSPIdata[mfdd_nummsv_u8] == MFDD_TOGGLECURRENT) ? MFDD_TOGGLESYNC : MFDD_TOGGLECURRENT;
    }
#else
    PARAM_UNUSED( mfdd_msvrecurloc );
    PARAM_UNUSED( mfdd_numckt_u8 );
    MfVPs_sendNormParameter(mfdd_nummsv_u8);
#endif
}

/* MISRA RULE 16.7 VIOLATION: const pointer is not needed */
LOCAL_INLINE void mfdd_synchronizedMode(uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8, sint16 *mfdd_dwmsvd_s16,
                                  sint16 *mfdd_dwmsvo_s16
#if( MFVLV_NVHTYP_SC > 0 )
								  , uint8 *mfdd_msvrecurloc
								  , uint16 *mfdd_tdelayoffset
#if( MFVLV_NVHTYP_SC == 3 )
								  , uint8* mfdd_msvrecurcss
#endif
#endif
                                                                   )
{
#if( MFVLV_NVHTYP_SC > 0 )
    uint16 MfDD_tiTV1POffset;
    enum Mfh_NVH_e MfDD_NVHMode;
	#if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
    sint16 mfdd_dwmsvodc_s16[INJGDI_NUMPRESCIR_SY];
    sint16 mfdd_dwmsvsdc_s16[INJGDI_NUMPRESCIR_SY];
    uint8 mfdd_msvdecl[INJGDI_NUMPRESCIR_SY];

    mfdd_dwmsvodc_s16[0] = dwmsvodc_w;
    mfdd_dwmsvsdc_s16[0] = dwmsvsdc_w;
    mfdd_msvdecl[0] = GET_MfVlv_bDeclPlsOn_msg;

        #if (INJGDI_NUMPRESCIR_SY>1)
        mfdd_dwmsvodc_s16[1] = dwmsvodc2_w;
        mfdd_dwmsvsdc_s16[1] = dwmsvsdc2_w;
        mfdd_msvdecl[1] = GET_MfVlv_bDeclPlsOn2_msg;
        #endif
    #endif
#endif



    /* Length of holding phase */
    MfDD_phiDur[mfdd_numckt_u8] = Mfx_Add_s16s16_u16(mfdd_dwmsvo_s16[mfdd_numckt_u8],
                                                     mfdd_dwmsvd_s16[mfdd_numckt_u8]);
#if( MFVLV_NVHTYP_SC > 0 )
    MfDD_tiTV1POffset = Mfx_Add_u16u16_u16(MfVlv_tiDlyMfvOpn_msg[mfdd_numckt_u8],
            mfdd_tdelayoffset[mfdd_numckt_u8]);
    MfDD_tiTV1Length[mfdd_numckt_u8] = Mfx_Sub_u16u16_u16(MfDD_tiTV1POffset,
            MfVlv_tvzmsv_msg[mfdd_numckt_u8]);
    if (MfDD_tiTV1Length[mfdd_numckt_u8] < MFDD_MINTITV1OFFSET)
    {
        MfDD_tiTV1Length[mfdd_numckt_u8] = MFDD_MINTITV1OFFSET;
    }

    if (mfdd_msvrecurloc[mfdd_numckt_u8])
    {
#if( MFVLV_NVHTYP_SC == 1 )
        /* ReCur mode without CSS or deceleration impulse */
        MfDD_NVHMode = MFH_NVHRECUR;
#elif( MFVLV_NVHTYP_SC == 2 )
        uint32 MfDD_declPlsTimeCpl;

        /* Deceleration impulse */

        /* time for deceleration impulse including pause time */
        if (GET_MfVlv_bDeclPlsOn_msg)
        {
            /* Deceleration impulse is enabled */
            MfDD_NVHMode = MFH_NVHDECL;
            MfDD_declPlsTimeCpl = (uint32) MFDD_US2TICK(
                      (uint32)MfVlv_DurDeclPlsPse_msg[mfdd_numckt_u8]
                    + (uint32)MfVlv_DurDeclPls_msg[mfdd_numckt_u8]
                    + (uint32)MfVlv_DurDeclPlsFreeWhl_msg[mfdd_numckt_u8]
            );
        }
        else
        {
            /* Deceleration impulse is disabled, use ReCur mode */
            MfDD_NVHMode = MFH_NVHRECUR;
            MfDD_declPlsTimeCpl = 0;
        }
#elif( MFVLV_NVHTYP_SC == 3 )
        sint32 MfDD_endAngleCSS;
        sint32 MfDD_endAngleCSSAdap;
        /* CSS mode, no deceleration impulse */
        if( mfdd_msvrecurcss[mfdd_numckt_u8] )
        {
            /* CSS is enabled */
            MfDD_NVHMode = MFH_NVHCSS;
            MfDD_endAngleCSS = (sint32)MFDD_ANG2HWE(MfVlv_DeltaEnerEndAg[mfdd_numckt_u8]);
            MfDD_endAngleCSSAdap = (sint32)MFDD_ANG2HWE(MfVlv_DeltaEnerEndAg2[mfdd_numckt_u8]);
        }
        else
        {
            /* CSS is disabled, use ReCur mode */
            MfDD_NVHMode = MFH_NVHRECUR;
            MfDD_endAngleCSS     = 0;
            MfDD_endAngleCSSAdap = 0;
        }
#elif(( MFVLV_NVHTYP_SC == 4 ) && (MFVLV_VAR_SY == 22))
        /* Deceleration impulse for DENSO GEN1 Angle Based Deceleration Pulse, no CSS used, no Blmp*/;
        /* time for deceleration impulse including pause time */
        if (mfdd_msvdecl[mfdd_numckt_u8])
        {
            /* Deceleration impulse is enabled */
            MfDD_NVHMode = MFH_NVHDECL_DENSO;
        }
        else
        {
            /* Deceleration impulse is disabled, use ReCur mode */
            MfDD_NVHMode = MFH_NVHRECUR;
        }
#endif
        Mfh_setDataRecur((uint8) mfdd_nummsv_u8, MfDD_pumpTDCs, MfDD_NVHMode,
                (uint32) MFDD_US2TICK(MfVlv_tvzmsv_msg[mfdd_numckt_u8]),
                (uint32) MFDD_US2TICK(MfVlv_tiDlyMfvOpn_msg[mfdd_numckt_u8]),
                (uint32) MFDD_US2TICK(MfDD_tiTV1Length[mfdd_numckt_u8]),
#if (MFVLV_NVHTYP_SC==2)
                MfDD_declPlsTimeCpl,
#endif
#if (MFVLV_NVHTYP_SC==3)
                MfDD_endAngleCSS,
                MfDD_endAngleCSSAdap,
#endif

#if((MFVLV_VAR_SY == 22) && ( MFVLV_NVHTYP_SC == 4 ))
                (uint32) MFDD_ANG2HWE(mfdd_dwmsvsdc_s16[mfdd_numckt_u8]),
                (uint32) MFDD_ANG2HWE(mfdd_dwmsvodc_s16[mfdd_numckt_u8]),
#endif
                (uint32) MFDD_ANG2HWE(mfdd_dwmsvd_s16[mfdd_numckt_u8]),
                (sint32) MFDD_ANG2HWE(-mfdd_dwmsvo_s16[mfdd_numckt_u8]));
    }
    else
#endif
    {
        Mfh_setDataCurrentControlled((uint8) mfdd_nummsv_u8, MfDD_pumpTDCs,
                (uint32) MFDD_US2TICK(MfVlv_tvzmsv_msg[mfdd_numckt_u8]),
                (uint32) MFDD_ANG2HWE(mfdd_dwmsvd_s16[mfdd_numckt_u8]),
                (sint32) MFDD_ANG2HWE(-mfdd_dwmsvo_s16[mfdd_numckt_u8]));
    }
#if (MFVLV_TSTRIFMOD_SY == 2)
    /* Indicates Mass Flow Valve is not Switched Off Via Tester*/
    Bfx_ClrBit_u8u8(&MfVlv_stTstrSwtOff_msg, mfdd_nummsv_u8);
#endif


#if (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0))
    mfdd_startstopDelayed = GET_MfVlv_bRedNumMsv_msg && (MFDD_nrPmpDi_C == mfdd_nummsv_u8);

    /* State machine */
    switch (MFDD_stopState[mfdd_nummsv_u8])
    {

        case MFDD_ON:
        {
            if( mfdd_startstopDelayed )
            {

                    MFDD_stopState[mfdd_nummsv_u8] = MFDD_STOP_DELAYED;
            }
        }
            break;
            case MFDD_STOP_DELAYED:
            {
                    MFDD_stopState[mfdd_nummsv_u8] = MFDD_START_DELAYED;
                Mfh_stopChannel(mfdd_nummsv_u8);
            }
            break;

            case MFDD_START_DELAYED:
            {
                if( !mfdd_startstopDelayed )
                {
                    MFDD_stopState[mfdd_nummsv_u8] = MFDD_START_IMMEDIATELY;
                }
            }
            break;
        case MFDD_START_IMMEDIATELY:
        {
            if( mfdd_startstopDelayed )
            {
                MFDD_stopState[mfdd_nummsv_u8] = MFDD_START_DELAYED;
            }
            else
            {

                /* set stop state to on --> channel not stopped in synchro again if 10ms process is interrupted */
                    MFDD_stopState[mfdd_nummsv_u8] = MFDD_ON;

                    /* start channel  */
                    Mfh_startChannel(mfdd_nummsv_u8);
            }
        }
            break;

        default:
        {
            /* not possible --> reset driver */
            mfdd_resetDriver();
        }
            break;
    }
#endif /* (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0)) */
    if(Epm_stSync == EPM_FULL_SYNC)
    {
        boolean mfdd_mfhIsRunning;
        mfdd_mfhIsRunning = Mfh_isRunning(mfdd_nummsv_u8);
        if ( (MfDD_DrvState[mfdd_nummsv_u8] != MFDD_S_SYN ) || (!mfdd_mfhIsRunning))
        {
            MfDD_DrvState[mfdd_nummsv_u8] = MFDD_S_SYN;

#if (( MFVLV_NVHTYP_SC == 2 )&&(SY_2HDP2>0))
            if (MFDD_stopState[mfdd_nummsv_u8] == MFDD_ON)
#endif
            {
                /* enable pump */
                Mfh_startChannel(mfdd_nummsv_u8);
            }
        }
    }
    else
    {
        MfDD_DrvState[mfdd_nummsv_u8] = MFDD_S_STOPPED;
        Mfh_stopChannelHard(mfdd_nummsv_u8);
    }
}

LOCAL_INLINE void mfdd_timeBasedMode( uint8 mfdd_nummsv_u8, uint8 mfdd_numckt_u8 )
{
    uint16 mfdd_tipullin_usrtrig;

#if(MFVLV_VAR_SY == 22)
/* when in continuous mode report number of degrees / number lobes (in correct units 0.1 deg.) */
    (*mfdd_dwmsvd_sha_s16[mfdd_numckt_u8]) = (sint16)(7200/SY_CAMNMSV);
#endif
    /* User Triggered Mode  of MSV *//* No electrical Failures in MSV powerstage */
    /* MISRA RULE 12.4 VIOLATION: Functions have no side effects */
    if (   (MfDD_DrvState[mfdd_nummsv_u8] != MFDD_S_USR_TRIG)
        && !Bfx_GetBit_u8u8_u8(mfpsdia_efMsv_u8_msg, mfdd_nummsv_u8))
    {
        /* Stop channel */
        Mfh_stopChannelHard(mfdd_nummsv_u8);

        /* New state user triggered */
        MfDD_DrvState[mfdd_nummsv_u8] = MFDD_S_USR_TRIG;

#if(MFVLV_VAR_SY == 22)
        /*The quantization of MfVlv_tvzmsv_msg[mfdd_numckt_u8] is 0.01 and the Quantization of MFDD_tiPullin_Fac_C is 0.001.
         Hence Divide by 10 */
        mfdd_tipullin_usrtrig = (uint16)(((uint32)(MfVlv_tvzmsv_msg[mfdd_numckt_u8] * MFDD_tiPullin_Fac_C)) / ((uint32)10));
#else
        mfdd_tipullin_usrtrig = MfVlv_tvzmsv_msg[mfdd_numckt_u8];
#endif

        /* Supply data for the User Triggered Mode */
        Mfh_startChannelTime((uint8) mfdd_nummsv_u8,
                            (uint32) MFDD_US2TICK(mfdd_tipullin_usrtrig),
                            (uint32) MFDD_US2TICK(MFDD_USRTRG_TIMEOUT));
    }
}

/*************************************************************************************
 Function : mfdd_chlActrTstRst(uint8)
 Description :This function resets the variables specific to Actuator Test Control
 Parameter : Chl : Channel number
 *************************************************************************************/
#if (MFVLV_TSTRIFMOD_SY > 0)
void mfdd_chlActrTstRst(uint8 chl)
{
    MfDD_DiagState[chl] = MFDD_S_DISABLE;
    mfdd_tHealIdle_a16[chl] = 0;
    mfdd_cntTstpulse_a8[chl] = 0;
    mfdd_cntActrpulse_a8[chl] = 0;
    MfVlv_stActrTest_msg[chl] = 0;
}

/*************************************************************************
 process: mfdd_proc_50ms
 purpose: Generation of pulse trains for Tester Interface Mode
 MFVLV_TSTRIFMOD_SY = 0 : No Tester Interface
 MFVLV_TSTRIFMOD_SY = 1 : ATS Tester Interface
 MFVLV_TSTRIFMOD_SY = 2 : Legacy Tester Interface
 *********************************************************************** */
void mfdd_proc_50ms(void)
{
    /* For channel array*/
    uint8 mfdd_numindex_u8;

#if (MFVLV_TSTRIFMOD_SY == 1)
    /* ATS Interface Status for each channel*/
    uint8 mfdd_getAtsStatus[MFDD_NUM_MSV];
    uint8 mfdd_chlActrID[MFDD_NUM_MSV];
#elif (MFVLV_TSTRIFMOD_SY == 2)
    /* Leagcy Interface Status for each channel*/
    uint8 mfdd_getTesterStatus = 0;
#endif

    /* Read the Tester Interface Status for all the channels */
#if (MFVLV_TSTRIFMOD_SY == 1)
    mfdd_chlActrID[0] = ACTR_TST_MFVLV1_ACT;
# if ((SY_2HDP2 > 0) || (INJGDI_NUMPRESCIR_SY == 2))
    mfdd_chlActrID[1] = ACTR_TST_MFVLV2_ACT;
#endif
#elif (MFVLV_TSTRIFMOD_SY == 2)
    Bfx_PutBit_u8u8u8(&mfdd_getTesterStatus, 0, GET_B_famfdd_msg);
# if ((SY_2HDP2 > 0) || (INJGDI_NUMPRESCIR_SY == 2))
    Bfx_PutBit_u8u8u8(&mfdd_getTesterStatus, 1, GET_B_famfdd2_msg);
#endif
#endif

    /* The Tester Control is handled such that */
    /* Tester Interface Status 	Test Bit                 		Description of Klacker-Test */
    /*		OFF						OFF								NO TEST		   			*/
    /*		ON 						OFF								INITIATE TEST			*/
    /*		ON						ON								TEST RUNNING			*/
    /*		OFF						ON								DEACTIVATE TEST			*/

    for(mfdd_numindex_u8 = 0; mfdd_numindex_u8 < MFDD_NUM_MSV; mfdd_numindex_u8++)
    {

        /*Tester is supported for the following cases */
        /* 1. No Electrical Fault of the Mass Flow Valve Actuator*/
        /* 2. Zero Engine Speed*/
        /* 4. Engine is in Drive state*/
        /* 3. If Legacy Tester Interface is used , then Tester active for B_fa*/

        if((SyC_stSub == SYC_DRIVE) && (Epm_nEng <= MfDD_nThdEngSpd_C) && (!Bfx_GetBit_u8u8_u8(mfpsdia_efMsv_u8_msg , mfdd_numindex_u8))
#if (MFVLV_TSTRIFMOD_SY == 2)
                && (GET_B_fa_msg)
#endif
        )
        {

#if (MFVLV_TSTRIFMOD_SY == 1)
            ATS_UpdEnaCond (TRUE, mfdd_chlActrID[mfdd_numindex_u8]);
            mfdd_getAtsStatus[mfdd_numindex_u8] = ATS_GetStatus(mfdd_chlActrID[mfdd_numindex_u8]);
#endif

            /* If the Actuator Test is Active and the testbit for the channel is not yet set */
            /* MISRA RULE 12.4 VIOLATION: Functions have no side effects */
            if(
#if (MFVLV_TSTRIFMOD_SY == 1)
                    (mfdd_getAtsStatus[mfdd_numindex_u8]== ATS_ST_ACT)
#elif (MFVLV_TSTRIFMOD_SY == 2)
                    (Bfx_GetBit_u8u8_u8(mfdd_getTesterStatus, mfdd_numindex_u8))
#endif
                    && (!Bfx_GetBit_u8u8_u8(MfVlv_flgTstr, mfdd_numindex_u8)))
            {
                /*INITIATE TEST */
                /* Set the testbit for the respective MSV */
                Bfx_SetBit_u8u8(&MfVlv_flgTstr, mfdd_numindex_u8);
                /*Reset the Actuator Test*/
                mfdd_chlActrTstRst(mfdd_numindex_u8);
                /* Give the information to the LLD about the type of Operating Mode */
                MfDD_DiagState[mfdd_numindex_u8] = MFDD_S_TESTPULSE;
                /* Activate the tester control via function mfvlv_activate_test. mfvlv_activate_test returns the status of the test*/
                /*status - MFVLV_ACTRTST_FAULT ,MFVLV_ACTRTST_SUCCESS or number of test pulses output*/
                MfVlv_stActrTest_msg[mfdd_numindex_u8] = mfvlv_activate_test(mfdd_numindex_u8);
            }
            /* Tester control is requested and active*/
            /* MISRA RULE 12.4 VIOLATION: Functions have no side effects */
            else if(
#if (MFVLV_TSTRIFMOD_SY == 1)
                    (mfdd_getAtsStatus[mfdd_numindex_u8]== ATS_ST_ACT)
#elif (MFVLV_TSTRIFMOD_SY == 2)
                    (Bfx_GetBit_u8u8_u8(mfdd_getTesterStatus, mfdd_numindex_u8))
#endif
                    && (Bfx_GetBit_u8u8_u8(MfVlv_flgTstr, mfdd_numindex_u8)))
            {
                /* TEST RUNNING */
                /* If the Actuator test is already complete, don't activate the test pulses*/
                if(MfVlv_stActrTest_msg[mfdd_numindex_u8] !=MFVLV_ACTRTST_SUCCESS)
                {
                    /* Activate the test and get the status of the test*/
                    MfVlv_stActrTest_msg[mfdd_numindex_u8] = mfvlv_activate_test(mfdd_numindex_u8);
                }
            }
            /* If the tester Control is inactive and the testbit is true*/
            /* MISRA RULE 12.4 VIOLATION: Functions have no side effects */
            else if(
#if (MFVLV_TSTRIFMOD_SY == 1)
                    (mfdd_getAtsStatus[mfdd_numindex_u8]!= ATS_ST_ACT)
#elif (MFVLV_TSTRIFMOD_SY == 2)
                    (!Bfx_GetBit_u8u8_u8(mfdd_getTesterStatus, mfdd_numindex_u8))
#endif
                    && (Bfx_GetBit_u8u8_u8(MfVlv_flgTstr, mfdd_numindex_u8)))
            {
                /* DE-ACTIVATE TEST*/
                /* This is the transition from Tester control to Healing with Test impulses or Synchronisation state*/
                Bfx_ClrBit_u8u8(&MfVlv_flgTstr, mfdd_numindex_u8);
                /* Stop the actuator Test */
                mfdd_chlActrTstRst(mfdd_numindex_u8);
                /* Reset variables specific to MSV Synchronisation */
                MfDD_DrvState[mfdd_numindex_u8] = MFDD_S_STOPPED;
                /* Set the actuator status as success*/
                MfVlv_stActrTest_msg[mfdd_numindex_u8]= MFVLV_ACTRTST_SUCCESS;
            }
            /* Tester control is not active*/
            else
            {
                /* NO REQUEST from ATS and No TEST*/
#if (MFVLV_TSTRIFMOD_SY == 1)
                MfVlv_stActrTest_msg[mfdd_numindex_u8]= MFVLV_ACTRTST_NOREQUEST;
#endif
            }
        }
        else
        {

            if (SyC_stSub != SYC_DRIVE)
            {
                /* Stop the actuator Test */
                mfdd_chlActrTstRst(mfdd_numindex_u8);
            }
            /*Status "Fault" is send for the following cases */
            /* 1. Electrical Fault of the Mass Flow Valve Actuator*/
            /* 2. Non -Zero Engine Speed*/
            /* 3. If Legacy Tester Interface is used , then Tester not active*/
#if (MFVLV_TSTRIFMOD_SY == 1)
            ATS_UpdEnaCond (FALSE, mfdd_chlActrID[mfdd_numindex_u8]);
#endif
            MfVlv_stActrTest_msg[mfdd_numindex_u8]= MFVLV_ACTRTST_FAULT;
            Bfx_ClrBit_u8u8(&MfVlv_flgTstr, mfdd_numindex_u8); /*To start new actuator test impulses*/

        }
#if (MFVLV_TSTRIFMOD_SY == 1)
        /*Send the updated value of the actuator test result*/
        ATS_UpdActrVal8(MfVlv_stActrTest_msg[mfdd_numindex_u8] , mfdd_chlActrID[mfdd_numindex_u8]);
#endif
    }
}

/**************************************************************************************/
/* Function mfvlv_activate_test : This function is used as an interface for Tester control
 If the engine speed is zero and there aren't any electrical failures in MSV , then the
 MSV is activated.
 Parameters:
 chl : Channel number
 Return:
 uint8 : Status of the test
 */
/**************************************************************************************/
uint8 mfvlv_activate_test(uint8 chl)
{
    uint8 status;
    status = MFVLV_ACTRTST_FAULT;

    /* Generate the required number of Test Pulses*/
    mfdd_activate_pulsetrain(chl , 1 , KW_MFDD_tiPerTstr_C); /* Periode */
    /* mfdd_cntActrpulse_a8 is incremented at every test pulse*/
    if(mfdd_cntActrpulse_a8[chl] >= KW_Mfdd_numPlsTstr_C)
    { /* Number of activations */
        /* Requested number of pulses are generated successfully*/
        status = MFVLV_ACTRTST_SUCCESS;
    }
    else
    {
        /* Gives the status of the number of pulses generated*/
        status = mfdd_cntActrpulse_a8[chl];
    }

    return(status);
}

/**************************************************************************************/
/* Function mfdd_activate_pulsetrain : This function is used to activate nop number
 of pulses in a train with a period of 50ms . The frequency of the pulse train is
 theal.
 Parameters :
 chl : Channel number
 nop : Number of pulses in the pulse train.
 theal : time between two successive pulse trains                                   */
/**************************************************************************************/
void mfdd_activate_pulsetrain(uint8 chl , uint8 nop , uint16 theal)
{
    uint8 mfdd_numckt_u8;

    /* Test Pulse Length quantisation 1 ms */
    uint16 MFDD_tTstrPulse_u16;
    /* Holding Phase of Test Pulse quantisation 1 ms */
    uint16 MFDD_tTstrPls_Hold_u16;
    /* local tvzmsv depending on chl quantisation 1 ms */
    uint16 tvzmsvloc_u16;

#if (INJGDI_NUMPRESCIR_SY == 2)
    mfdd_numckt_u8 = chl;
#else
    mfdd_numckt_u8 = 0;
#endif


    switch (MfDD_DiagState[chl])
    {
        case MFDD_S_DISABLE:

        /* Nothing to be done */
        break;

        case MFDD_S_TESTPULSE:
        if(mfdd_cntTstpulse_a8[chl]< nop ) /* For elimination of MISRA warning*/
        {
            mfdd_cntTstpulse_a8[chl]++;
            /* Give the information to the LLD about the type of Operating Mode */
            tvzmsvloc_u16 = MfVlv_tvzmsv_msg[mfdd_numckt_u8];

            /* change quantisation of test pulse length from 5 ms to 1 ms */
            MFDD_tTstrPulse_u16 = (uint16)(MFDD_tTstrPulse_C * MFDD_50US_TO_1US);

            /* MFDD_tTstrPulse_u16 is tvzmsv added to holding phase */
            /* if test pulse length is greater than tvzmsv */
            if(MFDD_tTstrPulse_u16 > tvzmsvloc_u16)
            {
                /* to calculate the holding phase subtract tvzmsv from test pulse length */
                MFDD_tTstrPls_Hold_u16 = MFDD_tTstrPulse_u16 -tvzmsvloc_u16;
            }
            else
            {
                /* holding phase is 0 because test pulse length is smaller than tvzmsv */
                MFDD_tTstrPls_Hold_u16 = 0;
                /* tvzmsv is set to test pulse length */
                tvzmsvloc_u16 = MFDD_tTstrPulse_u16;
            }

            Mfh_startChannelTime((uint8)chl,
                    (uint32)MFDD_US2TICK(tvzmsvloc_u16),
                    (uint32)MFDD_US2TICK(MFDD_tTstrPls_Hold_u16));
        }
        else
        {
            mfdd_cntTstpulse_a8[chl] = 0;
            MfDD_DiagState[chl] = MFDD_S_HEALIDLE;
        }
        break;

        case MFDD_S_HEALIDLE:
        mfdd_tHealIdle_a16[chl]++;
        if(mfdd_tHealIdle_a16[chl] >= (theal-1))
        {
            mfdd_tHealIdle_a16[chl] = 0;

            if(mfdd_cntActrpulse_a8[chl] < MFVLV_ACTRTST_MAXPULSES )
            {
                mfdd_cntActrpulse_a8[chl]++;
            }

            MfDD_DiagState[chl] = MFDD_S_TESTPULSE;
        }
        break;
        default:

        break;
    } /* Switch Statement  */
} /* End of mfdd_activate_pulsetrain */
#endif

/***********************************************************************/
/* process: mfdd_proc_100ms                                            */
/* purpose: To stop generation of the Pulse train to control Mass Flow */
/*          Valve Powerstage                                           */
/***********************************************************************/
void mfdd_proc_100ms(void)
{
    uint8 mfdd_nummsv_u8; /* index of the pump */
    uint8 mfdd_msvactloc[INJGDI_NUMPRESCIR_SY];
    uint16 tvzmsvloc_w;

    if(SyC_stSub == SYC_DRIVE)
    {
        mfdd_msvactloc[0] = GET_B_msvact_msg;
#if (INJGDI_NUMPRESCIR_SY>1)
        mfdd_msvactloc[1] = GET_B_msvact2_msg;
#endif

        for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++)
        {
            uint8 mfdd_numckt_u8;
#if (INJGDI_NUMPRESCIR_SY == 2)
            mfdd_numckt_u8 = mfdd_nummsv_u8;
#else
            mfdd_numckt_u8 = 0;
#endif
            tvzmsvloc_w = MfVlv_tvzmsv_msg[mfdd_numckt_u8];
            if (!mfdd_msvactloc[mfdd_numckt_u8])
            {
                if (Bfx_GetBit_u8u8_u8(mfpsdia_efMsv_u8_msg, mfdd_nummsv_u8)) /* Testpulsausgabe bei Fehler */
                {
                    /* Test Pulse Length quantisation 1 ms */
                    uint16 MFDD_tTstrPulse_u16;
                    /* Holding Phase of Test Pulse quantisation 1 ms */
                    uint16 MFDD_tTstrPls_Hold_u16;

                    /* change quantisation of test pulse length from 5 ms to 1 ms */
                    MFDD_tTstrPulse_u16 = (uint16)(MFDD_tTstPulse_C * MFDD_50US_TO_1US);

                    /* MFDD_tTstrPulse_u16 is tvzmsv added to holding phase */
                    /* if test pulse length is greater than tvzmsv */
                    if(MFDD_tTstrPulse_u16 > tvzmsvloc_w)
                    {
                        /* to calculate the holding phase subtract tvzmsv from test pulse length */
                        MFDD_tTstrPls_Hold_u16 = MFDD_tTstrPulse_u16 -tvzmsvloc_w;
                    }
                    else
                    {
                        /* holding phase is 0 because test pulse length is smaller than tvzmsv */
                        MFDD_tTstrPls_Hold_u16 = 0;
                        /* tvzmsv is set to test pulse length */
                        tvzmsvloc_w = MFDD_tTstrPulse_u16;
                    }
                    Mfh_startChannelTime(mfdd_nummsv_u8, (uint32) MFDD_US2TICK(tvzmsvloc_w),
                            (uint32) MFDD_US2TICK(MFDD_tTstrPls_Hold_u16));

                }  /* if (Bfx_GetBit_u8u8_u8(mfpsdia_efMsv_u8_msg, mfdd_nummsv_u8)) */
            }  /* if (!mfdd_msvactloc[mfdd_numckt_u8]) */
        }  /*  for (mfdd_nummsv_u8 = 0; mfdd_nummsv_u8 < MFDD_NUM_MSV; mfdd_nummsv_u8++) */
    }  /* if(SyC_stSub == SYC_DRIVE) */
} /* End of mfdd_proc_100ms */

