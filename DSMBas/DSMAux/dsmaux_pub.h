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

#ifndef _DSMAUX_PUB_H
#define _DSMAUX_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Auxiliary functions (Trigger interface, ... )
 *              Definition of public interfaces
 *
 *
 * \scope           API
 ***************************************************************************************************
 */
/* include is necessary to deal with DGS - CDG interface */
#include "dsmaux_rba_syc.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Makro for query of a trigger state */
/* MISRA RULE 4.9 VIOLATION:   Macro is used to enhance readability and to avoid
                                explicit function call  */
#define DSM_GetTrigger(xTrig)       (DSMAUX_DTRG[(xTrig).id] > 0u)

/* Makro for setting a trigger state */
/* MISRA RULE 4.9 VIOLATION:   Macro is used to enhance readability and to avoid
                                explicit function call  */
#define DSM_SetTrigger(xTrig)       (DSMAUX_DTRG[(xTrig).id] = 1u)

/* Macro for resetting a trigger state */
/* MISRA RULE 4.9 VIOLATION:   Macro is used to enhance readability and to avoid
                                explicit function call  */
#define DSM_ResetTrigger(xTrig)     (DSMAUX_DTRG[(xTrig).id] = 0u)

/* Makro for query of a trigger state with trigger number without structure */
/* MISRA RULE 4.9 VIOLATION:   Macro is used to enhance readability and to avoid
                                explicit function call  */
#define DSM_GetTrgInt(xTrig)   (DSMAUX_DTRG[xTrig] > 0u)


/* supported response on event types */
/***********************************/

#define DSM_EVT_TYP_NEW_ENTRY               1u
#define DSM_EVT_TYP_TSTFLAG_ERR             2u
#define DSM_EVT_TYP_TSTFLAG_OK              3u
#define DSM_EVT_TYP_STCHNG_OK2ERR           4u
#define DSM_EVT_TYP_STCHNG_ERR2OK           5u
#define DSM_EVT_TYP_STCHNG_HEAL2DLT         6u
#define DSM_EVT_TYP_RESTORE_PDTC            7u
#define DSM_EVT_TYP_STENTRY_CONFIRMED       8u
#define DSM_EVT_TYP_FRZTAKE                 9u
#define DSM_EVT_TYP_ENVTAKE                 10u
#define DSM_EVT_TYP_STCHK_OK                11u
#define DSM_EVT_TYP_STCHK_ERR               12u
#define DSM_EVT_TYP_STCHK_OKHEALED_2_ERRDEB 13u
#define DSM_EVT_TYP_STCHK_ERRDEB            14u
#define DSM_EVT_TYP_STCHK_OKHEALED          15u
#define DSM_EVT_TYP_IMDTDETN_ERR            16u
#define DSM_EVT_TYP_STCHNG_ERR2OK_ACT       17u
#define DSM_EVT_TYP_SHADOW_LIMIT            18u
#define DSM_EVT_TYP_NEW_CYCLE_KEYON         19u
#define DSM_EVT_TYP_NEW_CYCLE_OBD           20u
#define DSM_EVT_TYP_CLEAR_ENTRY             21u
#define DSM_EVT_TYP_PASSED_REPORT           22u
#define DSM_EVT_TYP_FAILED_REPORT           23u
#define DSM_EVT_TYP_CLEAR_ENTRY_DFC         24u

/* if no DFES entry is assigned to DSMAUX_EvtType.LstEvtIdxFES */
#define IDXFES_NOT_VALID    0xFFu

/* supported return values of function  DSM_GetInitState() (to compare with) */
#define DSM_INITIALIZING            1u
#define DSM_DONE_INIT               2u

/* DCy lifecycle states  */
#define DSMAUX_DCY_NEW         0x00u  /* DCy waits for engine speed qualification */
#define DSMAUX_DCY_QUALIFIED   0x01u  /* DCy has reached engine speed qualification */
#define DSMAUX_DCY_OPCYC       0x02u  /* Postdrive (T15 off) ended this cycle without qualification,
so it was an operation cycle the OBD driving cycle continous with waiting for qualification */
#define DSMAUX_DCY_COMPLETE    0x03u  /* DCy with engine speed qualification has entered postdrive (T15 off) */


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/* Definition of a structure to describe events for customer specific call back functions */
typedef struct
{
    uint8   LstEvtTyp;
    uint8   LstEvtIdxFES;
    uint16  Lst_idxDFC;
} DSMAUX_EvtType;


/**
 TRG = Trigger reference type.
 Integer packed into structure to enable parameter checking */
/***********************************/
typedef struct
{
    uint16 id; /* reference number  */
} DSM_TRGType;



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

MEMLAY_USE_ENVRAM(extern uint8, DSMAUX_ctWUC);
MEMLAY_USE_ENVRAM(extern uint16, DSMAUX_ctObdDCy);
MEMLAY_USE_ENVRAM(extern uint8, DSMAUX_stDCy);

/* declaration of Trigger state variables array */
MEMLAY_USE_ENVRAM(extern uint8, DSMAUX_DTRG[]);

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */


__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMAUX_Postdrive(void);

uint8   DSMAUX_RdLstEvtVal(DSMAUX_EvtType *valBuffer, uint16 *valRdCnt);
uint16  DSMAUX_GetEvtWrtCnt(void);
uint    DSMAUX_ChkEvtValid(DSMAUX_EvtType evt);

uint DSM_GetInitState(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
