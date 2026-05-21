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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------


#include "rba_IoSigIfAdapt.h"

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOSIGPWR_CFG_MODULE_ACTIVE == STD_ON)

#include "pwr.h"

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------
#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

// This function reads the power-fail-during-standby bit in the CY327 (isActive_b must be set to zero).
// It is the actual handler function behind the macro Pwr_Get(CLR_PWRFAIL_STBY)
// This legacy API will be used by the UBatt module in the Mx17 ASW.
uint8 rba_IoSigIfAdapt_PwrGet_CLR_PWRFAIL_STBY(void)
{
    boolean isActive_b;
    uint8   retVal_u8;

    retVal_u8 = RBA_IOSIGIFADAPT_PWR_SUPPLY_FAILED; /* Aquiring the power fail information failed */

    if (rba_IoSigPwr_GetReg_Pf_U_Sup(&isActive_b) == E_OK)
    {
        if(isActive_b == FALSE)
        {
            retVal_u8 = RBA_IOSIGIFADAPT_PWR_SUPPLY_STABLE; /* The power supply was stable during ECU-off time */
        }
        else
        {
            retVal_u8 = RBA_IOSIGIFADAPT_PWR_SUPPLY_UNSTABLE; /* The power supply failed during ECU-off time */
        }
    }
    return retVal_u8;
}

// This function sets the booster enable bit in the CY327.
// It is the actual handler function behind the macro Pwr_Set(BO_ENA)
// This legacy API was implemented based on request CSCRM00507772.
void rba_IoSigIfAdapt_PwrSet_BO_ENA(boolean isActive_b)
{
#ifdef rba_IoSigPwr_SetReg_Bo_En
    (void)rba_IoSigPwr_SetReg_Bo_En(isActive_b);
#else
    (void)isActive_b; // Avoid unused variable warning
#endif
}

// This function sets the booster time limitation bit in the CY327.
// It is the actual handler function behind the macro Pwr_Set(BOOST_TLIM)
// This legacy API was implemented based on request CSCRM00507772.
void rba_IoSigIfAdapt_PwrSet_BOOST_TLIM(boolean isActive_b)
{
#ifdef rba_IoSigPwr_SetReg_Boost_TLim
    (void)rba_IoSigPwr_SetReg_Boost_TLim(isActive_b);
#else
    (void)isActive_b; // Avoid unused variable warning
#endif
}

// This function clears the power-fail-during-standby bit.
// This API is identical to Mx17. In MDG1, the bit is inverted if rba_IoSigPwr is used.
// It is the actual handler function behind the macro Pwr_Set(CLR_PWRFAIL_STBY, bool)
// This legacy API will be used by the UBatt module in the Mx17 ASW.
void rba_IoSigIfAdapt_PwrSet_CLR_PWRFAIL_STBY(boolean isActive_b)
{
    isActive_b = !isActive_b;

    (void)rba_IoSigPwr_SetReg_Pf_U_Sup(isActive_b);
}

// This function sets the voltage pre-regulator configuration bit in the CY327.
// It is the actual handler function behind the macro Pwr_Set(VPR_CONF)
// This legacy API was implemented based on request CSCRM00507772.
void rba_IoSigIfAdapt_PwrSet_VPR_CONF(boolean isActive_b)
{
#ifdef rba_IoSigPwr_SetReg_Vpr_Conf
    (void)rba_IoSigPwr_SetReg_Vpr_Conf(isActive_b);
#else
    (void)isActive_b; // Avoid unused variable warning
#endif
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
