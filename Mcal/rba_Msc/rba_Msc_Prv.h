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

#ifndef RBA_MSC_PRV_H_
#define RBA_MSC_PRV_H_

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Mcu.h"
#include "rba_BswSrv.h"

#if (RBA_MSC_CFG_DEV_ERR_DET == STD_ON)
#include "Det.h"
#endif

#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_DSPI_H
#include RBA_REG_LINFLEXD_H
#else
#include RBA_REG_MSC_H
#include RBA_REG_SRC_H
#endif

// rba_Dma and rba_MemLay are only used if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#include "rba_Dma.h"
#include "rba_MemLay.h"
#include RBA_REG_DMA_H
#endif


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// bit position macros for command error status (rba_Msc_Prv_xCmd_tst -> xErr_u8)
#define RBA_MSC_ST_ERR_US_PND_BP        0u      // upstream frame pending error:
                                                // -> upstream frame is pending where no upstream frame is expected
#define RBA_MSC_ST_ERR_US_NOT_AVL_BP    1u      // upstream not available error:
                                                // -> upstream frame is missing but expected (only IFX)
#define RBA_MSC_ST_ERR_TOUT_BP          2u      // timeout error:
                                                // -> expected upstream frames are missing or not received in time
#define RBA_MSC_ST_ERR_PAR_BP           3u      // parity error:
                                                // -> parity error found in upstream frames

// mask for critical errors in command error status
// -> as the US pending error is not critical for the current command it is not considered in the error mask
// -> the US pending error is typically caused by a previous command which has either the wrong command value
//    causing the device to send more upstream frames than expected or the wrong number of upstream frames setting
#define RBA_MSC_ST_ERR_MASK ( (1uL << RBA_MSC_ST_ERR_US_NOT_AVL_BP) \
                            | (1uL << RBA_MSC_ST_ERR_TOUT_BP)       \
                            | (1uL << RBA_MSC_ST_ERR_PAR_BP))

// invalid physical HW unit index, used as invalid marker
#define RBA_MSC_IDX_PHY_HWUNIT_INVLD    0xFFu


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

// command configuration structure
typedef struct
{
    void                    (* xCmdEndNotif_pfct)(void);    // pointer to end notification function or NULL_PTR
    uint8 *                 xUsBuf_pu8;                     // pointer to upstream buffer of NULL_PTR if not required
    rba_Msc_xCmdVal_tuo     xCmdInitVal_uo;                 // command initialization value as configured
    uint8                   nrUsFrmMax_u8;                  // maximum number of upstream frames as configured
    uint8                   idxPrio_u8;                     // priority as configured
    uint8                   idxDev_u8;                      // device index to access device specific arrays
    uint8                   idxHwUnit_u8;                   // logical HW unit index to access HW unit specific arrays
} rba_Msc_Prv_xCmdCfg_tst;

// command info structure
typedef struct
{
#if ((RBA_MSC_CFG_ASYNC_MODE == STD_ON) && defined(RBA_MSC_CFG_MON_MAX_CMD_LTCY))
    uint32                  tiEntry_u32;        // timestamp when command is entered into queue
#endif
    rba_Msc_xCmdResult_ten  stCmd_en;           // command result status
    rba_Msc_xCmdVal_tuo     xCmdVal_uo;         // command value as initialized or set by rba_Msc_SetCmdVal()
    rba_Msc_idxCmd_tuo      idxNextCmd_uo;      // index of next command in queue or RBA_MSC_CFG_NR_CMD_MAX
    uint8                   nrUsFrm_u8;         // num. of upstream frames as initialized or set by rba_Msc_SetNrUsFrm()
    uint8                   xErr_u8;            // command error status
} rba_Msc_Prv_xCmd_tst;

// command monitoring structure
// -> available for each command if RBA_MSC_CFG_MON_LVL > 1
#if (RBA_MSC_CFG_MON_LVL > 1u)
typedef struct
{
    uint16  ctCmd_u16;                          // command counter, counts how often a command is sent
    uint16  ctErrCmdPnd_u16;                    // command pending error counter
    uint16  ctErrTout_u16;                      // timeout error counter
    uint16  ctErrPar_u16;                       // parity error counter
    uint16  ctErrUsNotAvl_u16;                  // upstream frame not available error counter
    uint16  ctErrUsPnd_u16;                     // upstream pending error counter
} rba_Msc_Prv_xCmdMon_tst;
#endif

