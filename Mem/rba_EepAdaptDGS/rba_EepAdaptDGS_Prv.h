/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef _RBA_EEPADAPTDGS_PRIV_H
#define _RBA_EEPADAPTDGS_PRIV_H

#include "Mcu.h"

/**
 ***************************************************************************************************
 * \moduledescription
 *                    EEP Eeprom and Emulation Handler
 *
 * \scope             API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
#define EEP_FIFO_SIZE   8           /* size of Eep-Queue in Mx17 Adapter */
#define EEP_FIFO_IDX_MSK 7          /* queue overflow-handling is done as pointer & EEP_FIFO_IDX_MSK */

typedef unsigned long long uint64_EepAdaptDGS;

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_ENVRAM_64
#include "rba_EepAdaptDGS_MemMap.h"
extern uint64_EepAdaptDGS Eep_EnvRamInfo_u64;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_ENVRAM_64
#include "rba_EepAdaptDGS_MemMap.h"

/* *************************************************************************************************
 * Legacy MEDC17 typedef for data types
 * ********************************************************************************************** */
typedef boolean bool;

typedef enum
{
    EEP_MODE_WRITE,
    EEP_MODE_READ,
    EEP_MODE_INVALIDATE
}Eep_Mode_t;

/* possible states of EEPRAM initialization */
typedef enum
{
    EEP_EEPRAM_PROT_RAM_INVALID    = 0,     /* Protected RAM is invalid (cleared) */
    EEP_EEPRAM_INIT_STARTED,                /* Initialization of EEPRAM started */
    EEP_EEPRAM_INIT_FINISHED,               /* Initialization of EEPRAM finished */
    EEP_EEPRAM_INVALID                      /* Only EEPRAM is invalid (e.g. after migration) */
} Eep_EepRamInit_t;

/* possible states of EEPRAM initialization */
typedef enum
{
    EEP_ENVRAM_PROT_RAM_INVALID    = 0,     /* Protected RAM is invalid (cleared) */
    EEP_ENVRAM_INIT_STARTED,                /* Initialization of Envram started */
    EEP_ENVRAM_INIT_FINISHED,               /* Initialization of Envram finished */
    EEP_ENVRAM_INVALID,                     /* Only Envram is invalid (e.g. after migration) */
    EEP_ENVRAM_CLEAR_REQUEST                /* Envram should be cleared */
} Eep_EnvRamInit_t;


typedef struct
{
    uint8 (* const Eep_FirstInitCallBack_pfn)(void); /* FirstInitialization CallBack-Function */
    const uint8*  adrInitVal_pu8;     /* pointer to the begin of the firstinitialization values */
    const uint8*  adrRepVal_pu8;      /* pointer to the begin of the replacement values */
    const uint8*  adrMigVal_pu8;      /* pointer to the begin of the migration values */
    uint8*        adrEepRam_pu8;      /* pointer to the begin of the Ram-Mirror */
    uint16        xBlkLen_u16;        /* blocklength */
    uint16        stBlkFlags_u16;     /* blockflags */
    uint16        contentHash_u16;    /* content hash of this block */
    uint16        BlkNrForFee_u16;    /* Block number for accesss to Fee */
} Eep_BlkProp_t;

/* Possible status usages of an order queue entry (stUsage_u8 of the order struct) */
typedef enum
{
    EEP_ENTRY_NOTUSED = 0x00,       /* Queue is empty, an order can be placed */
    EEP_ENTRY_USED    = 0x55,       /* Queue is used, an order will be placed */
    EEP_ENTRY_PLACED  = 0xAA        /* An order ist just placed               */
} Eep_Usage_t;

/* Structure of an order queue entry
   An entry contains all information which are necessary to process an EEP order */
typedef struct
{
    uint8*  adDataBuf_pu8;          /* Pointer to data buffer                */
    uint8*  stOrder_pu8;            /* Pointer to order status information   */
    uint16  xBlkIdx_u16;            /* Block index                           */
    uint16  xOfs_u16;               /* Block internal offset in bytes        */
    uint16  numBytes_u16;           /* Number of bytes                       */
    uint8   stMode_u8;              /* Mode of the order (read, write, init) */
    Eep_Usage_t   stUsage_u8;       /* Status of the usage of an entry       */
} Eep_OrderStruct_t;

