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
 *************************************************************************
</RBHead>*/

/*
**********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
**********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_H
#define RBA_IODIAGPS_H


/*
 **********************************************************************************************************************
 * AUTOSAR Defines
 **********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGPS_VENDOR_ID      6
#define RBA_IODIAGPS_MODULE_ID      254
#define RBA_IODIAGPS_INSTANCE_ID    66

/* AUTOSAR versions */
#define RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGPS_AR_RELEASE_REVISION_VERSION  2


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || \
    (DEM_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || \
    (DEM_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoDiagPs_Types.h"

#include "rba_IoDiagPs_Cfg.h"
#include "rba_IoDiagPs_PBcfg.h"

#include "Rte_rba_IoDiagPs_Type.h"

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_IoSigPwm.h"
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) || \
    (RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) || \
    (RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/** Signal types used in API functions */
/* :CAUTION: signal types have to be in ascended order; RBA_IODIAGPS_SIGTYPE_MAX is highest signal type number */
#define RBA_IODIAGPS_SIGTYPE_DIO    0u  /**< Dio signal type */
#define RBA_IODIAGPS_SIGTYPE_PWM    1u  /**< Pwm signal type */
#define RBA_IODIAGPS_SIGTYPE_CDRV   2u  /**< Cdrv signal type */
#define RBA_IODIAGPS_SIGTYPE_MAX    3u  /**< last used signal type + 1 */

/***************************************************************************************************
 * provide Bitpos for error info interfaces of devices
 * rba_IoDiagPs_DeviceInterfaceDio_tst -> GetErrorInfo_pfct
 * rba_IoDiagPs_DeviceInterfacePwm_tst -> GetErrorInfo_pfct
 * rba_IoDiagPs_DeviceInterfaceCdrv_tst -> GetErrorInfo_cfp
 *
 *
 *                updated since last call (new information)
 *                |
 *                | testimpulse since last call (testimpulse finished)
 *                | | testimpulse running
 *                | | | testimpulse requested
 *                | | | | diag running(for tst verify)
 *                | | | | | diag requested (for tst verify)
 *                | | | | | |
 *                | | | | | |         INFO central chip error flag
 *                | | | | | |         | INFO central chip overtemp. flag
 *                | | | | | |         | |
 *                | | | | | |         | |     SPI error
 *                | | | | | |         | |     | COM error
 *                | | | | | |         | |     | |
 *                | | | | | |         | |     | |         OL tested flag
 *                | | | | | |         | |     | |         | OT tested flag
 *                | | | | | |         | |     | |         | | SCG tested flag
 *                | | | | | |         | |     | |         | | | SCB tested flag
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |
 *                | | | | | |         | |     | |         | | | |         OL error (open load)
 *                | | | | | |         | |     | |         | | | |         | OT error (over temperature)
 *                | | | | | |         | |     | |         | | | |         | | SCG error (short circuit to ground)
 *                | | | | | |         | |     | |         | | | |         | | | SCB error (short circuit to battery)
 *                | | | | | |         | |     | |         | | | |         | | | |
 *                V V V V V V         V V     V V         V V V V         V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | | | |0|0|0|0| | |0|0| | |0|0|0|0| | | | |0|0|0|0| | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31...           23              15          ...8 7 6 5 4 3 2 1 0
 *
 *
 * =================================================================================================
*/
/* powerstage errors */
#define RBA_IODIAGPS_RB_ERR_SCB_MSK      0x00000001uL
#define RBA_IODIAGPS_RB_ERR_SCG_MSK      0x00000002uL
#define RBA_IODIAGPS_RB_ERR_OT_MSK       0x00000004uL
#define RBA_IODIAGPS_RB_ERR_OL_MSK       0x00000008uL
#define RBA_IODIAGPS_RB_ERR_MSK         (RBA_IODIAGPS_RB_ERR_SCB_MSK   |  \
                                         RBA_IODIAGPS_RB_ERR_SCG_MSK   |  \
                                         RBA_IODIAGPS_RB_ERR_OT_MSK    |  \
                                         RBA_IODIAGPS_RB_ERR_OL_MSK    )
/* tested flags */
#define RBA_IODIAGPS_RB_TF_SCB_MSK       0x00000100uL
#define RBA_IODIAGPS_RB_TF_SCG_MSK       0x00000200uL
#define RBA_IODIAGPS_RB_TF_OT_MSK        0x00000400uL
#define RBA_IODIAGPS_RB_TF_OL_MSK        0x00000800uL
#define RBA_IODIAGPS_RB_TF_MSK          (RBA_IODIAGPS_RB_TF_SCB_MSK | \
                                         RBA_IODIAGPS_RB_TF_SCG_MSK | \
                                         RBA_IODIAGPS_RB_TF_OT_MSK  | \
                                         RBA_IODIAGPS_RB_TF_OL_MSK  )
