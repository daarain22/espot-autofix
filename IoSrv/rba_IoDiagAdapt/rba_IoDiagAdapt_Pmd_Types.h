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

/*
**********************************************************************************************************************
*! \rba_comp rba_IoDiagAdapt
*! @{
**********************************************************************************************************************
*/
#ifndef RBA_IODIAGADAPT_PMD_TYPES_H
#define RBA_IODIAGADAPT_PMD_TYPES_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

/* include for rba_IoDiagPs_DeviceInterface_tst */
#include "rba_IoDiagPs.h"
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
/***************************************************************************************************
 * provide Bitposition macros for interfaces in Dio, PwmOut
 * Dio_GetErrorInfo / PwmOut_GetErrorInfo
 *
 *                                                              Frequency drift
 *                                                              | SPI error
 *                                                              | | COM error
 *                                                              | | | open load
 *                                                              | | | | overload
 *                updated since last call                       | | | | | short to battery
 *                | testimpulse since last call                 | | | | | or overtemperature
 *                | | testimpulse running                       | | | | | | overtemperature
 *                | | | testimpulse requested                   | | | | | | | short to ground
 *                | | | | central error flag                    | | | | | | | | short to batt
 *                | | | | | central overtemp. flag              | | | | | | | | |
 *                | | | | | |                                   | | | | | | | | |
 *                | | | | | | diag running(for tst verify)      | | | | | | | | |
 *                | | | | | | | diag requested (for tst verify) | | | | | | | | |
 *                | | | | | | | |                               | | | | | | | | |
 *                | | | | | | | |       TestedFlags             | | | | | | | | |
 *                | | | | | | | |       FD                      | | | | | | | | |
 *                | | | | | | | |       | OL                    | | | | | | | | |
 *                | | | | | | | |       | | OT                  | | | | | | | | |
 *                | | | | | | | |       | | | SCG               | | | | | | | | |
 *                | | | | | | | |       | | | | SCB             | | | | | | | | |
 *                | | | | | | | |       | | | | |               | | | | | | | | |
 *                V V V V V V V V       V V V V V               V V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * staReturn_u32 |N| | | | | | | |0|0|0| | | | | |0|0|0|0|0|0|0| | | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....                         ..8 7 6 5 4 3 2 1 0
 *
 * =================================================================================================
*/
/* powerstage errors */
#define PMD_GEI_ERR_SCB_MSK      RBA_IODIAGADAPT_GEI_ERR_SCB_MSK
#define PMD_GEI_ERR_SCG_MSK      RBA_IODIAGADAPT_GEI_ERR_SCG_MSK
#define PMD_GEI_ERR_OT_MSK       RBA_IODIAGADAPT_GEI_ERR_OT_MSK
#define PMD_GEI_ERR_SCBOT_MSK    RBA_IODIAGADAPT_GEI_ERR_SCBOT_MSK
#define PMD_GEI_ERR_OV_MSK       RBA_IODIAGADAPT_GEI_ERR_OV_MSK
#define PMD_GEI_ERR_OL_MSK       RBA_IODIAGADAPT_GEI_ERR_OL_MSK
#define PMD_GEI_ERR_FD_MSK       RBA_IODIAGADAPT_GEI_ERR_FD_MSK
#define PMD_GEI_ERR_MSK          (PMD_GEI_ERR_SCB_MSK   |  \
                                  PMD_GEI_ERR_SCG_MSK   |  \
                                  PMD_GEI_ERR_OT_MSK    |  \
                                  PMD_GEI_ERR_SCBOT_MSK |  \
                                  PMD_GEI_ERR_OV_MSK    |  \
                                  PMD_GEI_ERR_OL_MSK    |  \
                                  PMD_GEI_ERR_FD_MSK    )

/* protokoll errors */
#define PMD_GEI_ERR_COM_MSK      RBA_IODIAGADAPT_GEI_ERR_COM_MSK
#define PMD_GEI_ERR_SPI_MSK      RBA_IODIAGADAPT_GEI_ERR_SPI_MSK

/* tested flags */
#define PMD_GEI_TF_SCB_MSK       RBA_IODIAGADAPT_GEI_TF_SCB_MSK
#define PMD_GEI_TF_SCG_MSK       RBA_IODIAGADAPT_GEI_TF_SCG_MSK
#define PMD_GEI_TF_OT_MSK        RBA_IODIAGADAPT_GEI_TF_OT_MSK
#define PMD_GEI_TF_OL_MSK        RBA_IODIAGADAPT_GEI_TF_OL_MSK
#define PMD_GEI_TF_FD_MSK        RBA_IODIAGADAPT_GEI_TF_FD_MSK
#define PMD_GEI_TF_MSK           (PMD_GEI_TF_SCB_MSK | \
                                  PMD_GEI_TF_SCG_MSK | \
                                  PMD_GEI_TF_OT_MSK  | \
                                  PMD_GEI_TF_OL_MSK  | \
                                  PMD_GEI_TF_FD_MSK  )
/* general info bits */
#define PMD_GEI_INFO_CO_MSK      RBA_IODIAGADAPT_GEI_INFO_CO_MSK
#define PMD_GEI_INFO_CE_MSK      RBA_IODIAGADAPT_GEI_INFO_CE_MSK