// HW unit monitoring structure
// -> available for each HW unit if RBA_MSC_CFG_MON_LVL > 0
// -> all counters are HW unit specific and count all errors of all commands sent on the corresponding HW unit
#if (RBA_MSC_CFG_MON_LVL > 0u)
typedef struct
{
    rba_Msc_idxCmd_tuo  idxCmdLstErr_uo;        // command index of command with last error
    uint16              ctErrCmdPnd_u16;        // command pending error counter
    uint16              ctErrTout_u16;          // timeout error counter
    uint16              ctErrPar_u16;           // parity error counter
    uint16              ctErrUsNotAvl_u16;      // upstream frame not available error counter
    uint16              ctErrUsPnd_u16;         // upstream pending error counter
} rba_Msc_Prv_xHwUnitMon_tst;
#endif

// MSC handler related types are only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

// states of the MSC handler
typedef enum
{
    rba_Msc_HndlrIdle_e,        // MSC handler is idle
    rba_Msc_HndlrChkQue_e,      // MSC handler shall check the queues
    rba_Msc_HndlrEvalUs_e,      // MSC handler shall evaluate upstream reception
    rba_Msc_HndlrCmdCmpl_e,     // MSC handler shall complete the command (set command state, call notification)
    rba_Msc_HndlrOff_e          // MSC handler is off (e.g. not used in current post build variant)
} rba_Msc_Prv_stHndlr_ten;

// structure to store the start and end anchors of the queues
// -> present once for each priority level on each HW unit
typedef struct
{
    rba_Msc_idxCmd_tuo  idxStrt_uo;             // command index of first command in queue
    rba_Msc_idxCmd_tuo  idxEnd_uo;              // command index of last command in queue
} rba_Msc_Prv_xQueAnchr_tst;

// HW unit info structure
typedef struct
{
    volatile rba_Msc_Prv_stHndlr_ten    stHndlr_ven;        // state of MSC handler
                                                            // -> must be volatile to prevent changes of processing
                                                            //    order by compiler optimizations
    rba_Msc_Prv_xQueAnchr_tst           xQueAnchr_ast[RBA_MSC_CFG_NR_PRIO_MAX];
                                                            // queue anchors (once for each priority level)
    rba_Msc_idxCmd_tuo                  idxCmd_uo;          // index of the command in process
    uint8                               idxDmaUnit_u8;      // index of the DMA unit used for US reception
    uint8                               idxDmaCh_u8;        // index of the DMA channel used for US reception
    boolean                             stDmaVld_b;         // valid marker for DMA unit and channel index
} rba_Msc_Prv_xHwUnit_tst;

// structure for monitoring of maximum command latency
// -> available for each queue of each HW unit if RBA_MSC_CFG_MON_MAX_CMD_LTCY is defined
#ifdef RBA_MSC_CFG_MON_MAX_CMD_LTCY
typedef struct
{
    uint32              tiMaxLtcy_u32;          // maximum latency found for queue associated to the array element
    uint16              tiMaxLtcyUs_u16;        // maximum latency in microseconds
    rba_Msc_idxCmd_tuo  idxCmd_uo;              // command index for which maximum latency is found
} rba_Msc_Prv_xMonCmdLtcy_tst;
#endif

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
// JDP device configuration structure
// -> device specific configuration, addressed by rba_Msc_Prv_xCmdCfg_tst -> idxDev_u8
typedef struct
{
    uint32  regPushr_u32;                       // DSPI PUSHR configuration value (upper part of register)
    uint32  regCtar_u32;                        // DSPI CTAR configuration value used for command frames
    uint32  regUartcr_u32;                      // LINFlexD UARTCR configuration value for upstream reception
    uint32  regLinibrr_u32;                     // LINFlexD UART baud rate configuration value (integer part)
    uint8   regLinfbrr_u8;                      // LINFlexD UART baud rate configuration value (fractional part)
    uint8   nrUsFrmBits_u8;                     // number of upstream frame bits
} rba_Msc_Prv_xDevCfg_tst;

// JDP HW unit configuration structure
// -> HW unit specific configuration, addressed by rba_Msc_Prv_xCmdCfg_tst -> idxHwUnit_u8
typedef struct
{
    rba_Reg_DSPI_tst *      adrHwUnit_pst;      // base address of DSPI HW unit used to generate downstream frames
    rba_Reg_LINFLEXD_tst *  adrUartHwUnit_pst;  // base address of LINFlexD HW unit used for upstream frame reception
    uint32                  regMcrIni_u32;      // DSPI MCR configuration value
    uint32                  regDsicr0_u32;      // DSPI DSICR0 configuration value
    uint32                  regDsicr1_u32;      // DSPI DSICR1 configuration value
    uint32                  regDataCtar_u32;    // DSPI CTAR configuration value used for data frames
    uint32                  regSsr0_u32;        // DSPI SSR0 configuration value
    uint32                  regAsdr0_u32;       // DSPI ASDR0 configuration value
#ifdef RBA_MSC_CFG_ENA_64_BIT_EXTN
    uint32                  regSsr1_u32;        // DSPI SSR1 configuration value (only for 64 bit support)
    uint32                  regAsdr1_u32;       // DSPI ASDR1 configuration value (only for 64 bit support)
#endif
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
    rba_Dma_Id_ten          idxDma_en;          // DMA signal index
#endif
} rba_Msc_Prv_xHwUnitCfg_tst;

