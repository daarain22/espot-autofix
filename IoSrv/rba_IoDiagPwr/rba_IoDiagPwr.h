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

#ifndef RBA_IODIAGPWR_H
#define RBA_IODIAGPWR_H

/*
 **********************************************************************************************************************
 * AUTOSAR Defines
 **********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGPWR_VENDOR_ID      6
#define RBA_IODIAGPWR_MODULE_ID      254
#define RBA_IODIAGPWR_INSTANCE_ID    68

/* AUTOSAR versions */
#define RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGPWR_AR_RELEASE_REVISION_VERSION  2


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || \
    (DEM_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || \
    (DEM_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoDiagPwr_Types.h"

#include "rba_IoDiagPwr_Cfg.h"
#include "rba_IoDiagPwr_PBcfg.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/** Signal types used in API functions */
#define RBA_IODIAGPWR_SIGTYPE_MRLY    0  /**< Mrly signal type */
#define RBA_IODIAGPWR_SIGTYPE_VLTSPLY 1  /**< Vltsply signal type */

/***************************************************************************************************
 * provide Bitpos for error info interfaces of devices
 * rba_IoDiagPwr_DeviceInterfaceMrly_tst -> GetErrorInfo_cfp
 *
 *
 *                updated since last call (new information)
 *                |
 *                | test pulse since last call (test pulse finished)
 *                | | test pulse running
 *                | | | test pulse requested
 *                | | | |
 *                | | | |
 *                | | | |
 *                | | | |             INFO central chip error flag
 *                | | | |             | INFO central chip overtemp. flag
 *                | | | |             | |
 *                | | | |             | |
 *                | | | |             | |       COM error
 *                | | | |             | |       |
 *                | | | |             | |       |         OL tested flag
 *                | | | |             | |       |         |
 *                | | | |             | |       |         |   SCG tested flag
 *                | | | |             | |       |         |   | SCB tested flag
 *                | | | |             | |       |         |   | |
 *                | | | |             | |       |         |   | |
 *                | | | |             | |       |         |   | |         OL error (open load)
 *                | | | |             | |       |         |   | |         |
 *                | | | |             | |       |         |   | |         |   SCG error (short circuit to ground)
 *                | | | |             | |       |         |   | |         |   | SCB error (short circuit to battery)
 *                | | | |             | |       |         |   | |         |   | |
 *                V V V V             V V       V         V   V V         V   V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | | | | |0|0|0|0|0|0| | |0|0|0| |0|0|0|0| |0| | |0|0|0|0| |0| | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31...           23              15          ...8 7 6 5 4 3 2 1 0
 *
 *
 * =================================================================================================
*/

/***************************************************************************************************
 * provide Bitpos for error info interfaces of devices
 * rba_IoDiagPwr_DeviceInterfaceVltSply_tst -> GetErrorInfo_cfp
 *
 *
 *                updated since last call (new information)
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |
 *                |                   INFO central chip error flag
 *                |                   | INFO central chip overtemp. flag
 *                |                   | |
 *                |                   | |
 *                |                   | |       COM error
 *                |                   | |       |
 *                |                   | |       |         UV tested flag
 *                |                   | |       |         | OT tested flag
 *                |                   | |       |         | | SCG tested flag
 *                |                   | |       |         | | | OV tested flag
 *                |                   | |       |         | | | |
 *                |                   | |       |         | | | |
 *                |                   | |       |         | | | |         UV error (under voltage)
 *                |                   | |       |         | | | |         | OT error (over temperature)
 *                |                   | |       |         | | | |         | | SCG error (short circuit to ground)
 *                |                   | |       |         | | | |         | | | OV error (over voltage)
 *                |                   | |       |         | | | |         | | | |
 *                V                   V V       V         V V V V         V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * uint32        | |0|0|0|0|0|0|0|0|0| | |0|0|0| |0|0|0|0| | | | |0|0|0|0| | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31...           23              15          ...8 7 6 5 4 3 2 1 0
 *
 *
 * =================================================================================================
*/

/* powerstage errors */
#define RBA_IODIAGPWR_RB_ERR_SCB_MSK      0x00000001uL
#define RBA_IODIAGPWR_RB_ERR_OV_MSK       0x00000001uL
#define RBA_IODIAGPWR_RB_ERR_SCG_MSK      0x00000002uL
#define RBA_IODIAGPWR_RB_ERR_OT_MSK       0x00000004uL
#define RBA_IODIAGPWR_RB_ERR_OL_MSK       0x00000008uL
#define RBA_IODIAGPWR_RB_ERR_UV_MSK       0x00000008uL
#define RBA_IODIAGPWR_RB_ERR_MRLY_MSK     ( RBA_IODIAGPWR_RB_ERR_SCB_MSK   |  \
                                            RBA_IODIAGPWR_RB_ERR_SCG_MSK   |  \
                                            RBA_IODIAGPWR_RB_ERR_OT_MSK    |  \
                                            RBA_IODIAGPWR_RB_ERR_OL_MSK    )
#define RBA_IODIAGPWR_RB_ERR_VLTSPLY_MSK  ( RBA_IODIAGPWR_RB_ERR_OV_MSK   |  \
                                            RBA_IODIAGPWR_RB_ERR_SCG_MSK   |  \
                                            RBA_IODIAGPWR_RB_ERR_OT_MSK    |  \
                                            RBA_IODIAGPWR_RB_ERR_UV_MSK    )

