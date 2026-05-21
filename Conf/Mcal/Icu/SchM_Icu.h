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
 * $Namespace_:\Comp\Icu$
 * $Class_____:H$
 * $Name______:SchM_Icu$
 * $Variant___:AR40.0.7.0$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/


//-----------------------------------------------------------------------------
//! \file SchM_Pwm.h
//! \brief Pwm driver schedule manager interface
//!
//! \par Module Description
//! The ICU driver provides functions for initialization and control of the
//! microcontroller internal ICU (Pulse Width Modulation) stage. The ICU module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This files provides the ICU related
//! Schedule Manager functionality.
//-----------------------------------------------------------------------------


#ifndef SCHM_ICU_H
#define SCHM_ICU_H


//- Includes ------------------------------------------------------------------

#include "rba_BswSrv.h"


//- Macros --------------------------------------------------------------------


//! \brief Enter the Icu driver exclusive area.
#define SchM_Enter_Icu_Driver()     rba_BswSrv_GetLockCommon()

//! \brief Exit the Icu driver exclusive area.
#define SchM_Exit_Icu_Driver()      rba_BswSrv_ReleaseLockCommon()



#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:
 * 
 * AR40.0.7.0; 0     14.05.2013 INTECKEN
 *   first usage of spinlocks,
 *   removed header include check
 * 
 * $
 ***********************************************************************************************************************
</BASDKey>*/
