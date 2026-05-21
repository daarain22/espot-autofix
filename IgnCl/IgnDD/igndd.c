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

/** \internal
 \addtogroup IGNDD_PRIV
 @{
 */

#define     IGNDD_ModId         /* Module Identifier                     */

/* Include Headerfiles */
/* =================== */
#include "common.h"

#include <epm.h>                /* Global header file for Engine Position Management */
#include <rba_Gtm.h>
#include "rba_Reg.h"
#include RBA_REG_GTM_H

#include <Sia_EmsRls.h>         /* engine immobiliser header */
#include <srvb.h>               /* Basic service library. */
#include "srvx.h"
#include "Bfx.h"
#include <syc.h>                /* System Control                        */
#include <cdrv_memlay.h>        /* Macros to support flexible memory allocation for CDRV modules */
#include <cdrv_shared.h>        /* cdrv configuration header             */
#include <igndd.d>              /* DAMOS definitions and declarations    */
#include <ignh.h>               /* Header-file for ignition driver; include after igndd.d for MSI_SC */
#include "igndd_priv.h"         /* module private header */
#include "igndd.h"              /* module header                         */

/*   Module Internal Definitions */
/* **********************************************************************/
/*                             Module Internal Definitions              */
/* **********************************************************************/

/* IgnH MCS RAM measurement process:
   1 - copy in SyncIni, SyncS0
   2 - copy in SyncS1
   4 - copy in 10ms.
   Values can be bitwise ored. */
/* #define IGNH_MEAS_DEBUG 3 */
#if (defined(IGNH_MEAS_DEBUG))
    /* Debug code: copy IgnH MCS RAM data to standard RAm to allow for measurement by XCP.
       XCP fetches measurement values bytewise, which causes trap in case of variables allocated to MCS RAM. */
extern void IgnH_CopyData(void);
#endif

#if (defined(MDG1_SYNOPSYS))
#include "tspi.h"
#endif


/* externals */
/* ========= */

#ifndef SY_AIRBAG
#error >>>> 'SY_AIRBAG' undefined!
#endif

#ifndef SY_BDE
#error >>>> 'SY_BDE' undefined!
#endif

#ifndef SY_DMDZAG
#error >>>> 'SY_DMDZAG' undefined!
#endif

#ifndef NUMCYLMAX_SY
#error >>>> 'NUMCYLMAX_SY' undefined!
#endif

#ifndef SY_ZNDAUS
#error >>>> 'SY_ZNDAUS' undefined!
#endif

#if((SY_ZNDAUS==1) ||(SY_ZNDAUS==3))	/*for single ended ignition and Twin spark ignition with 2 single ended ignition coils*/
	        #define ZKANZAHL (Epm_numCyl)
#elif(SY_ZNDAUS==2)
			#error >>>> Double ended coil not yet supported.
	        #define ZKANZAHL (Epm_numCyl/SY_ZNDAUS)	/*for Double ended ignition coil */
#else
	        #error >>>> wrong 'SY_ZNDAUS' value
#endif

#ifndef SY_DOPZW
#error >>>> 'SY_DOPZW' undefined!
#endif
/* #if (SY_DOPZW == 1) && (ZKANZAHL != SY_ZYLZA) */
/*   #error >>>> 'SY_DOPZW cannot be 1 for twin spark coils.' */
/* #endif */

#ifndef SY_FFZ
#error >>>> 'SY_FFZ' undefined!
#endif

#ifndef SY_KTIGNBI
#error >>>> 'SY_KTIGNBI' undefined!
#endif

#ifndef SY_NLZOFF
#error >>>> 'SY_NLZOFF' undefined!
#endif

#ifndef SY_2SG
#error >>>> 'SY_2SG' undefined!
#endif

#ifndef SY_WMIN
#error >>>> 'SY_WMIN' undefined!
#endif

#ifndef IGNCL_QAG_SY
#error >>>> 'IGNCL_QAG_SY' undefined!
#endif

#ifndef MSI_SC
#error >>>> 'MSI_SC' undefined!
#endif

#if ((MSI_SC==1) && (SY_ZNDAUS==3))
#error >>>> 'Twin spark ignition with MSI is not supported'
#endif

#ifndef SY_KT
#error >>>> 'SY_KT' undefined!
#endif

#ifndef DRCTSTRT_SY
#error >>>> 'DRCTSTRT_SY' undefined!
#endif

#ifndef IGNCL_INTCALCNXTCHL_SC
#error >>>> 'IGNCL_INTCALCNXTCHL_SC' undefined!
#endif
#ifndef LOKINSTRT_SC
#error >>>> 'LOKINSTRT_SC' undefined!
#endif


/* Name adaptor [global interface variable <-> message interface variable]
 * Hint for maintainer:
 * Since for imported bit values always the GET macro is used, this GET macro is
 * set in the adaptor.
 * For all other values, this is a simple variable name replacement.  */
#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define ATS_STCLDTSTRLS ATS_stCldTstRls_msg
#else
#define ATS_STCLDTSTRLS ATS_stCldTstRls
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define ATS_STCLDTSTRLSCPL ATS_stCldTstRlsCpl_msg
#else
#define ATS_STCLDTSTRLSCPL ATS_stCldTstRlsCpl
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define AZOFFMSK_W azoffmsk_w_msg
#else
#define AZOFFMSK_W azoffmsk_w
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define GET_B_AIRBAG (GET_B_airbag_msg)
#else
#define GET_B_AIRBAG (GET_B_airbag)
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define GET_B_EWDIRST (GET_B_ewdirst_msg)
#else
#define GET_B_EWDIRST (GET_B_ewdirst)
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define GET_B_MASTERHW (GET_B_masterhw_msg)
#else
#define GET_B_MASTERHW (GET_B_masterhw)
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define GET_B_NLZOFF (GET_B_nlzoff_msg)
#else
#define GET_B_NLZOFF (GET_B_nlzoff)
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define GET_IGNDD_ACTVMSI_B (GET_igndd_ActvMSI_b_msg)
#else
#define GET_IGNDD_ACTVMSI_B (GET_igndd_ActvMSI_b)
#endif
#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define B_ZESYNC B_zesync_msg
#else
#define B_ZESYNC B_zesync
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define FLGSTIGN_W flgstign_w_msg
#else
#define FLGSTIGN_W flgstign_w
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define FIRST_INJ_CYL frstinjcyl_msg
#else
#define FIRST_INJ_CYL frstinjcyl
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define FUBAANZ   IgCtl_numfol_u8
	#if(SY_ZNDAUS==3)	/*for Twin spark ignition with 2 single ended ignition coils*/
	#define FUBAANZ1   IgCtl_numfol1_u8
	#endif
#else
#define FUBAANZ   fubaanz
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
	#define FUBAANZ1   fubaanz1
	#endif
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define OFFZ_W    IgCtl_opntfol_u16
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
	#define OFFZ1_W    IgCtl_opntfol1_u16
	#endif
#else
#define OFFZ_W  offz_w
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
	#define OFFZ1_W    offz1_w
	#endif
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define OVLCTR ovlctr_msg
#else
#define OVLCTR  ovlctr
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define SZFUBA_W  IgCtl_dwltfol_u16
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     SZFUBA1_W        IgCtl_dwltfol1_u16
	#endif
#else
#define SZFUBA_W  szfuba_w
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     SZFUBA1_W        szfuba1_w
	#endif
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
    #if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
        #define SZOUT_W   IgCtl_dwlt_au16
    #else
        #define SZOUT_W   IgCtl_dwlt_u16
    #endif
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
        #if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
            #define SZOUT1_W    IgCtl_dwlt1_au16
        #else
            #define SZOUT1_W    IgCtl_dwlt1_u16
        #endif
	#endif
#else
    #if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
        #define SZOUT_W   szout_ary_w
    #else
        #define SZOUT_W   szout_w
    #endif
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
        #if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
            #define SZOUT1_W    szout1_ary_w
        #else
            #define SZOUT1_W    szout1_w
        #endif
	#endif
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#if (IGNCL_QAG_SY == 1)     /* 0.75 deg quantisation */
#define     ZWCALCAR        Ign_iacalc_as8
#define     ZWOUTAKT        zwoutakt_msg
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     ZWCALC1_AR        Ign_iacalc1_as8
		#define     ZWOUT1_AKT        zwout1_akt_msg
	#endif
#elif (IGNCL_QAG_SY == 2)   /* 0.10 deg quantisation */
#define     ZWCALCAR        zwoutzyl_w_msg
#define     ZWOUTAKT        zwoutakt_w_msg
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     ZWCALC1_AR       zwoutzyl1_w_msg
		#define     ZWOUT1_AKT        zwout1_akt_w_msg
	#endif
#endif

#else
#if (IGNCL_QAG_SY == 1)     /* 0.75 deg quantisation */
#define     ZWCALCAR        zwcalcar
#define     ZWOUTAKT        zwoutakt
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     ZWCALC1_AR        zwcalc1_ar
		#define     ZWOUT1_AKT        zwout1_akt
	#endif
#elif (IGNCL_QAG_SY == 2)   /* 0.10 deg quantisation */
#define     ZWCALCAR        zwoutzyl_w
#define     ZWOUTAKT        zwoutakt_w
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		#define     ZWCALC1_AR       zwoutzyl1_w
		#define     ZWOUT1_AKT        zwout1_akt_w
	#endif
#endif

#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define ZZAEHL zzaehl_msg
#else
#define ZZAEHL zzaehl
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define ZZAEHL_W zzaehl_w_msg
#else
#define ZZAEHL_W zzaehl_w
#endif


#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))

#if (IGNCL_INTCALCNXTCHL_SC == 0)
/* if (IGNCL_INTCALCNXTCHL_SC == 0), we use extern var. */
#define ZZYLZUEAR Ign_ctCyl_a
#else
/* if (IGNCL_INTCALCNXTCHL_SC == 1), we use local variable igndd_ctCyl_a */
#define ZZYLZUEAR igndd_ctCyl_a
#endif

#else

#if (IGNCL_INTCALCNXTCHL_SC == 0)
/* if (IGNCL_INTCALCNXTCHL_SC == 0), we use extern var. */
#define ZZYLZUEAR zzylzuear
#else
/* if (IGNCL_INTCALCNXTCHL_SC == 1), we use local variable igndd_ctCyl_a */
#define ZZYLZUEAR igndd_ctCyl_a
#endif

#endif


#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define IGNDD_SPRKBANDDUR_W (igndd_SprkBandDur_w_msg)
#else
#define IGNDD_SPRKBANDDUR_W (igndd_SprkBandDur_w)
#endif

#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define KL_IGNDD_MSIMODE2PT_CUR (igndd_MsiMode2Pt_CUR(igndd_MsiMode_u8_msg))
#else
#define KL_IGNDD_MSIMODE2PT_CUR (igndd_MsiMode2Pt_CUR(igndd_MsiMode_u8))
#endif




/* define-Constants */
/* ================ */

/** Condition Synchronisation for ignition release. \n
 Ignition should be released if crankshaft gap is detected or engine position is determined through run-out position with DGI or if camshaft scanner is defect or
 crankshaft scanner is defect and system synchronized through camshaft */
#define COND_SYNCHRO_TRUE       (  ( Epm_stSync > EPM_CAS_SYNC ) || ( Epm_stOpMode == EPM_MODE_BACKUP_CAS ) || \
                                   ( (Epm_stSync == EPM_CAS_SYNC) && (Epm_stOpMode == EPM_MODE_BACKUP_CRS) )  )

#if (SY_KT>0)
/** Release of cold test. Returns true when engine cold test is requested by ASW */
#define KT_TRUE                 ((ATS_STCLDTSTRLS == IGNDD_KT_Rls_ON) && (ATS_STCLDTSTRLSCPL == IGNDD_KT_RlsCpl_ON))

/** Release of angle based cold test. Returns true when angle based test is requested. */
#if (defined(MDG1MSGCNCPT_SC) && (MDG1MSGCNCPT_SC > 0))
#define KT_ANG_TRUE             (GET_BasSvr_bCldTstAgSyncIgn_msg)
#else
#define KT_ANG_TRUE             (GET_BasSvr_bCldTstAgSyncIgn)
#endif

#endif

/** 24 BIT mask for global timer access access */
#define IGNDD_MASK_24 (0x00FFFFFF)

/** Value of CWZUEAB for X-program builds. In this case no ignition output is possible. */
#define CW_XPROG                255u

/** Angle horizont of future angles, angle > FUTPAST are considered past. This value used by EpmHCrS_CnvAg.
    PHI(x) is an Epm macro. */
#define IGNDD_FUTPASTLIMIT_IA  PHI(720)
#if (LOKINSTRT_SC > 0)
#define IGNDD_FUTPASTLIMIT_IA_LOKIN  PHI(540)   /* allow for 180deg past in case of LOKIN start */
#endif

/** Delay for ign fade out in post drive. */
#define IGNDD_SYNSWOFF_DELAY      (1+Epm_numCyl)

/* Overlapping states */
#define OVL0    0       /**< no overlap: dwell event takes place in ignition segment                 */
#define OVL1    1       /**< overlap 1:  dwell event takes place one segment before ignition segment */
#define OVL2    2       /**< overlap 2:  dwell event takes place 2 segments before ignition segment  */
#define OVL3    3       /**< overlap 3:  dwell event takes place 3 segments before ignition segment  */
/** Limitation of Overlapping. \n
 Limitation is based on component resources. */
#define OVLLIM                  (ZKANZAHL - 1)