/* protokoll errors */
#define RBA_IODIAGPS_RB_COM_MSK          0x00010000uL
#define RBA_IODIAGPS_RB_SPI_MSK          0x00020000uL
#define RBA_IODIAGPS_RB_COM_ERR_MSK     ( RBA_IODIAGPS_RB_COM_MSK | \
                                          RBA_IODIAGPS_RB_SPI_MSK )

/* general info bits */
#define RBA_IODIAGPS_RB_INFO_CO_MSK      0x00100000uL
#define RBA_IODIAGPS_RB_INFO_CE_MSK      0x00200000uL

/* status flags */
#define RBA_IODIAGPS_RB_TST_DRQ_MSK      0x04000000uL
#define RBA_IODIAGPS_RB_TST_DRU_MSK      0x08000000uL
#define RBA_IODIAGPS_RB_TST_TRQ_MSK      0x10000000uL
#define RBA_IODIAGPS_RB_TST_TRU_MSK      0x20000000uL
#define RBA_IODIAGPS_RB_TST_FIN_MSK      0x40000000uL
#define RBA_IODIAGPS_RB_TST_RUN_MSK     (RBA_IODIAGPS_RB_TST_DRQ_MSK | \
                                         RBA_IODIAGPS_RB_TST_DRU_MSK | \
                                         RBA_IODIAGPS_RB_TST_TRQ_MSK | \
                                         RBA_IODIAGPS_RB_TST_TRU_MSK )
#define RBA_IODIAGPS_RB_NEW_MSK          0x80000000uL


#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPS_START_SEC_CODE_SLOW
#include RBA_IODIAGPS_MEMMAP_H
extern FUNC(void, RBA_IODIAGPS_CODE_SLOW) rba_IoDiagPs_Init(
        CONSTP2CONST(rba_IoDiagPs_ConfigType, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) idConfigSet_cpcu8 );

#if (RBA_IODIAGPS_VERSION_INFO_API == STD_ON)
extern FUNC(void, RBA_IODIAGPS_CODE_SLOW) rba_IoDiagPs_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) VersionInfo_cpst
    );
#endif
#define  RBA_IODIAGPS_STOP_SEC_CODE_SLOW
#include RBA_IODIAGPS_MEMMAP_H


#define  RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
extern FUNC( Std_ReturnType, RBA_IODIAGPS_CODE ) rba_IoDiagPs_ExeElecDiag(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) pLstPsInfo_cpu32
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_ExeTstPls(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_GetDiagInfo(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        CONSTP2VAR(uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) xDiagInfo_cpu32
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgSigDiagDisbl(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const boolean xCfgSigDiagDisbl_cb
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgSigDiagDemRepDisbl(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const boolean xCfgSigDiagDemRepDisbl_cb
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgSigDiagTstPlsDisbl(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const boolean xCfgSigDiagTstPlsDisbl_cb
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgDgnsCrnt(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const uint8 stDiagCrnt_cu8
    );

extern FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_CfgErrDiagDemRepDisbl(
        const uint16 idSignal_cu16,
        const uint8 xSigType_cu8,
        const rba_IoDiagPs_xErrorType_tu8 xErrType_cu8,
        const boolean xCfgErrDiagDemRepDisbl_cb
    );

#define  RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H

#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

#endif /* RBA_IODIAGPS_H */

/*
*! @}
*/
