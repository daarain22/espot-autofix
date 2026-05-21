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
 *
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IODIAGHLFBR_H
#define RBA_IODIAGHLFBR_H

/*
**********************************************************************************************************************
* AUTOSAR Defines
**********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGHLFBR_VENDOR_ID    6
#define RBA_IODIAGHLFBR_MODULE_ID    254
#define RBA_IODIAGHLFBR_INSTANCE_ID  65

/* AUTOSAR versions */
#define RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGHLFBR_AR_RELEASE_REVISION_VERSION  2

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoDiagHlfBr_Types.h"

#include "rba_IoDiagHlfBr_Cfg.h"
#include "rba_IoDiagHlfBr_PBcfg.h"

#include "rba_IoSigHlfBr.h"
#if (!defined(RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/

/*!
 ***************************************************************************************************
 *
 * Bit positions for error info interfaces of devices:
 * rba_IoDiagHlfBr_DeviceInterface_tst => GetDiagInfo_pfct
 *
 *                New information is available since last call
 *                |
 *                |
 *                | Test Pulse state
 *                | ----------------
 *                | Finished since last call
 *                | | Running
 *                | | | Requested
 *                | | | | Aborted
 *                | | | | |
 *                | | | | |
 *                | | | | |
 *                | | | | |                                 TW
 *                | | | | | SwitchOff mode Diag state       | CR
 *                | | | | | -----------------               | | CL
 *                | | | | | Requested                       | | |   COM Error
 *                | | | | | | Aborted                       | | |   |
 *                | | | | | | |                             | | |   | Error bits
 *                | | | | | | |                             | | |   | -----------------
 *                | | | | | | |                             | | |   | UV
 *                | | | | | | |                             | | |   | | OT
 *                | | | | | | |                             | | |   | | | OL
 *                | | | | | | |           TestedFlags       | | |   | | | | SCAL
 *                | | | | | | |           -----------       | | |   | | | | | SCG
 *                | | | | | | |           OL                | | |   | | | | | | SCB
 *                | | | | | | |           | SCAL            | | |   | | | | | | |
 *                | | | | | | |           | | SCG           | | |   | | | | | | |
 *                | | | | | | |           | | | SCB         | | |   | | | | | | |
 *                | | | | | | |           | | | |           | | |   | | | | | | |
 *                V V V V V V V           V V V V           V V V   V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * Retval_u32    | | | | | | | |0|0|0|0|0| | | | |0|0|0|0|0| | | |0| | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31302928272625...                      ...10 9 8 7 6 5 4 3 2 1 0 *
 *
 ***************************************************************************************************
 */

/* Powerstage errors */
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_SCB_BP   0u
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_SCG_BP   1u
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_SCLA_BP  2u
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_OL_BP    3u
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_OT_BP    4u
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_UV_BP    5u

#define RBA_IODIAGHLFBR_RB_ERR_MSK (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCB_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCG_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_SCLA_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_OL_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_OT_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_ERR_UV_BP)

/* Communication errors */
#define RBA_IODIAGHLFBR_DIAGINFO_ERR_COM_BP   6u

/* Information bits */
#define RBA_IODIAGHLFBR_DIAGINFO_INFO_CL_BP   8u
#define RBA_IODIAGHLFBR_DIAGINFO_INFO_CR_BP   9u
#define RBA_IODIAGHLFBR_DIAGINFO_INFO_TW_BP   10u

/* Tested flags */
#define RBA_IODIAGHLFBR_DIAGINFO_TF_SCB_BP    16u
#define RBA_IODIAGHLFBR_DIAGINFO_TF_SCG_BP    17u
#define RBA_IODIAGHLFBR_DIAGINFO_TF_SCLA_BP   18u
#define RBA_IODIAGHLFBR_DIAGINFO_TF_OL_BP     19u

#define RBA_IODIAGHLFBR_RB_TF_MSK (1 << RBA_IODIAGHLFBR_DIAGINFO_TF_SCB_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_TF_SCG_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_TF_SCLA_BP) | \
    (1 << RBA_IODIAGHLFBR_DIAGINFO_TF_OL_BP)


/* SwitchOff Diag bits */
#define RBA_IODIAGHLFBR_DIAGINFO_SWOFF_ABORT_BP   25u
#define RBA_IODIAGHLFBR_DIAGINFO_SWOFF_REQ_BP     26u

/* Testimpulse status */
#define RBA_IODIAGHLFBR_DIAGINFO_TST_ABORT_BP     27u
#define RBA_IODIAGHLFBR_DIAGINFO_TST_REQ_BP       28u
#define RBA_IODIAGHLFBR_DIAGINFO_TST_RUN_BP       29u
#define RBA_IODIAGHLFBR_DIAGINFO_TST_FIN_BP       30u

/* New bit indicator */
#define RBA_IODIAGHLFBR_DIAGINFO_NEW_BP           31u

#define RBA_IODIAGHLFBR_RB_NODIAGINFO          (0x00000000ul)

/***** Defines for resulting pointer value of function rba_IoDiagHlfBr_SwtOffModeDiagReqd() **************/
#define RBA_IODIAGHLFBR_RB_SWTOFFMODEDIAGREQD_NO  0x00 /* Switchoff mode diagnosis not required for any error */
#define RBA_IODIAGHLFBR_RB_SWTOFFMODEDIAGREQD_OL  0x01 /* Mask for "switchoff mode diagnosis for OL error" */

/* Diagnosis information mode */
#define RBA_IODIAGHLFBR_DIAGMODE_NORMAL            0u /* get diagnosis info as cyclic result */
#define RBA_IODIAGHLFBR_DIAGMODE_TESTPULSE         1u /* get diagnosis info as test pulse result */


#if( RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IODIAGHLFBR_START_SEC_CODE_SLOW
#include RBA_IODIAGHLFBR_MEMMAP_H
extern FUNC(void, RBA_IODIAGHLFBR_CODE_SLOW) rba_IoDiagHlfBr_Init(
        CONSTP2CONST(rba_IoDiagHlfBr_ConfigType, AUTOMATIC, RBA_IODIAGHLFBR_APPL_CONST) idConfigSet_cpcu8
);

#if (RBA_IODIAGHLFBR_VERSION_INFO_API == STD_ON)
extern FUNC(void, RBA_IODIAGHLFBR_CODE_SLOW) rba_IoDiagHlfBr_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) VersionInfo_cpst
);
#endif
#define  RBA_IODIAGHLFBR_STOP_SEC_CODE_SLOW
#include RBA_IODIAGHLFBR_MEMMAP_H

#define RBA_IODIAGHLFBR_START_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

extern FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_GetDiagInfo(
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16,
        const rba_IoDiagHlfBr_stDiagMode_tu8 stDiagMode_cu8,
        CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stDiagInfo_cpu32
);

extern FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqTstPls (
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16
);

extern FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_SwtOffModeDiagReqd(
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16,
        CONSTP2VAR(uint8, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stSwtOffModeDiagReqd_cpu8
);

extern FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqSwtOffModeDiag(
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16
);

#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */


#endif /* RBA_IODIAGHLFBR_H */

