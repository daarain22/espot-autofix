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
</RBHead>*/

/*!
 * \rba_comp rba_Svbb
 *  @{
 */

#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"

#if (RBA_SVBB_ENABLE != 0)
#if (RBA_SVBB_ETK_ENABLE != 0)


/*************************/
/* Measurements for A2L  */
/*************************/

// SVBB_ETK

/*  8 bit values */
#define RBA_SVBB_START_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
uint8 rba_SvbbEtk_stEnable;             /* state of ETK-statemachine in platform variant */
#endif
#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
uint8 rba_SvbbEtk_EtkBypState;          /* state of ETK-statemachine in VOLKSWAGEN variant */
uint8 rba_SvbbEtk_EtkBypRpHwState;      /* State of external bypass configuration. rba_SvbbEtk_SrvPtResId_KWB[0] is evaluated therefore */
uint8 rba_SvbbEtk_EtkBypNoWbProc;       /* number of configured "reverse distabs" */
#endif

uint8 rba_SvbbEtk_DummyVar;
#define RBA_SVBB_STOP_SEC_VAR_CLEARED_8
#include "rba_Svbb_MemMap.h"

/*  16 bit values */
#define RBA_SVBB_START_SEC_VAR_CLEARED_16
#include "rba_Svbb_MemMap.h"

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
uint16 rba_SvbbEtk_TimeOutOccured;      /* 0: --> no timeout, otherwise number of SP where timeoput was detected */
#endif

#define RBA_SVBB_STOP_SEC_VAR_CLEARED_16
#include "rba_Svbb_MemMap.h"


/*  32 bit values */
#define RBA_SVBB_START_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"
#if (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1)

    /* T1 CPU time-stamp: ECU process calculation start time */
    uint32  rba_SvbbEtk_ProcessStartTime      [RBA_SVBB_ETK_NUM_TRIGGER];
    /* T2 CPU time-stamp: ECU process calculation end time */
    uint32  rba_SvbbEtk_ProcessEndTime        [RBA_SVBB_ETK_NUM_TRIGGER];
    /* T3 CPU time-stamp: time when RPU value is taken into account by ECU */
    uint32  rba_SvbbEtk_StimValuesReplaceTime [RBA_SVBB_ETK_NUM_TRIGGER];

/* (RBA_SVBB_ETK_TIME_MONITOR_SRV_PT == 1) */
#endif


#define RBA_SVBB_STOP_SEC_VAR_CLEARED_32
#include "rba_Svbb_MemMap.h"

/* +++++ Addressschema ADS_noPTASvbbEtk +++++ */

#if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)

#define  RBA_SVBB_START_SEC_CALIB_16
#include "rba_Svbb_MemMap.h"
/* This calibration label is not available in A2L normally, but it can be added manually on special request */
const volatile uint16 rba_SvbbEtk_BypWaitTime_C = RBA_SVBB_ETK_BYP_WAIT_TIME_VALUE;

#define  RBA_SVBB_STOP_SEC_CALIB_16
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN) */
#endif


#define  RBA_SVBB_START_SEC_ADAPTIVE_CALIB_8
#include "rba_Svbb_MemMap.h"
const volatile uint8  rba_SvbbEtk_SrvPtResId_KWB      [RBA_SVBB_ETK_NUM_SP + 1u];
const volatile uint8  rba_SvbbEtk_DisableProcExec_KWB [RBA_SVBB_ETK_NUM_SP + 1u];
const volatile uint8  rba_SvbbEtk_SrvPtEnabled_KWB    [RBA_SVBB_ETK_NUM_TRIGGER];

#define  RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_8
#include "rba_Svbb_MemMap.h"

#define  RBA_SVBB_START_SEC_ADAPTIVE_CALIB_16
#include "rba_Svbb_MemMap.h"
const volatile uint16 rba_SvbbEtk_TimeOutPost_KWB     [RBA_SVBB_ETK_NUM_SP];
const volatile uint16 rba_SvbbEtk_TimeOutPre_KWB      [RBA_SVBB_ETK_NUM_SP];

#if (RBA_SVBB_ETK_RESID_SRV_PT == 1)
const volatile uint16 rba_SvbbEtk_ResIdSrvPt_KWB      [RBA_SVBB_ETK_NUM_TRIGGER];
#endif

#define  RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_16
#include "rba_Svbb_MemMap.h"


#define  RBA_SVBB_START_SEC_ADAPTIVE_CALIB_32
#include "rba_Svbb_MemMap.h"



#define  RBA_SVBB_STOP_SEC_ADAPTIVE_CALIB_32
#include "rba_Svbb_MemMap.h"

/****************/
/* NoSerap-DATA */
/****************/


/***************/
/* DSERAP-DATA */
/****************/



/* RBA_SVBBETK_ENABLE */
#endif
/* (RBA_SVBB != 0) */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
