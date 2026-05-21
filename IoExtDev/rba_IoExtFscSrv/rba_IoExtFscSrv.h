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

#ifndef RBA_IOEXTFSCSRV_H
#define RBA_IOEXTFSCSRV_H

// Module IDs
#define RBA_IOEXTFSCSRV_VENDOR_ID   (6u)
#define RBA_IOEXTFSCSRV_MODULE_ID   (254u)
#define RBA_IOEXTFSCSRV_INSTANCE_ID (195u)

// Autosar versions
#define RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION    (4u)
#define RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION    (0u)
#define RBA_IOEXTFSCSRV_AR_RELEASE_REVISION_VERSION (2u)

/* Software versions  - MAJOR-Version will be fix to 5 forever (anyway SDOM variant is 1)*/
/*                      MINOR-Version represent the current SDOM-version                 */
/*                      PACTH-Version represent the current SDOM-bugfix                  */
#define RBA_IOEXTFSCSRV_SW_MAJOR_VERSION (5u)
#define RBA_IOEXTFSCSRV_SW_MINOR_VERSION (15u)
#define RBA_IOEXTFSCSRV_SW_PATCH_VERSION (0u)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Spi.h"
#if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) || (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SPI_AR_RELEASE_MINOR_VERSION) || (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mcu.h"
#if (!defined(MCU_AR_RELEASE_MAJOR_VERSION) || (MCU_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MCU_AR_RELEASE_MINOR_VERSION) || (MCU_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Gtm.h"
#if (!defined(RBA_GTM_AR_RELEASE_MAJOR_VERSION) || (RBA_GTM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_GTM_AR_RELEASE_MINOR_VERSION) || (RBA_GTM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_BswSrv.h"
/* no version supervision because of missing defines inside the rba_BswSrv.h */

#include "rba_Reset.h"
#if (!defined(RBA_RESET_AR_RELEASE_MAJOR_VERSION) || (RBA_RESET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_RESET_AR_RELEASE_MINOR_VERSION) || (RBA_RESET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_MemLay.h"
/* no version supervision because of missing defines inside the rba_Memlay.h */

//---------------------------------------------------------------------------------------------------------------------
// auto-generated header - non postbuild dependent
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtFscSrv_Cfg.h"

#include "rba_IoExtFscSrv_Types.h"

//---------------------------------------------------------------------------------------------------------------------
// auto-generated header - postbuild dependent
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtFscSrv_PBcfg.h"

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Service IDs which are needed for the DET calls
#define RBA_IOEXTFSCSRV_SERVICE_ID_GET_VERSION_INFO         0x01u // Service ID of the RBA_IOEXTFSCSRV_GetVersionInfo  API
#define RBA_IOEXTFSCSRV_SERVICE_ID_INIT                     0x02u // Service ID of the RBA_IOEXTFSCSRV_Init            Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_PROCINI1                 0x03u // Service ID of the RBA_IOEXTFSCSRV_Ini1            Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_PROCINI2                 0x04u // Service ID of the RBA_IOEXTFSCSRV_Ini2            Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_PROCINIEND1              0x05u // Service ID of the RBA_IOEXTFSCSRV_IniEnd1         Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_PROCINIEND2              0x06u // Service ID of the RBA_IOEXTFSCSRV_IniEnd2         Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_PROC                     0x07u // Service ID of the RBA_IOEXTFSCSRV_Proc            Proc
#define RBA_IOEXTFSCSRV_SERVICE_ID_REGMON                   0x08u // Service ID of the rba_IoExtFscSrv_RegMon          API
#define RBA_IOEXTFSCSRV_SERVICE_ID_CHECKPMERRORINI          0x09u // Service ID of the rba_IoExtFscSrv_CheckPmErrorIni API
#define RBA_IOEXTFSCSRV_SERVICE_ID_CHECKPMERRORRUN          0x0Au // Service ID of the rba_IoExtFscSrv_CheckPmError    API
#define RBA_IOEXTFSCSRV_SERVICE_ID_MOINITCHECK              0x0Bu // Service ID of the rba_IoExtFscSrv_MoInitCheck     API

