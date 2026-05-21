/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoSigFsc.h"
#include "rba_IoExtFscInjS_Prv.h"

/*
 ***************************************************************************************************
 * Static functions
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_ReadStatusReg(void);
static void rba_IoExtFscInjS_ReadStatusRegCbk(void);
static void rba_IoExtFscInjS_ReadDiagData(void);
static void rba_IoExtFscInjS_ReadDiagDataCbk(void);
static void rba_IoExtFscInjS_ResetDiagStatus(void);
static void rba_IoExtFscInjS_ResetDiagStatusCbk(void);
static void rba_IoExtFscInjS_SetFlagBank(uint8 idxBank_u8, uint32 stFlags_u32);
static void rba_IoExtFscInjS_ClrSetDiaFlags(uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8);
static uint32 rba_IoExtFscInjS_CalcBnkFlags(uint32 stSig_u32, uint32 stBnk_u32, uint32 stClrBnk_u32, uint32 stFltBnk_u32);
static uint32 rba_IoExtFscInjS_CalcStRegFlags(uint16 xStatusReg_u16, uint8 idxSig_u8, uint8 posnStReg_u8);
static void rba_IoExtFscInjS_GetActSig(void);
static void rba_IoExtFscInjS_WriteCtrlRegCbk(void);
#define RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Bit masks for status register
 ***************************************************************************************************
 */

/* Signal 0 */
#define RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG0   0x0001u  /* Pre diagnosis tested and OK */
#define RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG0   0x0002u  /* Actuation completed         */
#define RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG0      0x0004u  /* Fault detected              */
#define RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG0  0x0008u  /* Boost timeout               */
/* Signal 1 */
#define RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG1   0x0010u  /* Pre diagnosis tested and OK */
#define RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG1   0x0020u /* Actuation completed         */
#define RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG1      0x0040u  /* Fault detected              */
#define RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG1  0x0080u  /* Boost timeout               */
/* Signal 2 */
#define RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG2   0x0100u  /* Pre diagnosis tested and OK */
#define RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG2   0x0200u  /* Actuation completed         */
#define RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG2      0x0400u  /* Fault detected              */
#define RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG2  0x0800u  /* Boost timeout               */
/* Signal 3 */
#define RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG3   0x1000u  /* Pre diagnosis tested and OK */
#define RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG3   0x2000u  /* Actuation completed         */
#define RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG3      0x4000u  /* Fault detected              */
#define RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG3  0x8000u  /* Boost timeout               */

/* Mask for all faults of a bank */
#define RBA_IOEXTFSCINJS_DIAG_STREG_FAULTBANK     (RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG0 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG1 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG2 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG3)

/* Mask for all pre diagnosis tests of a bank */
#define RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKBANK  (RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG0 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG1 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG2 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG3)

/* Mask for all actuations of a bank */
#define RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDBANK  (RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG0 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG1 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG2 | \
                                     RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG3)

/* Redefines for rba_IoSigFsc defines */
#define RBA_IOEXTFSCINJS_DIAG_TSTD_AUTODIAG    ((uint32) RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_PREDIAG     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_PREDIAG)

#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDLS     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATHS     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATHS)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATLS)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCHSLS      ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCHSLS)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_OL          ((uint32) RBA_IOSIGFSC_DIAG_TSTD_OL)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK)

#define RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTGRAD   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_BOOSTGRAD)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_DCDC        ((uint32) RBA_IOSIGFSC_DIAG_TSTD_DCDC)
#define RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTTOUT   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_BOOSTTOUT)

#define RBA_IOEXTFSCINJS_DIAG_FLT_AUTODIAG     ((uint32) RBA_IOSIGFSC_DIAG_FLT_AUTODIAG)
#define RBA_IOEXTFSCINJS_DIAG_FLT_PREDIAG      ((uint32) RBA_IOSIGFSC_DIAG_FLT_PREDIAG)

#define RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDHS      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCGNDHS)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDLS      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCGNDLS)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCBATHS      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCBATHS)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCBATLS      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCBATLS)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCHSLS       ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCHSLS)
#define RBA_IOEXTFSCINJS_DIAG_FLT_OL           ((uint32) RBA_IOSIGFSC_DIAG_FLT_OL)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK    ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCBATBANK)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK    ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCGNDBANK)

#define RBA_IOEXTFSCINJS_DIAG_FLT_BOOSTGRAD    ((uint32) RBA_IOSIGFSC_DIAG_FLT_BOOSTGRAD)
#define RBA_IOEXTFSCINJS_DIAG_FLT_DCDC         ((uint32) RBA_IOSIGFSC_DIAG_FLT_DCDC)
#define RBA_IOEXTFSCINJS_DIAG_FLT_BOOSTTOUT    ((uint32) RBA_IOSIGFSC_DIAG_FLT_BOOSTTOUT)

#define RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ       ((uint32) RBA_IOSIGFSC_DIAG_FLT_SPIREQ)
#define RBA_IOEXTFSCINJS_DIAG_FLT_SPITX        ((uint32) RBA_IOSIGFSC_DIAG_FLT_SPITX)
/*
 ***************************************************************************************************
 *  Bit masks for diagnostic status
 ***************************************************************************************************
 */

/* Tested flags for a successful pre-diagnosis */
/* SCGND tested OK => All HS, LS faults of bank tested  */
/* SCBAT tested OK => All HS, LS faults of bank tested  */
/* OL    tested OK => Only fault for this signal tested */
/* Bank-wide mask for successful pre-diagnosis */
#define RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKPDBANK     (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDLS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATHS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS)
/* Signal specific mask for successful pre-diagnosis */
#define RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKPDSIG      (RBA_IOEXTFSCINJS_DIAG_TSTD_PREDIAG     | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_OL)

/* Tested flags for completed actuation */
/* Auto diagnosis OK        => RBA_IOEXTFSCINJS_DIAG_TSTD_AUTODIAG tested  */
/* Auto diagnosis HS Vds OK => RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS tested   */
/* Auto diagnosis LS Vds OK => RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS tested   */
/* Boost gradient OK        => RBA_IOEXTFSCINJS_DIAG_TSTD_SCHSLS tested    */
/*                          => RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTGRAD tested */
/* DCDC OK                  => RBA_IOEXTFSCINJS_DIAG_TSTD_DCDC tested      */
/* Boost time-out tested    => RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTTOUT tested */
/* Open load is only tested and OK if there was no boost time-out */
#define RBA_IOEXTFSCINJS_DIAG_ST_TSTOKACTUATION   (RBA_IOEXTFSCINJS_DIAG_TSTD_AUTODIAG  | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS   | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS   | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCHSLS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTGRAD | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_DCDC      | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTTOUT)

/* Tested flags for successful short-over-load test */
#define RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKSCHSLS     (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDLS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATHS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS    | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_SCHSLS     | \
                                     RBA_IOEXTFSCINJS_DIAG_TSTD_OL)



/*
 ***************************************************************************************************
 *  Macros for diagnostic status word
 ***************************************************************************************************
 */

