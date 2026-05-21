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


#ifndef _RBA_EEPADAPTDGS_H
#define _RBA_EEPADAPTDGS_H


/**
 ***************************************************************************************************
 * \moduledescription
 *                      EEP Eeprom and Emulation Handler.
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Re-Export Section: include structural comp header if necessary (this should be an exception)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * STC Section: include public header of the structural component Y
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "rba_BswSrv.h"
#include "memlay.h"
//#ifndef _LIBRARYABILITY_H
#include "Fee.h"
#include "rba_EepAdaptDGS_SupplyMem_Cfg.h"

typedef float eep_real32;
typedef double eep_real64;

#define EEP_MAXSINT32       (0x7fffffffl)

#ifndef __E_TARTYP_H
    #ifndef __QA_C_CHECKER
        /* diab compiler supports long long type. */
        /* explicitly define  __use64integers__ for other compilers supporting this type. */
        typedef unsigned long long eep_uint64;
        typedef signed long long   eep_sint64;
    #else
        typedef unsigned long eep_uint64;
        typedef signed long   eep_sint64;
    #endif
#endif
#include "rba_EepAdaptDGS_Cfg.h"

/* In difference to the old Mx17 Eep, all interface specific return values will have the same return value. Mapping of
 * a return value for a central function like Eep_PlaceOrder to the specific return value like in Eep_Write is not
 * necessary anymore! */
typedef enum
{
    EEP_MB_SUCCEEDED = 1,
    EEP_MB_WRG_PARAM,
    EEP_MB_BLK_NOT_IN_RAM,
    EEP_MB_SWOFF_ACTIVE,
    EEP_MB_WRG_CHKSUM,
    EEP_MB_ACCEPTED,
    EEP_MB_FIFO_FULL
}Eep_IndpFuncRetValues_t;

/* Values of function Eep_WriteRam */
#define EEP_WRITERAM_I_SUCCEEDED        EEP_MB_SUCCEEDED
#define EEP_WRITERAM_E_WRG_PARAM        EEP_MB_WRG_PARAM
#define EEP_WRITERAM_E_BLK_NOT_IN_RAM   EEP_MB_BLK_NOT_IN_RAM
#define EEP_WRITERAM_E_SWOFF_ACTIVE     EEP_MB_SWOFF_ACTIVE

/* Values of function Eep_InitRam */
#define EEP_INITRAM_I_SUCCEEDED         EEP_MB_SUCCEEDED
#define EEP_INITRAM_E_WRG_PARAM         EEP_MB_WRG_PARAM
#define EEP_INITRAM_E_BLK_NOT_IN_RAM    EEP_MB_BLK_NOT_IN_RAM
#define EEP_INITRAM_E_SWOFF_ACTIVE      EEP_MB_SWOFF_ACTIVE

/* Values of function Eep_ReadRam */
#define EEP_READRAM_I_SUCCEEDED         EEP_MB_SUCCEEDED
#define EEP_READRAM_E_WRG_PARAM         EEP_MB_WRG_PARAM
#define EEP_READRAM_E_BLK_NOT_IN_RAM    EEP_MB_BLK_NOT_IN_RAM
#define EEP_READRAM_E_WRG_CHKSUM        EEP_MB_WRG_CHKSUM

/* Values of function Eep_Read */
#define EEP_READ_I_ACCEPTED             EEP_MB_ACCEPTED
#define EEP_READ_W_FIFO_FULL            EEP_MB_FIFO_FULL
#define EEP_READ_E_WRG_PARAM            EEP_MB_WRG_PARAM
#define EEP_READ_E_SWOFF_ACTIVE         EEP_MB_SWOFF_ACTIVE

/* Values of function Eep_Write */
#define EEP_WRITE_I_ACCEPTED            EEP_MB_ACCEPTED
#define EEP_WRITE_W_FIFO_FULL           EEP_MB_FIFO_FULL
#define EEP_WRITE_E_WRG_PARAM           EEP_MB_WRG_PARAM
#define EEP_WRITE_E_SWOFF_ACTIVE        EEP_MB_SWOFF_ACTIVE

/* Values of function Eep_Init */
#define EEP_INIT_I_ACCEPTED             EEP_MB_ACCEPTED
#define EEP_INIT_W_FIFO_FULL            EEP_MB_FIFO_FULL
#define EEP_INIT_E_WRG_PARAM            EEP_MB_WRG_PARAM
#define EEP_INIT_E_SWOFF_ACTIVE         EEP_MB_SWOFF_ACTIVE

