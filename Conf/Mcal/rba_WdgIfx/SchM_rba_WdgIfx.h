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
 * $Name______:SchM_rba_WdgIfx$
 * $Variant___:14.03.00_IFX_COMMON$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/


//-----------------------------------------------------------------------------
//! \file SchM_rba_WdgIfx.h
//! \brief Schedule manager interface to be used by the RBA_WDGIFX driver
//!
//! \par Module Description
//! Schedule manager for RBA_WDGIFX description
//-----------------------------------------------------------------------------


#ifndef SCHM_RBA_WDGIFX_H
#define SCHM_RBA_WDGIFX_H

#include "rba_BswSrv.h"

//- Macro Definitions ---------------------------------------------------------

//! \brief Enter the RBA_WDGIFX driver exclusive area.
//!
//! The implementation of this macro has to ensure that no other
//! rba_WdgIfx component code is executed while the code between
//! SchM_Enter_rba_WdgIfx_Driver() and SchM_Exit_rba_WdgIfx_Driver() is executed.
//! The worst case execution time of the code between
//! SchM_Enter_rba_WdgIfx_Driver() and SchM_Exit_rba_WdgIfx_Driver() is lower
//! than the interrupt execution time of the rba_WdgIfx component.
#define SchM_Enter_rba_WdgIfx_Driver()     RBA_BSWSRV_GET_LOCK_COMMON()

#define SchM_Enter_rba_WdgIfx_InterruptLock()     rba_BswSrv_SuspendCoreLocalInt()

//! \brief Exit the RBA_WDGIFX driver exclusive area.
//!
//! For more information see SchM_Enter_rba_WdgIfx_Driver().
#define SchM_Exit_rba_WdgIfx_Driver()      RBA_BSWSRV_RELEASE_LOCK_COMMON()

#define SchM_Exit_rba_WdgIfx_InterruptLock()     rba_BswSrv_ResumeCoreLocalInt()

#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:
 * 
 * 14.03.00_IFX_COMMON; 0     17.03.2014 PBR4KOR
 *   GIT Synchronization:
 *   SHA1 ID: ae83fdb8fdf7a22e339c24fd0933fa6abbc004e6
 *   Tag: BASD_TRANSFER_14.04.00_1
 * 
 * 13.11.00_COMMON; 0     26.11.2013 PBR4KOR
 *   GIT Synchronization:
 *   Tag: BASD_TRANSFER_13.11.00_2
 *   SHA1 Id:  d8b8512618fd76bae32fb38cbf616f5e1114d6e2
 * 
 * 13.05.00_COMMON; 0     04.06.2013 PBR4KOR
 *   Git Synchronization of the May 2013 delivery
 * 
 * $
 ***********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:SchM_rba_WdgIfx$
**********************************************************************************************************************
</BASDKey>*/
