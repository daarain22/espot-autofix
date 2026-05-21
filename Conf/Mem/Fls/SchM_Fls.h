/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:H$
 * $Name______:SchM_Fls$
 * $Variant___:AR40.0.4.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _SCHM_FLS_H
#define _SCHM_FLS_H

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* TODO: include if available */
//#include "SchM_Default.h
#include "rba_BswSrv.h"

/*
 ***************************************************************************************************
 * Type definition and enums
 ***************************************************************************************************
 */
/* To be defined by the integrator */
/* All interrupts should be locked */
#define SchM_Enter_Fls()    rba_BswSrv_GetLockCommon()

/* To be defined by the integrator */
/* All interrupts should be unlocked */
#define SchM_Exit_Fls()     rba_BswSrv_ReleaseLockCommon()


/* _SCHM_FLS_H */
#endif