/* Values of function Eep_GetInitValues */
#define EEP_GETINIT_I_SUCCEEDED         EEP_MB_SUCCEEDED
#define EEP_GETINIT_E_WRG_PARAM         EEP_MB_WRG_PARAM


/* possible values for the return-value of writing eep- and envram via tester

 |  15 |  14 |  13 |  12 |  11 |  10 |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 |     |     |     |     |     |     |     |     |     |     |     |     |     |     |WRONG|     |
 | not | not | not | not | not | not | not | not | not | not | not | not |QUEUE|WRITE| CRC |READY|
 | used| used| used| used| used| used| used| used| used| used| used| used|FULL |ERROR| IN  |     |
 |     |     |     |     |     |     |     |     |     |     |     |     |     |     |EPRAM|     |
 +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
*/
enum
{
    EEP_EEP_ENV_CLEAR       = 0x00,
    EEP_EEP_ENV_FINISHED    = 0x01,
    EEP_EEP_ENV_CRC_ERROR   = 0x02,
    EEP_EEP_ENV_WRITE_ERROR = 0x04,
    EEP_EEP_ENV_QUEUE_FULL  = 0x08
};


/* Possible order status information values */
typedef enum
{
    EEP_ORDERSTAT_I_NOT_STARTED = 0,
    EEP_ORDSTAT_I_SUCCEEDED,
    EEP_ORDSTAT_I_PENDING,
    EEP_ORDSTAT_W_REPL_VALUES,
    EEP_ORDSTAT_W_HIST_VALUES,
    EEP_ORDSTAT_W_INVLD_VALUES,
    EEP_ORDSTAT_E_ABORTED
} Eep_OrdStat_t;


/* Possible values for function parameter xType_u8 of function Eep_Init */
typedef enum
{
    EEP_INIT_FIRSTINIT_VALUES     = 0xA0,
    EEP_INIT_REPLACE_VALUES       = 0xA1,
    EEP_INIT_DEFAULT_VALUES       = 0xA2
} Eep_InitValues_t;


/* Possible values for function parameter xType_u8 of function Eep_GetInitValues */
typedef enum
{
    EEP_GET_FIRSTINIT_VALUES      = 0xB0,
    EEP_GET_REPLACE_VALUES        = 0xB1
} Eep_GetInitValues_t;

/* internal state variable values, used if function for storing eep-ram by tester is used */
typedef enum
{
    EEP_WRITE_ENVRAM          = 0x00,
    EEP_WAIT_WRITE_ENVRAM     = 0x01,
    EEP_ENVRAM_FINISHED       = 0x02
} Eep_StoreEnvram_t;

/* internal state variable values, used if function for storing eep-ram by tester is used */
typedef enum
{
    EEP_EEPRAM_SEARCHBLK          = 0x00,
    EEP_EEPRAM_WAIT_WRITE_BLK     = 0x01,
    EEP_EEPRAM_WRITE_BLK_FINISHED = 0x02
} Eep_StoreEepram_t;

/* internal abort-condition of function which can be used for storing the eep-ram by tester */
typedef enum
{
    EEP_EEPRAM_ORDER_NOT_SEND     = 0x00,
    EEP_EEPRAM_ORDER_ACCEPTED     = 0x01,
    EEP_EEPRAM_ORDER_DENIED       = 0x02
} Eep_BlkFound_t;

#define EEP_STAT_INI_RUN_MSK          0x0001u
#define EEP_STAT_INI_ORGVAL_MSK       0x0002u
#define EEP_STAT_INI_REPLVAL_MSK      0x0004u
#define EEP_STAT_INI_DEFVAL_MSK       0x0008u
#define EEP_STAT_INI_HISTVAL_MSK      0x0010u
#define EEP_STAT_FINIT_RUN_MSK        0x0020u
#define EEP_STAT_FINIT_VALUES_MSK     0x00C0u
#define EEP_STAT_FINIT_CALLBERR_MSK   0x0100u
#define EEP_STAT_MIGRATION_RUN_MSK    0x0200u
#define EEP_STAT_MIGRATION_VALUES_MSK 0x0C00u
#define EEP_STAT_SWOFF_RUN_MSK        0x1000u
#define EEP_STAT_SWOFF_OK_MSK         0x2000u
#define EEP_STAT_RD_ERROR_MSK         0x4000u
#define EEP_STAT_WR_ERROR_MSK         0x8000u