#define RBA_IOEXTFSCSRV_SERVICE_ID_MILLIAMPER2DACV8VAL      0x10u // Service ID of the rba_IoExtFscSrv_MilliAmpere2Dac8Val      Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_DAC8VAL2MILLIAMPERE      0x11u // Service ID of the rba_IoExtFscSrv_Dac8Val2MilliAmpere      Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_MILLIAMPERBOOST2DACV4VAL 0x12u // Service ID of the rba_IoExtFscSrv_MilliAmpereBoost2Dac4Val Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_DAC4VAL2MILLIAMPEREBOOST 0x13u // Service ID of the rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_TIMERVAL2NANOSECONDS     0x14u // Service ID of the rba_IoExtFscSrv_TimerVal2NanoSeconds     Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_NANOSECONDS2TIMERVAL     0x15u // Service ID of the rba_IoExtFscSrv_NanoSeconds2TimerVal     Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_MILLIVOLTBOOST2DAC8VAL   0x16u // Service ID of the rba_IoExtFscSrv_MilliVoltBoost2Dac8Val   Lib
#define RBA_IOEXTFSCSRV_SERVICE_ID_DAC8VAL2MILLIVOLTBOOST   0x17u // Service ID of the rba_IoExtFscSrv_Dac8Val2MilliVoltBoost   Lib

#define RBA_IOEXTFSCSRV_SERVICE_ID_GET_SWVERSION_INFO       0x20u // Service ID of the rba_IoExtFscSrv_GetSWVersionInfo API
#define RBA_IOEXTFSCSRV_SERVICE_ID_GET_HWVERSION_INFO       0x21u // Service ID of the rba_IoExtFscSrv_GetHWVersionInfo API
#define RBA_IOEXTFSCSRV_SERVICE_ID_RDDRVEN                  0x22u // Service ID of the rba_IoExtFscSrv_RDDrven          API
#define RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTREG               0x24u // Service ID of the rba_IoExtFscSrv_WRStartReg       API
#define RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTREGERROR          0x25u // Service ID of the rba_IoExtFscSrv_WRStartRegError  API
#define RBA_IOEXTFSCSRV_SERVICE_ID_RDSTARTREG               0x26u // Service ID of the rba_IoExtFscSrv_RDStartReg       API
#define RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTSEL               0x27u // Service ID of the RBA_IOEXTFSCSRV_SwitchOff        API
#define RBA_IOEXTFSCSRV_SERVICE_ID_WRSTARTRSELERROR         0x28u // Service ID of the RBA_IOEXTFSCSRV_SwitchOff        API
#define RBA_IOEXTFSCSRV_SERVICE_ID_ACTVMETHOD               0x29u // Service ID of the rba_IoExtFscSrv_ActvMethod       API
#define RBA_IOEXTFSCSRV_SERVICE_ID_GETMETHODERROR           0x2Au // Service ID of the rba_IoExtFscSrv_ActvMethodError  API
#define RBA_IOEXTFSCSRV_SERVICE_ID_GETDIAGINFO              0x2Bu // Service ID of the rba_IoExtFscSrv_GetDiagInfo      API

/*********************************************************************************************************************
 *
 *            HW hanging
 *            |                     Perimon
 *            |                     | RDStartReg
 *            |                     | | WRStartRegError
 *            |                     | | | WRStartReg
 *            |                     | | | | GetDiag
 *            |                     | | | | | DrvEn
 *            |                     | | | | | | GetVar
 *            |                     | | | | | | | GetMethodError
 *            |                     | | | | | | | | Method
 *            |                     | | | | | | | | | RegMOn
 *            |                     | | | | | | | | | |
 *            |                     | | | | | | | | | |   MoInitCheck
 *            |                     | | | | | | | | | |   | Proc
 *            |                     | | | | | | | | | |   | | IniEnd2
 *            |                     | | | | | | | | | |   | | | IniEnd1
 *            |                     | | | | | | | | | |   | | | | Ini2
 *            |                     | | | | | | | | | |   | | | | | Ini1
 *            |                     | | | | | | | | | |   | | | | | | Init
 *            |                     | | | | | | | | | |   | | | | | | |
 *            V                     V V V V V V V V V V   V V V V V V V
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |0|0|0| |0|0|0|0|0|0|0|0|0|0| | | | | | | | | | |0| | | | | | | |
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |       |       |       |       |       |       |       |       |
 *     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0
 *
 *********************************************************************************************************************
 */
