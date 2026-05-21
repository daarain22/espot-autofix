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

#ifndef RBA_IODIAGHBR_H
#define RBA_IODIAGHBR_H

/*
**********************************************************************************************************************
* AUTOSAR Defines
**********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGHBR_VENDOR_ID    6
#define RBA_IODIAGHBR_MODULE_ID    254
#define RBA_IODIAGHBR_INSTANCE_ID  65

/* AUTOSAR versions */
#define RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGHBR_AR_RELEASE_REVISION_VERSION  2

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Rte_rba_IoDiagHbr_Type.h"

#include "rba_IoDiagHbr_Types.h"

#include "rba_IoDiagHbr_Cfg.h"
#include "rba_IoDiagHbr_PBcfg.h"

#include "rba_IoSigHbr.h"
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
/***************************************************************************************************
 * Bit masks for the result(stDiagInfo_pu32) of function rba_IoDiagHbr_GetDiagInfo()
 *
 *
 *                New information is available since last call
 *                |
 *                |
 *                | Test Pulse state                        COM Error
 *                | ----------------                        |
 *                | Finished since last call                | Information bits
 *                | | Running                               | ----------
 *                | | | Requested                           | CR
 *                | | | | Aborted                           | | CL
 *                | | | | |                                 | | |
 *                | | | | |   SwitchOff mode Diag state     | | |
 *                | | | | |   ---------                     | | | Error bits
 *                | | | | |   Requested                     | | | -----------------
 *                | | | | |   | Aborted                     | | | UV
 *                | | | | |   | |                           | | | | OT
 *                | | | | |   | |   TestedFlags             | | | | | OL
 *                | | | | |   | |   -----------             | | | | | | SCOL
 *                | | | | |   | |   OT                      | | | | | | | SCG - OUT2
 *                | | | | |   | |   | OL                    | | | | | | | | SCB - OUT2
 *                | | | | |   | |   | | SCOL                | | | | | | | | | SCG - OUT1
 *                | | | | |   | |   | | | SCG2              | | | | | | | | | | SCB - OUT1
 *                | | | | |   | |   | | | | SCB2            | | | | | | | | | | |
 *                | | | | |   | |   | | | | | SCG1          | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | SCB1        | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | |           | | | | | | | | | | |
 *                V V V V V   V V   V V V V V V V           V V V V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               | | | | | |0| | |0| | | | | | | |0|0|0|0|0| | | | | | | | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....                          ...7 6 5 4 3 2 1 0
 *
 * =================================================================================================
*/
/* Powerstage errors */
#define RBA_IODIAGHBR_RB_ERR_SCB1_MSK        (0x00000001ul)
#define RBA_IODIAGHBR_RB_ERR_SCG1_MSK        (0x00000002ul)
#define RBA_IODIAGHBR_RB_ERR_SCB2_MSK        (0x00000004ul)
#define RBA_IODIAGHBR_RB_ERR_SCG2_MSK        (0x00000008ul)
#define RBA_IODIAGHBR_RB_ERR_SCOL_MSK        (0x00000010ul)
#define RBA_IODIAGHBR_RB_ERR_OL_MSK          (0x00000020ul)
#define RBA_IODIAGHBR_RB_ERR_OT_MSK          (0x00000040ul)
#define RBA_IODIAGHBR_RB_ERR_UV_MSK          (0x00000080ul)


#define RBA_IODIAGHBR_RB_ERR_MSK             (RBA_IODIAGHBR_RB_ERR_SCB1_MSK |  \
                                             RBA_IODIAGHBR_RB_ERR_SCG1_MSK |  \
                                             RBA_IODIAGHBR_RB_ERR_SCB2_MSK |  \
                                             RBA_IODIAGHBR_RB_ERR_SCG2_MSK |  \
                                             RBA_IODIAGHBR_RB_ERR_OL_MSK   |  \
                                             RBA_IODIAGHBR_RB_ERR_SCOL_MSK |  \
                                             RBA_IODIAGHBR_RB_ERR_OT_MSK   |  \
                                             RBA_IODIAGHBR_RB_ERR_UV_MSK   )


/* Masks for information bits (these are H-bridge internal operating modes) */
#define RBA_IODIAGHBR_RB_INFO_CL_MSK          (0x00000100ul)
#define RBA_IODIAGHBR_RB_INFO_CR_MSK          (0x00000200ul)

#define RBA_IODIAGHBR_RB_INFO_MSK             (RBA_IODIAGHBR_RB_INFO_CL_MSK |  \
                                              RBA_IODIAGHBR_RB_INFO_CR_MSK )


/* Communication errors */
#define RBA_IODIAGHBR_RB_ERR_COM_MSK         (0x00000400ul)