/* #if (ZKANZAHL == SY_ZYLZA) */
/*     /\** Macro to get the ignition coil of the cylinder. *\/ */
/* /\* MISRA RULE 19.7 VIOLATION: intentionally used macro *\/ */
/* #define GET_ZKVEK(cyl)          (cyl) */
/* #elif (ZKANZAHL == SY_ZYLZA/2) */
/*     /\** Macro to get the ignition coil of the cylinder. *\/ */
/*     #define GET_ZKVEK(cyl)          ( cdrv_shared_addWithOverflow( cyl, (uint)0, (uint)ZKANZAHL ) ) */
/* #else */
/*     #error 'igndd: spark coil type is not supported!' */
/* #endif */
LOCAL_INLINE uint8 igndd_get_ZKVEK(uint8 cyl);
/* Return cyl [SY_ZNDAUS=1 or 3] or cyl modulo ZKANAHL [SY_ZNDAUS=2] */
LOCAL_INLINE uint8 igndd_get_ZKVEK(uint8 cyl)
{
    uint8 retval;
    /* IGNORE RULE 2995: logical operation returns true or false depending on SY_ZNDAUS.
       "Always true/false" is deliberately accepted to use compiler optimization to only generate the respective
       code branch. */
    retval = (Epm_numCyl == ZKANZAHL) ?
                (cyl) :
                ((uint8)cdrv_shared_addWithOverflow(cyl, (uint)0, (uint)ZKANZAHL));
    return(retval);
}
/* MISRA RULE 19.7 VIOLATION: intentionally used macro. */
#define GET_ZKVEK(cyl) (igndd_get_ZKVEK((cyl)))



#if (NUMCYLMAX_SY <= 8)
#define     IGNDD_CYLFREEZE     igndd_cylFreeze
#else
#define     IGNDD_CYLFREEZE     igndd_cylFreeze_w
#endif

#if (IGNCL_QAG_SY == 1)          /* 0.75 deg quantisation */
#define     ZWOUTAKTAR              zwoutaktar
#define     ZWCALC2HWE              ZWCALC2HWE075
#define     IGNDD_ZWFREEZE          igndd_zwFreeze
#if(SY_ZNDAUS==3)	/* For Twin spark ignition */
	#define     ZWOUT1_AKTAR             zwout1_aktar
	#define     IGNDD_ZWFREEZE1          igndd_zwFreeze1
#endif
#elif (IGNCL_QAG_SY == 2)        /* 0.10 deg quantisation */
#define     ZWOUTAKTAR              zwoutaktar_w
#define     ZWCALC2HWE              ZWCALC2HWE010
#define     IGNDD_ZWFREEZE          igndd_zwFreeze_w
#if(SY_ZNDAUS==3)	/* For Twin spark ignition */
	#define     ZWOUT1_AKTAR             zwout1_aktar_w
	#define     IGNDD_ZWFREEZE1          igndd_zwFreeze1_w
#endif
#endif



/* ZWCALC-quantisation zwcalcar                                                 */
/*                                                                              */
/* transform 0.75 GradKW to (720 / 2**15) Grad KW increments                     */
/* function resolution wesabr: (6.0 / 8  )  = (6.0/ 2**3)              GradKW    */
/* hwe resolution:             (720 / 2**15) = (6.0/ 2**3) * (15 / 2**9) GradKW    */
/*                                                                              */
/* hwe = func * (6.0/ 2**3) / (720 / 2**15)   = func * 2**9 / 15                   */
#if (EPM_PHIMAX_SY == 0x7fff)
#define ZWCALC075_SHFL_UMQ     9u  /* transformation shift right constant.      */
#elif (EPM_PHIMAX_SY == 0x3fff)
#define ZWCALC075_SHFL_UMQ     8u  /* transformation shift right constant.      */
#else
#error EPM_PHIMAX_SY not supported
#endif
#define ZWCALC075_DIV_UMQ     15u  /* transformation multiplicator constant.    */

/** runtime MACRO to change resolution */
/* MISRA RULE 19.7 VIOLATION: intentionally used macro */
#define ZWCALC2HWE075(zwcalc)   (Mfx_DivShLeft_s32u32u8_s32((zwcalc), ZWCALC075_DIV_UMQ, ZWCALC075_SHFL_UMQ))

/* ZWCALC-quantisation zwoutzyl_w                                               */
/*                                                                              */
/* transform 0.1  GradKW to (720 / 2**15) Grad KW increments                     */
/* function resolution wesabr: (0.1)                                  GradKW    */
/* hwe resolution:             (720 / 2**15)                           GradKW    */
/*                                                                              */
/* factor =  (0.1) / (720 / 2**15)   =  2**10 / 225                               */
#if (EPM_PHIMAX_SY == 0x7fff)
#define ZWCALC010_SHFL_UMQ       10u  /* transformation shift right constant.   */
#elif (EPM_PHIMAX_SY == 0x3fff)
#define ZWCALC010_SHFL_UMQ       9u   /* transformation shift right constant.   */
#else
#error EPM_PHIMAX_SY not supported
#endif
#define ZWCALC010_DIV_UMQ       225u  /* transformation multiplicator constant. */

/** runtime MACRO to change resolution */
/* MISRA RULE 19.7 VIOLATION: intentionally used macro */
#define ZWCALC2HWE010(zwcalc)   (Mfx_DivShLeft_s32u32u8_s32((zwcalc), ZWCALC010_DIV_UMQ, ZWCALC010_SHFL_UMQ))

/** ZUESZ-quantisation szout_w

 resolution change from 1 us to 0.4 us. \n
 resolution %ZUESZ dwell time:  1.0 us/inkr. \n

 runtime MACRO to change microseconds to GT0 ticks */
/* MISRA RULE 19.7 VIOLATION: intentionally used macro */
#define SZOUT2HWE(time)    ( rba_Gtm_TbuTS0Us2Ticks((time)) )

#if (SY_DMDZAG == 0)
/** Ueber diesen define wird angezeigt, ob DMDZAG ueber Zuendung aktiv ist [bool]. */
#define IGNDD_DMDZAG_ACTIVE     0
#else   /* (SY_DMDZAG == 0) */
/** DMDZAG ueber Zuendung aktiv [bool]. */
#define IGNDD_DMDZAG_ACTIVE     (CWDMDZAG == 3)
#endif  /* (SY_DMDZAG == 0) */

/* Macro to indicate 100 percent
 formula used is rel_ub_127p5
 each bit refers to 0.5 percent */
#define IGNDD_100PERC_b127p5    (200)

/* Local RAM-Definitions */
/* Local Module RAM-Definitions (Attribute static) */
/* =============================================== */
/* Definition of variables only local to this module */
/* that is, not to be exported to other modules. */
/* static_volatile_IRAM_8bit */

/* MISRA RULE 19.11 VIOLATION:
 Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNDD_DEBUG)) && IGNDD_DEBUG == 1)
/* test instrumentation */
static volatile bool igndd_testinstr_fadeout_flg;
static volatile bool igndd_testinstr_fadein_flg;
static volatile uint16 igndd_testinstr_fdOutPat;
static bool igndd_testinstr_immAgMtch_flg;
static bool igndd_testinstr_ovlap_flg;
static bool igndd_testinstr_ovlap0c_flg;
static bool igndd_testinstr_ovlap1_flg;
static bool igndd_testinstr_ovlap1c_flg;
#endif

/**
 Synchro counter for delay of ign fade out in post drive (synSwoff).
 */
RAM_SBSS_FAST8( static uint8 ignswofdly );

/**
 Overlap calculated from igndd_Getzzylzuear.
 */
RAM_SBSS_FAST8( static uint8 igndd_ovl_u8 );

/* overlap counter for complementary channels */
RAM_SBSS_FAST8( static uint8 igndd_ovlcmpl_u8 );

/** Zaehler der Anzahl der zzaehl (Zuendungszaehler) Resetierungen.

 \remarks    Der Zuendungszaehler wird, damit fuer das SyncS1 die aktuelle Anzahl von Zuendungen verfuegbar ist in der 10ms Task inkrementiert. Die Resetierung der Zuendungszaehler erfolgt in dem SyncIni-(\ref igndd_Proc_EngReStrt()) und EngReStrt- Process (\ref igndd_Proc_SyncIni()). Da der SyncIni- und EngReStrt-Process eine hoehere Prioritaet als der 10ms-Process (\ref igndd_Proc_10ms()) besitzen, kann die Aktualisierung im 10ms-Process von diesen Processen unterbrochen werden. Ueber diesen Zaehler soll solch eine Unterbrechung erkannt werden.
 */
RAM_SBSS_FAST8( static volatile uint8 igndd_wasZzaehlResetCnt_u8 );

/**
 Array of output ign angles.
 */

#if (IGNCL_QAG_SY == 1)                 /*0,75 Grad Winkelquantisierung*/
RAM_SBSS_FAST8( static sint8 zwoutaktar[NUMCYLMAX_SY] );
RAM_SBSS_FAST8( static sint8 igndd_zwFreeze[NUMCYLMAX_SY] ); /* freezed ignition angles */
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
	RAM_SBSS_FAST8( static sint8 zwout1_aktar[NUMCYLMAX_SY] );
	RAM_SBSS_FAST8( static sint8 igndd_zwFreeze1[NUMCYLMAX_SY] ); /* freezed ignition angles */
	#endif
#elif (IGNCL_QAG_SY == 2)               /*0,10 Grad Winkelquantisierung*/
RAM_SBSS_FAST( static sint16 zwoutaktar_w[NUMCYLMAX_SY] );
RAM_SBSS_FAST( static sint16 igndd_zwFreeze_w[NUMCYLMAX_SY] ); /* freezed ignition angles */
	#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
	RAM_SBSS_FAST( static sint16 zwout1_aktar_w[NUMCYLMAX_SY] );
	RAM_SBSS_FAST( static sint16 igndd_zwFreeze1_w[NUMCYLMAX_SY] ); /* freezed ignition angles */
	#endif
#endif

/** Flagbyte of the freezed cylinders */
#if (NUMCYLMAX_SY <= 8)
RAM_SBSS_FAST8( static uint8 igndd_cylFreeze );
#else
RAM_SBSS_FAST( static uint16 igndd_cylFreeze_w );
#endif

/**
 Current fade out pattern.
 */
RAM_SBSS_FAST( static uint16 igndd_fdOutPattern_u16 );

/**
 Old value of the hardware driver ignition counter.
 */
RAM_SBSS_FAST( static uint8 igndd_oldIgnCntVal_u8 );

/**
 Status RAM cell, which shows the fade out sources that current request an fade out.
 Meaning of the bits is fixed through the enum \ref igndd_fdoutSources_t .
 */
RAM_SBSS_FAST( static uint32 ignFadeStatBits_u32 );

/**
 Flag word which shows the channel activity. If GETBIT( ignactf, chan ) is equal to 0
 the ignition of this channel not active.
 */
RAM_SBSS_FAST( static uint16 ignactf_w );


/**
 Array of fade out patterns sorted by fade out sources from enum \ref igndd_fdoutSources_t \n
 (Array von Fade out Pattern sortiert nach der Quelle anhand dem enum \ref igndd_fdoutSources_t)
 */
RAM_SBSS_FAST( static uint16 igndd_fdPatArray_u16[IGN_FDOUT_EOL] );

static uint16 igndd_minoffti = 5000; /* minimum off-time [timer ticks]:  2000us / 0.4us */

#if (LOKINSTRT_SC > 0)
static boolean igndd_lokinstart_flg;
static uint8 igndd_lokinstrt_errno;
#endif

/* CAVEAT!
   All call tree
   igndd_Proc_SyncSx - igndd_synIgnParamUpdate - igndd_stateIgnParamUpdate - igndd_setIgn - igndd_setIgnData
   must be inlined! Otherwise mcop message replacement will not work, since in pavast all message accesses
   are specified on process igndd_Proc_SyncSx level. */
LOCAL_INLINE sint32 igndd_calcIgnAbsAngl (sint32 absAngle, sint32 relAngle);
LOCAL_INLINE uint16 igndd_getFadeOutPattern (uint16 *fdPatArray_pu16);
LOCAL_INLINE void igndd_resetIgnCnts (void);
LOCAL_INLINE uint8 igndd_setIgn (uint cyl_ui, uint8 ovlctr_u8,
                                 uint16 ignActFlag_u16,
                                 uint16 ignFadeOutFlag_u16,
                                 sint32 *tdcArrP_ps32,
                                 const sint32 offsetTDC_cs32);

LOCAL_INLINE void igndd_setIgnData (uint cyl_ui, sint32 *tdcArrP_ps32,
                                    const sint32 offsetTDC_cs32);
/* MISRA RULE 19.8 VIOLATION - not critical; functinality not affected */
LOCAL_INLINE void igndd_stateIgnParamUpdate (void);
/* MISRA RULE 19.8 VIOLATION - not critical; functinality not affected */
LOCAL_INLINE void igndd_synIgnParamUpdate (void);
/* MISRA RULE 19.8 VIOLATION - not critical; functinality not affected */
LOCAL_INLINE void igndd_synUpdate (void);