// Error IDs which are needed for the DET calls - and also for the internal global error variable
#define      RBA_IOEXTFSCSRV_ERROR_INIT_POS                 0u
#define      RBA_IOEXTFSCSRV_ERROR_INI1_POS                 1u
#define      RBA_IOEXTFSCSRV_ERROR_INI2_POS                 2u
#define      RBA_IOEXTFSCSRV_ERROR_INIEND1_POS              3u
#define      RBA_IOEXTFSCSRV_ERROR_INIEND2_POS              4u
#define      RBA_IOEXTFSCSRV_ERROR_PROC_POS                 5u
#define      RBA_IOEXTFSCSRV_ERROR_MOINITCHECK_POS          6u

#define      RBA_IOEXTFSCSRV_ERROR_REGMON_POS               8u
#define      RBA_IOEXTFSCSRV_ERROR_METHOD_POS               9u
#define      RBA_IOEXTFSCSRV_ERROR_GETMETHODERROR_POS       10u
#define      RBA_IOEXTFSCSRV_ERROR_GETVAR_POS               11u
#define      RBA_IOEXTFSCSRV_ERROR_DRVEN_POS                12u
#define      RBA_IOEXTFSCSRV_ERROR_GETDIAG_POS              13u
#define      RBA_IOEXTFSCSRV_ERROR_WRSTARTREG_POS           14u
#define      RBA_IOEXTFSCSRV_ERROR_WRSTARTREGERROR_POS      15u
#define      RBA_IOEXTFSCSRV_ERROR_RDSTARTREG_POS           16u
#define      RBA_IOEXTFSCSRV_ERROR_PERIMON_POS              17u

#define      RBA_IOEXTFSCSRV_ERROR_HW_HANGING_POS           28u


/*----------------------------------------------------------------------------------------------------*/
/* rba_IoExtFscSrv_GetDiagInfo                                                                        */
/*                                 Uv vccp -------------------------------------------------------+   */
/*                                 Uv ucc5-----------------------------------------------------+  |   */
/*                                 Uv boost-------------------------------------------------+  |  |   */
/*                                 Overtemperature---------------------------------------+  |  |  |   */
/*                                 Loss of clock--------------------------------------+  |  |  |  |   */
/*                                 SPI error---------------------------------------+  |  |  |  |  |   */
/*                                                                                 |  |  |  |  |  |   */
/*                                 diag10 error    -----------------------------+  |  |  |  |  |  |   */
/*                                 diag11 error    --------------------------+  |  |  |  |  |  |  |   */
/*                                 diag20 error    -----------------------+  |  |  |  |  |  |  |  |   */
/*                                 diag21 error    --------------------+  |  |  |  |  |  |  |  |  |   */
/*                                 diag30 error    -----------------+  |  |  |  |  |  |  |  |  |  |   */
/*                                 diag31 error    --------------+  |  |  |  |  |  |  |  |  |  |  |   */
/*                                                               |  |  |  |  |  |  |  |  |  |  |  |   */
/*                                 drive enable    -----------+  |  |  |  |  |  |  |  |  |  |  |  |   */
/*                                 Checksum error  --------+  |  |  |  |  |  |  |  |  |  |  |  |  |   */
/*                                 code            -----+  |  |  |  |  |  |  |  |  |  |  |  |  |  |   */
/*                                 RegMon          --+  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   */
/*                                                   |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |   */
/* |<---------higher bits must not be used---------| V  V  V  V  V  V  V  V  V  V  V  V  V  V  V  V   */
/* +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+  */
/* | 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0| 0|  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  */
/* +--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+--+  */
/*  31                   24 23                   16 15                    8  7                    0   */
/*----------------------------------------------------------------------------------------------------*/
/* defines for the BIT positions */
/* group errors1 2*/
#define RBA_IOEXTFSCSRV_CERR_ERROR1_POS        0u
#define RBA_IOEXTFSCSRV_CERR_UVCCP_POS         0u
#define RBA_IOEXTFSCSRV_CERR_UVCC5_POS         1u
#define RBA_IOEXTFSCSRV_CERR_UVBOOST_POS       2u
#define RBA_IOEXTFSCSRV_CERR_OT_POS            3u
/* group errors 2 */
#define RBA_IOEXTFSCSRV_CERR_ERROR2_POS        4u
#define RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS       4u
/* group errors spi */
#define RBA_IOEXTFSCSRV_CERR_SPI_POS           5u
#define RBA_IOEXTFSCSRV_CERR_SPI_WORD_POS             5u
#define RBA_IOEXTFSCSRV_CERR_SPI_FRAME_POS            5u
#define RBA_IOEXTFSCSRV_CERR_SPI_CKSYS_POS            5u
/* group errors diag */
#define RBA_IOEXTFSCSRV_CERR_DIAG10_POS        6u
#define RBA_IOEXTFSCSRV_CERR_DIAG11_POS        7u
#define RBA_IOEXTFSCSRV_CERR_DIAG20_POS        8u
#define RBA_IOEXTFSCSRV_CERR_DIAG21_POS        9u
#define RBA_IOEXTFSCSRV_CERR_DIAG30_POS       10u
#define RBA_IOEXTFSCSRV_CERR_DIAG31_POS       11u
/* group errors misc */
#define RBA_IOEXTFSCSRV_CERR_DRVEN_POS        12u
#define RBA_IOEXTFSCSRV_CERR_CHKSUM_POS       13u
#define RBA_IOEXTFSCSRV_CERR_CODE_POS         14u
#define RBA_IOEXTFSCSRV_CERR_REGMON_POS       15u