/* tested flags */
#define RBA_IODIAGPWR_RB_TF_SCB_MSK       0x00000100uL
#define RBA_IODIAGPWR_RB_TF_OV_MSK        0x00000100uL
#define RBA_IODIAGPWR_RB_TF_SCG_MSK       0x00000200uL
#define RBA_IODIAGPWR_RB_TF_OT_MSK        0x00000400uL
#define RBA_IODIAGPWR_RB_TF_OL_MSK        0x00000800uL
#define RBA_IODIAGPWR_RB_TF_UV_MSK        0x00000800uL
#define RBA_IODIAGPWR_RB_TF_MRLY_MSK      ( RBA_IODIAGPWR_RB_TF_SCB_MSK | \
                                            RBA_IODIAGPWR_RB_TF_SCG_MSK | \
                                            RBA_IODIAGPWR_RB_TF_OT_MSK  | \
                                            RBA_IODIAGPWR_RB_TF_OL_MSK  )
#define RBA_IODIAGPWR_RB_TF_VLTSPLY_MSK   ( RBA_IODIAGPWR_RB_TF_OV_MSK | \
                                            RBA_IODIAGPWR_RB_TF_SCG_MSK | \
                                            RBA_IODIAGPWR_RB_TF_OT_MSK  | \
                                            RBA_IODIAGPWR_RB_TF_UV_MSK  )

/* protokoll errors */
#define RBA_IODIAGPWR_RB_COM_MSK          0x00010000uL

/* general info bits */
#define RBA_IODIAGPWR_RB_INFO_CO_MSK      0x00100000uL
#define RBA_IODIAGPWR_RB_INFO_CE_MSK      0x00200000uL

/* status flags */
#define RBA_IODIAGPWR_RB_TST_TRQ_MSK      0x10000000uL
#define RBA_IODIAGPWR_RB_TST_TRU_MSK      0x20000000uL
#define RBA_IODIAGPWR_RB_TST_FIN_MSK      0x40000000uL
#define RBA_IODIAGPWR_RB_TST_RUN_MSK      ( RBA_IODIAGPWR_RB_TST_TRQ_MSK | \
                                            RBA_IODIAGPWR_RB_TST_TRU_MSK )
#define RBA_IODIAGPWR_RB_NEW_MSK          0x80000000uL

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/


/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE_SLOW
#include RBA_IODIAGPWR_MEMMAP_H
extern FUNC(void, RBA_IODIAGPWR_CODE_SLOW) rba_IoDiagPwr_Init(
        CONSTP2CONST(rba_IoDiagPwr_ConfigType, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) idConfigSet_cpcu8 );

#if (RBA_IODIAGPWR_VERSION_INFO_API == STD_ON)
extern FUNC(void, RBA_IODIAGPWR_CODE_SLOW) rba_IoDiagPwr_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) VersionInfo_cpst );
#endif
#define  RBA_IODIAGPWR_STOP_SEC_CODE_SLOW
#include RBA_IODIAGPWR_MEMMAP_H

#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
extern FUNC( void, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_DiagMrlyProc( void );
extern FUNC( void, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_DiagVltSplyProc( void );
extern FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_ExeElecDiag(
        uint16 idSignal_u16,
        uint8 xSigType_u8,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA ) pLstPwrInfo_cpu32
    );

#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */

#endif /* RBA_IODIAGPWR_H */
