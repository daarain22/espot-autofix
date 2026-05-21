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

#ifndef RBA_IOSIGIFADAPT_PWR_H
#define RBA_IOSIGIFADAPT_PWR_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"


//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

/* routing for Pwr_Get(SIGNAL) */
#define Pwr_Get(SIGNAL)         (uint8)(rba_IoSigIfAdapt_PwrGet_##SIGNAL())
/* routing for Pwr_Set(SIGNAL, STATE) */
#define Pwr_Set(SIGNAL, STATE)          rba_IoSigIfAdapt_PwrSet_##SIGNAL(STATE)

/* The power supply was stable during ECU-off time */
#define RBA_IOSIGIFADAPT_PWR_SUPPLY_STABLE   0x00
/* The power supply failed during ECU-off time */
#define RBA_IOSIGIFADAPT_PWR_SUPPLY_UNSTABLE 0x01
/* Aquiring the power fail information failed */
#define RBA_IOSIGIFADAPT_PWR_SUPPLY_FAILED   0xFF

//---------------------------------------------------------------------------------------------------------------------
// Type definitions
//---------------------------------------------------------------------------------------------------------------------

typedef enum
{
    BO_ENA,
    BOOST_TLIM,
    CLR_PWRFAIL_STBY,
    VPR_CONF
} Pwr_SigNames_t;

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern uint8 rba_IoSigIfAdapt_PwrGet_CLR_PWRFAIL_STBY(void);
extern void  rba_IoSigIfAdapt_PwrSet_BO_ENA          (boolean isActive_b);
extern void  rba_IoSigIfAdapt_PwrSet_BOOST_TLIM      (boolean isActive_b);
extern void  rba_IoSigIfAdapt_PwrSet_CLR_PWRFAIL_STBY(boolean isActive_b);
extern void  rba_IoSigIfAdapt_PwrSet_VPR_CONF        (boolean isActive_b);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
