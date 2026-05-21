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

#include "Mcu.h"
#include "rba_BswSrv.h" /* required by rba_Dme_Prv.h */
#include "rba_MemLay.h" /* required by rba_Dme_Prv.h */
#include "rba_Reg.h"    /* required by rba_Dme_Prv.h */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#endif

#include "rba_Dme_Prv.h"


/*
 ***********************************************************************************************************************
 * Variables
 ***********************************************************************************************************************
 */
#define RBA_DME_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"
rba_Dme_UserData_tst rba_Dme_UserData_ast[RBA_DME_NUM_USER];
#define RBA_DME_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"

/* measurement variables present in a2l-file */
#define RBA_DME_START_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
sint8  rba_Dme_ctDataSetVariant;
#define RBA_DME_STOP_SEC_VAR_CLEARED_8
#include "rba_Dme_MemMap.h"
#define RBA_DME_START_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"
uint32 rba_Dme_numBytesAvailable;
uint32 rba_Dme_numBytesAvailableOvl;
#define RBA_DME_STOP_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"

#define RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"
rba_Dme_tst* rba_Dme_pst; /* initialized on PowerOn-Reset and DME-Reset */
#define RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"

#ifdef RBA_DME_DEBUG
#define RBA_DME_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"
rba_Dme_Debug_tst rba_Dme_Debug_st;
#define RBA_DME_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Dme_MemMap.h"
#endif

/****************************************/
#ifdef RBA_DME_PTA_INIT
/* RBA_DME_PTA only */
#define RBA_DME_START_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"
const rba_Dme_PtaConfig_tst rba_Dme_PtaConfig_cst =
{
    /* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
    (uint32*)__PTA_STARTVECT,       /* adrVectTabFlash_pu32  */
    (uint32)__DME_VECTTAB_ELEMENTS, /* numVectTabElement_u32 */
};
#define RBA_DME_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"
#endif

/*
 ***********************************************************************************************************************
 * used functions
 ***********************************************************************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 ***********************************************************************************************************************
 * rba_Dme_Core0_10ms_Proc -
 *
 * Invalidates Datacache every 10ms to ensure, that recent calibration data is taken
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core0_10ms_Proc(void)
{
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    SchM_Enter_rba_Dme_SetCalPage(); /* required to prevent race condition with other page switch actions */

    #ifdef RBA_DME_PTA_INIT
    rba_Dme_SetCalPagePta(Ram_cpst, Ram_cpst->ctCalPageEcu_u8);
    #endif

    #ifdef RBA_DME_OVL
    rba_Dme_SetCalPageOvl(Ram_cpst, Ram_cpst->ctCalPageEcu_u8); /* also may invalidate data cache */
    #endif

    SchM_Exit_rba_Dme_SetCalPage();

    /* IFX: invalidate data cache of all cores */
    /* JDP: data cache invalidate is only done on local core*/
    rba_Dme_InvalidateDCache();
}

/**
 ***********************************************************************************************************************
 * rba_Dme_Core1_10ms_Proc -
 *
 * Invalidates data cache every 10ms to ensure, that recent calibration data is taken
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core1_10ms_Proc(void)
{
    #ifdef RBA_DME_PTA_INIT
    SchM_Enter_rba_Dme_CoreLocalInt(); /* required to prevent race condition on the same core */
    rba_Dme_SetCalPagePta(rba_Dme_pst, rba_Dme_pst->ctCalPageEcu_u8);
    SchM_Exit_rba_Dme_CoreLocalInt();
    #endif

    #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* data cache invalidate is only done on local core*/
    rba_Dme_InvalidateDCache();
    #endif
}

/**
 ***********************************************************************************************************************
 * rba_Dme_Core2_10ms_Proc -
 *
 * Invalidates data cache every 10ms to ensure, that recent calibration data is taken
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_Core2_10ms_Proc(void)
{
    rba_Dme_Core1_10ms_Proc();
}

/**
 ***********************************************************************************************************************
 * rba_Dme_InvalidateDCache -
 *
 * Invalidates data cache to ensure, that recent calibration data is taken.
 * On JDP data cache of current core is invalidated.
 * On IFX data cache of all cores is invalidated.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
void rba_Dme_InvalidateDCache(void)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 regOVCCON_u32 = 0;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags for all cores */
    regOVCCON_u32 |= (1uL << MCU_RB_NR_OF_AVL_CORES) - 1u;

    /* keep overlay areas unchanged */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    uint32 ctr_u32;
    const volatile uint32* xSrc_pvcu32;

    /* Read Flash outside Dataset to ensure that read line buffer content is replaced and most recent calibration data is used. */
    /* Read line buffer is 4 entry * 2 way * 256 Bit */
    /* only invalidate data cache if cache size is not 0  */
    /* MR12 RULE 9.1,1.2 VIOLATION: Misra checker doesn't know assembler */
    if((RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CFG0_MXSPR_OFFSET) & 0x7FFu) != 0u)
    {
        uint32 regL1Csr0_u32;

        /* Set data cache invalidate bit. This only invalidates cache on local core */
        /* Todo: check, if synchronous invalidate for all cores is necessary */
        /* MR12 RULE 9.1,1.2 VIOLATION: Misra checker doesn't know assembler */
        do /* wait until invalidate has finished. If this is always done before and after invalidate it is not necessary to suspend interrupts */
        {
            regL1Csr0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET);
        } while((regL1Csr0_u32 & 0x02u) != 0u);
        RBA_BSWSRV_JDP_MTSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET, regL1Csr0_u32 | 0x02u);
        do /* wait until invalidate has finished */
        {
            regL1Csr0_u32 = RBA_BSWSRV_JDP_MFSPR(RBA_REG_SPR_L1CSR0_MXSPR_OFFSET);
        } while((regL1Csr0_u32 & 0x02u) != 0u);
    }

    /* Read Flash outside used Dataset (Prolog) to ensure that read line buffer content is replaced and most recent calibration data is used. */
    /* Read line buffer is 4 entry * 2 way * 256 Bit */
    xSrc_pvcu32 = (const volatile uint32*)RBA_MEMLAY_DS0_START;
    for(ctr_u32 = 0u; ctr_u32 < 16u; ctr_u32++)
    {
        (void)*xSrc_pvcu32;
        xSrc_pvcu32 += (32u / sizeof(*xSrc_pvcu32)); /* increment pointer by 32 Byte */
    }
}
#else
#  error "Machine family not supported"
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
