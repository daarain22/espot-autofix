/*<BASDKey>
 ***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:SchM_Spi$
 * $Variant___:13.05.00_COMMON$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/


//-----------------------------------------------------------------------------
//! \file SchM_Spi.h
//! \brief Schedule manager interface to be used by the SPI driver
//!
//! \par Module Description
//! Schedule manager for SPI description
//-----------------------------------------------------------------------------


#ifndef SCHM_SPI_H
#define SCHM_SPI_H

#include "rba_BswSrv.h"

//- Macro Definitions ---------------------------------------------------------

//! \brief Enter the SPI driver exclusive area.
//!
//! The implementation of this macro has to ensure that no other
//! Spi component code is executed while the code between
//! SchM_Enter_Spi_Driver() and SchM_Exit_Spi_Driver() is executed.
//! The worst case execution time of the code between
//! SchM_Enter_Spi_Driver() and SchM_Exit_Spi_Driver() is lower
//! than the interrupt execution time of the Spi component.
#define SchM_Enter_Spi_Driver()     rba_BswSrv_GetLockCommon()


//! \brief Exit the SPI driver exclusive area.
//!
//! For more information see SchM_Enter_Spi_Driver().
#define SchM_Exit_Spi_Driver()      rba_BswSrv_ReleaseLockCommon()


#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:
 * 
 * 13.05.00_COMMON; 0     03.06.2013 PBR4KOR
 *   Git Synchronization of the May 2013 delivery
 * 
 * $
 ***********************************************************************************************************************
</BASDKey>*/
