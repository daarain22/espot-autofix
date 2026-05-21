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


/**
 ***************************************************************************************************
 * \moduledescription
 *              header file for DME module
 *
 * \scope           API
 ***************************************************************************************************
 */
#ifndef RBA_DME_PRV_H
#define RBA_DME_PRV_H

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* check presence of required includes */
#ifndef MCU_RB_MACHINE_FAM
#  error "MCU_RB_MACHINE_FAM is missing."
#endif
#ifndef RBA_MEMLAY_DS0_START
#  error "RBA_MEMLAY_DS0_START is missing."
#endif

/* Todo: to be generated from configuration */
#define RBA_DME_PTA_INIT      /* minimal PTA initialization */
#define RBA_DME_PTA_READ      /* PTA read (requ. PTA Init.) */
#define RBA_DME_PTA_WRITE     /* PTA write (requ. PTA Read) */
#define RBA_DME_OVL           /* OVL calibration            */

#define RBA_DME_NUM_MAX_COPY         (64u)     /* maximum number of bytes to copy */

#ifdef RBA_MEMLAY_EDRAM_START
#define RBA_DME_DATA_RETENTION_RAM
#endif

//#define RBA_DME_CYCLIC_CALIBRATION

/* enable DME debug traps */
//#define RBA_DME_DEBUG

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#define RBA_DME_OFFSET_NONCACHED           0x20000000u
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define RBA_DME_OFFSET_NON_OVL             0xF8000000u
#else
#error "Machine family not supported."
#endif

/* Array sizes for free memory handling */
#define RBA_DME_NUM_CAL_RAM_FREE  5u    /* Number of free areas handled by driver. Must be larger or equal than */
                                        /* any of the initialisation arrays in rba_Dme_CalibrationRam_cst */

/* machine and memory type dependent initialisation values for elements of rba_Dme_pst->Ovl_st */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/* Ovl size for tc1.6.1:                      32 - 128k   */
#define RBA_DME_MIN_OVLSIZE     0x20u
#define RBA_DME_MAX_OVLSIZE  0x20000u
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
/* Ovl size for JDP:                          32 - 8M, however on ST Dev3+ the PFLASH_0/1 border is 256k aligned */
#define RBA_DME_MIN_OVLSIZE     0x20u
#define RBA_DME_MAX_OVLSIZE  0x40000u
#else
#error "Machine type not supported."
#endif

/* Bits for rba_Dme_pst->stEnable_u8 */
#define RBA_DME_ENABLE_PTA          0x01u   /* serial calibration method DSERAP=PTA  */
#define RBA_DME_ENABLE_OVL          0x02u   /* serial calibration method overlay     */
#define RBA_DME_ENABLE_EDRAM        0x04u   /* EDRAM                                 */
#define RBA_DME_ENABLE_EXT_CAL_HW   0x08u   /* external calibration hardware uses OVL+EDRAM */

/* Bit for CalibrationRam */
#define RBA_DME_IS_OVL          0x01uL

#if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
/* On ST Dev3+ the RAM usable for overlay depends on PFLASH block. */
#define RBA_DME_PFLASH_0_START    0x093C0000u
#endif

#define RBA_DME_MIN(a, b) (((a) < (b)) ? (a) : (b))
#define RBA_DME_MAX(a, b) (((a) > (b)) ? (a) : (b))

/* Todo */
#define rba_Dme_stOverlayMethodOnly_C       0

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
# if (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)
/* Endinit is only required for Device 3 A-sample */
#  define RBA_DME_SET_SCU_OVCCON(value)         \
            Mcu_Rb_ResetEndInitSfty();          \
            SCU.OVCCON = (value);               \
            Mcu_Rb_SetEndInitSfty()
# else
#  define RBA_DME_SET_SCU_OVCCON(value) rba_BswSrv_SyncWrite32(&SCU.OVCCON, (value))
# endif
/* MISRA RULE 19.10 VIOLATION: () enclosing is not possible for structure elements in C-Language */
# if (MCU_RB_NR_OF_AVL_CORES == 1)
#  define RBA_DME_SET_ALL_OVC(element, value)   \
            OVC0.element  = (value)
# elif (MCU_RB_NR_OF_AVL_CORES == 2)
#  define RBA_DME_SET_ALL_OVC(element, value)   \
            OVC0.element  = (value);            \
            OVC1.element  = (value)
