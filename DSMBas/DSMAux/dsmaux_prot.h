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

#ifndef _DSMAUX_PROT_H
#define _DSMAUX_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Auxiliary functions (Trigger interface, ... )
 *              Definition of private interfaces and prototypes
 *
 *
 * \scope           INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define DSM_REINIT_IDLE         0u  /* IDLE means ReInit is inactive */
#define DSM_REINIT_DINH_PART1   1u
#define DSM_REINIT_DFC_PART1    2u
#define DSM_REINIT_DFC_PART2    3u
#define DSM_REINIT_CLR_ORDERS   4u
#define DSM_REINIT_DFES_PART1   5u
#define DSM_REINIT_DSCHED       6u
#define DSM_REINIT_DSMAUX       7u
#define DSM_REINIT_DSMDUR       8u
#define DSM_REINIT_DSMRDY       9u
#define DSM_REINIT_DINH_PART2   10u
#define DSM_REINIT_DIUMPR       11u
#define DSM_REINIT_DFES_PART2   12u
#define DSM_REINIT_DSM2AR       13u
#define DSM_REINIT_FINISHED     14u   /* must be highest value of all reinit states */


/* states for DSM_stPostDrive
   During the complete postdrive the state should be different from DSM_PSTDRV_IDLE.
   Some functions like ReInit or DIUMPR checks for DSM_stPostDrive != DSM_PSTDRV_IDLE to
   detect start of postdrive. Since DSM_PSTDRV_BLOCKED is set also during clear transition, the
   checks like  DSM_stPostDrive != DSM_PSTDRV_IDLE or DSM_stPostDrive > DSM_PSTDRV_IDLE work
   only when DSMAUX_stTranGlbJob == DSM_TRAN_IDLE. Otherwise, the check must also include the
   condition DSM_stPostDrive != DSM_PSTDRV_BLOCKED to exclude the clear transition and consider
   only the afterrun case */
#define DSM_PSTDRV_IDLE         0u  /* IDLE means PostDrive is inactive */

#define DSM_PSTDRV_BGN_MUL      1u
#define DSM_PSTDRV_BGN_CTDEL    2u
#define DSM_PSTDRV_BGN_FINSHD   3u
#define DSM_PSTDRV_END_MUL      4u
#define DSM_PSTDRV_END_DIUMPR   5u
#define DSM_PSTDRV_END_DSMRDY   6u
#define DSM_PSTDRV_END_FINSHD   7u
#define DSM_PSTDRV_PRE_PDTC     8u
#define DSM_PSTDRV_PRE_PDTCWAIT 9u

#define DSM_PSTDRV_FINISHED     10u

#define DSM_PSTDRV_BLOCKED      11u   /* During central transitions like ReInit or Clear */




/* states/jobs of global transition processing */
#define DSM_TRAN_IDLE   0u
/* all real jobs are >0  */
#define DSM_TRAN_REINI  1u
#define DSM_TRAN_CLEAR  2u
/* queue of transition requests */
#define DSMAUX_NUM_TRAN_REQ      3u  /* DSM_TRAN_IDLE is an element of the request array */
#define DSMAUX_FIRST_TRAN_REQ    1u  /* to exclude DSM_TRAN_IDLE from loops */


/* states of clear processing */
#define DSM_CLEAR_IDLE               0u
#define DSM_CLEAR_DINH_TRAN_PART1    1u
#define DSM_CLEAR_TRAN_START         2u
#define DSM_CLEAR_TRAN_END           3u
#define DSM_CLEAR_DINH_TRAN_PART2    4u
#define DSM_CLEAR_END                5u


/* calibration value for DSMAUX_xClearTrg_C to clear and initialize error memory */
#define DSMAUX_CLR_INI_TRG     0xFFu

/* DCy complete or not complete selector for DSMAUX Ini */
#define DSMAUX_INIT            0x00u
#define DSMAUX_INITDC          0x01u

/* define for not existing DTRG-ID */
#define DSMAUX_NON_DTRG_ID     (0xFFu)