/* defines for the MASK  */
#define RBA_IOEXTFSCSRV_CERR_UVCCP_MSK       ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_UVCCP_POS   ) )
#define RBA_IOEXTFSCSRV_CERR_UVCC5_MSK       ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_UVCC5_POS   ) )
#define RBA_IOEXTFSCSRV_CERR_UVBOOST_MSK     ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_UVBOOST_POS ) )
#define RBA_IOEXTFSCSRV_CERR_OT_MSK          ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_OT_POS      ) )
#define RBA_IOEXTFSCSRV_CERR_LOSSCLK_MSK     ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_LOSSCLK_POS ) )
#define RBA_IOEXTFSCSRV_CERR_SPI_MSK         ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_SPI_POS     ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG10_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG10_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG11_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG11_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG20_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG20_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG21_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG21_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG30_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG30_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DIAG31_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DIAG31_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_DRVEN_MSK       ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_DRVEN_POS   ) )
#define RBA_IOEXTFSCSRV_CERR_CHKSUM_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_CHKSUM_POS  ) )
#define RBA_IOEXTFSCSRV_CERR_CODE_MSK        ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_CODE_POS    ) )
#define RBA_IOEXTFSCSRV_CERR_REGMON_MSK      ( (uint16)( 1uL << RBA_IOEXTFSCSRV_CERR_REGMON_POS  ) )

#define RBA_IOEXTFSCSRV_CERR_UV_MSK          ( RBA_IOEXTFSCSRV_CERR_UVCCP_MSK    | RBA_IOEXTFSCSRV_CERR_UVCC5_MSK     | RBA_IOEXTFSCSRV_CERR_UVBOOST_MSK)
#define RBA_IOEXTFSCSRV_CERR_DIAG_MSK        ( RBA_IOEXTFSCSRV_CERR_DIAG10_MSK   | RBA_IOEXTFSCSRV_CERR_DIAG11_MSK    | RBA_IOEXTFSCSRV_CERR_DIAG20_MSK    | RBA_IOEXTFSCSRV_CERR_DIAG21_MSK | RBA_IOEXTFSCSRV_CERR_DIAG30_MSK    | RBA_IOEXTFSCSRV_CERR_DIAG31_MSK )

/**
 ***************************************************************************************************
 *  \brief
 ***************************************************************************************************
 */
/*  internal use defines for the all ..Error routines */
#define RBA_IOEXTFSCSRV_SPI_ERROR_OK           0x0000u
#define RBA_IOEXTFSCSRV_SPI_ERROR_WORD         0x0001u
#define RBA_IOEXTFSCSRV_SPI_ERROR_FRAME        0x0002u
#define RBA_IOEXTFSCSRV_SPI_ERROR_CHKSYS       0x0004u
#define RBA_IOEXTFSCSRV_SPI_ERROR_MSK         ( RBA_IOEXTFSCSRV_SPI_ERROR_WORD | RBA_IOEXTFSCSRV_SPI_ERROR_FRAME | RBA_IOEXTFSCSRV_SPI_ERROR_CHKSYS)

