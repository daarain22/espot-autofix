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


#ifndef _RBA_ETKS_PRIV_H
#define _RBA_ETKS_PRIV_H

/*!
 * \rba_comp rba_Etks
 *  @{
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* enable ETKS debug logging */
// #define RBA_ETKS_DEBUG_SIZE 1000uL

#define RBA_ETKS_RP_ACTIVE  0u
#define RBA_ETKS_WP_ACTIVE  1u

#define RBA_ETKS_OMD_CID     0x2uL
#define RBA_ETKS_OMD_VERSION 0x0uL

#define RBA_ETKS_EMUHANDLEMETHOD_OMDV1 1
#define RBA_ETKS_EMUHANDLEMETHOD_OMDV2 2

/* COMDATA definitions */
#define RBA_ETKS_REQUEST_POS                     0uL
#define RBA_ETKS_DATA_VALID_POS                  1uL
#define RBA_ETKS_RAM_VALID_POS                   2uL
#define RBA_ETKS_WAIT_FOR_MC_POS                 3uL
#define RBA_ETKS_WAIT_FOR_RP_POS                 4uL
#define RBA_ETKS_MASTER_PRESENT_POS              5uL
#define RBA_ETKS_CALWAKEUP_POS                   6uL
#define RBA_ETKS_FLASH_PROGRAMMING_REQUEST_POS   7uL
#define RBA_ETKS_LFAST_REQUEST_POS              15uL
#define RBA_ETKS_ETKS_PRESENT_POS               16uL
#define RBA_ETKS_DEBUGGER_PRESENT_POS           17uL
#define RBA_ETKS_HANDSHAKE_POS                  24uL

#define RBA_ETKS_HANDSHAKE                    0x01uL

/* definitions of Handshake statemachine */
#define RBA_ETKS_ST_HANDSHAKE_FIRSTINIT         0x40u
#define RBA_ETKS_ST_HANDSHAKE_1STDONE           0x80u
#define RBA_ETKS_ST_HANDSHAKE_2NDDONE           0x10u
#define RBA_ETKS_ST_HANDSHAKE_2NDFINISHING      0x01u
#define RBA_ETKS_ST_HANDSHAKE_2NDRETRY          0x20u

/* for rba_Etks_stCalWupTool_vu32 */
#define RBA_ETKS_CALWUP_TOOL_PRESENT       0x12345678uL    /* pattern for keeping ECU in CalWup */

/* for rba_Etks_stToolStart_vu32 */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#define RBA_ETKS_TOOL_START_WAIT            0x4DECADE5uL    /* pattern for rba_Etks_stToolStart_vu32  */
#define RBA_ETKS_TOOL_START_READY           0xFEEDC0DEuL    /* pattern for rba_Etks_stToolStart_vu32  */
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#define RBA_ETKS_TOOL_START_WAIT            0xE5ADEC4DuL    /* pattern for rba_Etks_stToolStart_vu32  */
#define RBA_ETKS_TOOL_START_READY           0xDEC0EDFEuL    /* pattern for rba_Etks_stToolStart_vu32  */
#else
#error "Machine family not supported"
#endif
/* Hex-encoded text pattern for page switching mailbox: rba_Etks_Mailbox_st */
#define RBA_ETKS_MAILBOX_MOD_REQUEST        0x4D4F5251uL    /* MemoryLayoutDescriptor request sent by tool    */
#define RBA_ETKS_MAILBOX_MOD_ACKNOWLEGE     0x4D4F414BuL    /* MemoryLayoutDescriptor request processed       */
#define RBA_ETKS_MAILBOX_MOD_ERROR          0x4D4F4552uL    /* MemoryLayoutDescriptor request failed          */
#define RBA_ETKS_MAILBOX_WP_REQUEST         0x57505251uL    /* working page request sent by tool    */
#define RBA_ETKS_MAILBOX_WP_ACKNOWLEGE      0x5750414BuL    /* working page request processed       */
#define RBA_ETKS_MAILBOX_WP_ERROR           0x57504552uL    /* working page request failed          */
#define RBA_ETKS_MAILBOX_RP_REQUEST         0x52505251uL    /* reference page request sent by tool  */
#define RBA_ETKS_MAILBOX_RP_ACKNOWLEGE      0x5250414BuL    /* reference page request processed     */
#define RBA_ETKS_MAILBOX_RP_ERROR           0x52504552uL    /* reference page request failed        */

