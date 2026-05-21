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
 * $Filename$
 *
 * $Author$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User$
 * $Date______:$
 * $Class_____:$
 * $Name$
 * $Variant___:$
 * $Revision$
 * $Typ$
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

#ifndef _DSCHED_PROT_H
#define _DSCHED_PROT_H

/**
 ***************************************************************************************************
 * moduledescription
 *                     DSCHED
 *
 * scope               INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#ifndef _LIBRARYABILITY_H
#include "dsched_cal_dat.h"                     /* provide CMBTYP_SY and DSCHED_COEOM_SY  */
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Define-Constants                                                                               */
/* ================                                                                               */

#define DSCHED_WTT_SET          TRUE            /* WTT action set state                           */
#define DSCHED_RESET            0u               /* Reset state of sched_flags                     */
#define DSCHED_FID_RESET        (DSCHED_PHY_MSK | DSCHED_ACT_MSK) /* RST mask of FId input state  */

#define DSCHED_ZOL_MSK          0x02u           /*  Mask for schedStat.zol = zpf of last/ raw sched*/
#define DSCHED_TIN_MSK          0x01u           /*  Mask for schedStat.tin = temprary inhibit      */
#define DSCHED_MRK_MSK          0x8000u        /*  Mask for dynPrio.mrk                           */
#define DSCHED_SWF_MSK          0x4000u        /*  Mask for dynPrio.swf                           */
#define DSCHED_WND_MSK          0x2000u        /*  Mask for dynPrio.win                           */
#define DSCHED_SWF_WND_MSK      0x6000u        /*  Mask for dynPrio.win and dynPrio.swf           */



#define DSM_WIND_RES            2u             /*  Time factor for DCY time count                 */

#define DFC_NO_DFC              0u             /*  None dfc code ==> move to dfc.h                */


#if (CMBTYP_SY == CMBTYP_DS)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define FID_CAN_RUN(fid)    ((DSCHED_getReady(fid) > 0u) && (!(DSCHED_getInhibInt(fid) > 0u))     \
                             && (!(DSCHED_getSleep(fid) > 0u)) \
                             && (   ((uint)DSCHED_GetDrvModeMsk(fid) == 0)          \
                                 || (((uint)DSCHED_GetDrvModeMsk(fid)                   \
                                       & (uint)DSCHED_stDrvMode) > 0)))
#else
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define FID_CAN_RUN(fid)    ((DSCHED_getReady(fid) > 0u) && (!(DSCHED_getInhibInt(fid) > 0u)) && (!(DSCHED_getSleep(fid) > 0u)))
#endif





#define DSCHED_NO_MODE          0u     /* no Operation mode possible - used to switch off scheduler*/


/* GDI-Mode specific conventions */
#if (DSCHED_COEOM_SY != 0)
    #define DSMBDETRANS         0x20u            /* extra GDI mode: "in transition"  */
    /* Minimum value of priority for fid to be evaluated */
    #define DSCHED_MIN_PRIO     (DSCHED_GetOfsPrioOpMode())

    /* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
    #define DO_START_FID(fid)   DSCHED_setSched (fid)       /* to use same code... */
    /* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
    #define DO_STOP_FID(fid)    DSCHED_resetSched (fid)
#else
    #define DSCHED_MIN_PRIO     0u     /* Minimum value of priority for fid to be evaluated */
    /* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
    #define DO_START_FID(fid)   DSCHED_setPermission (fid)
    /* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
    #define DO_STOP_FID(fid)    DSCHED_resetPermission (fid)
#endif



/* List of exclusion causes. This list must be mirrored in the verbal conversion table for
   exclusion causes which contains furthermore the scheduled FId */
#define DSCHED_NO_RUN            0xFFu          /* fid can't run due to internal reasons (py, inh) */
#define DSCHED_MODE_IMPOSSIBLE   0xFEu          /* fid not runable according to operation mode     */
#define DSCHED_NO_PRIO           0xFDu          /* fid can't run - priority too low                */






#if (DSCHED_WTT_SY != 0)
/* access to WTT calibration table */
#define DSCHED_WTT_FID_MSK            0x7FFFu
#define DSCHED_WTT_ACT_POS            15u

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSCHED_GetWTTTi(idx)         (DSCHED_tiWTT_CA[(idx)])
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSCHED_GetWTTFId(idx)        ((uint)((DSCHED_xWTTFId_CA[(idx)]) &  DSCHED_WTT_FID_MSK))
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSCHED_GetWTTMode(idx)       ((uint) ((DSCHED_xWTTFId_CA[(idx)]) >> DSCHED_WTT_ACT_POS))
#endif


#define DSCHED_MAXRATE_LIMIT    8191 /* = 0x1FFF,                                                    */
                                     /*   limiting calculated part of DSCHED_DynPrio.FId_xx to 13 bit */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

typedef     uint16      RprioType;                  /*  Scheduler Ramp priority type              */
typedef     sint16      DprioType;                  /*  Scheduler Dynamic priority type           */

typedef     uint8       DSCHED_StType;              /*  Scheduler state flags type                */
typedef     uint8       PprioType;                  /*  Scheduler Physical priority type          */


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__constant__x32__START
extern const uint DSCHED_numFIdMaxNoAckn;
extern const uint DSCHED_numFIdMaxAckn;
__PRAGMA_USE__dsm__1_5ms__constant__x32__END


/* global RAM values */
__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
extern uint16 DSCHED_tiWTT;                    /* time counter for windows time table             */
extern uint16 DSCHED_idxWTTAct;                /* actual working index of windows time table      */
extern uint16 DSCHED_stDrvMode;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
extern uint32   DSCHED_stOpMode;                 /* copy of the operation set mode                  */
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

/* RAM arrays with one element per scheduled FId */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
extern uint16  DSCHED_RmpPrio[];
extern uint16  DSCHED_TiActv[];
extern uint16  DSCHED_TiPas[];
extern sint16  DSCHED_DynPrio[];
extern uint16  DSCHED_WhyExcl[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

 __PRAGMA_USE__dsm__1_5ms__RAM__arr8__START
extern uint8   DSCHED_St[];           /* prototype for the status array, to allow access          */
extern uint8   DSCHED_PhysPrio[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr8__END

/* constant values */
__PRAGMA_USE__dsm__1_5ms__constant__x8__START
extern const uint8 DSCHED_numWTT;
extern const uint8 DSCHED_numFktTst;
__PRAGMA_USE__dsm__1_5ms__constant__x8__END

/* Calibration parameters */

/*
 ***************************************************************************************************
 * prototype definitions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void    DSCHED_TstReq(void);

void    DSCHED_Proc( void);
void    DSCHED_Proc1( void);
void    DSCHED_Proc2( void);
void    DSCHED_20msProc ( void);
void    DSCHED_Init ( void);

void    DSCHED_UpdDynPrio(void);
void    DSCHED_resetSleep(uint fid);
void    DSCHED_setSched(uint fid);
void    DSCHED_resetSched(uint fid);
void    DSCHED_setPermission(uint fid);
void    DSCHED_resetPermission(uint fid);
void    DSCHED_OpModeFlt(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


#endif /* _DSCHED_PROT_H */

