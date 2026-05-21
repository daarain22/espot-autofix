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
#endif

#define  RBA_SVBB_START_SEC_CODE
#include "rba_Svbb_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Svbb_Init
 *
 * Wrapper process which calls initialization processes for SvbbEtk, SvbbXcp and SvbbDspace
 *
 * \param   -
 * \return  -
 ***************************************************************************************************
 */
void rba_Svbb_Init(void)
{
    #if (RBA_SVBB_ENABLE == 1)
    {
        /* rba_SvbbEtk */
        #if(RBA_SVBB_ETK_ENABLE == 1)
        {
            if(rba_Etks_IsActive() != 0uL)
            {
                rba_SvbbEtk_Ini();
            }
        }
        #endif

        /* rba_SvbbXcp */
        #if(RBA_SVBB_XCP_ENABLE == 1)
        {
            // check, if tuning protection is active
            rba_Svbb_stDisableActivation_u8 = (uint8)rba_Svbb_EcuSecuIsActive();

            if (rba_Svbb_stDisableActivation_u8 == 0u)
            {
                rba_SvbbXcp_Ini();
            }
        }
        #endif
    }
    #endif
}


/**
 ***************************************************************************************************
 * rba_Svbb_InitEnd
 *
 * Wrapper process which calls second initialization processes for SvbbEtk, SvbbXcp and SvbbDspace
 *
 * Process should be called as late as possible, but in front of the first process, that shall be bypassed.
 * The standard way is to call rba_Svbb_InitEnd via EcuMDriverInitListOne,
 * but it is also possible to call rba_Svbb_InitEnd in os-iniend-Task.
 *
 * \param   -
 * \return  -
 ***************************************************************************************************
 */
void rba_Svbb_InitEnd(void)
{
    #if (RBA_SVBB_ENABLE == 1)
    #   if(RBA_SVBB_ETK_ENABLE == 1)
        if(rba_Etks_IsActive() != 0uL)
        {
            rba_SvbbEtk_IniEnd();
        }
    #   endif
    #endif
}

#define  RBA_SVBB_STOP_SEC_CODE
#include "rba_Svbb_MemMap.h"


/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