# elif (MCU_RB_NR_OF_AVL_CORES == 3)
#  define RBA_DME_SET_ALL_OVC(element, value)   \
            OVC0.element  = (value);            \
            OVC1.element  = (value);            \
            OVC2.element  = (value)
# else
#  error "Error: number of Cores not supported"
# endif
#endif

/* state of rba_Dme driver, shows which functionality is active */
#define RBA_DME_ST_BUSY_WRITE_COMPARE   (RBA_DME_ST_BUSY     ) /* write in progress: compare data            */
#define RBA_DME_ST_BUSY_WRITE_COPY      (RBA_DME_ST_BUSY + 1u) /* write in progress: allocate memory         */
#define RBA_DME_ST_BUSY_WRITE_COPY_OVL  (RBA_DME_ST_BUSY + 2u) /* write in progress: allocate overlay memory */
#define RBA_DME_ST_BUSY_WRITE_DO        (RBA_DME_ST_BUSY + 3u) /* write in progress: copy changed data       */
#define RBA_DME_ST_BUSY_CHECKSUM_CRC32  (RBA_DME_ST_BUSY + 4u) /* calculates checksum: crc32                 */
#define RBA_DME_ST_BUSY_CHECKSUM_ADD12  (RBA_DME_ST_BUSY + 5u) /* calculates checksum: add uint8 to uint16   */

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */

/* Real address of current memory block */
typedef struct
{
    uint32 adrData_u32;
    uint16 numData_u16;
    uint16 stIsRam_u16;
}rba_Dme_MemoryBlock_tst;

/* Real address of current memory block */
typedef struct
{
    sint32 ctGroup_s32;
    uint32 adNextGroup_u32;
}rba_Dme_PtaGroup_tst;

/* Calibration RAM to be used */
typedef struct
{
    uint32 adrStart_u32; /* Start address */
    uint32 adrNext_u32;  /* Address behind last Byte. */
                        /* When last bit is set, memory can be used for overlay */
}rba_Dme_CalibrationRamArea_tst;

typedef struct
{
    rba_Dme_CalibrationRamArea_tst IntRam_ast[RBA_DME_NUM_CAL_RAM_FREE];
    #ifdef RBA_MEMLAY_EDRAM_START
    rba_Dme_CalibrationRamArea_tst EdRam_ast[RBA_DME_NUM_CAL_RAM_FREE];
    #endif
} rba_Dme_CalibrationRam_tst;

typedef struct
{
    uint32 adrRequest_u32;          /* start address of action (write or checksum)                */
    void*  Buffer_pv;               /* pointer to data for action (write data or checksum)        */
    uint32 numBytes_u32;            /* number of bytes for action                                 */
    uint32 numBytesProcessed_u32;   /* number of bytes already processed                          */
    uint8  ctCalPage_u8;            /* calibration page used for action requested by tool         */
    uint8  stRequest_u8;            /* current action, must only be activated by rba_Dme_SetAction() */
                                    /* Modifying values < RBA_DME_ST_BUSY is only allowed under Lock */
                                    /* Modifying values > RBA_DME_ST_BUSY is only allowed in      */
                                    /* background task or if stInhibitBackground_u8 is set        */
    uint8  stRequestCyclicCal_u8;   /* modifier for write action: cyclic calibration,             */
                                    /* cleared by rba_Dme_SetAction()                             */
    uint8  stInhibitBackground_u8;  /* Inhibit Background action, to prevent race conditions with */
                                    /* direct actions in Dme_Write() on multicore systems.        */
                                    /* Must be set before activation of stRequest_u8              */
                                    /* Cleared before end of direct action                        */
                                    /* Todo: only required on multicore systems */
}rba_Dme_UserData_tst;

/* RBA_DME_OVL only */
typedef struct rba_Dme_OvlSet_st
{
    uint32  adrRedirect_u32;            /* redirected address, 0 if Ovl disabled */
    uint32  adrTarget_u32;              /* Overlay address to be replaced        */
    uint32  Mask_u32;                   /* Overlay address mask                  */
    struct rba_Dme_OvlSet_st *Next_pst; /* next element of link chain            */
} rba_Dme_OvlSet_tst;