/* testimpulse status */
#define PMD_GEI_TST_DRQ_MSK      RBA_IODIAGADAPT_GEI_TST_DRQ_MSK
#define PMD_GEI_TST_DRU_MSK      RBA_IODIAGADAPT_GEI_TST_DRU_MSK
#define PMD_GEI_TST_TRQ_MSK      RBA_IODIAGADAPT_GEI_TST_TRQ_MSK
#define PMD_GEI_TST_TRU_MSK      RBA_IODIAGADAPT_GEI_TST_TRU_MSK
#define PMD_GEI_TST_FIN_MSK      RBA_IODIAGADAPT_GEI_TST_FIN_MSK
#define PMD_GEI_TST_RUN_MSK      (PMD_GEI_TST_DRQ_MSK | \
                                  PMD_GEI_TST_DRU_MSK | \
                                  PMD_GEI_TST_TRQ_MSK | \
                                  PMD_GEI_TST_TRU_MSK)

#define PMD_GEI_NEW_MSK          RBA_IODIAGADAPT_GEI_NEW_MSK


/**
 ***************************************************************************************************
 * Pmd_GetErr -

 +--------------------------------updated since last call (content of return value changed since last call)
 | +------------------------------testimpulse finished
 | | +----------------------------testimpulse running
 | | | +--------------------------testimpulse requested
 | | | | +------------------------Testedflag OL
 | | | | | +----------------------Testedflag OT
 | | | | | | +--------------------Testedflag SCG
 | | | | | | | +------------------Testedflag SCB
 | | | | | | | | +----------------Error      SPI error
 | | | | | | | | | +--------------Error      COM error
 | | | | | | | | | | +------------Error      short to ground
 | | | | | | | | | | | +----------Error      open load
 | | | | | | | | | | | | +--------Error      open load    / overtemperature
 | | | | | | | | | | | | | +------Error      short to bat / overtemperature
 | | | | | | | | | | | | | | +----Error      short to bat / overtemperature / overload
 | | | | | | | | | | | | | | | +--Error      short to bat
 V V V V V V V V V V V V V V V V
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
| | | | | | | | | | | | | | | | | Returnvalue of Interface
+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 */
/* powerstage errors */
#define PMD_GE_ERR_SCB_MSK        0x0001u
#define PMD_GE_ERR_SCB_OT_OV_MSK  0x0002u
#define PMD_GE_ERR_SCB_OT_MSK     0x0004u
#define PMD_GE_ERR_OL_OT_MSK      0x0008u
#define PMD_GE_ERR_OL_MSK         0x0010u
#define PMD_GE_ERR_SCG_MSK        0x0020u

#define PMD_GE_ERR_MSK            (PMD_GE_ERR_SCB_MSK       |  \
                                   PMD_GE_ERR_SCB_OT_OV_MSK |  \
                                   PMD_GE_ERR_SCB_OT_MSK    |  \
                                   PMD_GE_ERR_OL_OT_MSK     |  \
                                   PMD_GE_ERR_OL_MSK        |  \
                                   PMD_GE_ERR_SCG_MSK       )

/* protokoll errors */
#define PMD_GE_ERR_COM_MSK        0x0040u
#define PMD_GE_ERR_SPI_MSK        0x0080u

/* tested flags */
#define PMD_GE_TF_SCB_MSK         0x0100u
#define PMD_GE_TF_SCG_MSK         0x0200u
#define PMD_GE_TF_OT_MSK          0x0400u
#define PMD_GE_TF_OL_MSK          0x0800u
#define PMD_GE_TF_MSK             (PMD_GE_TF_SCB_MSK | \
                                   PMD_GE_TF_SCG_MSK | \
                                   PMD_GE_TF_OL_MSK  | \
                                   PMD_GE_TF_OT_MSK  )

/* general info bits - never used in actual versions */
#define PMD_GE_INFO_CO_MSK        0x0000u
#define PMD_GE_INFO_CE_MSK        0x0000u

/* testimpulse status */
#define PMD_GE_TST_TRQ_MSK        0x1000u
#define PMD_GE_TST_TRU_MSK        0x2000u
#define PMD_GE_TST_FIN_MSK        0x4000u
#define PMD_GE_TST_RUN_MSK        (PMD_GE_TST_TRU_MSK |  \
                                   PMD_GE_TST_TRQ_MSK)

#define PMD_GE_NEW_MSK            0x8000u


/* Legacy defines for PMD h-bridge functionality */
#ifndef PMD_HBRIDGE_COM_ERROR
# define PMD_HBRIDGE_COM_ERROR        0x100u           /* control-byte was wrong */
#endif
#ifndef PMD_HBRIDGE_TIMEOUT_ERROR
# define PMD_HBRIDGE_TIMEOUT_ERROR    0x200u           /* sequence not received till now */
#endif
#ifndef PMD_HBRIDGE_IDENT_ERROR
# define PMD_HBRIDGE_IDENT_ERROR      0x400u           /* wrong ident read during INIT */
#endif



#endif /* RBA_IODIAGADAPT_PMD_TYPES_H */


/*
*! @}
*/
