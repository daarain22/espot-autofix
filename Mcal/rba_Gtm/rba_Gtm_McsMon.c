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

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"
#include "rba_Gtm_group_inv.h"


/* MCS code-RAM checksum storage, filled by hexmod-tool */
/* the volatile qualifyer is used to prevent the compiler from optimising array accesses because compiler might assume
   this array is filled with zeros (although it is initialised by hexmod, a fact which is unknown to compilers) */
/* initialising the array to zero (at least the first element) prevents the compiler/linker from putting it into RAM */
/* MISRA RULE 9.2 VIOLATION: the actual initialisers are not of interest as it is overwritten by rba_Memlay */
#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
const volatile uint32 rba_Gtm_McsChks_acu32[RBA_GTM_NUM_MCS_MODULES][RBA_GTM_NUM_PB_VRNT_E] = { {0} };
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetMcsFlashAdr (rba_Gtm_McsMon_tst* xResult_past)
{
    Std_ReturnType   xRet = E_OK;
    uint8_least      i;
    uint16           xSize_u16;
    // loop through all MCS modules
    for (i = 0; i < RBA_GTM_NUM_MCS_MODULES; i++)
    {
        // read start address and RAM size
        xSize_u16 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].xSize_u16;
        // check size for non-used MCS module
        if (xSize_u16 <= 32)
        {
            xResult_past[i].xMemSize_u16    = 0;
        }
        else
        {
            xResult_past[i].xMemSize_u16    = xSize_u16;
        }
        xResult_past[i].adrFlashStart_pcu32 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].ptrArr_pcu32;
        xResult_past[i].adrRamStart_pvu32   = &GTM.MCS_MEM[i].MEM[0];
        xResult_past[i].xChksFlash_u32      = rba_Gtm_McsChks_acu32[i][rba_Gtm_idxPbVar];
        xResult_past[i].xOffs_u16           = rba_Gtm_McsCodeOffs_acu16[i][rba_Gtm_idxPbVar];
    }
    return xRet;
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"


/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