/* MISRA RULE 19.11 VIOLATION:
 Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNDD_DEBUG)) && IGNDD_DEBUG == 1)
LOCAL_INLINE void igndd_testinstr_fadeout1 (void);
LOCAL_INLINE void igndd_testinstr_fadeout2 (void);
#endif

/* igndd_calcIgnAbsAngl */
/* ************************************************************** */
/**

 calculate absolut angle

 \param      absAngle    Absolute angle of the TDC [1 angle microtick/inc]
 = [720deg/2**15 /inc]

 \param      relAngle    delta angle refered to TDC, angle before
 TDC is positive [1 angle microtick/inc]
 = [720deg/2**15 /inc]

 \return     absolute angle [1 angle microtick/inc] = [720deg/2**15 /inc]
 */
LOCAL_INLINE sint32 igndd_calcIgnAbsAngl(sint32 absAngle, sint32 relAngle)
{
    return (absAngle - relAngle);
}

/* *************************************************************** */
/* function description is by prototype
 */
void igndd_ChlSetAgFreeze(uint8 chl)
{

    if ( !SrvB_GetBit(IGNDD_CYLFREEZE, chl) )
    {
        IGNDD_ZWFREEZE[chl] = ZWCALCAR[chl]; /* freeze  ignition angle */
		#if(SY_ZNDAUS==3)
		IGNDD_ZWFREEZE1[chl] = ZWCALC1_AR[chl]; /* freeze  ignition angle */
		#endif
        SrvB_SetBit(IGNDD_CYLFREEZE, chl); /* mark cylinder */
    }

}

/* igndd_getFadeOutPattern */
/* ************************************************************** */
/**

 Determine the current fade out pattern.
 The global fade out pattern is computed out of the individual fade
 out patterns, by useing a bitwise logic OR operation.

 \param      *fdPatArray_pu16    pointer to array of fade out patterns \n
 number of elements must be equal to \ref IGN_FDOUT_EOL

 \return     fade out pattern
 */
/* MISRA RULE 16.7 VIOLATION - not critical; functinality not affected */
LOCAL_INLINE uint16 igndd_getFadeOutPattern( uint16 *fdPatArray_pu16 )
{
    uint pattern_ui = 0;

    uint i;
    for (i=0; i<IGN_FDOUT_EOL; i++)
    {
        /* IGNORE RULE 2844: arithmetic oper. on NULL pointer prevented by calling instance never passing
           invalid pointer. */
        pattern_ui = pattern_ui | fdPatArray_pu16[i];
    }
    return( (uint16)pattern_ui );
}



/* ************************************************************** */
/** Reset ignition counters.

 \par used global variables:

 \param[out] igndd_oldIgnCntVal_u8   (global) Old value of the hardware driver ignition counter.

 \param[out] igndd_wasZzaehlResetCnt_u8  (global) Zaehler der Anzahl der zzaehl (Zuendungszaehler) Resetierungen.

 \param[out] zzaehl          (global) Ignition counter 8bit.

 \param[out] zzaehl_w        (global) Ignition counter 16bit.
 */
LOCAL_INLINE void igndd_resetIgnCnts(void)
{
    IGNDD_GET_LOCK;
    igndd_wasZzaehlResetCnt_u8++;
    /* Get current ignition counter value from the hardware driver.  */
    igndd_oldIgnCntVal_u8 = (uint8)IgnH_DrvGetStartDwellCtr();
    ZZAEHL_W = 0;
    ZZAEHL = 0;
    IGNDD_RELEASE_LOCK;
}

/* ************************************************************** */
/**
 Set ignition data if neither a fade out of this cylinder is requested nor
 the ignition of the cylinder is current active.

 \param[in]  cyl_ui          cylinder number to update

 \param[in]  ovlctr_u8       current overlap counter value

 \param[in]  ignActFlag_u32  ignition channel activity flag word

 \param[in]  ignFadeOutFlag_u16  current ignition fade out flag word

 \param[in]  *tdcArrP_ps32   pointer to TDC array. Elements must be
 quantizied with [1 angle microtick/inc]
 = [720deg/2**15 /inc].

 \param[in]  offsetTDC_cs32  [1 angle microtick/inc] = [720deg/2**15 /inc]
 negativ offset to TDC of cylinder - needed
 for phase-sensor limp-home with double
 ignition output with single ignition coils

 \return     new overlap counter value
 */
LOCAL_INLINE uint8 igndd_setIgn( uint cyl_ui, uint8 ovlctr_u8,
                                 uint16 ignActFlag_u16,
                                 uint16 ignFadeOutFlag_u16,
                                 sint32 *tdcArrP_ps32,
                                 const sint32 offsetTDC_cs32)
{
    if ( !SrvB_GetBit( ignFadeOutFlag_u16, cyl_ui ) )
    {
        /* ignition of cylinder is not faded out */

        /* increase overlap counter if ignition is active */
        if ( SrvB_GetBit( ignActFlag_u16, GET_ZKVEK((uint8)cyl_ui) ) )
        {
            ovlctr_u8++;
        }
        else
        {
            /* Update only if there has been or is no channel activity */

            /* update ignition data */
            igndd_setIgnData( cyl_ui, tdcArrP_ps32, offsetTDC_cs32 );

        }
    }
    return (ovlctr_u8);
}

/* ************************************************************** */
/**
 Set ignition data of one channel. \n
 Paramters which will be updated are the maximum ignition angle limit,
 the ignition angle, the dwell time and the data for the resparks
 of the current cylinder number. \n
 With MSI_SC == 1 multispark ignition is activated and IgnH_ChlSetDataMSI() is
 called instead of IgnH_ChlSetData(). The curve igndd_MsiMode2Pt_CUR is used to
 calculate the pause time out of the threshold secondary current
 (igndd_ThresSecCrnt_u8) which is povided by the application software.

 \param[in]  cyl_ui          cylinder number to update

 \param[in]  *tdcArrP_ps32   pointer to TDC array. Elements must be
 quantizied with [1 angle microtick/inc]
 = [720deg/2**15 /inc].

 \param[in]  offsetTDC_cs32  [1 angle microtick/inc] = [720deg/2**15 /inc]
 negativ offset to TDC of cylinder - needed
 for phase-sensor limp-home with double
 ignition output with single ignition coils

 \par used global variables:

 \param[in]  zwcalcar        (global) [0.75deg/inc] ignition angle output array
 refered to TDC, angle before TDC is positive

 \param[in]  szout_w         (global) [1us/inc] dwell time

 \param[in]  offz_w          (global) [1us/inc] Opening time resparks -
 Offenzeit Funkenpakete Funkenbandzuendung

 \param[in]  szfuba_w        (global) [1us/inc] dwell time resparks

 \param[in]  fubaanz         (global) number of resparks

 \param[in]  zwoutaktar      (global) current ignition output

 \param[in]  zwoutaktar_w    current ignition output
 angle - aktuell ausgebener Zuendwinkelarray

 \param[in]  igndd_ActvMSI_b    shows when MSI is active - MSI-Zuendausgabemodus aktiv
 (Um eine MSI - Zuendung d.h. mit einem Folgepuls zu machen muss dies gesetzt sein)

 \param[in]  igndd_SprkBandDur_w    MSI - Sparkbandduration - MSI-Funkenbanddauer

 \param[in]  igndd_MsiMode2Pt_CUR   Conversion MSI mode to pause times - Umrechnung MSI Mode in Pausezeiten

 \param[in]  igndd_ThresSecCrnt_u8    Threshold secondary current for MSI (multispark ignition) - Sekundaerstromschwelle
 (MSI-Zuendung)



 \par used system constants:

 \param[in]  SY_WMIN         (system constant) [0.75deg/inc] latest allowed
 ignition-angle, refered to TDC, angle before
 TDC is positive

 \param[in]  MSI_SC         (system constant) activate multispark ignition

 */
/* MISRA RULE 16.7 VIOLATION - not critical; functinality not affected */
LOCAL_INLINE void igndd_setIgnData( uint cyl_ui, sint32 *tdcArrP_ps32, const sint32 offsetTDC_cs32 )
{
    sint32 absAngletmp_s32;

#if (IGNCL_QAG_SY == 1)               /* 0,75 Grad KW Winkelquantisierung */
    sint8 zwout_tmp;
	#if(SY_ZNDAUS==3)
	sint8 zwout1_tmp;
	#endif
#elif (IGNCL_QAG_SY == 2)             /* 0,10 Grad KW Winkelquantisierung */
    sint16 zwout_tmp;
	#if(SY_ZNDAUS==3)
	sint16 zwout1_tmp;
	#endif
#endif
#if(SY_ZNDAUS==3)
	sint32 absAngle1tmp_s32;
#endif

#if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
	uint16 tmpDwlt = SZOUT_W[(uint8) GET_ZKVEK((uint8)cyl_ui)];
    #if(SY_ZNDAUS==3)
	    uint16 tmpDwlt1 = SZOUT1_W[(uint8) GET_ZKVEK((uint8)cyl_ui)];
    #endif
#else
	uint16 tmpDwlt = SZOUT_W;
    #if(SY_ZNDAUS==3)
        uint16 tmpDwlt1 = SZOUT1_W;
    #endif
#endif


    /* update maximum ignition angle */
    /* MISRA RULE 3.1,12.7, 17.4 VIOLATION - not critical;functinality not affected;
       pointer arithmetics tested for overflows.
       IGNORE RULE 2824: arithmetics on NULL pointer prevented by calling instance. */
    absAngletmp_s32 = igndd_calcIgnAbsAngl( ( *(tdcArrP_ps32 + cyl_ui) - offsetTDC_cs32), (sint32) ZWCALC2HWE075(SY_WMIN) );
    /* MISRA RULE 10.1 VIOLATION - not critical; functinality not affected */
    IgnH_ChlSetIAmax( GET_ZKVEK((uint8)cyl_ui), absAngletmp_s32 );
	#if(SY_ZNDAUS==3)
    /* MISRA RULE 10.1 VIOLATION - not critical; functinality not affected */
	IgnH_ChlSetIAmax( (GET_ZKVEK((uint8)cyl_ui) + Epm_numCyl), absAngletmp_s32 );
	#endif
    /* update ignition angle and dwell time */
    if (SrvB_GetBit(IGNDD_CYLFREEZE, cyl_ui))
    {
        zwout_tmp = IGNDD_ZWFREEZE[cyl_ui]; /* only if cylinder is marked then take the freezed angle */
		#if(SY_ZNDAUS==3)
		zwout1_tmp = IGNDD_ZWFREEZE1[cyl_ui]; /* only if cylinder is marked then take the freezed angle */
		#endif
    }
    else
    {
        zwout_tmp = ZWCALCAR[cyl_ui]; /* assume take the actual angle */
		#if(SY_ZNDAUS==3)
		zwout1_tmp = ZWCALC1_AR[cyl_ui]; /* assume take the actual angle */
		#endif
    }
    /* MISRA RULE 12.7, 17.4 VIOLATION - not critical; functinality not affected;
       pointer arithmetics tested for overflows.
       IGNORE RULE 2824: arithmetics on NULL pointer prevented by calling instance. */
    absAngletmp_s32 = igndd_calcIgnAbsAngl( ( *(tdcArrP_ps32 + cyl_ui) - offsetTDC_cs32), (sint32) ZWCALC2HWE( zwout_tmp ) );
	#if(SY_ZNDAUS==3)
    /* MISRA RULE 12.7, 17.4 VIOLATION - not critical; functinality not affected;
       pointer arithmetics tested for overflows.
       IGNORE RULE 2824: arithmetics on NULL pointer prevented by calling instance. */
	absAngle1tmp_s32 = igndd_calcIgnAbsAngl( ( *(tdcArrP_ps32 + cyl_ui) - offsetTDC_cs32), (sint32) ZWCALC2HWE( zwout1_tmp ) );
	#endif
    /* Daten fuer die Zuendspule dieses Zylinders updaten. */
#if (SY_FFZ > 0)
#if (MSI_SC == 1)
    if(GET_IGNDD_ACTVMSI_B)
    {
        IgnH_ChlSetDataMSI( (uint8) GET_ZKVEK((uint8)cyl_ui), (uint32)absAngletmp_s32, (uint32) SZOUT2HWE( tmpDwlt ),
        (uint32) SZOUT2HWE((uint32)KL_IGNDD_MSIMODE2PT_CUR), (uint32) SZOUT2HWE( IGNDD_SPRKBANDDUR_W ), FUBAANZ, TRUE);
    }
    else
    {
        IgnH_ChlSetDataMSI( (uint8) GET_ZKVEK((uint8)cyl_ui), (uint32)absAngletmp_s32, (uint32) SZOUT2HWE( tmpDwlt ),
                (uint32) SZOUT2HWE( OFFZ_W ), (uint32) SZOUT2HWE( SZFUBA_W ), FUBAANZ, FALSE);
    }
#else
    IgnH_ChlSetData( (uint8) GET_ZKVEK((uint8)cyl_ui), (uint32)absAngletmp_s32, (uint32) SZOUT2HWE( tmpDwlt ),
            (uint32) SZOUT2HWE( OFFZ_W ), (uint32) SZOUT2HWE( SZFUBA_W ), FUBAANZ );
	#if(SY_ZNDAUS==3)
    IgnH_ChlSetData( (uint8) (GET_ZKVEK((uint8)cyl_ui) + Epm_numCyl), (uint32)absAngle1tmp_s32,
            (uint32) SZOUT2HWE( tmpDwlt1 ), (uint32) SZOUT2HWE( OFFZ1_W ), (uint32) SZOUT2HWE( SZFUBA1_W ), FUBAANZ1 );
	#endif
#endif
#else
    IgnH_ChlSetData( (uint8) GET_ZKVEK((uint8)cyl_ui), (uint32)absAngletmp_s32, (uint32) SZOUT2HWE( tmpDwlt ),
            SZOUT2HWE( 0 ), SZOUT2HWE( 0 ), 0u );
	#if(SY_ZNDAUS==3)
    IgnH_ChlSetData( (uint8) (GET_ZKVEK((uint8)cyl_ui) + Epm_numCyl), (uint32)absAngle1tmp_s32,
            (uint32) SZOUT2HWE( tmpDwlt1 ), SZOUT2HWE( 0 ), SZOUT2HWE( 0 ), 0u );
	#endif
#endif

    ZWOUTAKTAR[cyl_ui] = zwout_tmp;
	#if(SY_ZNDAUS==3)
	ZWOUT1_AKTAR[cyl_ui] = zwout1_tmp;
	#endif
}