typedef struct
{
    rba_Dme_OvlSet_tst OvlSet_st;               /* first element of link chain for overlay register mirror */
    uint32 stOvlEnable_au32[RBA_DME_NUM_PAGE]; /* 2 overlay enable bit arrays */
}rba_Dme_Ovl_tst;

/* RBA_DME_PTA only */
typedef struct
{
    /* array with addresses of all avail. pages */
    uint32* adrPage_apu32[RBA_DME_NUM_PAGE];
    uint32* adrVectTabReference_pu32;
}rba_Dme_Pta_tst;

typedef struct
{
    /* pointer to flash ref. vecttable */
    uint32* adrVectTabFlash_pu32;
    uint32  numVectTabElement_u32;
}rba_Dme_PtaConfig_tst;

/* Todo: auto conf */
typedef struct
{
    #ifdef RBA_DME_OVL
    rba_Dme_Ovl_tst Ovl_st;
    #endif

    #ifdef RBA_DME_PTA_INIT
    rba_Dme_Pta_tst Pta_st;
    #endif

    /* Variables for Copy: additionally initialized on DME-Reset */
    uint32* CopyDestStart_pu32; /* Copy Destination: NULL_PTR = nothing allocated */
    uint32  numCopyDone_u32;    /* number of Bytes already copied */
    uint32  numCopy_u32;        /* number of Bytes for copy */
    #ifdef RBA_DME_OVL
    uint32  adrCopyFlashLimit_u32; /* number of Bytes for which flash content is valid (only used in rba_Dme_WriteCopyOvl and rba_Dme_OvlAlloc) */
    #endif

    /* Free RAM available for dynamic calibration using Overlay and PTA method */
    #if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
    rba_Dme_CalibrationRamArea_tst RamFree_ast[RBA_DME_NUM_CAL_RAM_FREE];
    #endif

    #ifdef RBA_DME_DATA_RETENTION_RAM
    /* checksum entries for data retention */
    uint32  DataRetentionChecksum_u32;
    uint32  BlockRetentionChecksum_u32;
    /* Start of area which is allocated from EEC driver */
    uint32  adrEdramAllocStart_u32;
    #endif

    /* current active page in ECU */
    uint8   ctCalPageEcu_u8;

    /* Init: user for background task */
    uint8   ctBackgroundUser_u8;

    /* enable calibration methods. For meaning of bits see RBA_DME_ENABLE_... */
    /* Only set in Init or under protection of SchM_Enter_rba_Dme_SetCalPage(). */
    uint8   stEnable_u8;

    /* DME reset state */
    uint8   stReset_u8;

    /* user action to be canceled (lower 8 bit for user id)*/
    uint16  stUserActionCancel_u16;

    #ifdef RBA_DME_CYCLIC_CALIBRATION
    uint8   stCyclicCal_u8;     /* Cyclic calibration active flag. Transition to FALSE only in DME reset. */
    uint8   stCyclicCalOvl_u8;  /* Cyclic overlay calibration active flag. Transition to FALSE only in DME reset state. */
    uint8   ctCyclicCalUser_u8; /* is only valid if stCyclicCal_u8 is 0, not cleared by rba_Dme_ResetDo() */
    #endif
}rba_Dme_tst;

#ifdef RBA_DME_DEBUG
typedef struct
{
    uint32 ticks_u32;
    uint8  var0_u8;
    uint8  var1_u8;
    uint8  var2_u8;
    uint8  var3_u8;
    uint32 var4_u32;
    uint32 var5_u32;
}rba_Dme_DebugLog_tst;

typedef struct
{
    uint32 tiCsDataRetention_u32;
    uint8 ctLog_u8;
    rba_Dme_DebugLog_tst Log_ast[10];
}rba_Dme_Debug_tst;
#endif

/*
 *********************************************************************
 * Import of linker labels
 *********************************************************************
 */
#define RBA_DME_START_SEC_LABEL_ONLY
#include "rba_Dme_MemMap.h"
/* RBA_DME_PTA only */
extern uint32 __PTA_STARTVECT[];        /* vecttab for PTA data begin   */
extern uint32 __PTA_ENDVECT[];          /* PTA vecttab end pointer       */
extern uint32 __PTAVECT_SIZE[];         /* PTA vecttab size             */
extern uint32 __DME_VECTTAB_ELEMENTS[]; /* number of vectors in vecttab */
extern uint32 __PTA_DATA_START[];
extern uint32 __PTA_DATA_END[];
extern uint32 __PTA_DATA0_END[];