typedef enum
{
    EEP_WR_INIT,                    /* initialization state of write order handling */
    EEP_WR_RD_BLOCK_BEFORE_WRITE,   /* in case of an element write, the block must be read first */
    EEP_WR_RD_WAIT_READ,            /* wait till reading is finished */
    EEP_WR_PREP_ERROR_HEALING,      /* if error healing is possible, prepare buffer yet */
    EEP_WR_RD_FINISHED,             /* reading finished */
    EEP_WR_WRITE_BLOCK,             /* write block */
    EEP_WR_WAIT_WRITE,              /* wait till write is finished */
    EEP_WR_ERROR,                   /* an error occures, e.g. read before write was not possible */
    EEP_WR_FINISHED                 /* WriteOrder finished */
}Eep_stWrOrder_t;

typedef enum
{
    EEP_RD_INIT,                    /* initialization state of write order handling */
    EEP_RD_BLOCK,                   /* in case of an element write, the block must be read first */
    EEP_RD_WAIT_READ,               /* wait till reading is finished */
    EEP_RD_FINISHED,                /* reading finished */
    EEP_RD_ERROR                    /* an error occures, e.g. read before write was not possible */
}Eep_stRdOrder_t;

typedef enum
{
    EEP_INV_INIT,       /* initialization state of invalidation order */
    EEP_INV_WAIT,       /* wait state of invalidation order */
    EEP_INV_FINISHED,   /* finished state of invalidation order */
    EEP_INV_ERROR
}Eep_stInvOrder_t;

typedef struct
{
    Eep_stWrOrder_t  Eep_stWrOrder_e;
    Eep_stRdOrder_t  Eep_stRdOrder_e;
    Eep_stInvOrder_t Eep_stInvOrder_e;
    uint8 Eep_OrdFifoPlacePos_u8;           /* Will show next free position in order queue
                                               to place an new order. */
    uint8 Eep_OrdFifoWorkPos_u8;            /* Will show order entry which will be processed.
                                               If processing of entry is finished this variable
                                               will show the next entry in queue. */
} Eep_GlobVars_t;
/*
 |  15 |  14 |  13 |  12 |  11 |  10 |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 |     |     |     |     |     |     |     |     |     |     | 1.  |Saved| Moment of | CS  |Full |
 |     |     |     |     |     |     |     |     |ext. |ext. | Init| in  | saving in | in  |Mig. |
 |     |     |     |     |     |     |     |     |write|read |     |Pre- | PostDrive | EEP-| =1  |
 |     |     |     |     |     |     |     |     |perm |perm.|     |drive| End |Begin| RAM |     |
 +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+

*/
/* Bitmasks to get the block flags */
//#define EEP_BLOCK_IN_RAM_MSK    0x0001ul
#define EEP_MIGRATION_MSK       0x0001ul
#define EEP_CHECKSUM_IN_RAM_MSK 0x0002ul
#define EEP_SAVING_BEGPD_MSK    0x0004ul
#define EEP_SAVING_ENDPD_MSK    0x0008ul
#define EEP_SAVING_PREDRIVE_MSK 0x0010ul
#define EEP_FIRSTINIT_VAL_MSK   0x0020ul
#define EEP_EXT_READ_PERM_MSK   0x0040ul
#define EEP_EXT_WRITE_PERM_MSK  0x0080ul

/* Position of the bits inside the block flags */
//#define EEP_BLOCK_IN_RAM_BP     0ul
#define EEP_MIGRATION_MP        0ul
#define EEP_CHECKSUM_IN_RAM_BP  1ul
#define EEP_SAVING_BEGPD_BP     2ul
#define EEP_SAVING_ENDPD_BP     3ul
#define EEP_SAVING_PREDRIVE_BP  4ul
#define EEP_FIRSTINIT_VAL_BP    5ul
#define EEP_EXT_READ_PERM_BP    6ul
#define EEP_EXT_WRITE_PERM_BP   7ul



/* Macros to get parts of the block property table ************************************************/
#define EEP_GET_TYPE_OF_MIGRATION(BLK)  (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_MIGRATION_MSK)
#define EEP_GET_CHECKSUM_IN_RAM(BLK)    (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_CHECKSUM_IN_RAM_MSK)
#define EEP_GET_FIRSTINITVAL(BLK)       (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_FIRSTINIT_VAL_MSK)
#define EEP_GET_EXT_READ_PERM(BLK)      (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_EXT_READ_PERM_MSK)
#define EEP_GET_EXT_WRITE_PERM(BLK)     (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_EXT_WRITE_PERM_MSK)
#define EEP_GET_SAVING_BEGPD(BLK)       (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_SAVING_BEGPD_MSK)
#define EEP_GET_SAVING_ENDPD(BLK)       (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_SAVING_ENDPD_MSK)
#define EEP_GET_SAVING_PREDRIVE(BLK)    (Eep_BlkProp_cas[BLK].stBlkFlags_u16 & EEP_SAVING_PREDRIVE_MSK)