#else

// IFX device configuration structure
// -> device specific configuration, addressed by rba_Msc_Prv_xCmdCfg_tst -> idxDev_u8
typedef struct
{
    uint32  regOcr_u32;                         // MSC OCR device specific configuration value
    uint32  regDsc_u32;                         // MSC DSC configuration value
    uint32  regUsr_u32;                         // MSC USR configuration value
} rba_Msc_Prv_xDevCfg_tst;

// IFX HW unit configuration structure
// -> HW unit specific configuration, addressed by rba_Msc_Prv_xCmdCfg_tst -> idxHwUnit_u8
typedef struct
{
    rba_Reg_MSC_tst *   adrHwUnit_pst;          // ToDo Get rid of this in favor of the physical HW unit index
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
    uint32 *            adrDmaUsBuf_pu32;
#endif
    uint32              regOcrIni_u32;          // MSC OCR initialization configuration value
    uint32              regOcrPostPortIni_u32;  // MSC OCR initialization configuration value after Port is initialized
    uint32              regDd_u32;              // MSC DD initialization configuration value
    uint32              regDsdsl_u32;           // MSC DSDSL initialization configuration value
    uint32              regDsdsh_u32;           // MSC DSDSH initialization configuration value
#ifdef RBA_MSC_CFG_ENA_64_BIT_EXTN
    uint32              regDde_u32;             // MSC DDE initialization configuration value (only for 64 bit)
    uint32              regDsdsle_u32;          // MSC DSDSLE initialization configuration value (only for 64 bit)
    uint32              regDsdshe_u32;          // MSC DSDSHE initialization configuration value (only for 64 bit)
#endif
    uint32              regDsc_u32;             // MSC DSC initialization configuration value
    uint32              regDsce_u32;            // MSC DSCE initialization configuration value
    uint32              regDss_u32;             // MSC DSS initialization configuration value
    uint32              regFdr_u32;             // MSC FDR initialization configuration value
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
    rba_Dma_Id_ten      idxDma_en;              // DMA signal index
#endif
    uint8               idxPhyHwUnit_u8;        // physical index of MSC HW unit
} rba_Msc_Prv_xHwUnitCfg_tst;

#endif

// signal configuration structure
// -> signal specific registers and masks for data and multiplexer registers
typedef struct
{
    volatile uint32 *   adrDataReg_pvu32;       // address of data register
    uint32              mskDataReg_u32;         // data mask
    volatile uint32 *   adrMuxReg_pvu32;        // address of multiplexer register
    uint32              mskMuxReg_u32;          // multiplexer mask
} rba_Msc_Prv_xSigCfg_tst;


/*
 ***********************************************************************************************************************
 * Inline functions (with prototype)
 ***********************************************************************************************************************
*/
// MSC handler related inline function is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

LOCAL_INLINE void rba_Msc_SyncWriteStHndlr(volatile rba_Msc_Prv_stHndlr_ten * stHndlr_pven,
                                           rba_Msc_Prv_stHndlr_ten stHndlrNew_en);
LOCAL_INLINE void rba_Msc_SyncWriteStHndlr(volatile rba_Msc_Prv_stHndlr_ten * stHndlr_pven,
                                           rba_Msc_Prv_stHndlr_ten stHndlrNew_en)
{
    // use sequence point to make sure that all variables are written at this point
    // -> the compiler is allowed to re-order non-volatile variable accesses across inline functions
    //    and volatile variable access
    // -> this only prevents re-ordering, it does not cause machine code
    RBA_BSWSRV_SET_SEQUENCE_POINT();

    // write new state
    *stHndlr_pven = stHndlrNew_en;

    // ensure that state is written to RAM
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    RBA_BSWSRV_JDP_MBAR();
#elif (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    RBA_BSWSRV_IFX_DSYNC();
    // IFX requires a read-back to ensure that state is written to RAM
    (void)*stHndlr_pven;
#else
#error "Machine family not supported"
#endif
}

// #if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
#endif


/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

#define  RBA_MSC_START_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

extern boolean rba_Msc_Prv_stInitialized_b;
extern boolean rba_Msc_Prv_stDsEnabled_b;

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
extern boolean rba_Msc_Prv_stInterruptMode_b;
#endif

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

extern const rba_Msc_Prv_xSigCfg_tst *    rba_Msc_Prv_xSigCfg_pcst;

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

extern const rba_Msc_Prv_xCmdCfg_tst *    rba_Msc_Prv_xCmdCfg_pcst;
extern const rba_Msc_Prv_xHwUnitCfg_tst * rba_Msc_Prv_xHwUnitCfg_pcst;
extern const rba_Msc_Prv_xDevCfg_tst *    rba_Msc_Prv_xDevCfg_pcst;