/* Tested flags */
#define RBA_IODIAGHBR_RB_TF_SCB1_MSK         (0x00010000ul)
#define RBA_IODIAGHBR_RB_TF_SCG1_MSK         (0x00020000ul)
#define RBA_IODIAGHBR_RB_TF_SCB2_MSK         (0x00040000ul)
#define RBA_IODIAGHBR_RB_TF_SCG2_MSK         (0x00080000ul)
#define RBA_IODIAGHBR_RB_TF_SCOL_MSK         (0x00100000ul)
#define RBA_IODIAGHBR_RB_TF_OL_MSK           (0x00200000ul)
#define RBA_IODIAGHBR_RB_TF_OT_MSK           (0x00400000ul)

#define RBA_IODIAGHBR_RB_TF_MSK              (RBA_IODIAGHBR_RB_TF_SCB1_MSK | \
                                             RBA_IODIAGHBR_RB_TF_SCG1_MSK | \
                                             RBA_IODIAGHBR_RB_TF_SCB2_MSK | \
                                             RBA_IODIAGHBR_RB_TF_SCG2_MSK | \
                                             RBA_IODIAGHBR_RB_TF_OL_MSK   | \
                                             RBA_IODIAGHBR_RB_TF_SCOL_MSK | \
                                             RBA_IODIAGHBR_RB_TF_OT_MSK   )

/* SwitchOff Diag bits */
#define RBA_IODIAGHBR_RB_SWOFF_ABORT_MSK     (0x01000000ul)
#define RBA_IODIAGHBR_RB_SWOFF_REQ_MSK       (0x02000000ul)

#define RBA_IODIAGHBR_RB_SWOFF_MSK           (RBA_IODIAGHBR_RB_SWOFF_REQ_MSK | \
                                              RBA_IODIAGHBR_RB_SWOFF_ABORT_MSK)


/* Testimpulse status */
#define RBA_IODIAGHBR_RB_TST_ABORT_MSK       (0x08000000ul)
#define RBA_IODIAGHBR_RB_TST_REQ_MSK         (0x10000000ul)
#define RBA_IODIAGHBR_RB_TST_RUN_MSK         (0x20000000ul)
#define RBA_IODIAGHBR_RB_TST_FI_MSK          (0x40000000ul)

#define RBA_IODIAGHBR_RB_TST_MSK             (RBA_IODIAGHBR_RB_TST_ABORT_MSK | \
                                             RBA_IODIAGHBR_RB_TST_REQ_MSK   | \
                                             RBA_IODIAGHBR_RB_TST_RUN_MSK   | \
                                             RBA_IODIAGHBR_RB_TST_FI_MSK )

#define RBA_IODIAGHBR_RB_NEW_MSK             (0x80000000ul)

#define RBA_IODIAGHBR_RB_NODIAGINFO          (0x00000000ul)

/***** Defines for resulting pointer value of function rba_IoDiagHbr_SwtOffModeDiagReqd() ****************************/
#define RBA_IODIAGHBR_RB_SWTOFFMODEDIAGREQD_NO      0x00 /* Switchoff mode diagnosis not required for any error */
#define RBA_IODIAGHBR_RB_SWTOFFMODEDIAGREQD_OL_MSK  0x01 /* Mask for "switchoff mode diagnosis for OL error" */

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IODIAGHBR_START_SEC_CODE_SLOW
#include RBA_IODIAGHBR_MEMMAP_H
extern FUNC(void, RBA_IODIAGHBR_CODE_SLOW) rba_IoDiagHbr_Init(
        CONSTP2CONST(rba_IoDiagHbr_ConfigType, AUTOMATIC, RBA_IODIAGHBR_APPL_CONST) idConfigSet_cpcu8
    );

#if (RBA_IODIAGHBR_VERSION_INFO_API == STD_ON)
extern FUNC(void, RBA_IODIAGHBR_CODE_SLOW) rba_IoDiagHbr_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) VersionInfo_cpst
    );
#endif
# define  RBA_IODIAGHBR_STOP_SEC_CODE_SLOW
# include RBA_IODIAGHBR_MEMMAP_H


#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_GetDiagInfo(
        const uint16 idSignal_cu16,
        const rba_IoDiagHbr_stDiagMode_tu8 stDiagMode_cu8,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stDiagInfo_cpu32
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqTstPls (
        const uint16 idSignal_cu16
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SwtOffModeDiagReqd(
        const uint16 idSignal_cu16,
        CONSTP2VAR( uint8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stSwtOffModeDiagReqd_cpu8
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqSwtOffModeDiag(
        const uint16 idSignal_cu16
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ExeElecDiag(
        const uint16 idSignal_cu16,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) pHbrDiagInfo_cpu32,
        CONSTP2VAR( rba_IoDiagHbr_SwtOffDiagSts_tu8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stSwtOffDiag_cpu8
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SetSwtOffDiag(
        const uint16 idSignal_cu16,
        const rba_IoDiagHbr_SwtOffDiagCtrl_tu8 stSwtOffDiagCtrl_cu8
);

extern FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_SetDiagDisbl(
        const uint16 idSignal_cu16,
        const boolean stDiagDisbl_cb
);

#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


#endif /* RBA_IODIAGHBR_H */

