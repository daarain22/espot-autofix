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
#ifndef RBA_IODIAGADAPT_TYPES_H
#define RBA_IODIAGADAPT_TYPES_H


/*
**********************************************************************************************************************
* AUTOSAR Defines
**********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGADAPT_VENDOR_ID    6
#define RBA_IODIAGADAPT_MODULE_ID    254
#define RBA_IODIAGADAPT_INSTANCE_ID  64

/* AUTOSAR versions */
#define RBA_IODIAGADAPT_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGADAPT_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGADAPT_AR_RELEASE_REVISION_VERSION  2

/* Software versions */
#define RBA_IODIAGADAPT_SW_MAJOR_VERSION  6
#define RBA_IODIAGADAPT_SW_MINOR_VERSION  14
#define RBA_IODIAGADAPT_SW_PATCH_VERSION  0


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
        (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


/*
**********************************************************************************************************************
* Defines/Macros
**********************************************************************************************************************
*/
#define RBA_IODIAGADAPT_MEMMAP_H "rba_IoDiagAdapt_MemMap.h"


/***************************************************************************************************
 * provide general Bitposition macros for several interfaces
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
#define RBA_IODIAGADAPT_GEI_ERR_SCB_MSK      0x00000001uL
#define RBA_IODIAGADAPT_GEI_ERR_SCG_MSK      0x00000002uL
#define RBA_IODIAGADAPT_GEI_ERR_OT_MSK       0x00000004uL
#define RBA_IODIAGADAPT_GEI_ERR_SCBOT_MSK    0x00000008uL
#define RBA_IODIAGADAPT_GEI_ERR_OV_MSK       0x00000010uL
#define RBA_IODIAGADAPT_GEI_ERR_OL_MSK       0x00000020uL
#define RBA_IODIAGADAPT_GEI_ERR_FD_MSK       0x00000100uL
#define RBA_IODIAGADAPT_GEI_ERR_MSK          (RBA_IODIAGADAPT_GEI_ERR_SCB_MSK   |  \
                                              RBA_IODIAGADAPT_GEI_ERR_SCG_MSK   |  \
                                              RBA_IODIAGADAPT_GEI_ERR_OT_MSK    |  \
                                              RBA_IODIAGADAPT_GEI_ERR_SCBOT_MSK |  \
                                              RBA_IODIAGADAPT_GEI_ERR_OV_MSK    |  \
                                              RBA_IODIAGADAPT_GEI_ERR_OL_MSK    |  \
                                              RBA_IODIAGADAPT_GEI_ERR_FD_MSK    )

/* protokoll errors */
#define RBA_IODIAGADAPT_GEI_ERR_COM_MSK      0x00000040uL
#define RBA_IODIAGADAPT_GEI_ERR_SPI_MSK      0x00000080uL

/* tested flags */
#define RBA_IODIAGADAPT_GEI_TF_SCB_MSK       0x00010000uL
#define RBA_IODIAGADAPT_GEI_TF_SCG_MSK       0x00020000uL
#define RBA_IODIAGADAPT_GEI_TF_OT_MSK        0x00040000uL
#define RBA_IODIAGADAPT_GEI_TF_OL_MSK        0x00080000uL
#define RBA_IODIAGADAPT_GEI_TF_FD_MSK        0x00100000uL
#define RBA_IODIAGADAPT_GEI_TF_MSK           (RBA_IODIAGADAPT_GEI_TF_SCB_MSK | \
                                              RBA_IODIAGADAPT_GEI_TF_SCG_MSK | \
                                              RBA_IODIAGADAPT_GEI_TF_OT_MSK  | \
                                              RBA_IODIAGADAPT_GEI_TF_OL_MSK  | \
                                              RBA_IODIAGADAPT_GEI_TF_FD_MSK  )
/* general info bits */
#define RBA_IODIAGADAPT_GEI_INFO_CO_MSK      0x04000000uL
#define RBA_IODIAGADAPT_GEI_INFO_CE_MSK      0x08000000uL

/* testimpulse status */
#define RBA_IODIAGADAPT_GEI_TST_DRQ_MSK      0x01000000uL
#define RBA_IODIAGADAPT_GEI_TST_DRU_MSK      0x02000000uL
#define RBA_IODIAGADAPT_GEI_TST_TRQ_MSK      0x10000000uL
#define RBA_IODIAGADAPT_GEI_TST_TRU_MSK      0x20000000uL
#define RBA_IODIAGADAPT_GEI_TST_FIN_MSK      0x40000000uL
#define RBA_IODIAGADAPT_GEI_TST_RUN_MSK      (RBA_IODIAGADAPT_GEI_TST_DRQ_MSK | \
                                              RBA_IODIAGADAPT_GEI_TST_DRU_MSK | \
                                              RBA_IODIAGADAPT_GEI_TST_TRQ_MSK | \
                                              RBA_IODIAGADAPT_GEI_TST_TRU_MSK)

#define RBA_IODIAGADAPT_GEI_NEW_MSK          0x80000000uL


#endif /* RBA_IODIAGADAPT_TYPES_H */


/*
*! @}
*/