#define EEP_GET_CONTENT_HASH(BLK)           (Eep_BlkProp_cas[BLK].contentHash_u16)
#define EEP_GET_BLK_LENGTH(BLK)             (Eep_BlkProp_cas[BLK].xBlkLen_u16)
#define EEP_GET_CALLBACK(BLK)               (Eep_BlkProp_cas[BLK].Eep_FirstInitCallBack_pfn)
#define EEP_GET_REPLACEMENTVALUES_ADDR(BLK) (Eep_BlkProp_cas[BLK].adrRepVal_pu8)
#define EEP_GET_FIRSTINITVALUES_ADDR(BLK)   (Eep_BlkProp_cas[BLK].adrInitVal_pu8)
#define EEP_GET_MIGVALUES_ADDR(BLK)         (Eep_BlkProp_cas[BLK].adrMigVal_pu8)
#define EEP_GET_EEPRAM_ADDR(BLK)            (Eep_BlkProp_cas[BLK].adrEepRam_pu8)
#define EEP_GET_RAM_CRC(BLK)                (Eep_BlkProp_cas[BLK].adrEepRam_pu8[Eep_BlkProp_cas[BLK].xBlkLen_u16])

#define EEP_GET_BLKID_FOR_FEE(BLK)          (Eep_BlkProp_cas[BLK].BlkNrForFee_u16)

/* internally used interface has changed */
typedef enum
{
    EEP_POSTDRIVE_INI = 0,
    EEP_POSTDRIVE_BGN,
    EEP_POSTDRIVE_END,
    EEP_PREDRIVE,
    EEP_STORE_ALL_BLOCK,    /* store all block in eepram */
    EEP_STORE_WB_BLOCKS,    /* store all blocks with writeback moment */
    EEP_FINISHED
} Eep_stSycPostDrv_t;

/* Possible states of EEP in PostDrive (or PreDrive) */
typedef enum
{
    EEP_POSTDRV_INI,
    EEP_POSTDRV_SEARCHBLKIDX,
    EEP_POSTDRV_SAVEBLK,
    EEP_POSTDRV_SAVEBLK_PENDING,
    EEP_POSTDRV_WAIT
} Eep_PostdrvStates_t;

#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
/* Internal Eep status enumerator */
typedef enum
{
    RBA_EEPADAPTDGS_NO_ORDER_E = 0,             /* No order currently placed */
    RBA_EEPADAPTDGS_RD_ORDER_E,                 /* Read order */
    RBA_EEPADAPTDGS_RD_END_ORDER_E,             /* Read end order */
    RBA_EEPADAPTDGS_WR_ORDER_E,                 /* Write order */
    RBA_EEPADAPTDGS_WR_END_ORDER_E              /* Write end order */
}rba_EepAdaptDGS_OrderType_ten;

/* Internal Eep job data */
typedef struct
{
    rba_EepAdaptDGS_OrderType_ten OrderType_en;  /* Type of current order */
    uint8 numRepOrder_u8;
    boolean stOrderSuccess_b;
}rba_EepAdaptDGS_Order_tst;

#define RBA_EEPADAPTDGS_SUPPLYMEM_PATTERN     0xCAFE                  /* Initial value of CRC16 */
#endif

/* Pattern for handling ram mirror */
#define 	EEP_CRC_COPY_FINISHED 0
#define 	EEP_CRC_START_COPY    1
#define 	EEP_CRC_INVALID       0xCAFED00Ful

#define EEP_STORE_ALL_BLOCKS          0
#define EEP_STORE_SEL_BLOCKS          1

#define RBA_EEPADAPTDGS_START_SEC_CONST_8
#include "rba_EepAdaptDGS_MemMap.h"
    extern const uint8 Eep_DefaultValues_cau8[];
