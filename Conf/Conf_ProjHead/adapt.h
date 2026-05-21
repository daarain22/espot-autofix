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
 *    Administrative Information (automatically filled in by [N]estor)   *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $generated_:$
 *************************************************************************
 *
 * $FDEF______:$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the H-file is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _ADAPT_H
#define _ADAPT_H

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

#include "coeng_glbdef_dat.h"
#include "gconf_sy_dat.h"
#include "dinh_pub.h"
#include "rba_BswSrv.h"
/* workaround for MDG1MSGCNCPT */
#include "epm.h"
#include "syc.h"
/* end of workaround for MDG1MSGCNCPT */
/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */
 /* Added to solve compilation issues. To be removed once COMSTACK is updated. */
# define CANTRCV_AR_RELEASE_MAJOR_VERSION    4
# define CANTRCV_AR_RELEASE_MINOR_VERSION    0
# define CANTRCV_AR_RELEASE_PATCH_VERSION    2

/* defines for ACCI */
#define CRCTL_CAN_STADR_MSK   0x03 // Funktion ACCI_CalcReq soll selbst defenieren.

#define DSCHED_GetStStrtEnd() (uint8)DSM_GetTrigger(DTRG_DrivingCycleFLC) // Im Modul EngECU_Eng100ms soll DSCHED_GetStStrtEnd zu DSM_GetStStrtEnd geändert werden. Das ist noch MED17 Problem.

/*Msg_u8 not of type bit*/
#define GET_EpmRRS_bEngStopAg  (EpmRRS_bEngStopAg) // Im Modul StrtCtl_StA ist den Zugriff falsch. Das ist noch MED17 Problem.

extern uint32 MemLay_GetIntInfo(uint32 BlkId_u32, uint32 Index_u32);

/* fixes for compiler errors for TM1.2 FlDev, FlSplG, flMA */
/**** exported constants in component PSPCTLG_CO_IMPL ****/
#define PSP_OFF (0u)
#define PSP_ON (1u)

#define DEVLIB_SHTOFF_BP  7       /* Bit position for power stage shut off state                  */


extern void DIUMPR_SetInh(DSM_FIdType FIDName);
extern uint KFMIRL_Get(uint16 x, uint16 m);
extern uint KFMIOP_Get(uint16 y,uint16 n);
#define setImpNDInhE    DIUMPR_SetInh
#define MILLmp_MODE3VIS_MSK    (0x04)
/* end of fixes for compiler errors for TM1.2 FlDev, FlSplG, flMA */

/*workaround for TM1.2 update BC : CoEng / 8.11.0; 1 */
#define COENG_ENGSPDZERO 0

void CoEOM_stEomDesReqd_AX_Search(uint16* x,uint16 y);
/* new APIs for Multicore locking */
//LOCAL_INLINE void RBPtCel_AcquireLock(void) { rba_BswSrv_GetLockCommon(); }
//LOCAL_INLINE void RBPtCel_ReleaseLock(void) { rba_BswSrv_ReleaseLockCommon(); }

/* temp fix for ExhSys */
#include "swadp_msg.h"
//extern uint16 KFMIOP_Get(uint16 x,uint8 y);
//#include "swadp.d"
/* end of temp fix for ExhSys */
//extern uint8 IKCtl_nUsdKnKSnsr;

/*--------------------------------------------------------------------------------------------------
 * Type definitions
 *--------------------------------------------------------------------------------------------------
 */
 #define DFP_HSV  42

/* compiler error fixes for BC:UEGO / 42.2.0_**ICE130 */

/* end of compiler error fixes for BC:UEGO */


/* workaround for inclusion of e_inface.h to get defn for SuspendOSInterrupts, ResumeOSInterrupts -> BSW10 update */
/* Es soll in Modulen korrigiert werden. */
#ifdef BDEMUM_ModId
	#include "os.h"
#endif
#ifdef ZWBAS_ModId
	#include "os.h"
#endif
/* end : workaround for inclusion of e_inface.h to get defn for SuspendOSInterrupts, ResumeOSInterrupts -> BSW10 update */

#ifdef DSM_Conf_ModId
__PRAGMA_USE__i15031__10ms__RAM__x8__START
/* Variable indicating srv8 call to DSM (Disabling of IUMPR counters) */
extern const uint8 I15031_stSrv8Actv;
__PRAGMA_USE__i15031__10ms__RAM__x8__END
#endif

/*necessary for interface to i15031appl_std_srv9 as long as no ComDia update */ /* With Comstack 13.09, this update is available */
//#include "diagcom_pub.h"
//extern uint16 Dcm_GetCALIBIDLength(uint8 calidnumber_u8);
//extern uint8 Dcm_GetEROTANLength(void);
//extern uint8 Dcm_GetCALIBID(uint8 calidnumber_u8,uint8 tempBufArr_u8);
//extern uint8 Dcm_GetEROTAN(DiagCom_Msg_t *Msg_ps);
//extern uint8 Dcm_GetVin(DiagCom_Msg_t *Msg_ps);
//extern uint8 Dcm_GetNumOfCALIBIDs(void);