#define EEP_UPDATE_BLK_STATE(BLK,VAL)       (Eep_stBlk[BLK] |= (VAL))

#define EEP_STAT_INI_RUN_BP           0
#define EEP_STAT_INI_ORGVAL_BP        1
#define EEP_STAT_INI_REPLVAL_BP       2
#define EEP_STAT_INI_DEFVAL_BP        3
#define EEP_STAT_INI_HISTVAL_BP       4
#define EEP_STAT_FINIT_RUN_BP         5
#define EEP_STAT_FINIT_VALUES_BP      6
#define EEP_STAT_FINIT_CALLBERR_BP    8
#define EEP_STAT_MIGRATION_RUN_BP     9
#define EEP_STAT_MIGRATION_VALUES_BP  10
#define EEP_STAT_SWOFF_RUN_BP         12
#define EEP_STAT_SWOFF_OK_BP          13
#define EEP_STAT_RD_ERROR_BP          14
#define EEP_STAT_WR_ERROR_BP          15


/*  Returnvalue of Eep_GetState
                   ============
                                     +-------------------------------- EEP_INIT_MSK
                                     | +------------------------------ EEP_READ_MSK
                                     | | +---------------------------- EEP_WRITE_MSK
                                     | | | +-------------------------- EEP_REINIT_INI_MSK
                                     | | | | +------------------------ EEP_ENVRAM_INI_MSK
                                     | | | | | +---------------------- EEP_RAM_INI_MSK
                                     | | | | | | +-------------------- EEP_FIRSTINIT_INI_MSK
                                     | | | | | | | +------------------ EEP_PREDRV_RUN_MSK
                                     | | | | | | | | +---------------- EEP_PREDRV_REQUEST_MSK
                                     | | | | | | | | | +-------------- EEP_ENDPD_RUN_MSK
                                     | | | | | | | | | | +------------ EEP_ENDPD_REQUEST_MSK
                                     | | | | | | | | | | | +---------- EEP_BEGPD_RUN_MSK
                                     | | | | | | | | | | | | +-------- EEP_BEGPD_REQUEST_MSK
                                     | | | | | | | | | | | | | +------ EEP_NORMAL_RUN_MSK
                                     | | | | | | | | | | | | | | +---- EEP_SHUTDWN_RUN_MSK
                                     | | | | | | | | | | | | | | | +-- EEP_INI_RUN_MSK
          memorymedia specific       | | | | | | | | | | | | | | | |
    |<----------------------------->|V V V V V V V V V V V V V V V V
    +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
    | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |
    +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
     A A A A A A A A A A A A A A A A|<----------------------------->|
     | | | | | | | | | | | | | | | ||    memorymedia independent
     | | | | | | | | | | | | | | | ||
     | | | | | | | | | | | | | | | ||<- EEP_MEMSPEC_STATE_OFF (offset of memory specific errors)
     | | | | | | | | | | | | | | | |
     | | | | | | | | | | | | | | | |
     | | | | | | | | | | | | | | | +-- EEP_SECTOR_CHANGE_MSK (only in case of eeprom-emulation)
     | | | | | | | | | | | | | | +---- EEP_SECTOR_ERASE_MSK (only in case of eeprom-emulation)
     | | | | | | | | | | | | | +------
     | | | | | | | | | | | | +--------
     | | | | | | | | | | | +----------
     | | | | | | | | | | +------------
     | | | | | | | | | +--------------
     | | | | | | | | +----------------
     | | | | | | | +------------------
     | | | | | | +--------------------
     | | | | | +----------------------
     | | | | +------------------------
     | | | +--------------------------
     | |+-----------------------------
     | +------------------------------
     +--------------------------------
*/
#define EEP_MEMSPEC_STATE_OFF       16                              /* offset of the memoryspecific states */

/* Main states of EEP */
/* these enumerators are also used as value into the interface Eep_GetState and it is not allowed to change
   interfaces anymore !!! */