/*--------------------------------------------------------------------------------------*/
/* | 15 | 14 | 13  | 12 | 11 | 10 |  9 |  8 ||  7 |  6 |  5 |  4 |  3 |  2 |  1 |  0 |  */
/*  \__________________/                      \_________________/ \__/      \_______/   */
/*   |                                         |                   |         |          */
/*   Pending signals                           Test-ID             PD     Signal number */
/*--------------------------------------------------------------------------------------*/

#define RBA_IOEXTFSCINJS_DIAG_MSK_NUMSIG          ((uint32)0x0003)  /* Mask for signal number           */
#define RBA_IOEXTFSCINJS_DIAG_POS_NUMSIG          ((uint8)0)        /* Bit position of signal number    */

#define RBA_IOEXTFSCINJS_DIAG_MSK_PREDIAG         ((uint32)0x0008)  /* Mask for pre-diagnosis fault     */
#define RBA_IOEXTFSCINJS_DIAG_POS_PREDIAG         ((uint8)3)        /* Bit position of pre-diagnosis    */

#define RBA_IOEXTFSCINJS_DIAG_MSK_TESTID          ((uint32)0x00F0)  /* Mask for test-ID                 */
#define RBA_IOEXTFSCINJS_DIAG_POS_TESTID          ((uint8)4)        /* Bit position of test-ID          */

#define RBA_IOEXTFSCINJS_DIAG_MSK_SIGPND          ((uint32)0xF000)  /* Mask for pending signals         */
#define RBA_IOEXTFSCINJS_DIAG_POS_SIGPND          ((uint8)12)       /* Bit position of pending signals  */

/* For Test-ID see auto generated code */

/* Value of bank index if released for next bank */
#define RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS          0xFF

/*************************************************************************************************/

/* Uncomment RBA_IOEXTFSCINJS_DIAG_DEBUG for additional debugging information in RAM */
#define RBA_IOEXTFSCINJS_DIAG_DEBUG 1
#ifdef RBA_IOEXTFSCINJS_DIAG_DEBUG

/*
 ***************************************************************************************************
 *  Store constants in RAM for test and debugging purposes
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Update period */
static uint16 rba_IoExtFscInjS_tiUpdPerOK_u16 = RBA_IOEXTFSCINJS_DIAG_UPDPEROK;
static uint16 rba_IoExtFscInjS_tiUpdPerFlt_u16 = RBA_IOEXTFSCINJS_DIAG_UPDPERFLT;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_16
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 *  Counters for testing and debugging
 ***************************************************************************************************
 */