/* Memory for DSERAP dataset variants */
extern uint32 __VDS_FREE_START[];
extern uint32 __VDS_FREE_END[];

/* series memory for calibration */
extern uint32 __RAM0_FREE_START[];
extern uint32 __RAM0_FREE_END[];
extern uint32 __RAM1_FREE_START[];
extern uint32 __RAM1_FREE_END[];
extern uint32 __RAM2_FREE_START[];
extern uint32 __RAM2_FREE_END[];
extern uint32 __PRAM0_FREE_START[];
extern uint32 __PRAM0_FREE_END[];
extern uint32 __PRAM1_FREE_START[];
extern uint32 __PRAM1_FREE_END[];
extern uint32 __PRAM2_FREE_START[];
extern uint32 __PRAM2_FREE_END[];
extern uint32 __SYSRAM_FREE_START[];
extern uint32 __SYSRAM_FREE_END[];
extern uint32 __SYSRAM2_FREE_START[];
extern uint32 __SYSRAM2_FREE_END[];
extern uint32 __OVRAM_FREE_START[];
extern uint32 __OVRAM_FREE_END[];

/* Import of linker labels for initialized EDRAM */
extern uint32 __EDRAM_STANDBY_START[];
extern uint32 __EDRAM_STANDBY_SIZE[];
extern uint32 __EDRAM_FIXCAL_START[];
extern uint32 __EDRAM_FIXCAL_SIZE[];

/* Import of linker labels for measurement points area */
extern uint32 __MPRAM_START[];
extern uint32 __MPRAM_END[];
extern uint32 __MPRAM_SIZE[];

/* Import of linker labels for dynamic dataset end */
extern uint32 __DS0_EPILOG_END[];
extern uint32 __DS1_EPILOG_END[];
#define RBA_DME_STOP_SEC_LABEL_ONLY
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

#define RBA_DME_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"
extern rba_Dme_UserData_tst rba_Dme_UserData_ast[]; /* initialized on Software-Reset, set on DME-Reset */
#ifdef RBA_DME_DEBUG
extern rba_Dme_Debug_tst rba_Dme_Debug_st;
#endif
#define RBA_DME_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"

#define RBA_DME_START_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
extern volatile uint8 rba_Dme_stInit_vu8;         /* Wait until initialisation on Core 0 has finished */
#define RBA_DME_STOP_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"

/* Variables for EDRAM initialization */
#define RBA_DME_START_SEC_PROTRAM_8
#include "rba_Dme_MemMap.h"
extern uint8 rba_Dme_stEdProtRam_u8;
extern uint8 rba_Dme_stExtCalHwRequest_u8;        /* to remember a very early call of rba_Dme_ReserveExtCalHw() */
#define RBA_DME_STOP_SEC_PROTRAM_8
#include "rba_Dme_MemMap.h"

#ifdef RBA_MEMLAY_EDRAM_START
#  define RBA_DME_START_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
extern uint32 rba_Dme_EdRamStandbyCs_u32;
#  define RBA_DME_STOP_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
#endif

#ifdef RBA_MEMLAY_EDRAM_FIXCAL_START
#  define RBA_DME_START_SEC_EDRAM_FIXCAL
#  include "rba_Dme_MemMap.h"
extern uint32 rba_Dme_EdRamFixCalCs_u32;
#  define RBA_DME_STOP_SEC_EDRAM_FIXCAL
#  include "rba_Dme_MemMap.h"
#endif

#define RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"
extern rba_Dme_tst* rba_Dme_pst; /* initialized on PowerOn-Reset and DME-Reset */
#define RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"

#define RBA_DME_START_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"
/* RBA_DME_PTA only */
extern const rba_Dme_PtaConfig_tst rba_Dme_PtaConfig_cst;
/* The structure must be global, as it has to be patched by EHOOKS tool */
extern const rba_Dme_CalibrationRam_tst rba_Dme_CalibrationRam_cst;
#define RBA_DME_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"

#define RBA_DME_START_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"
/* pointers to AMU data must be read before DSERAP is activated */
extern const uint32* rba_Dme_adAmuModelData_apcu32[];
extern uint32 rba_Dme_SizeAmuModelData_au32[];
#define RBA_DME_STOP_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */
#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"

/* rba_Dme.c */
extern void rba_Dme_InvalidateDCache(void);