#define DisableAllInterrupts rba_BswSrv_PrvGetLockCommon
#define EnableAllInterrupts  rba_BswSrv_PrvReleaseLockCommon

/* compiler error fixes for BC : ExhMgT / 10.33.0_MDG1_TM1; 0 */
#define fetakhtlfa_ADAP_VAL 0
#define fetakhllfa_ADAP_VAL 0

/*change done with 1409 update */
//uint SetFETAKHTLFA(uint8* const);
//uint GetFETAKHTLFA(uint8* const);
//uint SetFETAKHLLFA(uint8* const);
//uint GetFETAKHLLFA(uint8* const);

/* end of compiler error fixes for BC : ExhMgT / 10.33.0_MDG1_TM1; 0 */

/* TM1.2 AirSys */
/*extern void CoEOM_stEomDesReqd_AX_Search(uint16 * x,uint16 y);*/
/* end of TM1.2 AirSys */
/* Integration of TM1.2 BC:PtDev_1.54.0;0, BC:PwrTrn_11.13.0;0 , BC:TME_29.10.0;2, BC:TCE_77.0.0;0, BC:VehDev_20.52.0;2, BC:VehM_16.47.0;2, VehC_10.44.0;0 and BC:ElDev_1.27.0;3 */
#include "stsys_strt_pub.h"
/* Integration of TM1.2 BC:PtDev_1.54.0;0, BC:PwrTrn_11.13.0;0 , BC:TME_29.10.0;2, BC:TCE_77.0.0;0, BC:VehDev_20.52.0;2, BC:VehM_16.47.0;2, VehC_10.44.0;0 and BC:ElDev_1.27.0;3 */

/*#ifdef _KNDET_RESCHK_IMPL_
void KNDET_RESCHK_IMPL_calc(STRUCT_KNDET_RES_CHK_IMPL * arg);
#endif*/

/* workaround for header concept changes */
#ifndef CPU_H
#include "cpu.h"
#endif
/* end of workaround for header concept changes */

/* workaround for V190; 5 errors */
#include "syc_vld2lcy_pub.h"
#include "syc_msg.h"
/* end of workaround for V190; 5 errors */

/* WA for DSM updates */
#include "gnu_pragma_conf.h"
#include "dinh_pub.h"
/* set current suspected freeze frame status (freeze frame entry erease request) */
#define clrSfpFFR(Status)          ((Status).FFR = 0u)
/* set current suspected freeze frame status (freeze frame entry request) */
#define setSfpFFR(Status)          ((Status).FFR = 1u)

#define RUNINSETACTV_BP 2L
#define AVS_COME1_ADAP_VAL_S16          EEP_DA_AVSNOPOSTDRIVE_COME1_ADAP_VAL_S16
#define AVS_COME2_ADAP_VAL_S16          EEP_DA_AVSNOPOSTDRIVE_COME2_ADAP_VAL_S16
MEMLAY_USE_ENVRAM(extern sint16, EpmHCrS_ctAPTStopEnvRam);
#define PwmCycleCompleted(idxArr)         (TRUE)   // can be removed with TM1.2 FPCtl

/* added to solve compiler error*/
/* RBA_REG_GTM_DPLL_AOSV_2_AOSV_2B (R) */
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2b_POS                                RBA_REG_GTM_UL(8)
#define RBA_REG_GTM_DPLL_AOSV_2_AOSV_2b_LEN                                RBA_REG_GTM_UL(8)

/* compiler error fix to solve signal name change error*/
#define BattU_I_A BattURaw_I_A
/* compiler fix for V210_0 merge */
/* Defines for the return parameters of the Avs_SetValue function */
enum
{
    AVS_SET_I_SUCCEEDED_E,
    AVS_SET_E_NOTSUPP_E,
    AVS_SET_E_INVALIDSIZE_E,
    AVS_SET_E_OUTOFRANGE_E,
    AVS_SET_E_INVALIDDATA_E,
    AVS_SET_E_NULLPTR_E,
    AVS_SET_I_PENDING_E,
    AVS_SET_E_ABORTED_E,
    AVS_SET_E_IN_USE_E
};


/* Defines for the return parameters of the Avs_GetValue function */
enum
{
    AVS_GET_E_ERROR_E = 0,
    AVS_GET_I_SUCCEEDED_E = 1
};
/*end of compiler fix */

//added to solve error in BSW1509 update
typedef struct
{
    uint32      Pwmin_rDutycycle;             /* dutycycle                                */
    uint8       Pwmin_stSignal;               /* signal status information                */
}   Pwmin_DcResult_t;


#endif /* #ifndef _ADAPT_H */