/* Hex-encoded text pattern for safty mailbox: rba_Etks_SafetyMailbox_st */
#define RBA_ETKS_SAFETYMAILBOX_VERSION                     0x4D310100uL  /* (V0.1.0.0) */
#define RBA_ETKS_SAFETYMAILBOX_IDLE                        0x00000000uL  /* IDLE, Written while initialization after reset */
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_REQUEST          0x44465251uL  /* Data DATA_FREEZE_REQUEST freeze request ?the ECU can perform some
                                                                           initialization before it signalize the sage state. */
#define RBA_ETKS_SAFETYMAILBOX_WAIT_FOR_SAFE_STATE         0x77414954uL  /* Wait for safe state ? the tool displays the message
                                                                           defined with WAIT_MSG and waits for the pattern . not supported*/
#define RBA_ETKS_SAFETYMAILBOX_SAFE_STATE_DATA             0x53415644uL  /* Safe state to flash data ?the tool can proceed with the
                                                                           data freeze.*/
#define RBA_ETKS_SAFETYMAILBOX_SAFE_STATE_DATA_CODE        0x53415643uL  /* Safe state to flash code and data, not used yet. */
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_ACTIVE           0x41435449uL  /* Data freeze active */
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_FINISHED         0x46494E49uL  /* Data freeze finished */
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_CANCELED         0x43414E43uL  /* Data freeze CANCELED, not supported*/
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZE_ERROR            0x45525201uL  /* no safestate approched */
#define RBA_ETKS_SAFETYMAILBOX_DATAFREEZETST0_ERROR        0x45525202uL  /* Data freeze Errorcode TST0 couLd not set, no safestate approched */

//#define RBA_ETKS_NUM_RMB2                   (MCU_RB_NR_OF_AVL_CORES+1+1)  /* Number of RMB2-Structs: 3*OSEL + OVCCON + OVCENABLE  */

#if (RBA_ETKS_LFASTSUPPORT == STD_ON)          /* different time to wait for LFAST support to w/o LFAST */
#define RBA_ETKS_HANDSHAKE_WAIT4COMDATA	450uL  /* wait max 450us until IPS.JIN is erased by ETK-S */
#else
#define RBA_ETKS_HANDSHAKE_WAIT4COMDATA	150uL  /* wait max 150us until CBS.COMDATA/IPS.JIN is erased by ETK-S */
#endif

/********************************/
/* Function like macros         */
/********************************/

/* Makro to set OVC-Register for all available CPUs */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/* MISRA RuLE 19.10 VIOLATION: () enclosing is not possible for structure elements in C-Language */
# if (MCU_RB_NR_OF_AVL_CORES == 1uL)
#  define RBA_ETKS_SET_ALL_OVC(element, value) \
            OVC0.element  = (value)
# elif (MCU_RB_NR_OF_AVL_CORES == 2uL)
#  define RBA_ETKS_SET_ALL_OVC(element, value) \
            OVC0.element  = (value);            \
            OVC1.element  = (value)
# elif (MCU_RB_NR_OF_AVL_CORES == 3uL)
#  define RBA_ETKS_SET_ALL_OVC(element, value) \
            OVC0.element  = (value);            \
            OVC1.element  = (value);            \
            OVC2.element  = (value)
# else
#  error "Error: number of Cores not supported"
# endif
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
/* MISRA RuLE 19.10 VIOLATION: () enclosing is not possible for structure elements in C-Language */
# if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
#  define RBA_ETKS_SET_ALL_PFLASH(element, value) \
            PFLASH_0.element  = (value);            \
            PFLASH_1.element  = (value)
# else
#  define RBA_ETKS_SET_ALL_PFLASH(element, value) \
            PFLASH.element  = (value)
# endif
#else
#error "Machine Type not supported"
#endif

