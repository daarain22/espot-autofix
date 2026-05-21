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
 * \rba_comp rba_BypXcp
 *  @{
 */

#include "rba_Byp.h"
#include "rba_Byp_rba_BypXcp.h"
#include "rba_BypXcp_Prv.h"

#if (RBA_BYP_XCP_ENABLE != 0)

#define  RBA_BYP_START_SEC_CODE
#include "rba_Byp_MemMap.h"

/**
 ***************************************************************************************************
 * rba_BypXcp_Init - initialition function
 *
 * initializes variables for rba_BypXcp
 *
 * \param    none
 * \retval   stEcuGlobal_u32
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_BypXcp_Init(void)
{
    uint32 stEcuGlobal_u32;

    /* Send measurements for all bypass-raster */
    rba_BypXcp_State_st.EnableOld_u8 = SchM_CData_rba_BypXcp_rba_BypXcp_Enable_C();

    /* Values are reseted here, to be sure, that they are initialized at each reset and not only at PowernReset
       Maybe this can be skipped, depending on the used section */
    rba_BypXcp_State_st.stEcu_en     = rba_BypDrv_Inactive_e;
    stEcuGlobal_u32                  = rba_BypXcp_StateMachine();

    return stEcuGlobal_u32;
}

#define  RBA_BYP_STOP_SEC_CODE
#include "rba_Byp_MemMap.h"

/* (RBA_BYP_XCP_ENABLE != 0) */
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