/* Fault counters */
typedef struct
{
    uint32 PD;
    uint32 AD;
    uint32 BOOSTGRAD;
    uint32 DCDC;
    uint32 SCGNDBANK;
    uint32 SCGNDHS;
    uint32 SCGNDLS;
    uint32 SCBATBANK;
    uint32 SCBATHS;
    uint32 SCBATLS;
    uint32 SCHSLS;
    uint32 OL;
    uint32 BOOSTTOUT;
    uint32 OK;
}
rba_IoExtFscInjS_ctFault_tst;

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_ctFault_tst rba_IoExtFscInjS_ctFault_ast[RBA_IOEXTFSCINJS_MAX_INJECTORS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/* SPI error counters */
typedef struct
{
    uint32 ctRetry_u32;
    uint32 ctStatusReg_u32;
    uint32 ctStatusRegDenied_u32;
    uint32 ctStatusRegCbk_u32;
    uint32 ctStatusRegCbkError_u32;
    uint32 ctDiagData_u32;
    uint32 ctDiagDataDenied_u32;
    uint32 ctDiagDataCbk_u32;
    uint32 ctDiagDataCbkError_u32;
    uint32 ctReset_u32;
    uint32 ctResetDenied_u32;
    uint32 ctResetCbk_u32;
    uint32 ctResetCbkError_u32;
    uint32 ctCtrlReg_u32;
    uint32 ctCtrlRegDenied_u32;
    uint32 ctCtrlRegCbk_u32;
    uint32 ctCtrlRegCbkError_u32;
    uint32 ctRdStartReg_u32;
    uint32 ctRdStartRegDenied_u32;
}
rba_IoExtFscInjS_ctSPI_tst;

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_ctSPI_tst rba_IoExtFscInjS_ctSPI_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/* Content of status register */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* MISRA RULE VIOLATION: array only used for debugging, so data will only be read out by debugger */
static uint16 rba_IoExtFscInjS_xStatReg_au16[RBA_IOEXTFSCINJS_MAX_BANKS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

/* Diagnostic test results */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
/* MISRA RULE VIOLATION: array only used for debugging, so data will only be read out by debugger */
static rba_IoExtFscInjS_xDiagData_tst rba_IoExtFscInjS_xDiagData_ast[RBA_IOEXTFSCINJS_MAX_INJECTORS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/* Take timing values from RAM if DEBUG is enabled */
#define RBA_IOEXTFSCINJS_DIAG_TI_UPDPEROK             rba_IoExtFscInjS_tiUpdPerOK_u16
#define RBA_IOEXTFSCINJS_DIAG_TI_UPDPERFLT            rba_IoExtFscInjS_tiUpdPerFlt_u16
/* Enable counters for diagnostic faults and SPI errors */
/* MISRA RULE 19.10 VIOLATION: parentheses not possible here, and do not make sense for struct member names */
#define RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idx, fault)    (rba_IoExtFscInjS_ctFault_ast[idx].fault++)
/* MISRA RULE 19.10 VIOLATION: parentheses not possible here, and do not make sense for struct member names */
#define RBA_IOEXTFSCINJS_DIAG_CT_SPI(x)               (rba_IoExtFscInjS_ctSPI_st.x++)

#else /* RBA_IOEXTFSCINJS_DIAG_DEBUG */

/* Use constant timing values */
#define RBA_IOEXTFSCINJS_DIAG_TI_UPDPEROK             (RBA_IOEXTFSCINJS_DIAG_UPDPEROK)
#define RBA_IOEXTFSCINJS_DIAG_TI_UPDPERFLT            (RBA_IOEXTFSCINJS_DIAG_UPDPERFLT)
/* Disable counters */
#define RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idx,fault)
#define RBA_IOEXTFSCINJS_DIAG_CT_SPI(x)

#endif

/*
 ***************************************************************************************************
 * Static variables
 ***************************************************************************************************
 */

/* Pointer to next SPI request in case of failed SPI request/transmission */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static void (*rba_IoExtFscInjS_xSPIReq_fp)(void);
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/* Counter for update period */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
static uint16 rba_IoExtFscInjS_ctPer_u16;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

/* Update period */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_16
#include "rba_IoExtFscInjS_MemMap.h"
static uint16 rba_IoExtFscInjS_tiUpdatePeriod_u16 = RBA_IOEXTFSCINJS_DIAG_UPDPEROK;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_16
#include "rba_IoExtFscInjS_MemMap.h"

/* Current bank */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_8
#include "rba_IoExtFscInjS_MemMap.h"
static uint8 rba_IoExtFscInjS_idxBank_u8 = RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_8
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"
/* Test ID of last SC on same bank */
static uint8 rba_IoExtFscInjS_stIDLstSC_au8[RBA_IOEXTFSCINJS_MAX_BANKS];
/* Tested signals for pin pointing */
static uint8 rba_IoExtFscInjS_stTstdSigs_au8[RBA_IOEXTFSCINJS_MAX_BANKS];
/* Mask of active signals */
static uint8 rba_IoExtFscInjS_stMskSig_au8[RBA_IOEXTFSCINJS_MAX_BANKS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Global variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 *  Flags
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_BOOLEAN
#include "rba_IoExtFscInjS_MemMap.h"
/* Clear request for tested- and fault-flags */
static boolean rba_IoExtFscInjS_stClrFlags_ab[RBA_IOEXTFSCINJS_MAX_INJECTORS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_BOOLEAN
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"
/* Diagnostic tested- and fault-flags */
static uint32 rba_IoExtFscInjS_stDiagTst_au32[RBA_IOEXTFSCINJS_MAX_INJECTORS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"
/* Signals with activated diagnosis */
uint32 rba_IoExtFscInjS_stDiagAct_u32 = 0;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_INIT_32
#include "rba_IoExtFscInjS_MemMap.h"


/*
 ***************************************************************************************************
 *  Communication buffers
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Diagnostic results from test actuation */
rba_IoExtFscInjS_xDiagData_tst rba_IoExtFscInjS_xComBufGetDiagData_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Status register */
uint16 rba_IoExtFscInjS_xComBufGetStatusReg_u16;
/* Diagnostic status word */
uint16 rba_IoExtFscInjS_xComBufSetDiagData_u16;
/* Control register */
uint16 rba_IoExtFscInjS_xComBufSetCtrlReg_u16;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief   Read and clear the tested and fault flags for a specific injector
 *
 * \param [in]   idxSignal_cu8   signal index of injector
 * \param [out]  xDest_cpu32     destination pointer for the flags
 *
 * \retval  E_NOT_OK            FAIL
 * \retval  E_OK                OK
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscInjS_GetInjDiag ( const uint8 idxSignal_cu8, uint32 * const xDest_cpu32 )
{
    Std_ReturnType retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if ( ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS) > idxSignal_cu8 )
        {
            /* Use pointers to minimize spin lock */
            boolean *stClrFlags_pb = &(rba_IoExtFscInjS_stClrFlags_ab[idxSignal_cu8]);
            uint32 *stDiagTst_pu32 = &(rba_IoExtFscInjS_stDiagTst_au32[idxSignal_cu8]);

            if( ( NULL_PTR != xDest_cpu32 ) && !( *stClrFlags_pb ) )
            {
                SchM_Enter_rba_IoExtFscInjS_Diag();

                /* Read the diagnosis flags of the signal */
                *xDest_cpu32 = *stDiagTst_pu32;

                /* Remember that the flags of this signal shall be cleared */
                *stClrFlags_pb = TRUE;

                SchM_Exit_rba_IoExtFscInjS_Diag();

                retValue_u8 = E_OK;
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief   Reports the activation status of diagnosis for all injectors
 *
 * \param   [out] stDiagAct_ps32    Address to write the activation status of the diagnosis
 *           bit position           index of injector (0 means inactive, 1 means active)
 *
 * \retval  E_OK                    OK
 * \retval  E_NOT_OK                Post build selectable variant is not selected yet
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscInjS_GetDiagAct ( sint32 * const stDiagAct_ps32 )
{
    Std_ReturnType   retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        *stDiagAct_ps32 = (sint32)rba_IoExtFscInjS_stDiagAct_u32;
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief   Sets the activation status of diagnosis for all injectors
 *
 * \param [in]    stDiagAct_cs32 Activation status of diagnosis for all injectors
 *                bit position  index of injector (0 means inactive, 1 means active)
 *
 * \retval  E_OK                OK
 * \retval  E_NOT_OK            Post build selectable variant is not selected yet
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscInjS_SetDiagAct ( const sint32 stDiagAct_cs32 )
{
    Std_ReturnType   retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        rba_IoExtFscInjS_stDiagAct_u32 = (uint32)stDiagAct_cs32;
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief   Init the activation status of diagnosis for all injectors
 *
 * \param [in]    stDiagAct_cs32 Activation status of diagnosis for all injectors
 *                bit position  index of injector (0 means inactive, 1 means active)
 *
 * \retval  E_OK                OK
 * \retval  E_NOT_OK            Post build selectable variant is not selected yet
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscInjS_InitDiagAct ( const sint32 stDiagAct_cs32 )
{
    Std_ReturnType   retValue_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscInjS_IsStateInitDone();

    if ( E_OK == retValue_u8 )
    {
        rba_IoExtFscInjS_stDiagAct_u32 = (uint32)stDiagAct_cs32;
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief This function is used to read and clear the common errors for the given injector.
 *
 * \param [in]  idxDev_cu8   signal index of device (Asic)
 * \param [out] xDest_cpu32  pointer where info is written to, content:
 *                          common error of this asic:
 *                          bit 0 to bit 15: 16 bit of SPI common error from rba_IoExtFscSrv
 *                          bit 16 to bit 32: InjS specific error
 *
 * \retval  E_NOT_OK        FAIL
 * \retval  E_OK            OK
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscInjS_GetCErr ( const uint8 idxDev_cu8, uint32 * const xDest_cpu32 )
{
    Std_ReturnType   retValue_u8;
    uint32           result_u32 = 0;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if ( ((uint8) RBA_IOEXTFSCINJS_NUM_DEVS) > idxDev_cu8 )
        {
            if ( NULL_PTR != xDest_cpu32 )
            {
                /* store and clear the errors */
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_0_CERR
                if ( 0 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_0_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_1_CERR
                if ( 1 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_1_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_2_CERR
                if ( 2 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_2_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_3_CERR
                if ( 3 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_3_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_4_CERR
                if ( 4 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_4_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_5_CERR
                if ( 5 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_5_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_6_CERR
                if ( 6 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_6_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_INJS_7_CERR
                if ( 7 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_INJS_7_CERR(&result_u32); }
#endif
                SchM_Enter_rba_IoExtFscInjS_CommonError();
                result_u32 |= rba_IoExtFscInjS_stCommErrDev_au32[idxDev_cu8];
                rba_IoExtFscInjS_stCommErrDev_au32[idxDev_cu8] = 0;
                SchM_Exit_rba_IoExtFscInjS_CommonError();

                *xDest_cpu32 = result_u32;
            }
        }

    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Start a job to read and update the diagnostic information
 *
 * \param [in]          idxBank_u8 bank index
 *
 * \retval E_OK         OK (SPI-sequence requested successfully)
 * \retval E_NOT_OK     FAIL
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_UpdateDiagnosis(uint8 idxBank_u8)
{
    /* calling rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    Std_ReturnType retValue_u8 = E_NOT_OK;
    void (*SPIRequest_fp)(void) = rba_IoExtFscInjS_xSPIReq_fp;        /* Pointer to pending SPI request */

    /* Check for update period */
    rba_IoExtFscInjS_ctPer_u16++;
    if(rba_IoExtFscInjS_ctPer_u16 >= rba_IoExtFscInjS_tiUpdatePeriod_u16)
    {
        rba_IoExtFscInjS_ctPer_u16 = 0;

        /* Check if an SPI request is pending */
        if(NULL_PTR != SPIRequest_fp)
        {
            /* Reset pending request */
            rba_IoExtFscInjS_xSPIReq_fp = NULL_PTR;
            /* Request SPI transmission again */
            SPIRequest_fp();
            RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctRetry_u32);
        }
        else
        {
            /* Check if next bank can be processed */
            if(RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS == rba_IoExtFscInjS_idxBank_u8)
            {
                /* Save current bank number */
                rba_IoExtFscInjS_idxBank_u8 = idxBank_u8;
                /* Get active signals of current bank */
                rba_IoExtFscInjS_GetActSig();
                retValue_u8 = E_OK;
            }
        }
    }

    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Start a job to read the requested status register
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ReadStatusReg(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8   idxBank_u8 = rba_IoExtFscInjS_idxBank_u8;  /* Bank index */

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctStatusReg_u32);

    /* Request to read status register of current bank */
    if(E_OK != rba_IoExtFscSrv_ActvMethod(rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethGetStReg_en,
                          rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].xAdrStatusReg_u16,
                          &rba_IoExtFscInjS_ReadStatusRegCbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ReadStatusReg;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctStatusRegDenied_u32);
    }
}

/*!
 ***************************************************************************************************
 * \brief SPI callback when status register has been read
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ReadStatusRegCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint32  stSig_u32;          /* Tested- and fault-flags of signal */
    uint8   idxSig_u8;          /* Index of signal */
    uint16  xStatusReg_u16;     /* Content of status register */
    uint8   idxBank_u8;         /* Current bank */
    uint32  methodError_u32;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctStatusRegCbk_u32);

    /* Get current bank */
    idxBank_u8 = rba_IoExtFscInjS_idxBank_u8;

    /* Check if SPI transmission was successful */
    if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethGetStReg_en,
                                                    &methodError_u32 ) )
       || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
      )
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ReadStatusReg;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPITX);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctStatusRegCbkError_u32);
    }
    else
    {
        /* Get status register value */
        xStatusReg_u16 = rba_IoExtFscInjS_xComBufGetStatusReg_u16;

        #ifdef RBA_IOEXTFSCINJS_DIAG_DEBUG
        rba_IoExtFscInjS_xStatReg_au16[idxBank_u8] = xStatusReg_u16;
        #endif

        if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_FAULTBANK) != 0u)
        {
            /* There was a test actuation => Read diagnostic data (results of test actuation) */
            rba_IoExtFscInjS_ReadDiagData();

            /* Set update period for fault case */
            rba_IoExtFscInjS_tiUpdatePeriod_u16 = RBA_IOEXTFSCINJS_DIAG_TI_UPDPERFLT;
        }
        else
        {
            if(0x0000 != xStatusReg_u16)
            {
                /* There was a successful pre diagnosis or an actuation or a boost timeout, */
                /* but no test actuation */

                uint8 posnStReg_u8 = 0;
                uint8 mskSig_u8 = rba_IoExtFscInjS_stMskSig_au8[idxBank_u8];

                /* Loop through all signals of the bank */
                for(idxSig_u8 = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxFirstSig_u8;
                    idxSig_u8 <= rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxLastSig_u8;
                    idxSig_u8++)
                {

                    uint32 stSigOld_u32 = rba_IoExtFscInjS_stDiagTst_au32[idxSig_u8];

                    /* Reset notTested/failed state of bank faults */
                    if((stSigOld_u32 & (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK)) == RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK)
                    {
                        stSigOld_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK;
                    }
                    if((stSigOld_u32 & (RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK)) == RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK)
                    {
                        stSigOld_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK;
                    }

                    /* Check if signal is activated */
                    if((mskSig_u8 & 0x01u) != 0u)
                    {
                        /* Set tested- and fault-flags based on status register bits */
                        stSig_u32 = rba_IoExtFscInjS_CalcStRegFlags(xStatusReg_u16, idxSig_u8, posnStReg_u8);
                    }
                    else
                    {
                        stSig_u32 = 0;
                    }

                    /* Store flags */
                    rba_IoExtFscInjS_ClrSetDiaFlags(stSig_u32, stSig_u32 | stSigOld_u32, idxSig_u8);

                    posnStReg_u8 += 4u;
                    mskSig_u8 >>= 1u;
                }

                /* Reset tested signals and last detected SC */
                rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                rba_IoExtFscInjS_stIDLstSC_au8[idxBank_u8] = 0;
            }

            /* Test actuation has not been executed => next bank */
            rba_IoExtFscInjS_idxBank_u8 = RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS;

            /* Set update period for OK case */
            rba_IoExtFscInjS_tiUpdatePeriod_u16 = RBA_IOEXTFSCINJS_DIAG_TI_UPDPEROK;
        }
    }

}

/*!
 ***************************************************************************************************
 * \brief Start a job to read the diagnostic raw data
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ReadDiagData(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8 idxBank_u8 = rba_IoExtFscInjS_idxBank_u8; /* Bank index */
    uint8 xDramInst_u8 = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxDRamInstInfo_u8;
    uint16 xAbsDRamAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;
    xAbsDRamAddr_u16 += rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].xRelAdrDiagData_u16;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctDiagData_u32);

    /* Request to read results of diagnostic test of current bank */
    if(E_OK != rba_IoExtFscSrv_ActvMethod(rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethGetDiagData_en,
                          xAbsDRamAddr_u16,
                          &rba_IoExtFscInjS_ReadDiagDataCbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ReadDiagData;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctDiagDataDenied_u32);
    }

}

/*!
 ***************************************************************************************************
 * \brief SPI callback when diagnostic data has been read
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ReadDiagDataCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint32  stBnk_u32;              /* Bank-wide tested- and fault-flags */
    uint32  stSig_u32;              /* Tested- and fault-flags of signal */
    uint32  stClrBnk_u32;           /* Tested-OK status to be cleared */
    uint32  stFltBnk_u32;           /* Flags to be set for the bank fault */
    uint8   idxSig_u8;              /* Index of current signal */
    uint8   idxSigBnk_u8;           /* Counter for indices of signals of bank */
    uint8   posnStReg_u8;           /* Position of signal in status register */
    uint16  stTestAct_u16;          /* Status word of test actuation */
    uint8   numSig_u8;              /* Signal number within bank */
    uint8   numTestID_u8;           /* Test-ID */
    uint8   idxBank_u8;             /* Current bank */
    uint8   mskSig_u8;              /* Mask of active signals on bank */
    uint32  methodError_u32;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctDiagDataCbk_u32);

    /* Get current bank */
    idxBank_u8 = rba_IoExtFscInjS_idxBank_u8;

    /* Check if SPI transmission was successful */
    if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethGetDiagData_en,
                                                    &methodError_u32 ) )
       || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
      )
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ReadDiagData;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPITX);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctDiagDataCbkError_u32);
    }
    else
    {
        /* Get status word of test actuation */
        stTestAct_u16 = rba_IoExtFscInjS_xComBufGetDiagData_st.stTestAct_u16;

        /* Get signal number */
        numSig_u8 = (uint8)((stTestAct_u16 & RBA_IOEXTFSCINJS_DIAG_MSK_NUMSIG) >> RBA_IOEXTFSCINJS_DIAG_POS_NUMSIG);

        /* Check if a test result is available for the faulty signal */
        if( (stTestAct_u16 != 0u)
            &&
            ((rba_IoExtFscInjS_xComBufGetStatusReg_u16 & (uint16)(((uint16) RBA_IOEXTFSCINJS_DIAG_STREG_FAULTSIG0) << (numSig_u8*4u))) != 0u) )
        {
            /* Get test-ID */
            numTestID_u8 = (uint8)(stTestAct_u16 & RBA_IOEXTFSCINJS_DIAG_MSK_TESTID);

            /* Calculate signal index = bank specific signal number + index of first signal of bank */
            idxSig_u8 = numSig_u8 + rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxFirstSig_u8;

            /* Get mask of active signals on current bank */
            mskSig_u8 = rba_IoExtFscInjS_stMskSig_au8[idxBank_u8];

            #ifdef RBA_IOEXTFSCINJS_DIAG_DEBUG
            /* Save diagnostic test results */
            rba_IoExtFscInjS_xDiagData_ast[idxSig_u8] = rba_IoExtFscInjS_xComBufGetDiagData_st;
            #endif

            /* Initialize flags */
            stSig_u32    = 0;
            stBnk_u32    = 0;
            stClrBnk_u32 = 0;
            stFltBnk_u32 = 0;

            /* Reset tested signals if this is a new short circuit
               but don't do this for OL, since then we would never finish */
            if( (RBA_IOEXTFSCINJS_DIAG_TESTID_OL != numTestID_u8)
                &&
                (rba_IoExtFscInjS_stIDLstSC_au8[idxBank_u8] != numTestID_u8))
            {
                rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                rba_IoExtFscInjS_stIDLstSC_au8[idxBank_u8] = numTestID_u8;
            }

            /* Set bit of current signal */
            rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] |= (uint8)(1u << numSig_u8);

            /* Evaluate executed test */
            switch(numTestID_u8)
            {
                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_AUTODIAG):
                {
                    /* Auto diagnosis reported an error */
                    stSig_u32 = (RBA_IOEXTFSCINJS_DIAG_FLT_AUTODIAG | RBA_IOEXTFSCINJS_DIAG_TSTD_AUTODIAG);
                    RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, AD);
                    break;
                }
                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_BOOSTGRAD):
                {
                    /* Boost gradient monitoring reported an error */
                    stSig_u32 = (RBA_IOEXTFSCINJS_DIAG_FLT_BOOSTGRAD | RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTGRAD);
                    RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, BOOSTGRAD);
                    break;
                }
                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_DCDC):
                {
                    /* DCDC over current detected */
                    stSig_u32 = (RBA_IOEXTFSCINJS_DIAG_FLT_DCDC | RBA_IOEXTFSCINJS_DIAG_TSTD_DCDC);
                    RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, DCDC);
                    break;
                }

                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_SCGND):
                {
                    /* Short circuit to ground */

                    /* Clear tested-OK status for all pins of the bank */
                    stClrBnk_u32 = (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDLS);

                    /* Test procedure:                                                            */
                    /* First the highside-Bat FET is switched on for the minimum actuation time.  */
                    /* Thereafter the feedback signals of the Vds thresholds of the HS-Bat and    */
                    /* the LS FET are monitored.                                                  */
                    /* If there is no short circuit on HS the HS-Vds voltage should reach the     */
                    /* threshold voltage within the minimum actuation time and should not drop    */
                    /* under this voltage thereafter. If a HS-Vds voltage below the threshold is  */
                    /* detected after the minimum actuation time, the test is aborted and a time  */
                    /* stamp is stored in test result 1. A short circuit on HS is detected if the */
                    /* time stamp is less than the init value 0xFFFF.                             */
                    if(0xFFFFu != rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult1_u16)
                    {
                        /* SCGND-HS */
                        /* For all signals of the bank:                              */
                        /* set tested- and fault-flag for short circuit to GND on HS */
                        /* set tested-flag of LS                                     */
                        /* set bank fault to tested-OK (pin pointing possible)       */
                        stBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDHS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS;
                        stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK;
                        rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCGNDHS);
                    }
                    /* The LS-Vds voltage is expected to reach the threshold voltage within a     */
                    /* certain time (at least within the maximum actuation time), but only if     */
                    /* the test was not aborted due to a short circuit on HS.                     */
                    /* If the LS-Vds voltage reaches the threshold within the actuation time the  */
                    /* time stamp is stored in test result 2. Otherwise the result is 0xFFFF.     */
                    /* A short circuit on LS is detected if the test was not aborted and if the   */
                    /* LS-Vds needs more than a minimum time to reach the threshold .             */
                    else if(rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult2_u16 > RBA_IOEXTFSCINJS_DIAG_SCGND1_TIMMIN_SCLS)
                    {
                        /* SCGND-LS */
                        /* Set tested- and fault-flag for short circuit to GND on this LS */
                        /* For all signals of the bank:                                   */
                        /* set bank fault to tested-OK (pin pointing possible)            */
                        stSig_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDLS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDLS;
                        stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK;
                        rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCGNDLS);
                    }
                    else
                    {
                        /* SCGND: ambiguous test result */
                        if((rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] & mskSig_u8) == mskSig_u8)
                        {
                            /* Optionally the decay time of HS-Vsrc can be monitored after the HS-Bat FET */
                            /* has been switched off. If Hs-Vsrc drops below the threshold within the     */
                            /* maximum monitoring time the time stamp is stored in test result 3. If this */
                            /* happens within a maximum time a short circuit to HS is detected.           */
                            if(rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult3_u16 <= RBA_IOEXTFSCINJS_DIAG_SCGND2_TIMMAX_SCHS)
                            {
                                /* SCGND-HS */
                                /* For all signals of the bank:                              */
                                /* set tested- and fault-flag for short circuit to GND on HS */
                                /* set bank fault to tested-OK (pin pointing possible)       */
                                stBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDHS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDHS;
                                stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK;
                                rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                                RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCGNDHS);
                            }
                            else
                            {
                                /* SCGND-Bank */
                                /* Set bank fault to tested-failed if all signals show ambiguous test */
                                /* results (no pin pointing possible).                                */
                                stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK | RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK;
                                RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCGNDBANK);
                            }
                        }
                        else
                        {
                            /* Pin pointing not yet possible (wait for test results of remaining */
                            /* signals of the bank).                                             */
                            /* Request to set only the failed flag of bank fault.                */
                            stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK;
                        }
                    }
                    break;
                }

                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_SCBAT):
                {
                    /* Short circuit to battery */
                    uint16 xTestResult1_u16 = rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult1_u16;

                    /* Clear tested-OK status for all pins of the bank */
                    stClrBnk_u32 = (RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATHS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS);

                    /* Test procedure:                                                            */
                    /* The LS is switched on and the time stamp is stored in test result 1 when   */
                    /* the current through the LS shunt exceeds the threshold                     */
                    /* If the threshold is reached within a short time after LS-on a short cicuit */
                    /* on LS is detected.                                                         */
                    /* If the threshold is reached after a minimum time after LS-on a short       */
                    /* circuit on HS or a short circuit on another LS of the bank is detected.    */
                    /* For systems with more than one LS on the bank a second, similar test is    */
                    /* executed that switches on all lowsides of the bank. The time stamp when    */
                    /* the current threshold is reached is stored in test result 2. If the        */
                    /* current again needs more than a minimum time to reach the threshold a      */
                    /* short circuit on HS is detected.                                           */
                    if(xTestResult1_u16 <= RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMAX_SCLS)
                    {
                        /* SCBAT-LS */
                        /* Set tested- and fault-flag for short circuit to BAT on this LS */
                        /* For all signals of the bank:                                   */
                        /* set bank fault to tested-OK (pin pointing possible)            */
                        stSig_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCBATLS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATLS;
                        stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK;
                        rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCBATLS);
                    }
                    else
                    {
                        if( (xTestResult1_u16 > RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMIN_SCHS)
                            &&
                            (xTestResult1_u16 <= RBA_IOEXTFSCINJS_DIAG_SCBAT1_CURRISETIMMAX_SCHS)
                            &&
                            (rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult2_u16 > RBA_IOEXTFSCINJS_DIAG_SCBAT2_CURRISETIMMIN_SCHS))
                        {
                            /* SCBAT-HS */
                            /* For all signals of the bank:                              */
                            /* set tested- and fault-flag for short circuit to BAT on HS */
                            /* set bank fault to tested-OK (pin pointing possible)       */
                            stBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCBATHS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATHS;
                            stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK;
                            rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] = 0;
                            RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCBATHS);
                        }
                        else
                        {
                            /* SCBAT: ambiguous test result */
                            if((rba_IoExtFscInjS_stTstdSigs_au8[idxBank_u8] & mskSig_u8) == mskSig_u8)
                            {
                                /* SCBAT-Bank */
                                /* Set bank fault to tested-failed if all signals show ambiguous */
                                /* test results (no pin pointing possible).                      */
                                stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK | RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK;
                                RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCBATBANK);
                            }
                            else
                            {
                                /* Pin pointing not yet possible (wait for test results of */
                                /* remaining signals of the bank).                         */
                                /* Request to set only the failed flag of bank fault.      */
                                stFltBnk_u32 = RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK;
                            }
                        }
                    }
                    break;
                }

                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_SCHSLS):
                {
                    /* Short circuit HSLS or OK */
                    /* Test procedure:                                                            */
                    /* Switch on HS and wait the minimum actuation time. Then switch on LS and    */
                    /* store the time stamp in test result 1 if the current reaches the           */
                    /* threshold. If the HS-Bat Vds feedback is high store the time stamp in test */
                    /* result 2. Abort the test in both cases or if the maximum actuation time is */
                    /* reached.                                                                   */
                    /* A short circuit over load is detected if the HS Vds monitoring has stored  */
                    /* a time stamp in test result 2 or if the current monitoring has stored a    */
                    /* time stamp in test result 1.                                               */
                    /* Else the system is considered as error-free.                               */
                    if( (0xFFFFu != rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult1_u16)
                        ||
                        (0xFFFFu != rba_IoExtFscInjS_xComBufGetDiagData_st.xTestResult2_u16))
                    {
                        /* Set tested- and fault-flag of short circuit over load */
                        stSig_u32 = (RBA_IOEXTFSCINJS_DIAG_FLT_SCHSLS | RBA_IOEXTFSCINJS_DIAG_TSTD_SCHSLS);
                        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, SCHSLS);
                    }
                    else
                    {
                        /* No fault => Set tested-flags of all relevant faults */
                        stSig_u32 = RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKSCHSLS;
                        /* Pre diagnosis OK => set bank wide tested-flags */
                        stBnk_u32 = RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKPDBANK;

                        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, OK);
                    }
                    break;
                }

                case ((uint8) RBA_IOEXTFSCINJS_DIAG_TESTID_OL):
                {
                    /* Set tested- and fault-flag of open load */
                    stSig_u32 = (RBA_IOEXTFSCINJS_DIAG_FLT_OL | RBA_IOEXTFSCINJS_DIAG_TSTD_OL);
                    RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, OL);
                    break;
                }

                default:
                {

                    break;
                }
            }

            if(0u != (stTestAct_u16 & RBA_IOEXTFSCINJS_DIAG_MSK_PREDIAG))
            {
                /* Fault was detected by pre-diagnosis */
                stSig_u32 |= (RBA_IOEXTFSCINJS_DIAG_FLT_PREDIAG | RBA_IOEXTFSCINJS_DIAG_TSTD_PREDIAG);
                RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, PD);
            }

            /* Store tested- and fault-flags */
            posnStReg_u8 = 0;

            /* Set/clear bank faults for all signals */
            for(idxSigBnk_u8  = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxFirstSig_u8;
                idxSigBnk_u8 <= rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxLastSig_u8;
                idxSigBnk_u8++)
            {
                uint32 stSigNew_u32;
                uint32 stDiagTstClr_u32;
                uint32 stDiagTst_u32;

                /* Check if signal is activated */
                if((mskSig_u8 & 0x01u) != 0u)
                {
                    stSigNew_u32 = rba_IoExtFscInjS_CalcStRegFlags(rba_IoExtFscInjS_xComBufGetStatusReg_u16,
                                                          idxSigBnk_u8,
                                                          posnStReg_u8);

                    /* Get new signal specific flags */
                    if(idxSigBnk_u8 == idxSig_u8)
                    {
                        stSigNew_u32 |= stSig_u32;
                    }

                    /* Calculate bank wide flags */
                    /* Calculate diagnostic test result if old flags shall be cleared */
                    stDiagTstClr_u32 =  rba_IoExtFscInjS_CalcBnkFlags(
                                            stSigNew_u32,
                                            stBnk_u32,
                                            stClrBnk_u32,
                                            stFltBnk_u32);

                    /* Calculate diagnostic test result if old flags shall not be cleared */
                    stDiagTst_u32 =     rba_IoExtFscInjS_CalcBnkFlags(
                                            rba_IoExtFscInjS_stDiagTst_au32[idxSigBnk_u8] | stSigNew_u32,
                                            stBnk_u32,
                                            stClrBnk_u32,
                                            stFltBnk_u32);
                }
                else
                {
                    stDiagTstClr_u32 = 0;
                    stDiagTst_u32 = rba_IoExtFscInjS_stDiagTst_au32[idxSigBnk_u8];
                }

                rba_IoExtFscInjS_ClrSetDiaFlags(stDiagTstClr_u32, stDiagTst_u32, idxSigBnk_u8);

                posnStReg_u8 += 4u;
                mskSig_u8 >>= 1u;
            }

            rba_IoExtFscInjS_ResetDiagStatus();
        }
        else
        {
            /* No diagnostic data available (should never happen) */
            /* Release SPI sequence for next bank */
            rba_IoExtFscInjS_idxBank_u8 = RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS;
        }
    }
}