/* debug logging code */
#ifdef RBA_ETKS_DEBUG_SIZE
#define RBA_ETKS_DEBUG_WRITE(Identifier, Buffer1, Buffer2)                              \
{                                                                                       \
    /* CommonLock is called directly, because this is just debug-code ==> No ScheduLeManager used */\
    RBA_BSWSRV_GET_LOCK_COMMON();                                                       \                                                                                       \
    if(rba_Etks_ctDebug_u32 < RBA_ETKS_DEBUG_SIZE)                                      \
    {                                                                                   \
        rba_Etks_Debug_tst *rba_Etks_Debug_pst = &rba_Etks_Debug_ast[rba_Etks_ctDebug_u32]; \
                                                                                        \
        rba_Etks_Debug_pst->tiTim2_u32      = Mcu_Rb_GetTIM2;                           \
        rba_Etks_Debug_pst->Identifier_u32  = (uint32)Identifier;                       \
        rba_Etks_Debug_pst->Buffer1_u32     = (uint32)Buffer1;                          \
        rba_Etks_Debug_pst->Buffer2_u32     = (uint32)Buffer2;                          \
        rba_Etks_ctDebug_u32++;                                                         \
    }                                                                                   \
    RBA_BSWSRV_RELEASE_LOCK_COMMON();                                                   \
}
#else
/* this ugly statement is necessary to cheat MISRA checker */
#define RBA_ETKS_DEBUG_WRITE(Identifier, Buffer1, Buffer2)  do { } while(0)
#endif



/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

#if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
typedef struct
{
    uint32 PhysicalAddress_u32; /* Address in EmuLation Ram  */
    uint32 VirtualAddress_u32;   /* Original address in Flash */
    uint32 Size_u32;             /* Size of emulation handle  */
} rba_Etks_OmdEmuHandle_tst;

typedef struct
{
    uint32 NumEmuHandles_u32;
    uint32 AvailableEmuHandles_u32;
    uint32 AllocateEmuHandles_u32;
    uint32 ActivateEmuHandle_u32;
    uint32 ConfigureEmuHandle_u32;
    rba_Etks_OmdEmuHandle_tst OmdEmuHandle_ast[RBA_MEMLAY_NUM_OVERLAY_CAL];
} rba_Etks_OmdBody_tst;
#else
typedef struct
{
    uint32 NumEmuHandles_u32;
    uint32 AvailableEmuHandles_u32;
    uint32 AllocateEmuHandles_u32;
    uint32 ActivateEmuHandle_u32;
    uint32 ModifyEmuHandle_u32;
    uint32 TargetAddress_au32[RBA_MEMLAY_NUM_OVERLAY_ETKS];
} rba_Etks_OmdBody_tst;
#endif

typedef struct
{
    uint32 Cid_u32;
    uint32 Version_u32;
    uint32 Checksum_u32;
    uint32 OmdBodyLen_u32;
    rba_Etks_OmdBody_tst OmdBody_st;
} rba_Etks_Omd_tst;

typedef struct
{
    uint32 Page_u32;
    uint32 ErrorCode_u32;
    uint32 StartPage_u32;
} rba_Etks_Mailbox_tst;

typedef struct
{
    uint32 Version_u32;
    uint32 Pattern_u32;
} rba_Etks_SafetyMailbox_tst;

typedef enum
{
    RBA_ETKS_DATAFREEZE_IDLE = 0,
    RBA_ETKS_DATAFREEZE_REQUESTED,
#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
    RBA_ETKS_DATAFREEZE_SETTST0,
    RBA_ETKS_DATAFREEZE_CHECKTST0,
#endif
    RBA_ETKS_DATAFREEZE_WAIT,
    RBA_ETKS_DATAFREEZE_ERRORCONDITION,
    RBA_ETKS_DATAFREEZE_CHECKED,
    RBA_ETKS_DATAFREEZE_RESERVED
} rba_Etks_stDataFreeze_ten;

#ifdef RBA_ETKS_DEBUG_SIZE
typedef struct
{
    uint32 tiTim2_u32;
    uint32 Identifier_u32;
    uint32 Buffer1_u32;
    uint32 Buffer2_u32;
} rba_Etks_Debug_tst;
#endif

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

/* Variables */


/* rba_Etks_Init.c */
#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
extern          uint32 rba_Etks_tiStart_u32;
extern          uint32 rba_Etks_tiBetweenInit_u32;
extern volatile uint32 rba_Etks_stToolStart_vu32;
extern volatile rba_MemLay_uint64_t rba_Etks_CompRefDs0_vu64;
extern volatile rba_MemLay_uint64_t rba_Etks_CodeCheckPatternWp_vu64;
extern volatile rba_MemLay_uint64_t rba_Etks_CodeCheckPatternRam_vu64;
extern uint8 rba_Etks_MailboxParameter_u8;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