/* set AUTOSAR #defines if not present */
#ifndef DEM_INIT_MONITOR_CLEAR
#define DEM_INIT_MONITOR_CLEAR (0x01u)
#endif
#ifndef DEM_INIT_MONITOR_RESTART
#define DEM_INIT_MONITOR_RESTART (0x02u)
#endif


/* use a macro to copy the messages because a C function is a bottleneck for MCOP */
/* MISRA RULE 19.4 VIOLATION: code block macro is required because a C function is a problem for MCOP */
#define DSMAUX_MsgCopy()                \
/* MISRA RULE 19.4 VIOLATION: code block macro is required because a C function is a problem for MCOP */    \
{                                       \
   DSMAUX_stDCy_msg = DSMAUX_stDCy;     \
   DSMAUX_ctWUC_msg = DSMAUX_ctWUC;     \
   DSMAUX_ctObdDCy_msg = DSMAUX_ctObdDCy;  \
/* MISRA RULE 19.4 VIOLATION: code block macro is required because a C function is a problem for MCOP */    \
}


/*
  DSMAUX_SwtWucVrnt_C
  Calibration switch to choose between different variants of warm up cycle.
  This calibration parameter is defined only if DSM_WUCDET_SY = 255

  Physical Values               Coded Values                internal defines
  ==============================================================================================
  Vrnt_WUCDET_0                      0                      DSMAUX_WUC_VRNT_0
  Vrnt_WUCDET_1                      1                      DSMAUX_WUC_VRNT_1
  Vrnt_WUCDET_2                      2                      DSMAUX_WUC_VRNT_2
  Vrnt_WUCDET_eWUC                   3                      DSMAUX_WUC_VRNT_EWUC

*/

#define DSMAUX_WUC_VRNT_0       0x00u
#define DSMAUX_WUC_VRNT_1       0x01u
#define DSMAUX_WUC_VRNT_2       0x02u
#define DSMAUX_WUC_VRNT_EWUC    0x03u



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
extern sint16 DSMAUX_tClntStrt;       /* Start coolant temperature                                */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END
__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
/* only cooperative (serialized central DSM actor) access to postdrive and reinit state variables */
extern uint8 DSM_stPostDrive;
extern uint8 DSMAUX_stSycPostDrvReq;
extern uint8 DSMAUX_stPostDrvProc;
extern uint8 DSM_stReInit;
extern bool  DSMAux_stIniDrv;   /* Marker indicating if reinit handling (in IniDrv task) is in progress      */

/* only cooperative (serialized central DSM actor) access to DSMAUX_stTranGlbJob is allowed */
extern uint8 DSMAUX_stTranGlbJob;
extern uint8 DSMAUX_stTranGlbRun;
extern uint8 DSMAUX_stClrProc;
extern uint8 DSMAUX_stClrTaskFin;
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

MEMLAY_USE_PROTRAM(extern uint8, DSMAUX_stTranReq[DSMAUX_NUM_TRAN_REQ]);

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
extern bool  DSMAUX_stRefTemp;        /* status of reference temperature                          */
extern bool  DSMAUX_stStrtEnd;        /* Start end status                                         */
extern bool  DSMAUX_stWUCOld;         /* Old buffered value to detect new rising edge on WUC      */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END
/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Init(uint stInit);
void DSMAUX_TCSortInit(void);
void DSMAUX_TCSort(void);
void DSMAUX_PostDrv_Proc(void);
void DSMAUX_Clear_Proc(void);
uint DSM_ReInit(void);
void DSMAUX_AddTranReq(uint8 newJob);
void DSMAUX_SetTranJob(uint8 newJob);
void DSMAUX_StartTranRun(uint8 placedJob);
bool DSMAUX_IsTranRunFinished(uint8 startedRun);
void DSMAUX_TeminateTranJob(uint8 finishedJob);
void DSMAUX_TranFct(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__HighSpeed__START
void DSMAUX_ClearDfcSerialized(uint16 numDfc);
void DSMAUX_ReInitDfcSerialized(uint16 numDfc);
__PRAGMA_USE__CODE__dsm__HighSpeed__END

#endif
