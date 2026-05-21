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
 * rba_Svbb_DummyActivate
 *
 * This is just a dummy process which can be selected in bypass tool for SvbbEtk-activation
 * No static extern declaration is needed, this is generated automatically by rba_Svbb_generate.pm
 *
 * \param   -
 * \return  -
 ***************************************************************************************************
 */
void rba_Svbb_DummyActivate(void)
{
    return;
}



/**
 ***************************************************************************************************
 * rba_Svbb_Monitor_Proc
 *
 * Wrapper process which calls rba_SvbbEtk_StateMachine(), rba_SvbbXcp_StateMachine() and dsecu_service_background()
 * It must be called periodical (e.g. every 10ms)
 *
 * \param   -
 * \return  -
 ***************************************************************************************************
 */
void rba_Svbb_Monitor_Proc(void)
{
    #if(RBA_SVBB_ETK_ENABLE == 1)
    if(rba_Etks_IsActive() != 0uL)
    {
        rba_SvbbEtk_StateMachine();
    }
    #endif

    #if(RBA_SVBB_XCP_ENABLE == 1)
    if (rba_Svbb_stDisableActivation_u8 == 0uL)
    {
        rba_SvbbXcp_StateMachine();
    }
    #endif

    return;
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