/*!
 ***************************************************************************************************
 * \brief Start a job to reset the diagnostic data on the device
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ResetDiagStatus(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8 idxBank_u8 = rba_IoExtFscInjS_idxBank_u8; /* Bank index */
    uint8 idxDRamInstInfo_u8 = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxDRamInstInfo_u8;
    uint16 xAbsDRamAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[idxDRamInstInfo_u8].xDRamInstBaseAddr_u16;
    xAbsDRamAddr_u16 += rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].xRelAdrDiagStatus_u16;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctReset_u32);
    /* Request to write status word of current bank */
    if(E_OK != rba_IoExtFscSrv_ActvMethod(rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethSetDiagData_en,
                          xAbsDRamAddr_u16,
                          &rba_IoExtFscInjS_ResetDiagStatusCbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ResetDiagStatus;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctResetDenied_u32);
    }
}

/*!
 ***************************************************************************************************
 * \brief SPI callback when diagnostic data has been written
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ResetDiagStatusCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8   idxBank_u8 = rba_IoExtFscInjS_idxBank_u8; /* Bank index */
    uint32  methodError_u32;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctResetCbk_u32);

    /* Check if SPI transmission was successful */
    if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethSetDiagData_en,
                                                    &methodError_u32 ) )
       || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
      )
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_ResetDiagStatus;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPITX);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctResetCbkError_u32);
    }
    else
    {
        /* Release SPI sequence for next bank */
        rba_IoExtFscInjS_idxBank_u8 = RBA_IOEXTFSCINJS_DIAG_IDX_BNKRLS;
    }
}

