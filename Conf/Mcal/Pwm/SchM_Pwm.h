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
 * $Namespace_:\Comp\Pwm$
 * $Class_____:H$
 * $Name______:SchM_Pwm$
 * $Variant___:AR40.0.7.0$
 * $Revision__:0$
 ***********************************************************************************************************************
</BASDKey>*/


//-----------------------------------------------------------------------------
//! \file SchM_Pwm.h
//! \brief Pwm driver schedule manager interface
//!
//! \par Module Description
//! The PWM driver provides functions for initialization and control of the
//! microcontroller internal PWM (Pulse Width Modulation) stage. The PWM module
//! generates pulses with variable pulse width. It allows the selection of the
//! duty cycle and the signal period time. This files provides the PWM related
//! Schedule Manager functionality.
//-----------------------------------------------------------------------------


#ifndef SCHM_PWM_H
#define SCHM_PWM_H


//- Includes ------------------------------------------------------------------

#include "rba_BswSrv.h"


//- Macros --------------------------------------------------------------------


//! \brief Enter the Pwm driver exclusive area.
#define SchM_Enter_Pwm_Driver()     rba_BswSrv_GetLockCommon()

//! \brief Exit the Pwm driver exclusive area.
#define SchM_Exit_Pwm_Driver()      rba_BswSrv_ReleaseLockCommon()



#endif

/*<BASDKey>
 ***********************************************************************************************************************
 * $History___:
 * 
 * AR40.0.7.0; 0     14.05.2013 INTECKEN
 *   first usage of spinlocks,
 *   removed header include check
 * 
 * MIG_START; 0     05.10.2011 INTECKEN
 *   prototype, just check and compare version informations
 * 
 * $
 ***********************************************************************************************************************
</BASDKey>*/
