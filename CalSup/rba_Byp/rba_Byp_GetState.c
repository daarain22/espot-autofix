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
 * \rba_comp rba_Byp
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "rba_Byp.h"
#include "rba_Byp_rba_Byp.h"
#include "rba_Byp_Prv.h"



#if(RBA_BYP_ENABLE != 0)
#if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 ***************************************************************************************************
 * rba_Byp_GetState(void)
 *
 * rba_Byp_GetState() can be called by ASW to check, if rba_Byp is active.
 * It is no inline function to prevent accidentical change of rba_Byp_stEcuGlobal by ASW.
 *
 * \param   none
 * \return  (uint32)rba_Byp_stEcuGlobal
 * \retval  0:      Bypass is not active
            else:   Bypass is wating or active
 ***************************************************************************************************
 */
uint32 rba_Byp_GetState(void)
{
    return (uint32) rba_Byp_stEcuGlobal;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) ) */
#endif

/* (RBA_BYP_ENABLE != 0) */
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