/* rba_Dme_Block.c */
extern rba_Dme_MemoryBlock_tst rba_Dme_GetCurrentBlock(const rba_Dme_UserData_tst* UserData_pcst);

/* rba_Dme_SetAction.c */
extern uint32  rba_Dme_SetAction(uint32 adrRequest_u32, uint32 ctCalPage_u32, uint32 numBytes_u32,
                                 uint8* Buffer_pu8, uint32 stRequest_u32, rba_Dme_UserData_tst* UserData_pst);

/* rba_Dme_BgChecksum.c */
extern void    rba_Dme_BgChecksumCrc32(rba_Dme_UserData_tst *UserData_pst);
extern void    rba_Dme_BgChecksumAdd12(rba_Dme_UserData_tst *UserData_pst);

/* rba_Dme_WriteSub.c */
extern void    rba_Dme_WriteCompare(rba_Dme_MemoryBlock_tst MemBlock_st, rba_Dme_UserData_tst* UserData_pst);
extern void    rba_Dme_WriteCopy(rba_Dme_UserData_tst *UserData_pst);
extern void    rba_Dme_WriteDo(rba_Dme_UserData_tst *UserData_pst, rba_Dme_MemoryBlock_tst MemBlock_st);

/* rba_Dme_Init.c */
extern void    rba_Dme_ResetDo(void);

/* rba_Dme_Calmem.c */
extern rba_Dme_tst* rba_Dme_CalMemSelect(void);
extern void    rba_Dme_CalMemInitList(rba_Dme_CalibrationRamArea_tst* CalibrationRamFree_pst, uint32 stEnable_u32);
extern void    rba_Dme_CalcMemFree(const rba_Dme_CalibrationRamArea_tst* CalibrationRamFree_pcst);
extern uint32* rba_Dme_Alloc(uint32 numReqSize_u32);

/* rba_Dme_Pta.c */
extern void    rba_Dme_SetCalPagePta(const rba_Dme_tst* const Ram_cpcst, const uint32 ctCalPage_cu32);

/* rba_Dme_GetPtaGroup.c */
extern rba_Dme_PtaGroup_tst rba_Dme_GetPtaGroup(uint32 adrData_u32);

/* rba_Dme_Ovl.c */
extern void    rba_Dme_ReadOvl(const uint8* ReadData_pcu8, const uint32 ctCalPage_cu32, uint32 numRead_u32, uint8* DestBuffer_pu8);
extern uint32  rba_Dme_WriteCopyOvl(const rba_Dme_UserData_tst *UserData_pcst);
extern void    rba_Dme_EnableOverlayArea(uint32 stOvlEnable_u32);
extern void    rba_Dme_SetCalPageOvl(const rba_Dme_tst* const Ram_cpcst, const uint32 ctCalPage_cu32);
extern void    rba_Dme_SetAllOvlAreas(const rba_Dme_tst* const Ram_cpcst);
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
extern void    rba_Dme_OvlCalDisableCurrentCore(void);                       /* function is only available for IFX */
extern void    rba_Dme_EnableOverlayAreaCurrentCore(uint32 stOvlEnable_u32); /* function is only available for IFX */
#endif

/* rba_Dme_Variant.c */
extern uint32* rba_Dme_GetDataVariantVecTab(void);

#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * inline functions
 *********************************************************************
 */

 /**
 ***************************************************************************************************
 * rba_Dme_DebugLog - Debug Logging.
 ***************************************************************************************************
 */
