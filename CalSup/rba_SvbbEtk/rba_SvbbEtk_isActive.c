/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_Svbb
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Svbb.h"
#include "rba_Svbb_rba_SvbbEtk.h"
#include "rba_SvbbEtk_Prv.h"


/*
 ***************************************************************************************************
 * global variables
 ***************************************************************************************************
 */

#if(RBA_SVBB_ENABLE == 1)
#if(RBA_SVBB_ETK_ENABLE == 1)

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_SvbbEtk_isActive(void)
 *
 * rba_SvbbEtk_isActive() can be called by ASW to check, if Svbb replaces ECU internal variables by stimulation variables via ETK interface.
 *
 * \param   -
 * \return  1 --> stimuli-variables are used, variables are replaced
 * \return  0 --> internal values are used, NO variables are replaced
 ***************************************************************************************************
 */
uint32 rba_SvbbEtk_isActive(void)
{
    uint32 isActive_u32 = 0uL;

    /* Get state of SvbbEtk */
    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
    if (rba_SvbbEtk_stEnable == (uint8)RBA_SVBBETK_DISABLE_PROCESS_AND_USE_STIMULIDATA_E)
    {
        isActive_u32 = 1uL;
    }
    #endif
    #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
    if (    (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ENABLED_E)
         || (rba_SvbbEtk_EtkBypState == (uint8)RBA_SVBBETK_ERROR_FROM_ENABLED_E)
       )
    {
        isActive_u32 = 1uL;
    }
    #endif

    return isActive_u32;
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"

/* (RBA_SVBB_ETK_ENABLE == 1) */
#endif

/* (RBA_SVBB_ENABLE == 1) */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
