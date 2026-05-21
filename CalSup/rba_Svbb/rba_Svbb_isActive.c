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

#include "rba_Svbb.h"
#include "rba_Svbb_rba_Svbb.h"
#include "rba_Svbb_Prv.h"

#if (RBA_SVBB_ENABLE == 1)

#if(RBA_SVBB_ETK_ENABLE == 1)
#include "rba_Etks.h"
#endif


#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"


/**
 ***************************************************************************************************
 * rba_Svbb_isActive(void)
 *
 * rba_Svbb_isActive() can be called by ASW to check, if Svbb replaces ECU internal variables by stimulation variables.
 *
 * \param   -
 * \return  1 --> stimuli-variables are used, variables are replaced
 * \return  0 --> internal values are used, NO variables are replaced
 ***************************************************************************************************
 */
uint32 rba_Svbb_isActive(void)
{
    uint32 isActive_u32 = 0;

    #if(RBA_SVBB_ETK_ENABLE == 1)
    {
        isActive_u32 = rba_SvbbEtk_isActive();
    }
    #endif

    #if(RBA_SVBB_XCP_ENABLE == 1)
    {
        /* Get state of SvbbXcp */
        if (rba_SvbbXcp_stEnable == (uint8)RBA_SVBBXCP_USE_STIMDATA)
        {
            isActive_u32 = 1;
        }
    }
    #endif

    return (isActive_u32);
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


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
