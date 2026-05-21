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
#ifndef RBA_IODIAGADAPT_DIO_TYPES_H
#define RBA_IODIAGADAPT_DIO_TYPES_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Types.h"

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
/* Defines for Dio_GetErrorInfo and Dio_GetErrorInfoFunc return value */
/* powerstage errors */
#define DIO_GEI_ERR_SCB_MSK      RBA_IODIAGADAPT_GEI_ERR_SCB_MSK
#define DIO_GEI_ERR_SCG_MSK      RBA_IODIAGADAPT_GEI_ERR_SCG_MSK
#define DIO_GEI_ERR_OT_MSK       RBA_IODIAGADAPT_GEI_ERR_OT_MSK
#define DIO_GEI_ERR_SCBOT_MSK    RBA_IODIAGADAPT_GEI_ERR_SCBOT_MSK
#define DIO_GEI_ERR_OV_MSK       RBA_IODIAGADAPT_GEI_ERR_OV_MSK
#define DIO_GEI_ERR_OL_MSK       RBA_IODIAGADAPT_GEI_ERR_OL_MSK
#define DIO_GEI_ERR_FD_MSK       RBA_IODIAGADAPT_GEI_ERR_FD_MSK
#define DIO_GEI_ERR_MSK          (DIO_GEI_ERR_SCB_MSK   |  \
                                  DIO_GEI_ERR_SCG_MSK   |  \
                                  DIO_GEI_ERR_OT_MSK    |  \
                                  DIO_GEI_ERR_SCBOT_MSK |  \
                                  DIO_GEI_ERR_OV_MSK    |  \
                                  DIO_GEI_ERR_OL_MSK    |  \
                                  DIO_GEI_ERR_FD_MSK    )

/* protokoll errors  */
#define DIO_GEI_ERR_COM_MSK      RBA_IODIAGADAPT_GEI_ERR_COM_MSK
#define DIO_GEI_ERR_SPI_MSK      RBA_IODIAGADAPT_GEI_ERR_SPI_MSK

/* tested flags  */
#define DIO_GEI_TF_SCB_MSK       RBA_IODIAGADAPT_GEI_TF_SCB_MSK
#define DIO_GEI_TF_SCG_MSK       RBA_IODIAGADAPT_GEI_TF_SCG_MSK
#define DIO_GEI_TF_OT_MSK        RBA_IODIAGADAPT_GEI_TF_OT_MSK
#define DIO_GEI_TF_OL_MSK        RBA_IODIAGADAPT_GEI_TF_OL_MSK
#define DIO_GEI_TF_FD_MSK        RBA_IODIAGADAPT_GEI_TF_FD_MSK
#define DIO_GEI_TF_MSK           (DIO_GEI_TF_SCB_MSK | \
                                  DIO_GEI_TF_SCG_MSK | \
                                  DIO_GEI_TF_OT_MSK  | \
                                  DIO_GEI_TF_OL_MSK  | \
                                  DIO_GEI_TF_FD_MSK  )

/* general info bits */
#define DIO_GEI_INFO_CO_MSK      RBA_IODIAGADAPT_GEI_INFO_CO_MSK
#define DIO_GEI_INFO_CE_MSK      RBA_IODIAGADAPT_GEI_INFO_CE_MSK

/* testimpulse status */
#define DIO_GEI_TST_DRQ_MSK      RBA_IODIAGADAPT_GEI_TST_DRQ_MSK
#define DIO_GEI_TST_DRU_MSK      RBA_IODIAGADAPT_GEI_TST_DRU_MSK
#define DIO_GEI_TST_TRQ_MSK      RBA_IODIAGADAPT_GEI_TST_TRQ_MSK
#define DIO_GEI_TST_TRU_MSK      RBA_IODIAGADAPT_GEI_TST_TRU_MSK
#define DIO_GEI_TST_FIN_MSK      RBA_IODIAGADAPT_GEI_TST_FIN_MSK
#define DIO_GEI_TST_RUN_MSK      (DIO_GEI_TST_DRQ_MSK | \
                                  DIO_GEI_TST_DRU_MSK | \
                                  DIO_GEI_TST_TRQ_MSK | \
                                  DIO_GEI_TST_TRU_MSK)

#define DIO_GEI_NEW_MSK          RBA_IODIAGADAPT_GEI_NEW_MSK


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/
typedef uint16 Dio_Signal_t;


#endif /* RBA_IODIAGADAPT_DIO_TYPES_H */


/*
*! @}
*/