extern rba_Msc_Prv_xCmd_tst    rba_Msc_Prv_xCmd_ast[RBA_MSC_CFG_NR_CMD_MAX];

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
extern rba_Msc_Prv_xHwUnit_tst rba_Msc_Prv_xHwUnit_ast[RBA_MSC_CFG_NR_HWUNIT_MAX];
#endif

#if (RBA_MSC_CFG_MON_LVL > 0u)
extern rba_Msc_Prv_xCmdMon_tst rba_Msc_Prv_xCmdMon_ast[RBA_MSC_CFG_NR_CMD_MAX];
#endif

#if (RBA_MSC_CFG_MON_LVL > 1u)
extern rba_Msc_Prv_xHwUnitMon_tst rba_Msc_Prv_xHwUnitMon_ast[RBA_MSC_CFG_NR_HWUNIT_MAX];
#endif

#if ((RBA_MSC_CFG_ASYNC_MODE == STD_ON) && defined(RBA_MSC_CFG_MON_MAX_CMD_LTCY))
extern rba_Msc_Prv_xMonCmdLtcy_tst rba_Msc_Prv_xMonCmdLtcy_aast[RBA_MSC_CFG_NR_HWUNIT_MAX][RBA_MSC_CFG_NR_PRIO_MAX];
#endif

#define  RBA_MSC_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
// rba_MemLay macro is used here to ensure proper DMA operation on JDP cut1 devices and IFX dev3 A
// -> these devices require a specific allocation which is ensured by the rba_MemLay macro
RBA_MEMLAY_USE_RAM_DMA_BUFFER(extern uint8, rba_Msc_Prv_xUsBuf_au8[RBA_MSC_CFG_NR_US_FRMS_ALL_MAX]);
#else
#define  RBA_MSC_START_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"

extern uint8 rba_Msc_Prv_xUsBuf_au8[RBA_MSC_CFG_NR_US_FRMS_ALL_MAX];

#define  RBA_MSC_STOP_SEC_VAR_CLEARED_8
#include "rba_Msc_Cfg_MemMap.h"
#endif

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CONST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

extern const rba_Msc_Prv_xSigCfg_tst    rba_Msc_Prv_xSigCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_SIG_MAX];

#define  RBA_MSC_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

extern const rba_Msc_Prv_xCmdCfg_tst    rba_Msc_Prv_xCmdCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_CMD_MAX];
extern const rba_Msc_Prv_xHwUnitCfg_tst rba_Msc_Prv_xHwUnitCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_HWUNIT_MAX];
extern const rba_Msc_Prv_xDevCfg_tst    rba_Msc_Prv_xDevCfg_aacst[rba_Msc_Cfg_nrPbCfg_e][RBA_MSC_CFG_NR_DEV_MAX];

#define  RBA_MSC_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

extern void rba_Msc_Prv_HwDpdtInit(uint32 idxHwUnit_u32);
extern void rba_Msc_Prv_PostPort_HwDpdtInit(uint32 idxHwUnit_u32);

// rba_Msc_End_Init() to switch form synchronous to asynchronous mode and rba_Msc_SwtToSync() are only present
// if asynchronous mode is enabled -> the below functions are called by these APIs
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

extern void rba_Msc_Prv_End_HwDpdtInit(uint32 idxHwUnit_u32);
extern void rba_Msc_Prv_ChkHwUnitSt(uint32 idxHwUnit_u32);

#endif

#define  RBA_MSC_STOP_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

extern void rba_Msc_Prv_HwDpdtTransmit(uint32 idxHwUnit_u32, rba_Msc_idxCmd_tuo idxCmd_uo);

// MSC shut down is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

extern void rba_Msc_Prv_HwDpdtShDwn(uint32 idxHwUnit_u32);

#endif

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------
#define  RBA_MSC_START_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"

// MSC handler is only present if asynchronous mode is enabled
#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)

extern void               rba_Msc_Prv_AppendCmd(uint32 idxHwUnit_u32, rba_Msc_idxCmd_tuo idxCmd_uo);
extern rba_Msc_idxCmd_tuo rba_Msc_Prv_GetNxtCmd(uint32 idxHwUnit_u32);
extern void               rba_Msc_Prv_RemoveCmd(uint32 idxHwUnit_u32, rba_Msc_idxCmd_tuo idxCmd_uo);
extern void               rba_Msc_Prv_TrigHndlr(uint32 idxHwUnit_u32);
extern void               rba_Msc_Prv_Hndlr(uint32 idxHwUnit_u32);

#endif

#define  RBA_MSC_STOP_SEC_CODE_FAST
#include "rba_Msc_Cfg_MemMap.h"


// RBA_MSC_PRV_H_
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