/* igndd_stateIgnParamUpdate */

/* ************************************************************** */
/**
 Function to update ignition parameters of output channels.
 Offset values, stored in arrays, can be used for asymetrical TDC-values.
 The ignition parameters of the next 2 igniting cylinders will be updated.

 \par        Malfunction Camshaft Sensor
 If Epm_stOpMode is equal to  EPM_MODE_BACKUP_CAS and (SY_DOPZW == 1)
 and (ZKANZAHL == Epm_numCyl) the complementary cylinder is
 also updated.

 \remarks    If DMDZAG is active and \ref ZKANZAHL is smaller/equal than 2, only the next igniting cylinder will be updated, because of TSWR_IGNCLDMDZAG_1.

 \par used global variables:

 \param[in]  zzylzuear       (global) array of cylinder numbers relevant
 to ignition angle calculation in actual
 bisynchro task

 \param[in]  CDRV_TDC_CYL    (global) [1 angle microtick/inc] = [720deg/2**15 /inc]
 TDC positions (master), possible values: [0, 720degcrs[

 \param[in]  CDRV_TDC_S1_CYL (global) [1 angle microtick/inc] = [720deg/2**15 /inc]
 TDC positions slave only, possible
 values: [0, 720degcrs[

 \param[in]  CDRV_DELTA_TDC_CYL  (global) distance beween TDC positions
 (master), possible values: [0, 720degcrs[

 \param[in]  CDRV_DELTA_TDC_S1_CYL   (global) distance beween TDC positions
 slave, possible values: [0, 720degcrs[

 \param[in]  B_masterhw      (global) condition Master-SG corresponding
 with code-pin (plausible)

 \param[in]  igndd_TDCs_acl  (global) [1 angle microtick/inc] = [720deg/2**15 /inc]
 TDC array with absolute angle, possible
 values: [0,368640degcrs[

 \param[in]  B_zesyncen      (global) first injected cylinder is detected


 \param[in]  Epm_stOpMode    (global) operation mode of Epm. If
 Epm_stOpMode is equal to EPM_MODE_BACKUP_CAS
 no camshaft signal is available.

 \param[in]  IGNDD_DMDZAG_ACTIVE \ref IGNDD_DMDZAG_ACTIVE

 \par used system constants:

 \param[in]  SY_2SG        (system constant) number of engine
 control units

 \param[in]  Epm_numCyl        (system constant) number of cylinders

 \param[in]  SY_DOPZW        (system constant) phase-sensor limp-home
 with double ignition output (single ignition coils)
 */
LOCAL_INLINE void igndd_stateIgnParamUpdate( void )
{
    uint i;
    uint cyltmp_ui;
    uint ovl_ui;

    /* For odd cylinder numbers and camshaft backup mode, we need overlap of complementary cylinder. */
    uint ovlcmpl_ui;
    uint cyltmpcmpl_ui;

    sint32 angletmp_s32;
    sint32 tdcAbsAnglel_as32 [NUMCYLMAX_SY]; /*  [1 angle microtick/inc] = [720deg/2**15 /inc] TDC array with
     absolute angle, possible values: [0, 368640degcrs[ */

    const uint16 *tdcArr_pu16; /* pointer to const uint16 (read-only) array */
    const uint16 *deltatdcArr_pu16;

    /* MISRA RULE 19.11 VIOLATION:
     Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNDD_DEBUG)) && IGNDD_DEBUG == 1)
    igndd_testinstr_fadeout1();
#endif
    /* ************************************************************** */
    /* Update tdc array */
    /* calculate TDC-Array in angle clock ticks */

#if (SY_2SG == FALSE)

    tdcArr_pu16 = &CDRV_TDC_CYL[0];

    deltatdcArr_pu16 = &CDRV_DELTA_TDC_CYL [0];

#else
    if (GET_B_MASTERHW)
    {
        tdcArr_pu16 = &CDRV_TDC_CYL[0];

        deltatdcArr_pu16 = &CDRV_DELTA_TDC_CYL[0];
    }
    else
    {
        tdcArr_pu16 = &CDRV_TDC_S1_CYL[0];

        deltatdcArr_pu16 = &CDRV_DELTA_TDC_S1_CYL[0];
    }
#endif

    cyltmp_ui = (uint)ZZYLZUEAR[0];

    IgnH_DrvCheckMOT();

    /* convert angle to absolute microticks [1 angle microtick/inc] = [720deg/2**15 /inc],
       possible value: [0, 368640degcrs[ */
#if (LOKINSTRT_SC > 0)
    if (igndd_lokinstart_flg)
    {
    /* MISRA RULE 17.4 VIOLATION - not critical; functinality not affected;
     pointer arithmetics tested for overflows */
        angletmp_s32 = EpmHCrS_CnvAgCor( (sint32) *(tdcArr_pu16 + cyltmp_ui), (sint32) IGNDD_FUTPASTLIMIT_IA_LOKIN );
    }
    else
#endif
    {
        /* MISRA RULE 17.4 VIOLATION - not critical; functinality not affected;
           pointer arithmetics tested for overflows */
    angletmp_s32 = EpmHCrS_CnvAgCor( (sint32) *(tdcArr_pu16 + cyltmp_ui), (sint32) IGNDD_FUTPASTLIMIT_IA );
    }
    /* calculate next absolute TDC positions, depending on current engine postion */
    tdcAbsAnglel_as32[cyltmp_ui] = angletmp_s32;
    for (i = 1; i < Epm_numCyl; i++)
    {
        cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, 1, Epm_numCyl); /* next cylinder */

        /* MISRA RULE 3.1,12.7, 17.4 VIOLATION - not critical;functinality not affected;
         pointer arithmetics tested for overflows */
        angletmp_s32 = angletmp_s32 + (sint32) *(deltatdcArr_pu16 + cyltmp_ui);

        tdcAbsAnglel_as32[cyltmp_ui] = angletmp_s32;
    }

    ovl_ui = igndd_ovl_u8; /* ini value for overlap out of last call of igndd_Getzzylzuear() */

    /* read out ignition channel activity */
    ignactf_w = (uint16) IgnH_DrvGetActFlag();

    /* ************************************************************** */
    /* Update ignition channels */
    /* IGNORE RULE 2991: expression can become false on SY_DOPZW > 0.
       IGNORE RULE 2995: expression can become true or false.
       "Always true/false" is deliberately accepted to use compiler optimization to only generate respective code. */
    if (((Epm_numCyl & 1) == 0) || (((Epm_numCyl & 1) == 1) && (SY_DOPZW == 0)))
    /* Even cylinder numbers OR [odd cyl. number AND NOT camshaft backup]
       Can update zzylzuear[0] and zzylzuear[1] and for camshaft backup mode
       the respective complementaries for even cyl. numbers, too. */
    {
        /* First parameter set      */
        cyltmp_ui = ZZYLZUEAR[0];

        ovl_ui = igndd_setIgn( cyltmp_ui, (uint8)ovl_ui, ignactf_w,
                igndd_fdOutPattern_u16, &tdcAbsAnglel_as32[0], 0 );

        /* IGNORE RULE 2992: expression can become true on (SY_DOPZW==1) && (SY_ZNDAUS==1).
           "Always true/false" is deliberately accepted to use compiler optimization to only generate respective code.*/
        if ( (SY_DOPZW == 1) && (ZKANZAHL == Epm_numCyl) )
        {
            /* also means even cylinder count */
            /* IGNORE RULE 2880: code is reachable, see above "IGNORE RULE 2992" */
            if (Epm_stOpMode == EPM_MODE_BACKUP_CAS)
            {
                /* camshaft sensor malfunction */

                /* Get complementary cylinder */
                cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, (Epm_numCyl+1)/2, Epm_numCyl );

                ovl_ui = igndd_setIgn( cyltmp_ui, (uint8)ovl_ui, ignactf_w,
                        igndd_fdOutPattern_u16,
                        &tdcAbsAnglel_as32[0],
                        (const sint32)(CDRV_ACT_A720/2) );
            }
        }

        /* second parameter set */
        /* Immer schreiben wenn DMDZAG nicht aktiv ist. Nicht schreiben, wenn DMDZAG aktiv ist und es weniger als 3
         Zuendkreise hat. */
        /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
        if ( (ZKANZAHL > 2) || (!(bool)IGNDD_DMDZAG_ACTIVE) )
        {
            cyltmp_ui = ZZYLZUEAR[1];
            /* MISRA RULE 12.7 VIOLATION - not critical; functinality not affected */
            if ( !GETBIT( igndd_fdOutPattern_u16, cyltmp_ui ) )
            {
                /* increase overlap counter if ignition is active */
                /* MISRA RULE 12.7 VIOLATION - not critical; functinality not affected. */
                if ( GETBIT( ignactf_w, GET_ZKVEK((uint8)cyltmp_ui) ) )
                {
                    ovl_ui++;
                }

                /* update in any case to come back from maximum overlapping */
                igndd_setIgnData( cyltmp_ui, &tdcAbsAnglel_as32[0], 0 );
            }
            /* IGNORE RULE 2992: expression can become true on (SY_DOPZW==1) && (SY_ZNDAUS==1).
               "Always true/false" is deliberately accepted to use compiler optimization to only generate respective
                code. */
            if ( (SY_DOPZW == 1) && (ZKANZAHL == Epm_numCyl) )
            {
                /* IGNORE RULE 2880: code is reachable - see above "IGNORE RULE 2992". */
                if (Epm_stOpMode == EPM_MODE_BACKUP_CAS)
                {
                    /* camshaft sensor malfunction - even and odd cylinder count. */

                    /* Get complementary cylinder */
                    cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, (Epm_numCyl+1)/2, Epm_numCyl );
                    if ( !GETBIT( igndd_fdOutPattern_u16, cyltmp_ui ) )
                    {
                        /* increase overlap counter if ignition is active */
                        if ( GETBIT( ignactf_w, GET_ZKVEK((uint8)cyltmp_ui) ) )
                        {
                            ovl_ui++;
                        }

                        /* update in any case to come back from maximum overlapping */
                        igndd_setIgnData( cyltmp_ui, &tdcAbsAnglel_as32[0],
                                (const sint32)(CDRV_ACT_A720/2) );

                    }
                }
            }
        }
    }

    /* IGNORE RULE 2992: expression can become true on (SY_DOPZW==1).
       "Always true/false" is deliberately accepted to use compiler optimization to only generate respective code. */
    if (((Epm_numCyl & 1) == 1) && (SY_DOPZW == 1))
    /* Odd cylinder numbers AND camshaft backup mode.
     Can update zzylzuear[0] and zzylzuear[1]; in camshaft backup take care of next complementary's
     overlap, too! Also, for 3 cyl. take care to trigger no more than 3 or 2 channels, respectively,
     because otherwise events already set up could be overwritten. */
    {
        /* First parameter set */
        /* IGNORE RULE 2880: code is reachable - see above "IGNORE RULE 2992". */
        cyltmp_ui = ZZYLZUEAR[0];

        ovl_ui = igndd_setIgn( cyltmp_ui, (uint8)ovl_ui, ignactf_w,
                igndd_fdOutPattern_u16, &tdcAbsAnglel_as32[0], 0 );

        if (Epm_stOpMode == EPM_MODE_BACKUP_CAS)
        {
            /* camshaft sensor malfunction. */

            /* search next free complementary cylinder; start at:
             (zzylzuear[0] - igndd_ovl_u8) + (Epm_numCyl+1)/2; always Epm_numCyl > 2 */
            cyltmp_ui = cdrv_shared_subWithOverflow( cyltmp_ui, igndd_ovl_u8, Epm_numCyl );
            cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, (Epm_numCyl+1)/2, Epm_numCyl );
            /* this is borrowed from igndd_Getzzylzuear */
            ovlcmpl_ui = 0u;
			#if(SY_ZNDAUS==3)	/*For Twin spark ignition: untested code*/
			while ( ( (IgnH_ChlIsCycleActive((uint8) cyltmp_ui) || IgnH_ChlIsCycleActive((uint8) cyltmp_ui + Epm_numCyl)) || SrvB_GetBit(igndd_fdOutPattern_u16, cyltmp_ui) )
                    && (ovlcmpl_ui < ((uint)OVLLIM - 1u)) ) /* OVLLIM = (ZKANZAHL - 1) */
			#else
            while ( ( IgnH_ChlIsCycleActive((uint8) cyltmp_ui) || SrvB_GetBit(igndd_fdOutPattern_u16, cyltmp_ui) )
                    && (ovlcmpl_ui < ((uint)OVLLIM - 1u)) ) /* OVLLIM = (ZKANZAHL - 1) */
			#endif
            {
                cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, 1u, Epm_numCyl );
                ovlcmpl_ui++;
            }
            igndd_ovlcmpl_u8 = (uint8) ovlcmpl_ui;
            cyltmpcmpl_ui = cyltmp_ui;
            if (Epm_numCyl > 3)
            {
                if ((cyltmp_ui != ZZYLZUEAR[0]) && (cyltmp_ui != ZZYLZUEAR[1]))
                {
                    ovlcmpl_ui = igndd_setIgn( cyltmp_ui, (uint8)ovlcmpl_ui, ignactf_w,
                            igndd_fdOutPattern_u16,
                            &tdcAbsAnglel_as32[0],
                            (const sint32)(CDRV_ACT_A720/2) );
                }
            }
            else
            {
                ovlcmpl_ui = igndd_setIgn( cyltmp_ui, (uint8)ovlcmpl_ui, ignactf_w,
                        igndd_fdOutPattern_u16,
                        &tdcAbsAnglel_as32[0],
                        (const sint32)(CDRV_ACT_A720/2) );
            }
        }

        /* second parameter set */
        if (Epm_stOpMode == EPM_MODE_BACKUP_CAS)
        {
            /* Write only, if DMDZAG is not active! */
            if ((Epm_numCyl > 3) || (igndd_ovl_u8 == 0))
            {
                if (!(bool)IGNDD_DMDZAG_ACTIVE)
                {
                    cyltmp_ui = ZZYLZUEAR[1];

                    if ( !SrvB_GetBit( igndd_fdOutPattern_u16, cyltmp_ui ) )
                    {
                        /* ignition of cylinder is not faded out */

                        /* increase overlap counter if ignition is active */
                        if ( SrvB_GetBit( ignactf_w, GET_ZKVEK((uint8)cyltmp_ui) ) )
                        {
                            ovl_ui++;
                        }
                        /* Update always to revert from maximum overlap [cannot use igndd_setIgn here!] */
                        igndd_setIgnData( cyltmp_ui, &tdcAbsAnglel_as32[0], 0 );
                    }

                    if (Epm_numCyl > 3)
                    {
                        /* If we have only 3 cyl., only 3 channels can be updated at a time. Otherwise the
                           4th would overwrite the 1st! */

                        /* camshaft sensor malfunction - even and odd cylinder count. */

                        /* Get next complementary cylinder */
                        cyltmp_ui = cdrv_shared_addWithOverflow( cyltmpcmpl_ui, 1u, Epm_numCyl );
                        if ((cyltmp_ui != ZZYLZUEAR[0]) && (cyltmp_ui != ZZYLZUEAR[1]))
                        {
                            if ( !SrvB_GetBit( igndd_fdOutPattern_u16, cyltmp_ui ) )
                            {
                                /* ignition of cylinder is not faded out */

                                /* increase overlap counter if ignition is active */
                                if ( SrvB_GetBit( ignactf_w, GET_ZKVEK((uint8)cyltmp_ui) ) )
                                {
                                    ovlcmpl_ui++;
                                }
                                /* Update always to revert from maximum overlap [cannot use igndd_setIgn here!] */
                                igndd_setIgnData( cyltmp_ui, &tdcAbsAnglel_as32[0], (const sint32)(CDRV_ACT_A720/2) );
                            }
                        }
                    }
                }
            }
        }
        else /* (Epm_stOpMode != EPM_MODE_BACKUP_CAS) */
        {
            if ((Epm_numCyl > 2) || (!(bool)IGNDD_DMDZAG_ACTIVE))
            {
                cyltmp_ui = ZZYLZUEAR[1];

                if ( !SrvB_GetBit( igndd_fdOutPattern_u16, cyltmp_ui ) )
                {
                    /* ignition of cylinder is not faded out */

                    /* increase overlap counter if ignition is active */
                    if ( SrvB_GetBit( ignactf_w, GET_ZKVEK((uint8)cyltmp_ui) ) )
                    {
                        ovl_ui++;
                    }
                    /* Update always to revert from maximum overlap [cannot use igndd_setIgn here!] */
                    igndd_setIgnData( cyltmp_ui, &tdcAbsAnglel_as32[0], 0 );
                }
            }
        }
    } /* ((Epm_numCyl & 1) && (SY_DOPZW == 1)) */

    OVLCTR = (uint8)ovl_ui;

    /* MISRA RULE 19.11 VIOLATION:
     Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNDD_DEBUG)) && IGNDD_DEBUG == 1)
    igndd_testinstr_fadeout2();
#endif
}

/* ************************************************************** */
/**
 This program part should be run in syns-task. In a single syncro
 system this part is executed before \ref igndd_synUpdate is called.

 */