typedef enum
{
    EEP_SHUTDWN_RUN    = 0,      /* Polling mode required, because scheduling is off */
    EEP_INI_RUN        = 1,      /* Polling mode required, because scheduling is off */
    EEP_MIGRATION_RUN  = 2,
    EEP_INI_INTERNAL   = 3,
    EEP_NORMAL_RUN     = 4,
    EEP_BEGPD_REQUEST  = 5,
    EEP_BEGPD_RUN      = 6,
    EEP_ENDPD_REQUEST  = 7,
    EEP_ENDPD_RUN      = 8,
    EEP_PREDRV_REQUEST = 9,
    EEP_PREDRV_RUN     = 10,
    EEP_FIRSTINIT_INI  = 11,     /* Polling mode required, because scheduling is off                   */
    EEP_RAM_INI        = 12,     /* Polling mode required, because scheduling is off                   */
    EEP_ENVRAM_INI     = 13,     /* Polling mode required, because scheduling is off                   */
    EEP_REINIT_INI     = 14,     /* Polling mode required, because scheduling is off                   */
    EEP_DUMMY = EEP_MAXSINT32    /* Dummy enum for compability for enum definition between IFX and JDP */
} Eep_MainState_t;

/* The arrangement of this enumerator is defined intentionally in such a way. The xzy_INI values
   must be after EEP_NORMAL_RUN because the functions who place an order will only accept an order
   if EEP is in EEP_INI_RUN, EEP_SHUTDWN_RUN or EEP_NORMAL_RUN mode.
   This is guaranteed by: if (Eep_stMain <= EEP_NORMAL_RUN).
   If EEP is in EEP_INI_RUN or EEP_SHUTDWN_RUN mode a special loop must be done to call order
   processing processes without support of time slots.
   To use EEP in ShutDown after destructive RAM test a special ini function must be called. */
#define EEP_INI_RUN_MSK             (1 << EEP_INI_RUN)              /* mask, generated from Eep_MainState define      */
#define EEP_SHUTDWN_RUN_MSK         (1 << EEP_SHUTDWN_RUN)          /* mask, generated from Eep_MainState define      */
#define EEP_NORMAL_RUN_MSK          (1 << EEP_NORMAL_RUN)           /* mask, generated from Eep_MainState define      */
#define EEP_BEGPD_REQUEST_MSK       (1 << EEP_BEGPD_REQUEST)        /* mask, generated from Eep_MainState define      */
#define EEP_BEGPD_RUN_MSK           (1 << EEP_BEGPD_RUN)            /* mask, generated from Eep_MainState define      */
#define EEP_ENDPD_REQUEST_MSK       (1 << EEP_ENDPD_REQUEST)        /* mask, generated from Eep_MainState define      */
#define EEP_ENDPD_RUN_MSK           (1 << EEP_ENDPD_RUN)            /* mask, generated from Eep_MainState define      */
#define EEP_PREDRV_REQUEST_MSK      (1 << EEP_PREDRV_REQUES)        /* mask, generated from Eep_MainState define      */
#define EEP_PREDRV_RUN_MSK          (1 << EEP_PREDRV_RUN)           /* mask, generated from Eep_MainState define      */
#define EEP_FIRSTINIT_INI_MSK       (1 << EEP_FIRSTINIT_INI)        /* mask, generated from Eep_MainState define      */
#define EEP_RAM_INI_MSK             (1 << EEP_RAM_INI)              /* mask, generated from Eep_MainState define      */
#define EEP_ENVRAM_INI_MSK          (1 << EEP_ENVRAM_INI)           /* mask, generated from Eep_MainState define      */
#define EEP_REINIT_INI_MSK          (1 << EEP_REINIT_INI)           /* mask, generated from Eep_MainState define      */
#define EEP_WRITE_MSK               (1 << (EEP_REINIT_INI + 1))     /* additional mask, based on main-state define    */
#define EEP_READ_MSK                (1 << (EEP_REINIT_INI + 2))     /* additional mask, based on main-state define    */
#define EEP_INIT_MSK                (1 << (EEP_REINIT_INI + 3))     /* additional mask, based on main-state define    */

#define EEP_SECTOR_CHANGE_MSK       (1 << EEP_MEMSPEC_STATE_OFF)
#define EEP_SECTOR_ERASE_MSK        (1 << (EEP_MEMSPEC_STATE_OFF+1))


/* Define used in SYC to detect that ENVRAM will be saved in SHUTDOWN */
#define EEP_ENVRAM_IN_SHUTDOWN

/* Defines to get the blockindex of the requested block */
#define EEP_GET_BLK_IDX1(blkindx,ofs,numbytes) (blkindx)
#define EEP_GET_BLK_IDX(blockname) EEP_GET_BLK_IDX1(blockname)

