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
 * rba_Svbb_GetState(void)
 *
 * rba_Svbb_GetState() can be called by ASW to check, if Svbb is active.
 * The first 8 Bits give information about SvbbEtk. Bit 16 to bit 24 gives information about SvbbXcp
 *
 * \param   -
 * \return  stSvbbEnable_u32
 ***************************************************************************************************
 */
uint32 rba_Svbb_GetState(void)
{
    uint32 stSvbbEnable_u32;

    stSvbbEnable_u32 = 0;

    #if(RBA_SVBB_ETK_ENABLE == 1)
    {
        /* Get Svbb state of Etk */
        uint32 stEtk_u32;
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_STANDARD)
        stEtk_u32 = (uint32) rba_SvbbEtk_stEnable;
        #endif
        #if (RBA_SVBB_ETK_STATEMACHINE_VARIANT == RBA_SVBBETK_VARIANT_VOLKSWAGEN)
        stEtk_u32 = (uint32) rba_SvbbEtk_EtkBypState;
        #endif

        stEtk_u32 = stEtk_u32 << RBA_SVBB_ETK_SHIFT_POS;
        stSvbbEnable_u32 |= stEtk_u32;
    }
    #endif

    #if(RBA_SVBB_XCP_ENABLE == 1)
    {
        /* Get Svbb state of Etk */
        uint32 stXcp_u32;
        stXcp_u32 = (uint32) rba_SvbbXcp_stEnable;
        stXcp_u32 = stXcp_u32 << RBA_SVBB_XCP_SHIFT_POS;
        stSvbbEnable_u32 |= stXcp_u32;
    }
    #endif

    return (stSvbbEnable_u32);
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