/* rba_Etks_Calwup.c */
#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
extern volatile uint32 rba_Etks_stCalWupTool_vu32;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

/* rba_Etks_Setpage.c */
#define RBA_ETKS_START_SEC_ETKS_INITOMDRAM
#include "rba_Etks_MemMap.h"
extern rba_Etks_Omd_tst rba_Etks_Omd_st;
#define RBA_ETKS_STOP_SEC_ETKS_INITOMDRAM
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
extern volatile rba_Etks_Mailbox_tst rba_Etks_Mailbox_st;
extern uint8 rba_Etks_CurrentPage_u8; // Page, that is selected at the moment
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

/* rba_Etks_DataFreeze.c */
#define RBA_ETKS_START_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"
extern volatile rba_Etks_SafetyMailbox_tst rba_Etks_SafetyMailbox_st;
#define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"
extern uint8 rba_Etks_ctSentTST0_u8;
extern uint8 rba_Etks_stHandshake_u8;
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_8
#include "rba_Etks_MemMap.h"

#define RBA_ETKS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Etks_MemMap.h"
extern rba_Etks_stDataFreeze_ten rba_Etks_stDataFreeze_en;
#define RBA_ETKS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Etks_MemMap.h"

/* import linker labels */
#define RBA_ETKS_START_SEC_LABEL_ONLY
#include "rba_Etks_MemMap.h"
extern uint32 __EDRAM_ETKS_START[];
extern uint32 __EDRAM_ETKS_SIZE[];
extern uint32 __EDRAM_FIXCAL_START[];
extern uint32 __EDRAM_FIXCAL_SIZE[];
extern uint32 __EDRAM_DYN0_START[];
extern uint32 __EDRAM_DYN0_SIZE[];
#define RBA_ETKS_STOP_SEC_LABEL_ONLY
#include "rba_Etks_MemMap.h"

/* functions */
#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
extern void   rba_Etks_SetReferencePage(void);
extern uint32 rba_Etks_SetWorkingPage(void);
extern uint32 rba_Etks_ModifyOverlayConfig(void);
extern uint32 rba_Etks_OmdIsValid(rba_Etks_Omd_tst* Omd_pst);
extern void   rba_Etks_CopyCodeCheckPattern(void);
extern void   rba_Etks_EnableOverlayRegions(uint32 regOsel_u32);
#if (RBA_ETKS_EMUHANDLEMETHOD == RBA_ETKS_EMUHANDLEMETHOD_OMDV2)
extern void   rba_Etks_SetOverlayRegions(const rba_Etks_OmdEmuHandle_tst *OmdEmuHandle_cpst, uint32 ctOmdEmuHandle_u32);
#endif
extern uint32 rba_Etks_GetNewMailboxParams(void);
extern void   rba_Etks_SetErrorCode(uint32 ErrorCode_u32);

extern void    rba_EtkS_DataFreeze_Proc (void);
extern uint32  rba_EtkS_DataFreezeReq (void);
extern boolean rba_Etks_CheckSafetyMBVersion (void);
extern uint32 rba_Etks_GetJInIps(void);
#if (RBA_ETKS_LFASTSUPPORT == STD_ON)
extern void rba_Etks_LfastEnable(void);
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
extern void rba_Etks_OpenOCDS (void);
#endif

#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
extern uint32 rba_EtkS_CalWup_GetStTST0 (void);
extern void rba_EtkS_CalWup_AB1En (void);
extern void rba_EtkS_CalWup_AB1Dis (void);
#endif
#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/* debug buffer */
#ifdef RBA_ETKS_DEBUG_SIZE
#  define RBA_ETKS_START_SEC_ETKS_INITRAM
#  include "rba_Etks_MemMap.h"
extern rba_Etks_Debug_tst rba_Etks_Debug_ast[RBA_ETKS_DEBUG_SIZE];
extern uint32 rba_Etks_ctDebug_u32;
#  define RBA_ETKS_STOP_SEC_ETKS_INITRAM
#  include "rba_Etks_MemMap.h"
#endif


/*
 ***************************************************************************************************
 * Inline Functions
 ***************************************************************************************************
 */





/*! @} */

/* _RBA_ETKS_PRIV_H */
#endif


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

