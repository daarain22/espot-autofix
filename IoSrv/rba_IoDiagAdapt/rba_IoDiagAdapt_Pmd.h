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
#ifndef RBA_IODIAGADAPT_PMD_H
#define RBA_IODIAGADAPT_PMD_H


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Pmd_Types.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

/* include header with integration code */
#include "rba_IoDiagAdapt_dekon.h"
#include "rba_IoDiagAdapt_Cfg.h"

/*
**********************************************************************************************************************
* Function prototypes
**********************************************************************************************************************
*/
/*
 * datatype information:
 * Mx17         C                 Platform Type
 * bit16        unsigned short    uint16
 * bit8         unsigned char     uint8
 * uint         unsigned int      uint32
 */
#define RBA_IODIAGADAPT_START_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H
extern FUNC(uint16, RBA_IODIAGADAPT_CODE) Pmd_GetErr( uint16 idSignal_u16 );
extern FUNC(uint8, RBA_IODIAGADAPT_CODE) Pmd_TstImp( uint16 idSignal_u16 );
extern FUNC(void, RBA_IODIAGADAPT_CODE) Pmd_ClearErr( uint16 idSignal_u16 );
extern FUNC(void, RBA_IODIAGADAPT_CODE) Pmd_ClrErrTrace( void );
#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


#endif /* #define RBA_IODIAGADAPT_PMD_H */


/*
*! @}
*/