LOCAL_INLINE void igndd_synIgnParamUpdate( void )
{
    bool bDoAgain_b;
    do
    {
        igndd_states_t state = igndd_getState();
        bDoAgain_b = FALSE;
        switch ( state )
        {
            /* MISRA RULE 15.3 VIOLATION - not critical; functinality not affected */
            default:
            /* error setzen, dieser state sollte nicht vorkommen */
            /* go on with following state */

            case IGNDD_STATE_SyncIni:
            {
#if (SY_KT > 0)
                if (KT_TRUE)
                {
                    if ( (SyC_stSub == SYC_DRIVE) && (COND_SYNCHRO_TRUE) )
                    {
                        igndd_setState( IGNDD_STATE_TEST_RUNNING );
                        igndd_fadeInIgn (IGN_FDOUT_IGNSTRT);
                        bDoAgain_b = TRUE;
                    }
                }
                else
                {
#if (DRCTSTRT_SY == 2)
                    if (GET_B_EWDIRST) /* direct start, so do not wait for frstinjcyl */
                    {
                        igndd_setState( IGNDD_STATE_WAIT4SYN );
                        bDoAgain_b = TRUE;
                    }
                    else /* normal start, so wait for frstinjcyl */
                    {
                        if ( ZZYLZUEAR[0] == FIRST_INJ_CYL )
                        {
                            igndd_setState( IGNDD_STATE_WAIT4SYN );
                            bDoAgain_b = TRUE;
                        }
                    }
#else /* DRCTSTRT_SY < 2*/
                    if ( ZZYLZUEAR[0] == FIRST_INJ_CYL )
                    {
                        /* first injected cylinder detected */
                        igndd_setState( IGNDD_STATE_WAIT4SYN );
                        bDoAgain_b = TRUE;
                    }
#endif /* DRCTSTRT_SY */
                }
#else /* SY_KT == 0 */
#if (DRCTSTRT_SY == 2)
                if (GET_B_EWDIRST) /* direct start, so do not wait for frstinjcyl */
                {
                    igndd_setState( IGNDD_STATE_WAIT4SYN );
                    bDoAgain_b = TRUE;
                }
                else /* normal start, so wait for frstinjcyl */
                {
                    if ( ZZYLZUEAR[0] == FIRST_INJ_CYL )
                    {
                        igndd_setState( IGNDD_STATE_WAIT4SYN );
                        bDoAgain_b = TRUE;
                    }
                }
#else /* DRCTSTRT_SY < 2*/
                if ( ZZYLZUEAR[0] == FIRST_INJ_CYL )
                {
                    /* first injected cylinder detected */
                    igndd_setState( IGNDD_STATE_WAIT4SYN );
                    bDoAgain_b = TRUE;
                }
#endif /* DRCTSTRT_SY */
#endif /* SY_KT */
            }
            break;

            case IGNDD_STATE_WAIT4SYN:
            if ( (SyC_stSub == SYC_DRIVE) && COND_SYNCHRO_TRUE )
            {
                /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
                if (CWZUEAB != CW_XPROG)
                {
                    /* ignition and injection synchronized */
#if (DRCTSTRT_SY == 2)
                    igndd_setState(IGNDD_STATE_MIXED);
#else /* DRCTSTRT_SY < 2 */
                    igndd_setState(IGNDD_STATE_RUNNING);
#endif /* DRCTSTRT_SY */
                    igndd_fadeInIgn (IGN_FDOUT_IGNSTRT);
                    B_ZESYNC = TRUE; /* bit is used by ASW */
                    bDoAgain_b = TRUE;
                }
                else
                {
                    igndd_setState(IGNDD_STATE_XPROG);
                }
            }
            break;

#if (DRCTSTRT_SY == 2)
            case IGNDD_STATE_MIXED:
            {
                /* bring channels where angle based ignitions are setup into NORMAL Mode */
                /* size of zzylzuear = 2 */
                uint8 i;
                for (i=0; i<2; i++)
                {
                    uint8 chl;
                    chl = GET_ZKVEK(ZZYLZUEAR[i]);
                    if ( (IgnH_ChlGetMode(chl) != IGNH_DRV_NORMAL) )
                    {
                        /* MISRA RULE 16.10 VIOLATION: return value not important */
                        IgnH_ChlSetMode(chl, IGNH_DRV_NORMAL);
                    }
                }
                /* state new parametrs */
                igndd_stateIgnParamUpdate();

                /* when all channels of IgnH are in NORMAL Mode goto state RUNNING */
                {
                    bool normal = TRUE;
                    uint8 chl;
                    for (chl=0; chl < ZKANZAHL; chl++)
                    {
                        if (IgnH_ChlGetMode(chl) != IGNH_DRV_NORMAL)
                        {
                            normal = FALSE;
                            break;
                        }
                    }
                    if (normal)
                    {
                        /* all channels in Normal mode so goto state RUNNING */
                        igndd_setState(IGNDD_STATE_RUNNING);
                    }
                }
                break;
            }
#endif /* DRCTSTRT_SY */

            case IGNDD_STATE_RUNNING:
            igndd_stateIgnParamUpdate();
            /* Transition to IGNDD_STATE_SWOFF --> igndd_synUpdate(..) */
            break;

            case IGNDD_STATE_SWOFF:
            /* ignition fade out through switch off */
            /* Es werden keine Zuendungen mehr angefordert, dies auch in der Ausblendmaske
             anzeigen. */
            if ( SyC_stSub == SYC_DRIVE )
            {
                igndd_fadeInIgn(IGN_FDOUT_POSTDRV);
                state = IGNDD_STATE_RUNNING;
                igndd_setState(state);
                bDoAgain_b = TRUE;
            }
            break;

            case IGNDD_STATE_XPROG:
            /* x PST for factory, do nothing */
            break;

#if (SY_KT > 0)
            case IGNDD_STATE_TEST_RUNNING:
            /* test if engine cold test and angle synchronous test */
            if (KT_TRUE && KT_ANG_TRUE)
            {
                /* fade in angle-synchronous test */
                igndd_fadeInIgn(IGN_FDOUT_KT);
            }
            else
            {
                /* fade-out angle synchronous test */
                igndd_fadeOutIgn(IGN_FDOUT_KT);
            }
            igndd_stateIgnParamUpdate();
            break;

            case IGNDD_STATE_TEST_DIRECT:
            /* do nothing DIRECT mode is not aborted despite syncro */
            break;
#endif
        }
    }while ( bDoAgain_b );
}

/* igndd_synUpdate */
/* ************************************************************** */
/**

 Function for synchro task. \n
 Switch off ignitions in post drive, request fade out/in for DMD misfire
 generation, update ignition counter and update current ignition output
 value RAM cell for application software.

 That residual fuel will be ignited each cylinder will be ignited for one
 additional cycle in post drive.

 Check if DMDZAG requests an ignition fade out (TSWR_IGNCLDMDZAG_1). DMDZAG requests the fade out of a ignition in the synchro after the ignition TDC, i. e. fade out request of ignition 0 is at Epm_ctCyl == (0+1)

 \par used global variables:

 \param[in]  SyC_stSub       (global) system state

 \param[in]  ignswofdly      (global) synchro counter for delay of
 ign fade out in post drive

 \param[in]  ignFadeStatBits_u32   (global) flagword for stimulated ignition misfires

 \param[in]  Epm_ctCyl       (global) Actual TDC counter. Its counting ever
 from zero to Epm_numCyl

 \param[in]  SY_DMDZAG       (system constant) misfire stimulator
 via ignition fade out

 \param[in]  zwoutaktar      (global) array of output
 ign angles

 \param[in]  zwoutaktar_w    array of output
 ign angles

 \param[out] zwoutakt        (global) ignition angle
 output value: real angle in actual
 ignition segment

 \param[out] zwoutakt_w      ignition angle
 output value: real angle in actual
 ignition segment
 */
LOCAL_INLINE void igndd_synUpdate( void )
{
#if (SY_DMDZAG > 0)
    uint lastCtCylVal_ui;
#endif

    /* Post Drive Activities */
    /* MISRA RULE 12.4 VIOLATION - not critical; functinality not affected */
    if ( (SyC_stSub == SYC_POSTDRIVE) && (igndd_getState() == IGNDD_STATE_RUNNING) )
    {
        /* Post Drive Activities */
        if (ignswofdly >= IGNDD_SYNSWOFF_DELAY)
        {
            /* fade out ignition in postdrive mode */

            igndd_fadeOutIgn (IGN_FDOUT_POSTDRV);
            igndd_setState( IGNDD_STATE_SWOFF );
        }
        else
        {
            /* post drive ign fade out delay */
            ignswofdly++;
        }
    }
    else
    {
        /* post drive ign fade out delay */
        ignswofdly = 0;
    }

    /* Interface for %DMDZAG */
#if (SY_DMDZAG > 0)
    lastCtCylVal_ui = cdrv_shared_addWithOverflow( Epm_ctCyl, (uint)(Epm_numCyl-1), (uint)Epm_numCyl );
    if ( SrvB_GetBit(FLGSTIGN_W, lastCtCylVal_ui) )
    {
        /* fade out request for channel lastCtCylVal_ui   */

        igndd_fadeOutIgnPattern ( IGN_FDOUT_DMDZAG, (uint16)(1<<lastCtCylVal_ui) );
    }
    else
    {
        if (igndd_testFadeOutSrc(IGN_FDOUT_DMDZAG))
        {
            igndd_fadeInIgnPattern( IGN_FDOUT_DMDZAG, (uint16)(1<<lastCtCylVal_ui ) );
        }
    }
#endif
    ZWOUTAKT = ZWOUTAKTAR[Epm_ctCyl];
	#if(SY_ZNDAUS==3)
	ZWOUT1_AKT = ZWOUT1_AKTAR[Epm_ctCyl];
	#endif
    SrvB_ClrBit(IGNDD_CYLFREEZE, Epm_ctCyl); /* clear the marker at the proper cylinder TDC */
}

