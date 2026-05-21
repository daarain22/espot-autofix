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

#include "rba_IoSigIfAdapt_PwmOut.h"

#define  RBA_IOSIGIFADAPT_START_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H

// Initialised calibration variables
Pwmout_appar_t PwmSignal_0_cal = {  20000,1,10000,1,0  };
Pwmout_appar_t PwmSignal_1_cal = {  20000,1,10000,1,0  };
Pwmout_appar_t PwmSignal_2_cal = {  20000,1,10000,1,0  };
Pwmout_appar_t PwmSignal_3_cal = {  20000,1,10000,1,0  };
Pwmout_appar_t PwmSignal_4_cal = {  20000,1,32767,1,0  };

#define  RBA_IOSIGIFADAPT_STOP_SEC_INTERNAL_VAR_INIT_UNSPECIFIED
#include RBA_IOSIGIFADAPT_MEMMAP_H
