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
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_CSFR_H
#endif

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
 * rba_Dme_SetCalPagePta - Set the pta register for calibration page selection.
 *
 * Must be called with suspended interrupts or in init task to ensure that changes
 * done by calls from interrupting tasks are not overwritten by older values.
 * The MultiCore case is not critical, as Pta_st.adrPage_apu32[] always contains a valid pointer
 * and only Core local resources are modified.
 *
 * \param   uint32 ctCalPage_u32 - page number
 * \seealso
 * \usedresources
 *********************************************************************
 */
#ifdef RBA_DME_PTA_INIT
void rba_Dme_SetCalPagePta(const rba_Dme_tst* const Ram_cpcst, const uint32 ctCalPage_cu32)
{
    uint32 adrVectTab_u32;

    /* switch to reference vector table during reset for fast reset reaction. */
    if((Ram_cpcst->stReset_u8) != 0u)
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        adrVectTab_u32 = (uint32)Ram_cpcst->Pta_st.adrVectTabReference_pu32;
    }
    else
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        adrVectTab_u32 = (uint32)Ram_cpcst->Pta_st.adrPage_apu32[ctCalPage_cu32];
    }

    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    {
        uint32 PswTemp_u32;
        /* redirect segment 8/9 access to segment A/B to disable cache or data read buffer. This is better for runtime */
        adrVectTab_u32 = rba_Dme_TranslateToNonCached(adrVectTab_u32);

        /* MR12 RULE 9.1,1.2 VIOLATION: Misra checker doesn't know assembler */
        PswTemp_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_PSW_MXCR_OFFSET);                                     /* save PSW     */
        RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_PSW_MXCR_OFFSET, (PswTemp_u32 | (1uL << RBA_REG_CSFR_PSW_GW_POS)));   /* set bit GW   */
        RBA_BSWSRV_IFX_ISYNC();
        #ifdef __TASKING__
            __asm volatile ("mov.a a9, %0" : : "d" (adrVectTab_u32) : "memory");         /* set DSERAP small addressing register */
        #else
            asm volatile ("mov.a %%a9, %0" : : "d" (adrVectTab_u32) : "memory");         /* set DSERAP small addressing register */
        #endif
        RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_PSW_MXCR_OFFSET, PswTemp_u32);                                      /* restore PSW  */
        RBA_BSWSRV_IFX_ISYNC();
    }
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    {
        /* MISRA RULE 9.1,1.1 VIOLATION: Misra checker doesn't know assembler */
        asm volatile ("mr %%r13, %0" : : "r" (adrVectTab_u32) : "memory"); /* set DSERAP small addressing register */
    }
    #  else
    #    error "Machine family not supported"
    #  endif
    return;
}
#endif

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