/** @} */
/* end of private functions ******************************* */

/* igndd_fadeInIgnPattern */

/* ************************************************************** */
/* function documentation is in header file
 */
void igndd_fadeInIgnPattern (igndd_fdoutSources_t fdOutRequest, uint16 fdOutPattern)
{
    if (fdOutRequest < (uint8)IGN_FDOUT_EOL)
    {
        /* MISRA RULE 12.7 VIOLATION - not critical; functinality not affected */
        /* get lock; read/modify/write access - API can be called anytimw/anywhere */
        IGNDD_GET_LOCK;
        igndd_fdPatArray_u16 [fdOutRequest] &= ~fdOutPattern;

        /* determine the current fade out pattern */
        igndd_fdOutPattern_u16 = igndd_getFadeOutPattern( &igndd_fdPatArray_u16[0] );

        /* clear fade out source from status RAM cell (ignFadeStatBits_u32) */
        if (igndd_fdPatArray_u16 [fdOutRequest] == 0)
        {
            /* MISRA RULE 21.1 VIOLATION - not critical; functinality not affected */
            SrvB_ClrBit( ignFadeStatBits_u32, (uint16)fdOutRequest );
        }
        /* release lock */
        IGNDD_RELEASE_LOCK;
    }
    else
    {
        /* FDOUT-ID out of range. */
    }
}

/* igndd_fadeOutIgnPattern */

/* ************************************************************** */
/* function documentation is in header file
 */
void igndd_fadeOutIgnPattern (igndd_fdoutSources_t fdOutRequest, uint16 fdOutPattern)
{
    if (fdOutRequest < (uint8)IGN_FDOUT_EOL)
    {
        /* get lock; read/modify/write access - API can be called anytimw/anywhere */
        IGNDD_GET_LOCK;
        /* valid fade out ID */
        igndd_fdPatArray_u16 [fdOutRequest] |= fdOutPattern;

        /* determine the current fade out pattern */
        igndd_fdOutPattern_u16 = igndd_getFadeOutPattern( &igndd_fdPatArray_u16[0] );

        /* save fade out source to status RAM cell (ignFadeStatBits_u32) */
        if (igndd_fdPatArray_u16 [fdOutRequest] != 0)
        {
            SrvB_SetBit( ignFadeStatBits_u32, (uint16)fdOutRequest );
        }
        IGNDD_RELEASE_LOCK;
        /* release lock */
    }
    else
    {
        /* FDOUT-ID out of range. */
    }
}

/* *************************************************************** */
/* function description is by prototype
 This function is no more inline to avoid missing system constants
 references [in ZKANZAHL] for calling functions
 */
void igndd_fadeOutImmediate(void)
{
    int i;
    for (i=0; i<(int)(ZKANZAHL); i++)
    {
        IgnH_ChlStopImm( (uint8)i );
		#if(SY_ZNDAUS==3)	/*twin spark*/
		IgnH_ChlStopImm( (uint8)(i+Epm_numCyl) );
		#endif

    }
}

/* igndd_Getzzylzuear */

/* ************************************************************** */
/* function documentation is in header file
 */
uint8 igndd_Getzzylzuear(uint8 cyl_u8, uint8 cylar_au8[2])
{
    uint cyltmp_ui;
    uint chltmp_ui;
    uint ovl_ui;
    uint ovlLim_ui;

#if (LOKINSTRT_SC > 0)
    {
        /* For low kinetic start:
           EngStrt_stIrrCylIgn[] provides the cylinder information which has to be ignited for fast start.
           If EngStrt_stIrrCylIgn[] contains values then overwrite the calculated current and next cylinder
           numbers with irregular cylinder numbers. */
        uint8 i;
        uint8 rotleft = 0;
        uint8 shright = 0;
        uint8 mask;
        uint8 igndd_irrcyl;
        uint8 igndd_stIrrCylIgn = 0;           /* local copy of interface array as bit pattern */
        uint8 igndd_stIrrCylIgn1;
        uint8 sum_stIrrCyl = 0;

        for (i=0; i < Epm_numCyl; i++)
        {
            sum_stIrrCyl += EngStrt_stIrrCylIgn[i];
            Bfx_PutBit_u8u8u8(&igndd_stIrrCylIgn, i, EngStrt_stIrrCylIgn[i]);
        }

        /* Now, sum_stIrrCyl indicates, how many irregular cylinders are requested */
        if (sum_stIrrCyl == 0)
        {
            /* EngStrt_stIrrCylIgn was empty; no lokin start. */
            igndd_lokinstart_flg = FALSE;
        }
        else
        {
            igndd_lokinstart_flg = TRUE;

            igndd_irrcyl = MAXUINT8;

            /* add the regular cylinder ... */
            Bfx_PutBit_u8u8u8(&igndd_stIrrCylIgn, cyl_u8, 1u);
            /* Now, all requested cylinder numbers are marked in igndd_stIrrCylIgn. */

            /* Infer the earliest cylinder to be set up w/o knowing current angle position:
               We assume that the group of cylinders requested is always a contiguous block
               within cyl. 0 ... cyl. Epm_numCyl-1 [maximum 7, i.e. 8 cylinders].
               Then, if the block is a connected subset within [0, Epm_mumCyl-1], the numerically
               lowest cyl. number is considered the earliest. If the block is a non connected subset
               within [0, Epm_mumCyl-1], e.g. cylinders {7, 6, 0}, the numerically lowest cyl. number
               of the upper part of the block is considered the earliest. */
            igndd_stIrrCylIgn1 = igndd_stIrrCylIgn;
            rotleft= 0;
            mask = 1u << (Epm_numCyl-1u);
            /* Non connected subset: Check for and if yes, rotate the pattern left until a connected block
               of rightmost bits results. Earliest cyl. is Epm_numCyl - <space of rotations>. */
            while (((igndd_stIrrCylIgn1 & mask) == mask) && ((igndd_stIrrCylIgn1 & 0x01) == 0x01))
            {
                /* rotate left by 1 around Epm_numCyl bits */
                igndd_stIrrCylIgn1 = ((igndd_stIrrCylIgn1 << 1u) | 1u) & ((1u << Epm_numCyl) - 1u);
                rotleft++;
#if 0 /*(defined(MDG1_SYNOPSYS))*/
                TspiHostPrintString("### igndd_stIrrCylIgn1 = 0x%x\n", igndd_stIrrCylIgn1);
                TspiHostPrintString("### rotleft = 0x%x  \n", rotleft);
#endif
            }
            /* Now, igndd_stIrrCylIgn1 holds a contiguous block of rightmost 1 bits.
               rotleft is the number of rotations w.r.t. Epm_numCyl. */

            /* Connected subset: Check for and if yes, shift the pattern right until a connected block
               of rightmost bits results. Earliest cyl. is Epm_numCyl - <space of shift>. */
            if (rotleft == 0)
            {
                igndd_stIrrCylIgn1 = igndd_stIrrCylIgn;
                /* this loop to find rightmost 1 bit */
                shright = 0;
                while ((igndd_stIrrCylIgn1 & 1u) == 0)
                {
                    igndd_stIrrCylIgn1 = igndd_stIrrCylIgn1 >> 1u;
                    shright++;
#if 0 /*(defined(MDG1_SYNOPSYS))*/
                    TspiHostPrintString("### igndd_stIrrCylIgn1 = 0x%x\n", igndd_stIrrCylIgn1);
                    TspiHostPrintString("### shright = 0x%x  \n", shright);
#endif
                }
            }
            /* Now, igndd_stIrrCylIgn1 holds a contiguous block of rightmost 1 bits.
               rotleft is the number of rotations w.r.t. Epm_numCyl.
               shright is the number of shifts. */

            if (rotleft == 0)
            {
                igndd_irrcyl = shright;
            }
            else
            {
                igndd_irrcyl = Epm_numCyl - rotleft;
            }

            if (igndd_irrcyl < MAXUINT8)
            {
                cyl_u8 = igndd_irrcyl;
            }
            else
            {
                igndd_lokinstrt_errno = 1u;
            }
        }

#if 0 /*(defined(MDG1_SYNOPSYS))*/
        TspiHostPrintString("### igndd_stIrrCylIgn = 0x%x   igndd_stIrrCylIgn1 = 0x%x\n", igndd_stIrrCylIgn,
                             igndd_stIrrCylIgn1);
        TspiHostPrintString("### rotleft = 0x%x   shright = 0x%x \n", rotleft, shright);
        TspiHostPrintString("### igndd_irrcyl = %u \n", igndd_irrcyl);
#endif
    }
#endif
    /* end of low kinetic start */
    cyltmp_ui = cyl_u8;

    chltmp_ui = cyl_u8;

    /* Wird eine Doppelfunkenzuendspule verwendet, und ein Zylinder der oberen Haelfte soll auf Aktivitaet hin
     untersucht werden, so wird der zugehoerige Zylinder der unteren Haelfte untersucht, der an der gleichen
     Zuendspule angeschlossen ist.*/
    /* IGNORE RULE 2991: Expression can become true or false depending on SY_ZNDAUS.
       "Always true/false" is deliberately accepted to use compiler optimization to only generate respective code.*/
    if (ZKANZAHL == (Epm_numCyl/2))
    {
        /* IGNORE RULE 2991: depending on ZKANZAHL == Epm_numCyl checker tool infers Epm_numCyl == 0 (no warning.
           on above "if (ZKANZAHL == Epm_numCyl/2)". Since cyl_u8 is unsigned, below logical expression is considered
           alway true. That is wrong, because ZKANZAHL can be Epm_numCyl or Epm_numCyl/2 depending on SY_ZNDAUS.
           Epm_numCyl == 0 can only occur by wrong calibration or post build configuration.
           IGNORE RULE 2995: see above.
           "Always true/false" is deliberately accepted to use compiler optimization to only generate respective code.*/
        if (cyl_u8 >= (uint8)(ZKANZAHL))
        {
            /* emulate single spark to overlap check */
            chltmp_ui -= ZKANZAHL;
        }
    }

    /* Maximum Overlap is limited to OVLLIM = ZKANZAHL-1.            */
    /* Because of updating two parameter sets, ovl_ui is limited        */
    /* to OVLLIM-1. Thus the update of a running channel is avoided. */

    ovl_ui = 0;

    /* Wenn ein Zylinder ausgeblendet werden soll, fordert DMDZAG dies im Synchro nach dem Zuend-OT an.
     Es muss sichergestellt sein, dass dann die naechste Zuendung auf diesem Zylinder unterdrueckt wird
     (TSWR_IGNCLDMDZAG_1).
     Deshalb wird bei aktivierter DMDZAG ueber Zuendung der maximale erlaubte Overlap um 1 reduziert.
     Ausgeblendete Zylinder werden wie aktive Zylinder behandelt. */
    /* IGNORE RULE 2897: depending on ZKANZAHL == Epm_numCyl checker tool infers Epm_numCyl == 0 from above
       "if (ZKANZAHL == Epm_numCyl/2)". Since OVLLIM == Epm_numCyl, this results in assumption of negative value
       assigned to unsigned variable.
       This inference is wrong: see reasoning above. */
    ovlLim_ui = (uint)OVLLIM - 1; /* max. zulaessiger Ueberlab. */
    /* IGNORE RULE 2995: conditional (ZKANZAHL == Epm_numCyl) can be true or false depending on SY_ZNDAUS. */
    if ( (ZKANZAHL > 2) && (ZKANZAHL == Epm_numCyl) )
    {
        /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
        if ( (bool)IGNDD_DMDZAG_ACTIVE )
        {
            /* Wenn DMDZAG ueber Zuendung aktiv ist und es mehr als 2 Zuendkreise hat, den max. zulaessiger Ueberlab reduzieren. Wenn es nur 2 Zuendkreise hat und DMDZAG ueber Zuendung aktiv ist wird nur 1 Zuendkreis aktualisiert.  */
            ovlLim_ui--;
        }
    }

    if ( igndd_state == IGNDD_STATE_RUNNING )
    {
        /* Diesen Block nur im Zustand IGNDD_STATE_RUNNING ausfuehren. In den anderen Zustaenden ist die Ausblendmaske gesetzt, dadurch wird nicht der Zylinder dessen ZOT in unmittelbarer naehe ist als aufsetzbar zurueckgemeldet. Ausgeblendete Zylinder werden wie aktive Zylinder behandelt. */
		#if(SY_ZNDAUS==3)	/*For Twin spark ignition*/
		while ( ( IgnH_ChlIsCycleActive((uint8)chltmp_ui) || IgnH_ChlIsCycleActive((uint8)chltmp_ui + Epm_numCyl) || SrvB_GetBit(igndd_fdOutPattern_u16, cyltmp_ui) ) && (ovl_ui < ovlLim_ui) )
		#else
        while ( ( IgnH_ChlIsCycleActive((uint8)chltmp_ui) || SrvB_GetBit(igndd_fdOutPattern_u16, cyltmp_ui) ) && (ovl_ui < ovlLim_ui) )
		#endif
        {
            /* tested channel is active */

            /* goto next channel        */
            chltmp_ui = cdrv_shared_addWithOverflow( chltmp_ui, 1, ZKANZAHL ); /* next channel         */
            cyltmp_ui = cdrv_shared_addWithOverflow( cyltmp_ui, 1, Epm_numCyl ); /* next cylinder        */

            ovl_ui++; /* incr. ovl_ui counter */
        }
    }
    /* tested channel not active or */
    /* ovl_ui limitation reached.      */

    /* for OVL X update   */
    /* IGNORE RULE 2824: NULL pointer dereference prevented by calling instance. */
    cylar_au8[0] = (uint8)cyltmp_ui;

    /* for OVL x+1 update */
    cylar_au8[1] = (uint8)cdrv_shared_addWithOverflow( cyltmp_ui, 1, Epm_numCyl ); /* next cylinder        */

    igndd_ovl_u8 = (uint8)ovl_ui;
    return (uint8)ovl_ui;
}