/* Defines to get the blocklength of the requested block */
#define EEP_GET_LEN_IDX1(blkindx,ofs,numbytes) (numbytes)
#define EEP_GET_LEN_IDX(blockname) EEP_GET_LEN_IDX1(blockname)

/* Possible states in detection of codeword to start a first initialization */
typedef enum
{
    EEP_CHECK_REINIT = 0x00,
    EEP_READ_FACTORY_BLOCK,
    EEP_CHECK_READ_FACTORY_BLOCK,
    EEP_CHECK_WRITE
} Eep_CheckRestartFirstInit_t;

#define EEP_NO_NEW_FIRSTINIT    0xAA        /* Default value for Eep_EnFirstInitialization_CW */
#define EEP_START_NEW_FIRSTINIT 0xBB        /* Value for Eep_EnFirstInitialization_CW to indicate a new
                                               first- or reintialization via CodeWord (first part) */
#define EEP_DO_NEW_FIRST_INIT   0xCC        /* Value for Eep_EnFirstInitialization_CW to indicate a new
                                               first- or reintialization via CodeWord (second part) */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
    /* Prototypes auf API Functions */
    extern uint8  Eep_Read            (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xRdBuf_p, uint8* stOrder_pu8);
    extern uint8  Eep_Write           (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xWrBuf_p, uint8* stOrder_pu8);
    extern uint8  Eep_ReadRam         (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xRdBuf_p);
    extern uint8  Eep_WriteRam        (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, void* xWrBuf_p);
    extern uint8  Eep_Init            (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, Eep_InitValues_t xType_e, uint8* stOrder_pu8);
    extern uint8  Eep_InitRam         (uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16, Eep_InitValues_t xType_e);
    extern uint8  Eep_GetInitValues   (uint16 xBlkIdx_u16,  uint16 xOfs_u16, uint16 numBytes_u16, Eep_GetInitValues_t xType_e,void* xBuf_p);
    extern boolean   Eep_GetRdPerm    (uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16);
    extern boolean   Eep_GetWrPerm    (uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16);
    extern void   Eep_EraseEnvRam     (void);   // currently not implemented, but necessary in future
    extern boolean   Eep_TrigEraseEnvRam (void);   // currently not implemented, but necessary in future
    extern boolean   Eep_PrepareJumpToCB (void);   // currently not implemented, but MAYBE necessary in future
    extern uint32 Eep_StoreEepram(void);
    extern uint32 Eep_StoreEnvram(void);
    extern uint32 Eep_GetState(void);
    extern void   Eep_StoreAllEepRamBlocks(uint16 xEepRamSavMode_u16);
    extern uint16 Eep_ReadBlockStatus(uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16);

    /* Prototypes auf required processes */
    extern void   Eep_Proc_Ini        (void);
    extern void   Eep_Proc_IniEnd     (void);
    extern void   Eep_EnvRam_Proc_Ini (void);   // currently not implemented, but necessary in future

    /* Prototypes for functions which are required e.g. by SyC */
    extern void     Eep_ShutDownIni     (void);   // currently not implemented, but necessary in future
    extern boolean  Eep_EnvRamShutDown  (void);   // currently not implemented, but necessary in future
    extern boolean  Eep_PreDrive_End    (void);
    extern boolean  Eep_Postdrive_Bgn   (void);
    extern boolean  Eep_Postdrive_End   (void);
    extern boolean  Eep_Shutdown_Proc   (void);
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE_SLOW
#include "rba_EepAdaptDGS_MemMap.h"
    extern void   Eep_100ms_Proc      (void);
    extern void   Eep_Main_Proc       (void);
    extern void   Eep_StateMon_100ms  (void);
#define RBA_EEPADAPTDGS_STOP_SEC_CODE_SLOW
#include "rba_EepAdaptDGS_MemMap.h"

extern void     Eep_OrderFifoProc (void);
extern Eep_MainState_t Eep_stMain;

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_16
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint16 Eep_ctCallWrFkt;
    extern uint16 Eep_xBlockIndex_u16;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_16
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint16 Eep_ctMaxCallWrFkt;
    extern uint16 Eep_ctAbsCallWrFkt;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint8 Eep_EnvRamInvld;
    extern uint8 Eep_EnvRamHist;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
#endif