#define RBA_EEPADAPTDGS_STOP_SEC_CONST_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CONST_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    extern const Eep_BlkProp_t Eep_BlkProp_cas[];
#define RBA_EEPADAPTDGS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_32
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint32 Eep_BlkBuf_au32[];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_32
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
    extern void Eep_CopyContentHash2BlkBuffer(uint16 Blocknumber);
    extern uint16 Eep_GetContentHashFromBlkBuffer(uint16 Blocknumber);
    extern uint8 Eep_WrOrder(Eep_OrderStruct_t const *xOrdptr_p);
    extern uint8 Eep_WrOrderForEnvram(Eep_OrderStruct_t const *xOrdptr_p);
    extern uint8 Eep_RdOrder(Eep_OrderStruct_t const *xOrdptr_p);
    extern uint8 Eep_InvOrder(Eep_OrderStruct_t const *xOrdptr_p);
    extern uint8 Eep_PlaceOrder(uint16 xBlkIdx_u16, uint16 xOfs_u16, uint16 numBytes_u16,
                                       void* xBuf_p, uint8* stOrder_pu8, Eep_Mode_t xMode_e);

    //extern uint32 Eep_CalculateCRC32( const uint8*, uint32, uint32);
    extern void Eep_FirstInitIni(void);
    extern void Eep_EepRamIni(void);
    extern boolean Eep_PostDrive(Eep_stSycPostDrv_t SysState_ui);
    extern void Eep_ProcIntIni(void);
    extern void Eep_InitFactoryDataBlock(void);
    extern void Eep_MigrationIni(void);
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
    extern void Eep_EnvRam_100ms(void);
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    extern Eep_GlobVars_t Eep_GlobVars_s;
    extern Eep_FactoryData_t Eep_FactoryData_s;
    extern Eep_OrderStruct_t Eep_OrderFifo_a[EEP_FIFO_SIZE];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EepAdaptDGS_MemMap.h"
    extern boolean   Eep_PostDrv_Active_b;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_BOOLEAN
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"
    extern sint16  Eep_PostdrvBlkIdx_s16;
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_CALIB_8
#include "rba_EepAdaptDGS_MemMap.h"
    extern const volatile uint8  Eep_ClrWrCounter_CW;
    extern const volatile uint8  Eep_EnFirstInit_CW;
    extern const volatile uint8  Eep_EnvRamClr_CW;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_CALIB_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"
    extern volatile Eep_EnvRamInit_t Eep_EnvRamInit_e;
    extern volatile Eep_EepRamInit_t Eep_EepRamInit_e;
    extern Eep_EnvramState_t Eep_EnvramState_s;
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_UNSPECIFIED
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_DEFAULT_RESET_SAFE_8
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint8 Envram_Order_u8;
#if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == FALSE)
    extern uint8 rba_EepAdaptDGS_SupplyMem_Order_u8;
#endif
#define RBA_EEPADAPTDGS_STOP_SEC_DEFAULT_RESET_SAFE_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint8  Eep_StoreAllBlocks_u8;  /* initialization value is EEP_STORE_ALL_BLOCKS = 0 */
    extern uint8  Eep_stPostDrv;
    extern uint8 Eep_OrderStat_u8;
    extern uint8 Eep_EnvRam_stInternal_u8;
    extern uint8 Eep_EnvRam_swtStore_u8;
    /* buffer for the function which read/write power supply memory */
    #if(RBA_EEPADAPTDGS_SUPPLYMEM_AVAILABLE == TRUE)
    extern uint8 rba_EepAdaptDGS_ExtMem_auo[RBA_EEPADAPTDGS_SUPPLYMEM_SIZE_WITH_CRC];
    #endif
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_8
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"
    extern uint16 Eep_MigrationHashValue_u16;
    extern uint16 Eep_stBlk[];
#define RBA_EEPADAPTDGS_STOP_SEC_VAR_CLEARED_16
#include "rba_EepAdaptDGS_MemMap.h"

#define RBA_EEPADAPTDGS_START_SEC_CONST_32
#include "rba_EepAdaptDGS_MemMap.h"
    extern const uint32 Eep_GlobalLayoutHs_cu32;
    extern void (* const Eep_DiagClbck_pfct)(uint16 xBlkIdx_u16, uint8 xMode_e, uint8 stOrder_u8);
#define RBA_EEPADAPTDGS_STOP_SEC_CONST_32
#include "rba_EepAdaptDGS_MemMap.h"

/*_RBA_EEPADAPTDGS_PRIV_H*/
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