#if ( ((IGNDD_CONF_ENABLE_TEST_FUNC == TRUE) || (SY_KT > 0)) && (MSI_SC == 0) )
/* *************************************************************** */
/* function description is by prototype
 */
/* IGNORE RULE 2889: Intentionally use multiple return paths. */
igndd_testStatus_t igndd_Test(uint16 cyl_u16, uint32 tDwell_u32, uint32 tPeriod_u32, uint16 numPulses_u16)
{
    uint i_ui;
    igndd_states_t state;

#if (SY_KT > 0)
    state = igndd_getState();
    /* igndd_test() call is only allowed in states SynIni, TEST_RUNNING and TEST_DIRECT.
     * In TEST_DIRECT HW must not be set into DIRECT Mode because it is already there. */
    if ((state != IGNDD_STATE_TEST_DIRECT))
    {
        if ( ((state == IGNDD_STATE_SyncIni) || (state == IGNDD_STATE_TEST_RUNNING))
                && KT_TRUE )
        {
            /* bring IgnH to Direct Mode */
            /* MISRA RULE 16.10 VIOLATION - Return value intenionally not used. */
            IgnH_DrvSetMode( IGNH_DRV_STOPPED );
            IgnH_Proc_Ini();
            for (i_ui=0; i_ui<ZKANZAHL; i_ui++)
            {
                /* MISRA RULE 16.10 VIOLATION - Return value intenionally not used. */
                IgnH_ChlSetMode( (uint8)i_ui, IGNH_DRV_DIRECT );
            }
            igndd_setState(IGNDD_STATE_TEST_DIRECT);
        }
        else /* igndd_Test() is called from a state where this is not allowed */
        {
            /* Driver is not ready. Leave function with IGN_ALREADY_RUNNING so that
             ** caller tries it again later. */
            return IGN_ALREADY_RUNNING;
        }
    }

#else /* SY_KT == 0 */
    /* Check if engine is turning. */
    if (Epm_nEng > 0)
    {
        return IGN_N_ENG_GT_0;
    }

    /* Check if the hardware driver is in direct mode.
     ** -
     ** Checken ob der Hardwaretreiber im direkt Modus ist. */
    state = igndd_getState();
    if ( (state != IGNDD_STATE_INI) )
    {
        /* Check if state equal to IGNDD_STATE_SyncIni to go for sure
         ** that driver is ready for ignition requests.
         ** -
         ** Abpruefung state gleich IGNDD_STATE_SyncIni ist vorhanden,
         ** falls das Tester Modul schon in der ini Test Zuendungen angefordert
         ** versuchen wuerde. */
        if ( state != IGNDD_STATE_DIRECT )
        {
            for (i_ui=0; i_ui<ZKANZAHL; i_ui++)
            {
                /* MISRA RULE 16.10 VIOLATION - not critical; functinality not affected */
                IgnH_ChlSetMode( (uint8)i_ui, IGNH_DRV_DIRECT );
            }
            /* Now the hardware driver is in direct mode.
             ** -
             ** Nun ist der Hardwaretreiber im Direct Mode */
            igndd_setState(IGNDD_STATE_DIRECT);
        }
    }
    else
    {
        /* Driver is not ready. Leave function with IGN_ALREADY_RUNNING so that
         ** the caller tries it later again.
         ** -
         ** Sollte nicht vorkommen, Aktor test ist vermutlich schon in der
         ** Initialiserung aufgerufen worden. Funktion mit already running verlassen. */
        return IGN_ALREADY_RUNNING;
    }
#endif /* SY_KT */

    /* The hardware driver checks the number of restrikes through a mask. That
     ** is why we have to limit the number of strikes to the maximum possible number.
     ** -
     ** Da der Hardwaretreiber die Ueberpruefung, dass die Anzahl der Folgefunken
     ** groesser der maximal moeglichen Anzahl ueber ausmaskieren macht, wird hier
     ** der Wert begrenzt. */
    if ( numPulses_u16 > (IGNH_NOFS_MAX+1) )
    {
        numPulses_u16 = IGNH_NOFS_MAX + 1;
    }

    /* Driver is in direct mode.
     ** Check if actuator test of this/these cylinder/cylinders is already running */
    for (i_ui=0; i_ui<Epm_numCyl; i_ui++)
    {
        if ( SrvB_GetBit(cyl_u16, (uint16)i_ui) )
        {
            /* for this cylinder an actor test is requested */
            /* The activity flag is set on start dwell interrupt and reset at the
             ** end of the last follow up pulse. */
            if ( IgnH_ChlGetActFlag( (uint8)GET_ZKVEK((uint8)i_ui) ) )
            {
                return IGN_ALREADY_RUNNING;
            }
        }
    }

    /* At this point, the driver is in direct mode and there is no ignition
       already running on one of the requested cylinders */

    if (numPulses_u16 > 0)
    {
        uint numReStrPulses_ui;
        sint32 tCurGpta_s32;
        uint32 tDwellMax_u32;
        uint32 tPse_u32;

        /* Check impulse length and period. */
        if (tPeriod_u32 < IGNDD_T_DM_PERIOD_MN)
        {
            tPeriod_u32 = IGNDD_T_DM_PERIOD_MN;
        }
        else if (tPeriod_u32 > IGNDD_T_DM_PERIOD_MX)
        {
            tPeriod_u32 = IGNDD_T_DM_PERIOD_MX;
        }
        else
        {
            /* dummy else - to remove misra warning */
        }

        /* The impulse length must be shorter than the period  */
        tDwellMax_u32 = tPeriod_u32 - IGNDD_T_DM_DIFF_MN;
        if (tDwell_u32 > tDwellMax_u32)
        {
            tDwell_u32 = tDwellMax_u32;
        }

        /* The hardware driver needs the pause and the impulse time. The time
         ** values have to be in tick quantisation */
        tDwell_u32 = rba_Gtm_TbuTS0Us2Ticks(tDwell_u32);

        tPse_u32 = rba_Gtm_TbuTS0Us2Ticks(tPeriod_u32);
        tPse_u32 = tPse_u32 - tDwell_u32;

        /* Number of pulses that will be output as restrikes. */
        numReStrPulses_ui = numPulses_u16 - 1;

        /* Get current value of the time base - GPTA0 [1 tick/inc]. */
        tCurGpta_s32 = (sint32)rba_Gtm_GetTbuTs0();

        for (i_ui=0; i_ui<Epm_numCyl; i_ui++)
        {
            if ( SrvB_GetBit(cyl_u16, (uint16)i_ui) )
            {
                /* Request actuator test for the coil of this cylinder. */
                /* MISRA RULE 16.10 VIOLATION - not critical; functinality not affected. */
                IgnH_ChlSetData( (uint8)GET_ZKVEK((uint8)i_ui), (uint32)tCurGpta_s32, (uint32)tDwell_u32,
                                 (uint32)tPse_u32, (uint32)tDwell_u32, (uint16)numReStrPulses_ui );
            }
        }
    }
    return IGN_OK;
}
#endif  /* (IGNDD_CONF_ENABLE_TEST_FUNC == TRUE) */

#if (SY_KT > 0)
/* *************************************************************** */
/* function description is by prototype
 */
void igndd_StopTest(void)
{
    if ( igndd_getState() == IGNDD_STATE_TEST_DIRECT )
    {
        /* set new state already here to proceed to SyncIni when calling igndd_Proc_SyncIni() */
        igndd_setState( IGNDD_STATE_SyncIni );
        /* damit das Selbe gemacht wird wie in inisyn: */
        igndd_Proc_SyncIni();
    }
}
#else
/* *************************************************************** */
/* function description is by prototype
 */
void igndd_StopTest(void)
{
    if ( igndd_getState() == IGNDD_STATE_DIRECT )
    {
        /* damit das Selbe gemacht wird wie in inisyn: */
        igndd_Proc_SyncIni();
    }
}
#endif

/* igndd_testFadeOutSrc */

/* **************************************************************
 process: igndd_testFadeOutSrc
 purpose: test if fade out of source <fdOutRequest> is active.
 input:   fade out source
 output:  bool, fade  out state of source
 ****************************************************************/
bool igndd_testFadeOutSrc(igndd_fdoutSources_t fdOutRequest)
{
    return (SrvB_GetBit(ignFadeStatBits_u32,(uint16)fdOutRequest));
}

#if (DRCTSTRT_SY == 2)
/* *************************************************************** */
/* function description is by prototype
 */
bit8 igndd_IgnDirect( const uint16 cyl_u16, const uint32 ignMoment_u32, const uint16 dwellTime_u32, bool actvMSI_b,
        const uint8 followCount_u8, const uint16 followDwellTime_u16, const uint16 pauseTime_u16 )
{
    /* time based ignitions are only allowed in states: SyncIni, Wait4Syn, Mixed
     * and if no ignition is running and if HW driver is in direct mode */
    bit8 retValue;
    igndd_states_t state;
    uint8 chl;

    state = igndd_getState();
    /* cyl_u16 can be safely shortend, since no more than 255! */
    chl = (uint8) GET_ZKVEK((uint8)cyl_u16);
    retValue = !VALID;

    if(chl >= ZKANZAHL)
    {
        return !VALID;
    }

    if ( (IgnH_ChlGetMode(chl) == IGNH_DRV_DIRECT)
            && (!IgnH_ChlGetActFlag(chl))
            && ( (state == IGNDD_STATE_SyncIni) || (state == IGNDD_STATE_WAIT4SYN) || (state == IGNDD_STATE_MIXED) )
    )
    {
        /* remove fadeOut because of waiting for injection */
        igndd_fadeInIgn (IGN_FDOUT_IGNSTRT);
        /* check if ingnition faded out */
        if ( !SrvB_GetBit( igndd_fdOutPattern_u16, cyl_u16 ) )
        {
            /* transform ignition data for IgnH interface */
            sint32 startDwell;
            uint32 dwT;
            sint32 fspt;
            sint32 fsdt;
            /* dwell time */
            dwT = (uint32) rba_Gtm_TbuTS0Us2Ticks(dwellTime_u32);
            /* start of dwell */
            startDwell = (sint32) ((ignMoment_u32 - dwT) & (uint32) IGNDD_MASK_24);
            /* follow up pause time */
            fspt = (sint32) rba_Gtm_TbuTS0Us2Ticks(pauseTime_u16);
            /* follow up dwell time */
            fsdt = (sint32) rba_Gtm_TbuTS0Us2Ticks(followDwellTime_u16);

            /* set ignition data for IgnH */
#if (MSI_SC == 1)
            if(actvMSI_b)
            {
                /* MSI ignition pauseTime_u16 contains secondary current threshold */
                retValue = IgnH_ChlSetDataMSI( chl, startDwell, (sint32) dwT, (sint32) SZOUT2HWE( (uint32) igndd_MsiMode2Pt_CUR( (uint8) pauseTime_u16 )), fsdt, (sint16) 1, TRUE);

            }
            else
            { /* normal ignition with MSI_SC == 1 */
                retValue = IgnH_ChlSetDataMSI(chl, startDwell, (sint32) dwT, (sint32) SZOUT2HWE( pauseTime_u16 ), fsdt, (sint16) followCount_u8, FALSE);
            }
#else /* MSI_SC == 0 */
            actvMSI_b = 0; /* to avoid compiler warning for unused parameter */
            retValue = IgnH_ChlSetData(chl, startDwell, (sint32) dwT, fspt, fsdt, (sint16) followCount_u8);
#endif  /* MSI_SC */

            /* In case time task (e.g. 10ms) which calls igndd_IgnDirect has been interrupted by a synchro for the same channel,
             * ignition data of IgnH does not have correct values so the channel's output must be stopped. This should never
             * occure because setting up a time based ignition when a synchro of that channel is reached is not allowed. */
            if(IgnH_ChlGetMode(chl) == IGNH_DRV_NORMAL)
            {
                IgnH_ChlStop(chl);
            }
        }
    }

    return retValue;
}
#endif /* DRCTSTRT_SY */

/* igndd_Proc_Ini */
/* ************************************************************** */
/* process documentation is in header file
 */
void igndd_Proc_Ini( void )
{
    IgnH_InitResourceTable();

    igndd_setState( IGNDD_STATE_INI );
}

