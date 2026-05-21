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

#ifndef _EPMERR_TRACE_PROT_H
#define _EPMERR_TRACE_PROT_H


/*
 ***************************************************************************************************
 * Atomic generated includes not allowed but no other way is possible
 ***************************************************************************************************
 */
#include "epmerr_trace_dat.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Atomic generated includes not allowed but no other way is possible
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* EpmErr_stCntrlBuffer.StatusBitField */
#define EPMERR_CNTRLOVFFLG_POS       0  /* Information buffer overflow                   */
#define EPMERR_CNTRLEVLNINDCR_POS    1  /* Error evaluation synchronisation indicator    */
#define EPMERR_CNTRLEVLNACTV_POS     2  /* Error evaluation active                       */
#define EPMERR_CNTRLEVLNREQD_POS     3  /* Error evaluation request flag                 */
#define EPMERR_CNTRL_4_POS           4  /*                                               */
#define EPMERR_CNTRL_5_POS           5  /*                                               */
#define EPMERR_CNTRL_6_POS           6  /*                                               */
#define EPMERR_CNTRL_7_POS           7  /*                                               */

/* EpmErr_stInfoBuffer.StatusBitField */
#define EPMERR_ERRREACTN_REQD_POS    0 /*  error reaction is requested                   */
#define EPMERR_ERRREACTN_SUPP_POS    1 /*  error reaction is suppressed                  */
#define EPMERR_ERRREACTN_DONE_POS    2 /*  error reaction is triggered / done            */
#define EPMERR_INFOENTRYUSD_POS      3 /* Entry in buffer is used                        */
#define EPMERR_INFOENTRYVLD_POS      4 /* Entry in buffer is valid                       */
#define EPMERR_INFOADDINFOVLD_POS    5 /* additional error information is available      */
#define EPMERR_INFO_6_POS            6 /*                                                */
#define EPMERR_INFO_7_POS            7 /*                                                */

/* pattern for PORST detection */
#define EPM_RESET_RSTPATTERN  0xABCD1234ul

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
 /* definition of additional error information structure */
typedef struct
{
    uint32   AddInfo1_u32;
    uint32   AddInfo2_u32;
    uint32   AddInfo3_u32;
    uint32   AddInfo4_u32;
} EpmErr_AddInfo_t;

typedef enum
{
    EPMERR_NO_ERR_E             = 0,         // no error detected
    EPMERR_RPRT_E               = 1,         // error reporting
    EPMERR_RESYNC_E             = 2,         // Epm resynchronisation
    EPMERR_INTERR_E             = 3,         // Internal error handler error -> Epm resynchronisation
    EPMERR_RSTRT_E              = 4,         // ECU restart
    EPMERR_NUM_ERR_CLASS_MAX_E  = 5,         // maximum number of error classes
	EPMERR_ERRCLASS_DUMMY       = MAXSINT32  // dummy to satisfy compiler dependencies
} EpmErr_ErrClass_t;

typedef struct
{
    uint8   numNxtFreeEntry_u8;
    uint8   stStsByte_u8;
} EpmErr_stErrCntrl_t;

typedef struct
{
    Epm_ModId_t          numModuleId_u8;
    EpmErr_ErrClass_t    numErrClass_s32;
    EpmErr_ErrClass_t    stErrReac_s32;
    uint32               tiErrorOccurence_u32;
    uint32               numCoreId_u32;
    uint32               AddInfo1_u32;
    uint32               AddInfo2_u32;
    uint32               AddInfo3_u32;
    uint32               AddInfo4_u32;
    uint8                numErrId_u8;
    uint8                stStsByte_u8;
} EpmErr_stErrInfo_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
extern const EpmErr_stErrInfo_t EpmErr_stErrInfoFldNvMRomBlk_cst[];

/*
 ***************************************************************************************************
 * extern-declarations for owned messages
 ***************************************************************************************************
 */
extern uint16 NvM_Prv_idConfigStored_u16;

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
extern void EpmErr_TraceErrRprt(Epm_ModId_t             Module_Id,
                                EpmErr_ErrClass_t       Error_class,
                                uint8                   Error_number,
                                const EpmErr_AddInfo_t  *AddInfo_ptr);

/* _EPMERR_TRACE_PROT_H */
#endif
