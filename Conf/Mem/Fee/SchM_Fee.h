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
 * $Namespace_:\Deliveries\DGS_MDG1$
 * $Class_____:H$
 * $Name______:SchM_Fee$
 * $Variant___:13.11.00_COMMON$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _SCHM_FEE_H
#define _SCHM_FEE_H

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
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
 * Defines/Macros
 ***************************************************************************************************
 */
/* To be defined by the integrator
 * *******************************
 * Hint: Necessary from the Fee point of view:
 * disable the interrupts on any core in order to ensure
 * a correct order queue handling. */
#define SchM_Enter_Fee()    RBA_BSWSRV_GET_LOCK_COMMON()

/* To be defined by the integrator
 * *******************************
 * Hint: Necessary from the Fee point of view:
 * enable the interrupts on any core in order to ensure
 * a correct order queue handling. */
#define SchM_Exit_Fee()     RBA_BSWSRV_RELEASE_LOCK_COMMON()

/* _SCHM_FEE_H */
#endif