/*  external used defines (based on the internal defines) */
/*  for error rba_IoExtFscSrv_GetMethodError              */
#define RBA_IOEXTFSCSRV_METHOD_ERROR_OK        RBA_IOEXTFSCSRV_SPI_ERROR_OK
#define RBA_IOEXTFSCSRV_METHOD_ERROR_WORD      RBA_IOEXTFSCSRV_SPI_ERROR_WORD
#define RBA_IOEXTFSCSRV_METHOD_ERROR_FRAME     RBA_IOEXTFSCSRV_SPI_ERROR_FRAME
#define RBA_IOEXTFSCSRV_METHOD_ERROR_CHKSYS    RBA_IOEXTFSCSRV_SPI_ERROR_CHKSYS
#define RBA_IOEXTFSCSRV_METHOD_ERROR_MSK       RBA_IOEXTFSCSRV_SPI_ERROR_MSK

/*  external used defines (based on the internal defines) */
/*  for error rba_IoExtFscSrv_WRStartRegError             */
#define RBA_IOEXTFSCSRV_STARTREG_ERROR_OK      RBA_IOEXTFSCSRV_SPI_ERROR_OK
#define RBA_IOEXTFSCSRV_STARTREG_ERROR_WORD    RBA_IOEXTFSCSRV_SPI_ERROR_WORD
#define RBA_IOEXTFSCSRV_STARTREG_ERROR_FRAME   RBA_IOEXTFSCSRV_SPI_ERROR_FRAME
#define RBA_IOEXTFSCSRV_STARTREG_ERROR_CHKSYS  RBA_IOEXTFSCSRV_SPI_ERROR_CHKSYS
#define RBA_IOEXTFSCSRV_STARTREG_ERROR_MSK     RBA_IOEXTFSCSRV_SPI_ERROR_MSK

/**
 **********************************************************************************************************************
 * \brief   Register Adresses  (used by all configsets and devices)
 *
 *          only for temporarely use until we found a hw undependent solution
 *
 ***************************************************************************************************
 */
 /* user by DCDC and QCV - same for both device types */
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ0_CH1     0x105u
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ1_CH1     0x106u
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ0_CH2     0x125u
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ1_CH2     0x126u
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ0_CH3     0x145u
#define RBA_IOEXTFSCSRV_REGADDR_STATUS_REG_SEQ1_CH3     0x146u

 /* used by QCV  - same for both device types */
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ0_CH1       0x101u
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ1_CH1       0x102u
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ0_CH2       0x121u
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ1_CH2       0x122u
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ0_CH3       0x141u
#define RBA_IOEXTFSCSRV_REGADDR_CTRL_REG_SEQ1_CH3       0x142u

/**
 **********************************************************************************************************************
 * \brief   Extern declarations - public functions
 **********************************************************************************************************************
 */
#ifdef RBA_IOEXTFSCSRV_ACTIVE