/*!
 ***************************************************************************************************
 * \brief Set requested tested- and fault flags for each signal of the bank
 *
 * \param [in] idxBank_u8  bank index
 * \param [in] stFlags_u32 flags to be set
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_SetFlagBank(uint8 idxBank_u8, uint32 stFlags_u32)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8   idxSig_u8;  /* Index of signal */

    for(idxSig_u8  = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxFirstSig_u8;
        idxSig_u8 <= rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxLastSig_u8;
        idxSig_u8++)
    {
        rba_IoExtFscInjS_ClrSetDiaFlags( stFlags_u32,
                                rba_IoExtFscInjS_stDiagTst_au32[idxSig_u8] | stFlags_u32,
                                idxSig_u8);
    }
}

/*!
 ***************************************************************************************************
 * \brief Calculate bank flags for diagnostic status
 *
 * \param [in] stSig_u32     signal specific diagnostic flags
 * \param [in] stBnk_u32     diagnostic flags to be set (bank-wide)
 * \param [in] stClrBnk_u32  diagnostic flags (tested-OK status) to be cleared (bank-wide)
 * \param [in] stFltBnk_u32  bank faults
 *
 * \return diagnostic flags
 ***************************************************************************************************
 */
static uint32 rba_IoExtFscInjS_CalcBnkFlags(uint32 stSig_u32, uint32 stBnk_u32, uint32 stClrBnk_u32, uint32 stFltBnk_u32)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */

    /* If a tested flag is set in stClrBnk_u32 clear the tested-OK status, */
    /* i.e. copy the fault-flag to the tested-flag.                        */
    stSig_u32 =  (stSig_u32 & ~stClrBnk_u32) | ((stSig_u32 << 16u) & stClrBnk_u32);

    /* Set bank-wide faults */
    stSig_u32 |= stBnk_u32;

    /* Handle pin pointing information */

    /* stSig_u32:  old pin pointing flags                                                         */
    /* stBnk_u32:  current state of pin pointing                                                  */
    /* table:      new pin pointing flags                                                         */
    /*                                                                                            */
    /* Values:                                                                                    */
    /* 0                    | 0                    <=>  NT/OK  (no short circuit)                 */
    /* 0                    | ST_FLTSCxxxBANK      <=>  NT/FLT (SC, pin pointing unfinished)      */
    /* ST_TSTDSCxxxBANK     | 0                    <=>  T/OK   (SC, pin pointing possible)        */
    /* ST_TSTDSCxxxBANK     | ST_FLTSCxxxBANK      <=>  T/FLT  (SC, pin pointing impossible)      */
    /*                                                                                            */
    /*                                                                                            */
    /*                                 stSig_u32  =                                               */
    /*                     | NT/OK  | NT/FLT | T/OK   | T/FLT                                     */
    /*              -------------------------------------------                                   */
    /*              NT/OK  | NT/OK  | NT/OK  | T/OK   | T/FLT                                     */
    /*              -------------------------------------------                                   */
    /*              NT/FLT | NT/FLT | NT/FLT | T/OK   | T/FLT                                     */
    /* stBnk_u32  = -------------------------------------------                                   */
    /*              T/OK   | T/OK   | T/OK   | T/OK   | T/FLT                                     */
    /*              -------------------------------------------                                   */
    /*              T/FLT  | T/FLT  | T/FLT  | T/FLT  | T/FLT                                     */
    /*                                                                                            */
    if( (stFltBnk_u32 == (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK))
        ||
        (stFltBnk_u32 == (RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK)))
    {
        /* Set tested-failed unconditionally (pin pointing impossible) */
        /* (0,0),(0,1),(1,0),(1,1) -> (1,1) */
        stSig_u32 |= stFltBnk_u32;
    }
    else
    {
        /* Modify bank fault of SCGND only if tested flag is not yet set */
        if((stSig_u32 & RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK) == 0u)
        {
            switch(stFltBnk_u32 & (RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK))
            {
                case 0u:
                {
                    /*  Withdraw NotTested-Failed if there is no SCGND */
                    /* (0,0),(0,1) -> (0,0) */
                    stSig_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK;
                    break;
                }
                case RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK:
                {
                    /* Set temporary bank fault (not fully tested) */
                    /* (pin pointing not yet possible).       */
                    /* (0,0),(0,1) -> (0,1) */
                    stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK;
                    break;
                }
                case RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK:
                {
                    /* Set bank fault tested-OK (pin pointing possible) */
                    /* (0,0),(0,1) -> (1,0) */
                    stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_TSTD_SCGNDBANK;
                    stSig_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCGNDBANK;
                    break;
                }
                default:
                {
                    break;
                }
            }
        }

        /* Modify bank fault of SCBAT only if tested flag is not yet set */
        if(0u == (stSig_u32 & RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK))
        {
            switch(stFltBnk_u32 & (RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK | RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK))
            {
                case 0u:
                {
                    /*  Withdraw NotTested-Failed if there is no SCBAT */
                    /* (0,1) -> (0,0) */
                    stSig_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK;
                    break;
                }
                case RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK:
                {
                    /* Set temporary bank fault (not fully tested) */
                    /* (pin pointing not yet possible).       */
                    /* (0,0) -> (0,1) */
                    stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK;
                    break;
                }
                case RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK:
                {
                    /* Set bank fault tested-OK (pin pointing possible) */
                    /* (0,0),(0,1) -> (1,0) */
                    stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_TSTD_SCBATBANK;
                    stSig_u32 &= ~RBA_IOEXTFSCINJS_DIAG_FLT_SCBATBANK;
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }

    return(stSig_u32);
}

/*!
 ***************************************************************************************************
 * \brief Set or clear diagnostic flags atomically
 *
 * \param [in] stDiagTstClr_u32    diagnostic flags if the diagnostic status shall be cleared
 * \param [in] stDiagTst_u32       diagnostic flags if the diagnostic status shall not be cleared
 * \param [in] idxSig_u8           signal index
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_ClrSetDiaFlags(uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */

    /* Use pointers to minimize spin lock */
    boolean *stClrFlags_pb = &(rba_IoExtFscInjS_stClrFlags_ab[idxSig_u8]);
    uint32 *stDiagTst_pu32 = &(rba_IoExtFscInjS_stDiagTst_au32[idxSig_u8]);

    SchM_Enter_rba_IoExtFscInjS_Diag();

    if(*stClrFlags_pb)
    {
        /* Store only new flags and reset clear request */
        *stClrFlags_pb  = FALSE;
        *stDiagTst_pu32 = stDiagTstClr_u32;
    }
    else
    {
        /* Set new flags */
        *stDiagTst_pu32 = stDiagTst_u32;
    }

    SchM_Exit_rba_IoExtFscInjS_Diag();
}

/*!
 ***************************************************************************************************
 * \brief Calculate diagnostic flags dependend on the status register
 *
 * \param [in] xStatusReg_u16  content of status register
 * \param [in] idxSig_u8       index of signal
 * \param [in] posnStReg_u8    position of the status bits of the signal in the status register
 *
 * \return  diagnostic flags
 ***************************************************************************************************
 */
static uint32 rba_IoExtFscInjS_CalcStRegFlags(uint16 xStatusReg_u16, uint8 idxSig_u8, uint8 posnStReg_u8)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint32 stSig_u32;

    #ifndef RBA_IOEXTFSCINJS_DIAG_DEBUG
    (void)idxSig_u8;
    #endif

    /*************************************************************/
    /* Set tested- and fault-flags based on status register bits */
    /*************************************************************/

    if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKBANK) != 0u)
    {
        /* There was a successful pre diagnosis                */
        /* => SCGND and SCBAT of bank were tested successfully */
        stSig_u32 = RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKPDBANK;
    }
    else
    {
        stSig_u32 = 0;
    }

    xStatusReg_u16 >>= posnStReg_u8;

    if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_PDTSTDOKSIG0) != 0u)
    {
        /* Pre diagnosis was successful => Set corresponding tested flags */
        stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_ST_TSTDOKPDSIG;
    }
    if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_ACTUATEDSIG0) != 0u)
    {
        /* Actuation completed => Set corresponding tested flags */
        stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_ST_TSTOKACTUATION;

        if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG0) == 0u)
        {
            /* Open load is tested and OK if there was no boost time-out */
            stSig_u32 |= RBA_IOEXTFSCINJS_DIAG_TSTD_OL;
        }
    }
    if((xStatusReg_u16 & RBA_IOEXTFSCINJS_DIAG_STREG_BOOSTTOUTSIG0) != 0u)
    {
         /* Boost time out => Set corresponding tested and fault flag */
        stSig_u32 |= (RBA_IOEXTFSCINJS_DIAG_FLT_BOOSTTOUT | RBA_IOEXTFSCINJS_DIAG_TSTD_BOOSTTOUT);
        RBA_IOEXTFSCINJS_DIAG_CT_FAULT(idxSig_u8, BOOSTTOUT);
    }
    return(stSig_u32);
}