#ifdef RBA_DME_DEBUG
LOCAL_INLINE void rba_Dme_DebugLog(uint8 var0_u8, uint8 var1_u8, uint8 var2_u8, uint8 var3_u8, uint32 var4_u32, uint32 var5_u32);
LOCAL_INLINE void rba_Dme_DebugLog(uint8 var0_u8, uint8 var1_u8, uint8 var2_u8, uint8 var3_u8, uint32 var4_u32, uint32 var5_u32)
{
    rba_Dme_DebugLog_tst* Log_pst = &rba_Dme_Debug_st.Log_ast[rba_Dme_Debug_st.ctLog_u8];
    Log_pst->ticks_u32 = Mcu_Rb_GetTIM0;
    Log_pst->var0_u8  = var0_u8;
    Log_pst->var1_u8  = var1_u8;
    Log_pst->var2_u8  = var2_u8;
    Log_pst->var3_u8  = var3_u8;
    Log_pst->var4_u32 = var4_u32;
    Log_pst->var5_u32 = var5_u32;

    rba_Dme_Debug_st.ctLog_u8++;
    rba_Dme_Debug_st.ctLog_u8 %= sizeof(rba_Dme_Debug_st.Log_ast) / sizeof(rba_Dme_Debug_st.Log_ast[0]);
}
#endif

 /**
 ***************************************************************************************************
 * rba_Dme_FastCheckSum32 - Fast Checksum abstraction for EDRAM data retention.
 *
 * \param  Check_pcu32      : start address of checksum area
 * \param  numBytes_cu32    : size of checksum area
 * \param  Checksum_u32     : start value of checksum
 * \return                  : checksum
 * \retval                  : checksum
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Dme_FastCheckSum32(const uint32* Check_pcu32, const uint32 numBytes_cu32, uint32 Checksum_u32);
LOCAL_INLINE uint32 rba_Dme_FastCheckSum32(const uint32* Check_pcu32, const uint32 numBytes_cu32, uint32 Checksum_u32)
{
    uint32 ctLoop_u32 = numBytes_cu32 / 4u;
    RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prevent compiler from shifting memory modifications across checksum calculation */
    while(ctLoop_u32 > 0u)
    {
        /* Todo: use real crc32 assembly */
        Checksum_u32 ^= *Check_pcu32;
        Check_pcu32++;
        ctLoop_u32--;
    }
    RBA_BSWSRV_SET_SEQUENCE_POINT(); /* prevent compiler from shifting memory modifications across checksum calculation */
    return Checksum_u32;
}

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/**
 ***************************************************************************************************
 * rba_Dme_TranslateToNonCached - Translate to noncached address.
 *
 * Redirect address from segment 8/9 to segment A/B to disable cache or data read buffer.
 *
 * \param  adrVar_u32       : address to be translated
 * \return                  : address of corresponding noncached memory
 * \retval                  : translated address
 * \seealso rba_Dme_TranslateToCached()
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Dme_TranslateToNonCached(uint32 adrVar_u32);
LOCAL_INLINE uint32 rba_Dme_TranslateToNonCached(uint32 adrVar_u32)
{
    /* redirect segment 8/9 to segment A/B to disable cache or data read buffer */
    if ((adrVar_u32 >> 29u) == 0x4u)
    {
        adrVar_u32 += RBA_DME_OFFSET_NONCACHED;
    }
    return adrVar_u32;
}

/**
 ***************************************************************************************************
 * rba_Dme_TranslateToCached - Translate to cached address.
 *
 * Redirect address from segment A/B to segment 8/9 to enable cache or data read buffer.
 *
 * \param  adrVar_u32        : address to be translated
 * \return                  : address of corresponding cached memory
 * \retval                  : translated address
 * \seealso rba_Dme_TranslateToNonCached()
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Dme_TranslateToCached(uint32 adrVar_u32);
LOCAL_INLINE uint32 rba_Dme_TranslateToCached(uint32 adrVar_u32)
{
    /* redirect segment A/B to segment 8/9 to enable cache or data read buffer */
    if ((adrVar_u32 >> 29u) == 0x5u)
    {
        adrVar_u32 -= RBA_DME_OFFSET_NONCACHED;
    }
    return adrVar_u32;
}
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
/**
 ***************************************************************************************************
 * rba_Dme_TranslateToNonOvl - Translate to non-Overlay address.
 *
 * Redirect address from segment 08/09 to segment 00/01 to disable overlay redirection.
 *
 * \param  adrVar_u32        : address to be translated
 * \return                  : address of corresponding non-Ovl memory
 * \retval                  : translated address
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
LOCAL_INLINE uint32 rba_Dme_TranslateToNonOvl(uint32 adrVar_u32);
LOCAL_INLINE uint32 rba_Dme_TranslateToNonOvl(uint32 adrVar_u32)
{
    /* Redirect address from segment 08/09 to segment 00/01 to disable overlay redirection. */
    if ((adrVar_u32 >> 25u) == 0x04u)
    {
        adrVar_u32 += RBA_DME_OFFSET_NON_OVL;
    }
    return adrVar_u32;
}
#endif

/* end #ifndef RBA_DME_PRV_H */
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
