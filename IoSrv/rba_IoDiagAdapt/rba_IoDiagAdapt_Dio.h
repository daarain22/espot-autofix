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
#ifndef RBA_IODIAGADAPT_DIO_H
#define RBA_IODIAGADAPT_DIO_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Dio_Types.h"

#include "rba_IoDiagPs.h"
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION) || \
        (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION) || \
        (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagAdapt_Cfg.h"


/*
**********************************************************************************************************************
* Function prototypes
**********************************************************************************************************************
*/
/*
 * datatype information:
 * Mx17         C                 Platform Type
 * bit32        unsigned long     uint32
 */
#define RBA_IODIAGADAPT_START_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H
extern FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_GetErrorInfo( Dio_Signal_t idSignal_u16 );
extern FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_TstImpFunc( Dio_Signal_t idSignal_u16 );
extern FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_TstImp( Dio_Signal_t idSignal_u16 );
extern FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_GetErrorInfoFunc( Dio_Signal_t idSignal_u16 );
extern FUNC(void, RBA_IODIAGADAPT_CODE) Dio_ClearErr( Dio_Signal_t idSignal_u16 );
#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


#endif /* #define RBA_IODIAGADAPT_DIO_H */

/*
*! @}
*/