/* -------------------------------------------------------------------------------------- */
// init processes
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern void           rba_IoExtFscSrv_Init       (const rba_IoExtFscSrv_ConfigType * idxPB_cpu32);
/* Init check for monitoring */
extern Std_ReturnType rba_IoExtFscSrv_MoInitCheck(const rba_IoExtFscSrv_ConfigType * idxPB_cpcu8);
extern void           rba_IoExtFscSrv_ProcIni1   (void);
extern void           rba_IoExtFscSrv_ProcIni2   (void);
extern void           rba_IoExtFscSrv_ProcIniEnd1(void);
extern void           rba_IoExtFscSrv_ProcIniEnd2(void);
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// scheduled process
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern void           rba_IoExtFscSrv_Proc       (void);
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface to the version information of this module or device
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern void           rba_IoExtFscSrv_GetVersionInfo           ( Std_VersionInfoType  *VersionInfo_pst);
extern Std_ReturnType rba_IoExtFscSrv_GetSWVersionInfo         ( sint32               *SWVersionInfo_ps32);
extern Std_ReturnType rba_IoExtFscSrv_GetHWVersionInfo         ( uint16                xDev_u16,
                                                                 sint32               *HWVersionInfo_ps32
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface to the get errors
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern Std_ReturnType rba_IoExtFscSrv_GetDiagInfo              ( rba_IoExtFscSrv_DiagId_ten  xDiagId_en,
                                                                 uint32                    * xDiagInfo_pu32
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface library
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern uint8          rba_IoExtFscSrv_MilliAmpere2Dac8Val      ( sint32 milliAmpere_s32,
                                                                 uint16 milliOhm_u16,
                                                                 uint16 milliGain_u16
                                                               );
extern sint32         rba_IoExtFscSrv_Dac8Val2MilliAmpere      ( uint8  Dac8Val_u8,
                                                                 uint16 milliOhm_u16,
                                                                 uint16 milliGain_u16
                                                               );
extern uint8          rba_IoExtFscSrv_MilliAmpereBoost2Dac4Val ( sint32 milliAmpere_s32,
                                                                 uint16 milliOhm_u16
                                                               );
extern sint32         rba_IoExtFscSrv_Dac4Val2MilliAmpereBoost ( uint8  Dac4Val_u8,
                                                                 uint16 milliOhm_u16
                                                               );
extern sint32         rba_IoExtFscSrv_TimerVal2NanoSeconds     ( uint16 timerval_u16,
                                                                 uint8  prescaler_u8
                                                               );
extern uint16         rba_IoExtFscSrv_NanoSeconds2TimerVal     ( sint32 ns_s32,
                                                                 uint8  prescaler_u8
                                                               );
extern uint16         rba_IoExtFscSrv_MilliVoltBoost2Dac8Val   ( sint32 milliVolt_s32);
extern sint32         rba_IoExtFscSrv_Dac8Val2MilliVoltBoost   ( uint8  Dac8Val_u8);

#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface method
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern Std_ReturnType rba_IoExtFscSrv_ActvMethod               ( rba_IoExtFscSrv_MethodId_ten   idxMethod_en,
                                                                 uint16                         idxDram_u16,
                                                                 void                  (* const xCallback_pfct)(void)
                                                               );
extern Std_ReturnType rba_IoExtFscSrv_GetMethodError           ( rba_IoExtFscSrv_MethodId_ten   idxMethod_en,
                                                                 uint32*                        xError_pu32
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface drive enable status
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern Std_ReturnType rba_IoExtFscSrv_RDDrven                  ( uint16    xDev_u16,
                                                                 sint32*   datUserBuf_ps32,
                                                                 void   (* const xCallback_pfct)(void)
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface bitaccess to start register
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern Std_ReturnType rba_IoExtFscSrv_WRStartReg               ( uint16    xDev_u16,
                                                                 uint16    xCha_u16,
                                                                 uint16    xValue_u16,
                                                                 uint16    xMask_u16,
                                                                 void   (* const xCallback_pfct)(void)
                                                               );
extern Std_ReturnType rba_IoExtFscSrv_WRStartRegError          ( uint16    xDev_u16,
                                                                 uint16    xCha_u16,
                                                                 uint32*   xError_pu32
                                                               );
extern Std_ReturnType rba_IoExtFscSrv_RDStartReg               ( uint16    xDev_u16,
                                                                 uint16    xCha_u16,
                                                                 uint16 *  xDestPtr_pu16
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"

/* -------------------------------------------------------------------------------------- */
// Interface peripheral monitoring - keep alive
#ifdef RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE
#define  RBA_IOEXTFSCSRV_START_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
extern Std_ReturnType rba_IoExtFscSrv_CheckPmErrorIni          ( uint32    xDev_u32,
                                                                 boolean * xErrState_pb
                                                               );
extern Std_ReturnType rba_IoExtFscSrv_CheckPmErrorRun          ( uint32    xDev_u32,
                                                                 boolean * xErrState_pb
                                                               );
#define  RBA_IOEXTFSCSRV_STOP_SEC_CODE
#include "rba_IoExtFscSrv_MemMap.h"
/* #ifdef RBA_IOEXTFSCSRV_CFG_PERIMON_ENABLE */
#endif

/* #ifdef RBA_IOEXTFSCSRV_ACTIVE */
#endif

/* #ifndef RBA_IOEXTFSCSRV_H */
#endif
