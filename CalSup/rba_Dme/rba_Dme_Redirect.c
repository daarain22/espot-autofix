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
 ***********************************************************************************************************************
 * \moduledescription
 *              Dynamic memory emulation driver
 *
 * \scope           API
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */
#include "rba_Dme.h"

#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */

#include "rba_Dme_Prv.h"

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */


/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */


/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 *********************************************************************
 * rba_Dme_Redirect - redirects address like normal access in application software.
 *
 * redirects address like normal access in application software
 * Cached/noncached access mode is preserved from parameter if access is not redirected for calibration.
 * If redirected for calibration, redirection address is used directly.
 *
 * \param       adrBlockData_cu32    requested address
 * \retval      rba_Dme_RedirectBlock_tst redirected address and size of block
 * \seealso
 * \usedresources
 *********************************************************************
 */
rba_Dme_RedirectBlock_tst rba_Dme_Redirect(uint32 adrBlockData_u32)
{
    rba_Dme_RedirectBlock_tst MemBlock_st;
    #ifdef RBA_DME_PTA_READ
    rba_Dme_PtaGroup_tst PtaGroup_st;

    /* get PTA Group */
    PtaGroup_st = rba_Dme_GetPtaGroup(adrBlockData_u32);
    MemBlock_st.numData_u32 = PtaGroup_st.adNextGroup_u32 - adrBlockData_u32;

    if((PtaGroup_st.ctGroup_s32 >= 0L) &&
       (PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
    {
        /* index is a valid index of a PTA group */
        uint32* adrVectTab_pu32;

        /* get DSERAP small addressing register */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  ifdef __TASKING__
        __asm volatile ("mov.aa %0, a9" : "=a" (adrVectTab_pu32)); /* move from reg. */
#  else
        asm volatile ("mov.aa %0, %%a9" : "=a" (adrVectTab_pu32)); /* move from reg. */
#  endif
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
        asm volatile ("mr %0, %%r13" : "=r" (adrVectTab_pu32)); /* move from reg. */
#else
#error "Machine family not supported"
#endif

        /* MR12 RULE 9.1 VIOLATION: adrVectTab_pu32 is definitely set at this point, MISRA just does not understand assembler */
        adrVectTab_pu32 = adrVectTab_pu32; /* for MISRA */

        adrBlockData_u32 = (adrBlockData_u32 - rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32]) +
                           adrVectTab_pu32[PtaGroup_st.ctGroup_s32];
    }

    #else
    /* ifndef RBA_DME_PTA_READ */
    {
        /* Overflow is used! */
        MemBlock_st.numData_u32 = 0u - adrBlockData_u32;
        /* fix for start address = 0 */
        if (MemBlock_st.numData_u32 == 0u)
        {
            MemBlock_st.numData_u32 = 0xFFFFFFFFu;
        }
    }
    #endif

    MemBlock_st.adrData_u32 = adrBlockData_u32;

    return MemBlock_st;
}
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
