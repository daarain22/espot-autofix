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
#include RBA_REG_OVC_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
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

#define RBA_DME_START_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"
static uint32 rba_Dme_OvlSuspend_u32;
#define RBA_DME_STOP_SEC_VAR_CLEARED_32
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 \api
 *********************************************************************
 * rba_Dme_OvlSuspend.
 *
 * Deactivates all overlays on all cores. Must not be called outside init or shutdown.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
void rba_Dme_OvlSuspend(void)
{
    uint32 ct_u32;
    uint32 stEnable_u32 = 0;
    uint32 regOVCCON_u32;

    /* collect active overlay areas. assume that all cores are configured the same */
    for(ct_u32 = 0; ct_u32 < RBA_MEMLAY_NUM_OVERLAY_TOTAL; ct_u32++)
    {
        /* shift and get enable bit from core 0. */
        /* It is assumed that the the overlay areas are the same for all cores */
        /* We don't trust the values in OSEL register as we don't know about ETKS page switching */
        stEnable_u32 >>= 1u;
        stEnable_u32 |= (OVC0.OVR[ct_u32].RABR & (1uL << RBA_REG_OVC_RABRx_OVEN_POS));
    }

    /* Shift first overlay enable bit to LSB. RBA_MEMLAY_NUM_OVERLAY_TOTAL is <= 32 in current hardware. */
    rba_Dme_OvlSuspend_u32 = stEnable_u32 >> (32u - RBA_MEMLAY_NUM_OVERLAY_TOTAL);

    /* set stop flag to disable all overlay areas */
    regOVCCON_u32 = 1uL << RBA_REG_SCU_OVCCON_OVSTP_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags. */
    regOVCCON_u32 |= (1uL << MCU_RB_NR_OF_AVL_CORES) - 1uL;

    /* enable/disable overlay areas */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);

    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
void rba_Dme_OvlSuspend(void)
{
#  if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /* remember active overlay areas */
    rba_Dme_OvlSuspend_u32 = PFLASH_0.PFCRDE;

    /* disable all overlay areas */
    PFLASH_0.PFCRDE = 0;
    PFLASH_1.PFCRDE = 0;
#  else
    /* remember active overlay areas */
    rba_Dme_OvlSuspend_u32 = PFLASH.PFCRDE;

    /* disable all overlay areas */
    PFLASH.PFCRDE = 0;
#  endif

    rba_Dme_InvalidateDCache();

    return;
}
#else
#error "Machine family not supported"
#endif

/**
 \api
 *********************************************************************
 * rba_Dme_OvlResume.
 *
 * Reactivates all overlays. Must not be called outside init or shutdown.
 *
 * \param           none
 * \return          none
 * \seealso
 * \usedresources
 ***********************************************************************************************************************
 */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
void rba_Dme_OvlResume(void)
{
    uint32 regOVCCON_u32;

    /* set active overlay areas: Todo: only local CPU */
    RBA_DME_SET_ALL_OVC(OSEL, rba_Dme_OvlSuspend_u32);

    /* set start flag */
    regOVCCON_u32 = 1uL << RBA_REG_SCU_OVCCON_OVSTRT_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags. */
    regOVCCON_u32 |= (1uL << MCU_RB_NR_OF_AVL_CORES) - 1u;

    /* enable/disable overlay areas */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);

    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
void rba_Dme_OvlResume(void)
{
    /* restore active overlay areas */
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    PFLASH_0.PFCRDE = rba_Dme_OvlSuspend_u32;
    PFLASH_1.PFCRDE = rba_Dme_OvlSuspend_u32;
    #else
    PFLASH.PFCRDE = rba_Dme_OvlSuspend_u32;
    #endif

    rba_Dme_InvalidateDCache();

    return;
}
#else
#error "Machine family not supported"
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
