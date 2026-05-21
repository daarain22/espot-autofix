/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/


/**
 *********************************************************************************************************************
 * \moduledescription
 *              reset utilities
 *
 * \scope           API
 *********************************************************************************************************************
 */

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
 */
#include "rba_MemLay.h"
#if(RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL)
#include "rba_Reset.h"
#include "rba_Reset_Prv.h"

/* Start MemMap for default code */
#define RBA_RESET_START_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
/**
 *********************************************************************************************************************
 * rba_Reset_GetDemEvent -
 * This function returns the configured DEM event.
 * The real DEM/DSM handling must be done in project specific part.
 *
 * \param           none
 * \return          rba_Reset_DemEvent_ten: configured DEM event for current reset id
 * \seealso
 * \usedresources
 *********************************************************************************************************************
 */
rba_Reset_DemEvent_ten rba_Reset_GetDemEvent(void)
{
    /* MR12 RULE 10.5, 10.8 VIOLATION: cast cannot be avoided here */
    return((rba_Reset_DemEvent_ten) ((RBA_RESET_GETCONFIG((*rba_Reset_CurConf_ppcst)->ConfTable_acpcu8,
                                 (((uint32)rba_Reset_Env_pst->Type_en & RBA_RESET_CONFTABLE_MSK)>>12uL),
                                 ((uint32)rba_Reset_Env_pst->Type_en & RBA_RESET_CONFID_MSK) )
                                 & RBA_RESET_DEM_MSK) >> 5uL));
}
/* Start MemMap for default code */
#define RBA_RESET_STOP_SEC_DEFAULT_CODE
#include "rba_Reset_MemMap.h"
/* ***************************** */

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