/* igndd_inisyn */
/* ************************************************************** */
/* process documentation is in header file */
void igndd_Proc_SyncIni( void )
{
#if (SY_KT >0)
    igndd_states_t state = igndd_getState();
    /* do nothing if coming from state TEST_DIRECT */
    if(state != IGNDD_STATE_TEST_DIRECT)
    {
#endif
        IgnH_Proc_Ini();
        IgnH_DrvSetMinOffT((uint32) igndd_minoffti);

        /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
        IgnH_DrvSetDwtLimit(KL_igndd_PercOffsDwlMin_T, KL_igndd_PercOffsDwlMax_T);
        /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
        IgnH_DrvSetDwTThd(KW_IgnDD_tiPercDwellThd_C);

        B_ZESYNC = FALSE;
        /* ignition counters */
        igndd_resetIgnCnts();
        /* post drive ign fade out delay */
        ignswofdly = 0;

#if (DRCTSTRT_SY == 2)
        /* for direct start switch to direct mode of ignh */
        /* MISRA RULE 16.10 VIOLATION - not critical; functinality not affected */
        IgnH_DrvSetMode(IGNH_DRV_DIRECT);
#else /* DRCTSTRT_SY == 0 */
        /* MISRA RULE 16.10 VIOLATION - not critical; functinality not affected */
        IgnH_DrvSetMode(IGNH_DRV_NORMAL);
#endif /* DRCTSTRT_SY */

#if (IGNCL_INTCALCNXTCHL_SC == 1)
        igndd_ctCyl_a[0] = 0u;
        igndd_ctCyl_a[1] = 0u;
#endif

#if (LOKINSTRT_SC > 0)
        /* set no lokin start ... */
        igndd_lokinstart_flg = FALSE;
        igndd_lokinstrt_errno = 0;
#endif

        /* Reset overlap counter, so that it holds a defined value within the first some synchros, in which no
         ignitions are triggered yet. */
        OVLCTR = 0;

        /* fade out ignition, start synchronisation */
        igndd_fadeOutIgn (IGN_FDOUT_IGNSTRT);
        /* fade in ignition, postdrive mode */
        igndd_fadeInIgn (IGN_FDOUT_POSTDRV);
#if (SY_KT >0)
        /* fade in KT angle synchronous test for not having effect in normal mode
         * because of a previously executed test. */
        igndd_fadeInIgn(IGN_FDOUT_KT);
#endif
        igndd_setState( IGNDD_STATE_SyncIni );
        /* no cyl is freezed */
        IGNDD_CYLFREEZE = 0;
#if (SY_KT >0)
    }
#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNH_MEAS_DEBUG)) && ((IGNH_MEAS_DEBUG & 1)==1) )
    /* Debug code: copy IgnH MCS RAM data to standard RAm to allow for measurement by XCP.
       XCP fetches measurement values bytewise, which causes trap in case of variables allocated to MCS RAM. */
    IgnH_CopyData();
#endif
}

/* ************************************************************** */
/* process documentation is in header file
 */
void igndd_Proc_EngReStrt( void )
{
    /* ignition counters */
    igndd_resetIgnCnts();
}

/* igndd_syn */
/* ************************************************************** */
/* process documentation is in header file */
/* put this function after the igniton calculation into synchro */
/* pass the ignition values to the ignition driver */
void igndd_Proc_SyncS0( void)
{

#if ( (SY_BDE == 1) && (SY_KTIGNBI == 1) )

    /* 2 Synchro BDE System (syns and syn tasks) */

    igndd_synUpdate();

#else

    /* 1 Synchro System (only syn task) */
#if (IGNCL_INTCALCNXTCHL_SC == 1)
    PARAM_UNUSED(igndd_Getzzylzuear(Epm_ctCyl, &igndd_ctCyl_a[0]));
#endif

    igndd_synIgnParamUpdate();

    igndd_synUpdate();

#endif

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNH_MEAS_DEBUG)) && ((IGNH_MEAS_DEBUG & 1)==1))
    /* Debug code: copy IgnH MCS RAM data to standard RAm to allow for measurement by XCP.
       XCP fetches measurement values bytewise, which causes trap in case of variables allocated to MCS RAM. */
    IgnH_CopyData();
#endif
}

#if ( (SY_BDE == 1) && (SY_KTIGNBI == 1) )
/* igndd_syns */
/* ************************************************************** */
/* process documentation is in header file */
void igndd_Proc_SyncS1( void)
{
    /* 2 Synchro System (syns and syn) */
#if (IGNCL_INTCALCNXTCHL_SC == 1)
    PARAM_UNUSED(igndd_Getzzylzuear(Epm_ctCyl, &igndd_ctCyl_a[0]));
#endif

    igndd_synIgnParamUpdate();

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNH_MEAS_DEBUG)) && ((IGNH_MEAS_DEBUG & 2)==2))
    /* Debug code: copy IgnH MCS RAM data to standard RAm to allow for measurement by XCP.
       XCP fetches measurement values bytewise, which causes trap in case of variables allocated to MCS RAM. */
    IgnH_CopyData();
#endif
}
#endif

/* igndd_Proc_10ms */
/* ************************************************************** */
/* process documentation is in header file */
void igndd_Proc_10ms(void)
{
    uint wasZzaehlResetCnt_u;
    uint8 ignCntVal_u8;
    uint8 numNewIgn_u8;
    uint newZzaehl_u;
    sint32 dwellcorrection_s32;

#if (IGNDD_CONF_ENABLE_DWELL_ARRAY == 1)
    uint16 tmpDwlt = SZOUT_W[0];
#else
    uint16 tmpDwlt = SZOUT_W;
#endif

#if (SY_KT >0)

    igndd_states_t state = igndd_getState();

    if ( !( KT_TRUE && ((state == IGNDD_STATE_TEST_DIRECT) || (state == IGNDD_STATE_TEST_RUNNING))) )
    {
        /* no KT usual case */
#if (SY_NLZOFF)
        /* fade out interface for supervisor */
        /* supervisor interface */
        if (GET_B_NLZOFF)
        {
            igndd_fadeOutIgn (IGN_FDOUT_NLZOFF);
        }
        else
        {
            igndd_fadeInIgn (IGN_FDOUT_NLZOFF);
        }
#endif

#if (SY_AIRBAG)
        /* fade out interface for airbag */
        /* airbag interface */
        if (GET_B_AIRBAG)
        {
            igndd_fadeOutIgn (IGN_FDOUT_AIRBAG);
            igndd_fadeOutImmediate();
        }
        else
        {
            igndd_fadeInIgn (IGN_FDOUT_AIRBAG);
        }
#endif

    }
    else /* KT demanded */
    {
        /* fade-in NLZOFF and AIRBAG for test */
#if (SY_NLZOFF)
        igndd_fadeInIgn (IGN_FDOUT_NLZOFF);
#endif
#if (SY_AIRBAG)
        igndd_fadeInIgn (IGN_FDOUT_AIRBAG);
#endif
    }

#else /* SY_KT == 0 */

    if ( igndd_getState() == IGNDD_STATE_DIRECT )
    {
        /* igndd is in direct mode. */
        if (Epm_nEng > 0)
        {
            /* Engine is turning. */
            igndd_StopTest();
        }
    }

#if (SY_NLZOFF)
    /* fade out interface for supervisor */
    /* supervisor interface */
    if (GET_B_NLZOFF)
    {
        igndd_fadeOutIgn (IGN_FDOUT_NLZOFF);
    }
    else
    {
        igndd_fadeInIgn (IGN_FDOUT_NLZOFF);
    }
#endif

#if (SY_AIRBAG)
    /* fade out interface for airbag */
    /* airbag interface */
    if (GET_B_AIRBAG)
    {
        igndd_fadeOutIgn (IGN_FDOUT_AIRBAG);
        igndd_fadeOutImmediate();
    }
    else
    {
        igndd_fadeInIgn (IGN_FDOUT_AIRBAG);
    }
#endif

#endif /* SY_KT */

    /* minimum dwell time calculation from requested dwell time */
    /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
    dwellcorrection_s32 = SrvB_MulDiv32((sint32)KL_igndd_PercOffsDwlMin_T,
            (sint32)tmpDwlt,
            (sint32)IGNDD_100PERC_b127p5);

    igndd_TiDwlMin_u16 = SrvB_SubU16((sint32)tmpDwlt, dwellcorrection_s32);

    /* maximum dwell time calculation from requested dwell time */
    /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
    dwellcorrection_s32 = SrvB_MulDiv32((sint32)KL_igndd_PercOffsDwlMax_T,
            (sint32)tmpDwlt,
            (sint32)IGNDD_100PERC_b127p5);

    igndd_TiDwlMax_u16 = SrvB_AddU16((sint32)tmpDwlt, dwellcorrection_s32);

    /* This block for MDG1 with calculation of times from percent value in IgnH */
    /* set calibration parameters min./max. relative dwell time */
    /* ************* get lock ******************** */
    /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
    IgnH_DrvSetDwtLimit(KL_igndd_PercOffsDwlMin_T, KL_igndd_PercOffsDwlMax_T);
    /* ++++++++++++ release lock ++++++++++++++++++ */
    /* end block MDG1 */

    /* fade out feedback for supervisor */
    AZOFFMSK_W = igndd_fdOutPattern_u16;

    IGNDD_GET_LOCK;
    /* ignition counter */
    wasZzaehlResetCnt_u = igndd_wasZzaehlResetCnt_u8;
    ignCntVal_u8 = (uint8)IgnH_DrvGetStartDwellCtr();
    /* Codeteil mit Debugger getestet, funktioniert auch bei ueberlauf. */
    numNewIgn_u8 = ignCntVal_u8 - igndd_oldIgnCntVal_u8;
    igndd_oldIgnCntVal_u8 = (uint8)ignCntVal_u8;
    newZzaehl_u = ZZAEHL_W + numNewIgn_u8;
    ZZAEHL_W = (uint16)newZzaehl_u;
    ZZAEHL = (uint8)newZzaehl_u;
    IGNDD_RELEASE_LOCK;
    if (wasZzaehlResetCnt_u != igndd_wasZzaehlResetCnt_u8)
    {
        /* Es wurde der Zuendungszahler von einem anderen Process resetiert. An welcher Stelle genau dieser Reset auftrat ist nicht bekannt, deshalb sicherheitshalber die Zuendungszaehler nochmals resetieren. */
        igndd_resetIgnCnts();
    }

    /* MISRA RULE 19.11 VIOLATION:
       Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
    #if ((defined(IGNH_MEAS_DEBUG)) && ((IGNH_MEAS_DEBUG & 4)==4))
        /* Debug code: copy IgnH MCS RAM data to standard RAm to allow for measurement by XCP.
           XCP fetches measurement values bytewise, which causes trap in case of variables allocated to MCS RAM. */
        IgnH_CopyData();
    #endif
}

/* ************************************************************** */
/* process documentation is in header file
 */
void igndd_Proc_100ms(void)
{
#if (SY_KT > 0)
    igndd_states_t state = igndd_getState();
    if ( !( KT_TRUE && ((state == IGNDD_STATE_TEST_DIRECT) || (state == IGNDD_STATE_TEST_RUNNING))) )
    {
        /* no KT usual case */
        if ( Sia_Rls( (uint16)Sia_IgnRls ) )
        {
            /* release of ignition path controlled by Sia function */
            igndd_fadeInIgn( IGN_FDOUT_WFS );
        }
        else
        {
            /* lock of ignition path controlled by Sia function */
            igndd_fadeOutIgn( IGN_FDOUT_WFS );
        }

    }
    else /* KT demanded */
    {

        /* fade in immobilizer for KT */
        igndd_fadeInIgn(IGN_FDOUT_WFS);
    }

#else /* SY_KT == 0 */
    if ( Sia_Rls( (uint16)Sia_IgnRls ) )
    {
        /* release of ignition path controlled by Sia function */
        igndd_fadeInIgn( IGN_FDOUT_WFS );
    }
    else
    {
        /* lock of ignition path controlled by Sia function */
        igndd_fadeOutIgn( IGN_FDOUT_WFS );
    }

#endif /* SY_KT */

    /* MDG1: set dwell period continuation threshold */
    /* IGNORE RULE 2814: NULL pointer dereference prevented. DAMOS/ICE generated code. */
    IgnH_DrvSetDwTThd(KW_IgnDD_tiPercDwellThd_C);
}

/* MISRA RULE 19.11 VIOLATION:
   Macros are tested for definition. If not def'd, respective code is intended to be excluded. */
#if ((defined(IGNDD_DEBUG)) && IGNDD_DEBUG == 1)
/* ************************************************************** */
/*  test instrumentation for igndd_stateIgnParamUpdate
 */

void igndd_testinstr_fadeout1 (void)
{
    if (igndd_testinstr_fadeout_flg)
    {
        igndd_fadeOutIgnPattern( IGN_FDOUT_CUSTOM0, igndd_testinstr_fdOutPat );
    }
    igndd_testinstr_ovlap_flg = FALSE;
    igndd_testinstr_ovlap0c_flg = FALSE;
    igndd_testinstr_ovlap1_flg = FALSE;
    igndd_testinstr_ovlap1c_flg = FALSE;
}
void igndd_testinstr_fadeout2 (void)
{
    if (igndd_testinstr_fadein_flg)
    {
        igndd_fadeInIgnPattern( IGN_FDOUT_CUSTOM0, igndd_testinstr_fdOutPat );
    }
}
#endif