/*!
 ***************************************************************************************************
 * \brief Get active signals of current bank from ACT and DIAG_ACT interface and set corresponding bits in control register
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_GetActSig(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8 ctSig_u8;          /* Counter for signals on bank      */
    uint16 xStartConfReg_u16;  /* Content of start config register */
    uint32 stActSig_u32 = 0;   /* Mask of active signals on bank   */
    uint32 stDiagAct_u32;   /* Activated signals from DIAG_ACT  */

    uint8 idxBank_u8 = rba_IoExtFscInjS_idxBank_u8;  /* Bank index */

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctRdStartReg_u32);

    /* Get signals with deactivated actuation => diagnosis has to be deactivated as well */
    if ( E_OK == rba_IoExtFscSrv_RDStartReg(  rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxDev_u8,
                                              rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxCh_u8,
                                              &xStartConfReg_u16 ) )
    {
        /* Get signals with deactivated diagnosis */
        stDiagAct_u32 = rba_IoExtFscInjS_stDiagAct_u32;

        /* Loop through all signals of the bank */
        for(   ctSig_u8  = rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxLastSig_u8;
             ( ctSig_u8 >= rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxFirstSig_u8 )
          && ( ctSig_u8 <= rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxLastSig_u8 );
               ctSig_u8--)
        {
            /* Next bit => shift mask */
            stActSig_u32 <<= 1u;

            /* Set bit in mask if actuation and diagnosis is activated */
            if( ((xStartConfReg_u16 & (1uL << rba_IoExtFscInjS_xInjectorInfo_cast[ctSig_u8].idxStartRegBitPos_u16) ) != 0u)
                &&
                ((stDiagAct_u32 & (uint32)(1uL << ctSig_u8)) != 0u))
            {
                stActSig_u32 |= 1u;
            }
        }

        /* Transmit control register if the activation status of diagnosis has changed */
        if(stActSig_u32 != rba_IoExtFscInjS_stMskSig_au8[idxBank_u8])
        {
            RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctCtrlReg_u32);

            /* Shift mask to the upper nibble in control register */
            rba_IoExtFscInjS_xComBufSetCtrlReg_u16 = (uint16)(stActSig_u32 << 4u);

            /* Request to write control register of current bank (only low byte will be written) */
            if(E_OK != rba_IoExtFscSrv_ActvMethod(rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethSetCrReg_en,
                                  rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].xAdrCtrlReg_u16,
                                  &rba_IoExtFscInjS_WriteCtrlRegCbk))
            {
                /* Request not accepted => try again */
                rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_GetActSig;
                /* Set SPI error flag for all signals of the bank */
                rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ);
                RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctCtrlRegDenied_u32);
            }
        }
        else
        {
            /* Read status register of current bank */
            rba_IoExtFscInjS_ReadStatusReg();
        }
    }
    else
    {
        /* Request not accepted => try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_GetActSig;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctRdStartRegDenied_u32);
    }
}

/*!
 ***************************************************************************************************
 * \brief SPI callback when control register has been written
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_WriteCtrlRegCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8 idxBank_u8 = rba_IoExtFscInjS_idxBank_u8; /* Bank index */
    uint32 methodError_u32;

    RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctCtrlRegCbk_u32);

    /* Check if SPI transmission was successful */
    if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xBankInfo_cast[idxBank_u8].idxSpiMethSetCrReg_en,
                                                    &methodError_u32 ) )
       || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
      )
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscInjS_xSPIReq_fp = &rba_IoExtFscInjS_GetActSig;
        /* Set SPI error flag for all signals of the bank */
        rba_IoExtFscInjS_SetFlagBank(idxBank_u8, RBA_IOEXTFSCINJS_DIAG_FLT_SPITX);
        RBA_IOEXTFSCINJS_DIAG_CT_SPI(ctCtrlRegCbkError_u32);
    }
    else
    {
        /* Set mask of active signals */
        rba_IoExtFscInjS_stMskSig_au8[idxBank_u8] = (uint8)(rba_IoExtFscInjS_xComBufSetCtrlReg_u16 >> 4u);

        /* Read status register of current bank */
        rba_IoExtFscInjS_ReadStatusReg();
    }
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
