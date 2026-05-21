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

//-------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTCY327_MEM_H
#define RBA_IOEXTCY327_MEM_H

//-------------------------------------------------------------------------------------------------------------------
// Includes
//-------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"

#if ( RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON )
#if ( RBA_IOEXTCY327_CFG_MEM_API == STD_ON )

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

extern Std_ReturnType rba_IoExtCy327_MemRd ( uint8  *memGetData_pau8 );

extern Std_ReturnType rba_IoExtCy327_MemWr (const uint8  *memSetData_pau8 );

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H


#endif/**End of --MEM map header **/
#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MEM_API == STD_ON) **/
#endif/**End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/

//! @}



