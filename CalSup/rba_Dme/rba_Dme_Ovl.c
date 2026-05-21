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

#ifdef RBA_MEMLAY_EDRAM_START
#  include "rba_Eec.h"
#endif

#include "rba_Dme_Prv.h"



/* Only OVL functionality is covered by this module.                  */
#ifdef RBA_DME_OVL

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
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
static uint32 rba_Dme_OvlMaxSize(const rba_Dme_tst* const Ram_cpcst);
static uint32 rba_Dme_OvlAlloc(rba_Dme_tst* const Ram_cpst, uint32 adrFlash_u32);
static void rba_Dme_SetOvlArea(const rba_Dme_OvlSet_tst* const OvlSet_cpcs, const uint32 ctOvlArea_cu32);
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 *********************************************************************
 * rba_Dme_OvlMaxSize
 *
 * calculate maximum overlay size
 *
 * \param   pointer to Dme globals
 * \return  maximum possible overlay size
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
static uint32 rba_Dme_OvlMaxSize(const rba_Dme_tst* const Ram_cpcst)
{
    uint32 stOvlEnable_u32;
    uint32 numOvlRegFree_u32;
    uint32 numBytesOvlReg_u32;
    uint32 numBytesAvailableOvl_u32;
    uint32 numLeadingZero_u32;
    uint32 numMaxOvlSize_u32;

    /* Count number of free overlay registers */
    /* Both pages use the same overlay registers */
    /* It is guaranteed, that <= RBA_MEMLAY_NUM_OVERLAY_CAL bits are set */
    stOvlEnable_u32 = Ram_cpcst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_0] |
                      Ram_cpcst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_1];
    /* Todo if overlay areas are freed again: what about gaps? */

    /* Calculate number of remaining unallocated mirrors for overlay registers. */
    /* rba_BswSrv_CountLeadingZero32 returns always values >= (32 - RBA_MEMLAY_NUM_OVERLAY_CAL) */
    numOvlRegFree_u32 = rba_BswSrv_CountLeadingZero32(stOvlEnable_u32) -
                        ((sizeof(numOvlRegFree_u32) * 8u) - RBA_MEMLAY_NUM_OVERLAY_CAL);

    /* The first used overlay register mirror is statically located in Ovl_t */
    numOvlRegFree_u32 = RBA_DME_MIN(numOvlRegFree_u32, (RBA_MEMLAY_NUM_OVERLAY_CAL - 1u));

    /* Calculate memory required for overlay register mirror */
    /* Reserve additional memory for overlay register settings */
    /* Overlay register setting may also use non-overlay memory */
    numBytesOvlReg_u32 = numOvlRegFree_u32 * sizeof(rba_Dme_OvlSet_tst);
    numBytesAvailableOvl_u32 = rba_Dme_numBytesAvailable;
    if(numBytesAvailableOvl_u32 > numBytesOvlReg_u32)
    {
        numBytesAvailableOvl_u32 -= numBytesOvlReg_u32;
    }
    numBytesAvailableOvl_u32 = RBA_DME_MIN(numBytesAvailableOvl_u32, rba_Dme_numBytesAvailableOvl);

    /* prevent division by zero */
    if(numOvlRegFree_u32 > 0u)
    {

        /* number of free bytes for each free overlay area */
        numMaxOvlSize_u32 = numBytesAvailableOvl_u32 / numOvlRegFree_u32;

        /* select maximum possible 2^n value: count leading zeros + shift */
        numLeadingZero_u32 = rba_BswSrv_CountLeadingZero32(numMaxOvlSize_u32);
        numMaxOvlSize_u32  = 0x80000000u >> numLeadingZero_u32;

        /* double size if this is at least possible for one area */
        if(((numOvlRegFree_u32 + 1u) * numMaxOvlSize_u32) <=  numBytesAvailableOvl_u32)
        {
            numMaxOvlSize_u32 *= 2u;
        }

        /* limit size of overlay area to hardware limit */
        numMaxOvlSize_u32 = RBA_DME_MIN(numMaxOvlSize_u32, RBA_DME_MAX_OVLSIZE);
        numMaxOvlSize_u32 = RBA_DME_MAX(numMaxOvlSize_u32, RBA_DME_MIN_OVLSIZE);
    }
    else
    {
        numMaxOvlSize_u32 = 0; /* prevent allocation of overlay RAM if there is no overlay area available */
    }


    return numMaxOvlSize_u32;
}

/**
 *********************************************************************
 * rba_Dme_OvlAlloc - allocates memory for ovl.
 *
 * Searches in all memory areas for biggest possible free memory block
 * and returns the start address of this free memory. It also updates the list of free RAM.
 * The number of allocated memory is store in rba_Dme_pst->numCopy_u32.
 * Allocation of Overlay RAM starts at the lower address of the block.
 * Must only be called from rba_Dme_Background_Proc(). Therefore no locking required.
 * Possible return values are within noncached SYSRAM+EDRAM area
 *
 * \param   pointer to current DME settings
 * \param   address of flash to be emulated
 * \return  start address of free memory (aligned to size) or zero if not enough memory available.
 * \retval  uint32
 * \seealso rba_Dme_Alloc
 * \usedresources
 *********************************************************************
 */
static uint32 rba_Dme_OvlAlloc(rba_Dme_tst* const Ram_cpst, uint32 adrFlash_u32)
{
    uint32  numMaxOvlSize_u32;
    uint32  adrAllocStart_u32;
    uint32  adrStart_u32;
    uint32  adrNext_u32;
    uint32  ct_u32;
    uint32  numMaxAlloc_u32;
    rba_Dme_CalibrationRamArea_tst* AllocBlock_pst;
    rba_Dme_CalibrationRamArea_tst* CurrentBlock_pst;

    numMaxAlloc_u32   = 0u;
    AllocBlock_pst    = NULL_PTR;
    CurrentBlock_pst  = &(Ram_cpst->RamFree_ast[0]);

    /* calculate range of overlay size: use best size depending on free RAM and hardware limits */
    numMaxOvlSize_u32 = rba_Dme_OvlMaxSize(Ram_cpst);

    /* Do not emulate areas outside the specified areas, as we do not know if Flash content is valid: limit overlay size. */
    {
        uint32 adrFlashStart_u32;
        uint32 adrFlashEnd_u32;
        uint32 numLeadingZeroBegin_u32;
        uint32 numLeadingZeroEnd_u32;
        uint32 numMaxOvlFlashSize_u32;
        uint32 adrCopyFlashLimit_u32;

        /* MISRA RULE 11.3 VIOLATION: cast is required for import of linker labels */
        if((adrFlash_u32 >= RBA_MEMLAY_DS0_START) && (adrFlash_u32 <= (uint32)__DS0_EPILOG_END))
        {
            adrFlashStart_u32     = RBA_MEMLAY_DS0_START;
            adrFlashEnd_u32       = RBA_MEMLAY_DS0_END;
            adrCopyFlashLimit_u32 = (uint32)__DS0_EPILOG_END; /* only copy programmed flash with valid ECC */
        }
        #ifdef RBA_MEMLAY_DS1_START
        else if((adrFlash_u32 >= RBA_MEMLAY_DS1_START) && (adrFlash_u32 <= (uint32)__DS1_EPILOG_END))
        {
            adrFlashStart_u32     = RBA_MEMLAY_DS1_START;
            adrFlashEnd_u32       = RBA_MEMLAY_DS1_END;
            adrCopyFlashLimit_u32 = (uint32)__DS1_EPILOG_END; /* only copy programmed flash with valid ECC */
        }
        #endif
        #ifdef RBA_MEMLAY_VDS_START
        else if((adrFlash_u32 >= RBA_MEMLAY_VDS_START) && (adrFlash_u32 <= RBA_MEMLAY_VDS_END))
        {
            adrFlashStart_u32     = RBA_MEMLAY_VDS_START;
            adrFlashEnd_u32       = RBA_MEMLAY_VDS_END;
            adrCopyFlashLimit_u32 = RBA_MEMLAY_VDS_END;
        }
        #endif
        else
        {
            /* Flash target address is invalid: set size to 1. */
            /* This is below of possible overlay size. Therefore emulation will fail intentionally. */
            adrFlashStart_u32     = adrFlash_u32;
            adrFlashEnd_u32       = adrFlash_u32;
            adrCopyFlashLimit_u32 = adrFlash_u32;
        }

        Ram_cpst->adrCopyFlashLimit_u32 = adrCopyFlashLimit_u32;
        /* calculate maximum possible exp2 alignment before and after flash target: get most left changed bit */
        numLeadingZeroBegin_u32 = rba_BswSrv_CountLeadingZero32((adrFlashStart_u32 - 1u) ^ adrFlash_u32);
        numLeadingZeroEnd_u32   = rba_BswSrv_CountLeadingZero32(adrFlash_u32 ^ (adrFlashEnd_u32 + 1u));
        /* calculate maximum possible Overlay size */
        numMaxOvlFlashSize_u32  = 0x80000000uL >> RBA_DME_MAX(numLeadingZeroBegin_u32, numLeadingZeroEnd_u32);
        /* limit Overlay size to prevent overlaying of different memory areas (with possible invalid ECC). */
        numMaxOvlSize_u32       = RBA_DME_MIN(numMaxOvlSize_u32, numMaxOvlFlashSize_u32);
    }

    #if(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /* On ST Dev3+ the RAM usable for overlay depends on PFLASH block. */
    /* For simplification the overlay enable flag RBA_DME_IS_OVL describes the overlay capability for the PFLASH which contain DS0. */
    if((adrFlash_u32 < RBA_DME_PFLASH_0_START) != (RBA_MEMLAY_DS0_START < RBA_DME_PFLASH_0_START))
    {
        /* Address is not in the same PFLASH block as DS0: disable Overlay calibration */
        numMaxOvlSize_u32 = 0;
    }
    #endif

    /* find last matching OVL-RAM block */
    /* Ram for PTA is used from the beginning whereas Ram for Overlay is used from the end. */
    /* However, both use the memory blocks in ascending order  */
    for(ct_u32 = 0u; ct_u32 < RBA_DME_NUM_CAL_RAM_FREE; ct_u32++)
    {
        /* clear RBA_DME_IS_OVL bit */
        adrNext_u32 = CurrentBlock_pst->adrNext_u32 & ~RBA_DME_IS_OVL;
        adrStart_u32 = CurrentBlock_pst->adrStart_u32;

        /* Allocation of EDRAM from rba_Eec: ensure compatibility to debugger trace */
        #ifdef RBA_MEMLAY_EDRAM_START
        if((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_EDRAM) != 0u)
        {
            if((Ram_cpst->adrEdramAllocStart_u32 == 0u) ||
               (Ram_cpst->adrEdramAllocStart_u32 > adrStart_u32))
            {
                /* current EDRAM block is not yet allocated from EEC driver */
                if(numMaxAlloc_u32 != 0u)
                {
                    break; /* skip EDRAM allocation: a previous block is usable. Therefore it is not useful to allocate a new block */
                }
                Ram_cpst->adrEdramAllocStart_u32 = rba_Eec_AllocateCalRam(adrStart_u32);
                if(Ram_cpst->adrEdramAllocStart_u32 > adrStart_u32)
                {
                    /* MISRA RULE 14.6 VIOLATION: second break statement is required for readable code here */
                    break; /* EDRAM allocation failed: block is not usable */
                }
            }
        }
        #endif

        /* RBA_DME_IS_OVL bit is set: memory can be used for Overlay */
        if(adrNext_u32 != CurrentBlock_pst->adrNext_u32)
        {
            uint32 AlignMask_u32;
            uint32 adrAlignMax_u32;
            uint32 numLeadingZero_u32;
            uint32 numFree_u32;

            /* calculate address with maximum alignment in current block */
            /* count leading zeros + shift, mask all bits after the first different bit */
            /* 0x80000000 is not set: this would clear the first different bit */
            AlignMask_u32 = adrStart_u32 ^ adrNext_u32;
            numLeadingZero_u32 = rba_BswSrv_CountLeadingZero32(AlignMask_u32);
            AlignMask_u32 = 0x7FFFFFFFuL >> numLeadingZero_u32;
            adrAlignMax_u32 = adrNext_u32 & (~AlignMask_u32);

            /* get size of the largest part of the current block */
            numFree_u32 = RBA_DME_MAX((adrAlignMax_u32 - adrStart_u32), (adrNext_u32 - adrAlignMax_u32));

            /* current block matches better than the blocks before */
            if((numFree_u32 >= numMaxAlloc_u32) || (numFree_u32 >= numMaxOvlSize_u32))
            {
                numMaxAlloc_u32 = numFree_u32;
                AllocBlock_pst  = CurrentBlock_pst;
            }
        }

        CurrentBlock_pst++;
    }

    /* ensure that value of numMaxAlloc_u32 is in allowed range */
    numMaxAlloc_u32 = RBA_DME_MIN(numMaxAlloc_u32, numMaxOvlSize_u32);
    if(numMaxAlloc_u32 >= RBA_DME_MIN_OVLSIZE)
    {
        uint32 AllocMask_u32;
        uint32 adrAllocNext_u32;

        /* IGNORE RULE 0505: AllocBlock_pst is not NULL_PTR if numMaxAlloc_u32 is not 0 */
        adrStart_u32 = AllocBlock_pst->adrStart_u32;
        adrNext_u32  = AllocBlock_pst->adrNext_u32 & ~RBA_DME_IS_OVL;

        /* calculate alignment mask for allocation */
        AllocMask_u32 = 0x7FFFFFFFuL >> rba_BswSrv_CountLeadingZero32(numMaxAlloc_u32);

        /* calculate aligned allocation addresses */
        adrAllocNext_u32  = adrNext_u32 & (~AllocMask_u32);
        adrAllocStart_u32 = adrAllocNext_u32 - (AllocMask_u32 + 1u);

        /* check if selected area is large enough */
        if(adrAllocStart_u32 >= adrStart_u32)
        {
            /* use existing block for gap before allocated memory */
            AllocBlock_pst->adrNext_u32 = adrAllocStart_u32 + RBA_DME_IS_OVL;

            /* force write order: memory must be allocated before it is used (CopyDestStart_pu32 != NULL_PTR) */
            RBA_BSWSRV_SET_SEQUENCE_POINT();

            /* store pointers to allocated memory */
            /* MISRA RULE 11.3 VIOLATION: cast of address required */
            Ram_cpst->CopyDestStart_pu32 = (uint32*)adrAllocStart_u32;
            Ram_cpst->numCopy_u32        = AllocMask_u32 + 1u;
            Ram_cpst->numCopyDone_u32    = 0;

            /* Memory gap after allocation can be ignored, because the end address */
            /* of overlay memory is aligned properly in most cases. */

            /* recalculate size of free RAM: also done after each reset */
            rba_Dme_CalcMemFree(&(Ram_cpst->RamFree_ast[0]));
        }
        else
        {
            #ifdef RBA_DME_DEBUG
            RBA_BSWSRV_DEBUG_HALT();
            #endif
            adrAllocStart_u32 = 0u;
        }
    }
    else
    {
        #ifdef RBA_DME_DEBUG
        RBA_BSWSRV_DEBUG_HALT();
        #endif
        adrAllocStart_u32 = 0u;
    }

    return adrAllocStart_u32;
}

/**
 *********************************************************************
 * rba_Dme_SetOvlArea.
 *
 * Set the OVL registers with content of OVL table of current page.
 * Overlay capable areas supported for TC_27x
 * DMI_RAM0    0x70000000,  0x1C000,   0
 * PMI_SPRAM0  0x70100000,   0x6000,   0
 * DMI_RAM1    0x60000000,  0x1E000,   1
 * PMI_SPRAM1  0x60100000,   0x6000,   1
 * DMI_RAM2    0x50000000,  0x1E000,   2
 * PMI_SPRAM2  0x50100000,   0x6000,   2
 * LMU_RAM     0xB0000000,   0x8000,   6
 * EDRAM       0xBF000000,  0x80000,   7
 *
 * Overlay capable areas supported for JDP
 * SYSRAM      0x40000000, 0x200000
 * OVRAM       0x0D000000,   0x4000     not used because it is not reset proof
 *
 * Function also disables the specified overlay area
 * Function must not be called, if Overlay is inactive in rba_Dme driver
 *
 * \param   const rba_Dme_tst* const Ram_cpcst - contains rba_Dme_pst for runtime reasons
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
static void rba_Dme_SetOvlArea(const rba_Dme_OvlSet_tst* const OvlSet_cpcs, const uint32 ctOvlArea_cu32)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    rba_Reg_OVC_Unit_tst* OVR0_ps = &(OVC0.OVR[ctOvlArea_cu32]);
#if (MCU_RB_NR_OF_AVL_CORES >= 2)
    rba_Reg_OVC_Unit_tst* OVR1_ps = &(OVC1.OVR[ctOvlArea_cu32]);
#endif
#if (MCU_RB_NR_OF_AVL_CORES >= 3)
    rba_Reg_OVC_Unit_tst* OVR2_ps = &(OVC2.OVR[ctOvlArea_cu32]);
#endif

    uint32 regOMASK_u32;
    uint32 regOTAR_u32;
    uint32 regRABR_u32;
    uint32 regPartOMEM_u32;

    /* calculate OMEM memory selection bits in first byte from the first byte of the address */
    /* No range check is necessary, as input value range is guaranteed  */
    regPartOMEM_u32 = OvlSet_cpcs->adrRedirect_u32 >> 24u;
    if ((regPartOMEM_u32 >> 4u) == 0x0Bu)
    {
        regPartOMEM_u32  = 0x06u + (regPartOMEM_u32 & 0x01u);   /* LMU:     0xB0 -> 6 */
                                                                /* EMEM:    0xBF -> 7 */
    }
    else
    {
        regPartOMEM_u32  = 7u - (regPartOMEM_u32 >> 4u);        /* Core 0:  0x70 -> 0 */
                                                                /* Core 1:  0x60 -> 1 */
                                                                /* Core 2:  0x50 -> 2 */
    }

    regRABR_u32  = (regPartOMEM_u32 << 24u) | (OvlSet_cpcs->adrRedirect_u32  & 0x00FFFFFFu);

    /* read area values and modify them to fit to the register specification */
    regOTAR_u32  = OvlSet_cpcs->adrTarget_u32 & 0x0FFFFFFFu;
    regOMASK_u32 = OvlSet_cpcs->Mask_u32      & 0x0FFFFFFFu;

    /* write RABR with cleared enable bit first for save configuration */
    /*  prevents overlapping Overlay areas, which would cause traps on access */
    OVR0_ps->RABR  = regRABR_u32;
    OVR0_ps->OTAR  = regOTAR_u32;
    OVR0_ps->OMASK = regOMASK_u32;

#if (MCU_RB_NR_OF_AVL_CORES >= 2)
    OVR1_ps->RABR  = regRABR_u32;
    OVR1_ps->OTAR  = regOTAR_u32;
    OVR1_ps->OMASK = regOMASK_u32;
#endif

#if (MCU_RB_NR_OF_AVL_CORES >= 3)
    OVR2_ps->RABR  = regRABR_u32;
    OVR2_ps->OTAR  = regOTAR_u32;
    OVR2_ps->OMASK = regOMASK_u32;
#endif

#if (MCU_RB_NR_OF_AVL_CORES >= 4)
#error "Hardware not supported"
#endif


    return;
}
#elif (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
{
    /* JDP: set the ovl registers */
    rba_Reg_PFLASH_Pfcrd_tst* PFCRD_0_ps     = &(PFLASH_0.PFCRD[ctOvlArea_cu32]);
    rba_Reg_PFLASH_Pfcrd_tst* PFCRD_1_ps     = &(PFLASH_1.PFCRD[ctOvlArea_cu32]);
    uint32             OvlMask_u32  = OvlSet_cpcs->Mask_u32;

    /* write of any WORD* register deactivates the corresponding register set */
    /* flash logical start address*/
    PFCRD_0_ps->WORD0 = OvlSet_cpcs->adrTarget_u32 & OvlMask_u32;
    PFCRD_1_ps->WORD0 = OvlSet_cpcs->adrTarget_u32 & OvlMask_u32;
    /* calibration overlay RAM */
    PFCRD_0_ps->WORD1 = OvlSet_cpcs->adrRedirect_u32 & OvlMask_u32;
    PFCRD_1_ps->WORD1 = OvlSet_cpcs->adrRedirect_u32 & OvlMask_u32;
    /* calibration overlay size: 2^n */
    PFCRD_0_ps->WORD2 = 0xFFFF0000u | (32u - rba_BswSrv_CountLeadingZero32(~OvlMask_u32));
    PFCRD_1_ps->WORD2 = 0xFFFF0000u | (32u - rba_BswSrv_CountLeadingZero32(~OvlMask_u32));

    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    /* JDP: set the ovl registers */
    rba_Reg_PFLASH_Pfcrd_tst* PFCRD_ps     = &(PFLASH.PFCRD[ctOvlArea_cu32]);
    uint32             OvlMask_u32  = OvlSet_cpcs->Mask_u32;

    /* write of any WORD* register deactivates the corresponding register set */
    /* flash logical start address*/
    PFCRD_ps->WORD0 = OvlSet_cpcs->adrTarget_u32 & OvlMask_u32;
    /* calibration overlay RAM */
    PFCRD_ps->WORD1 = OvlSet_cpcs->adrRedirect_u32 & OvlMask_u32;
    /* calibration overlay size: 2^n */
    PFCRD_ps->WORD2 = 0xFFFF0000u | (32u - rba_BswSrv_CountLeadingZero32(~OvlMask_u32));

    return;
}
#else
#error "Machine family not supported"
#endif

/**
 *********************************************************************
 * rba_Dme_SetAllOvlAreas.
 *
 * Set the OVL registers with content of OVL table of current page.
 * Function must only be used in Init-Task because it disables overlay areas
 *
 * \param   const rba_Dme_tst* const Ram_cpcst - contains rba_Dme_pst for runtime reasons
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_SetAllOvlAreas(const rba_Dme_tst* const Ram_cpcst)
{
    /* check if overlay is used for serial calibration */
    if((Ram_cpcst->stEnable_u8 & RBA_DME_ENABLE_OVL) != 0u)
    {
        const rba_Dme_OvlSet_tst* OvlSet_pcs;
        uint32 ct_u32;

        OvlSet_pcs = &(Ram_cpcst->Ovl_st.OvlSet_st);

        for(ct_u32 = 0; ct_u32 < RBA_MEMLAY_NUM_OVERLAY_CAL; ct_u32++)
        {
            if(OvlSet_pcs != NULL_PTR)
            {
                rba_Dme_SetOvlArea(OvlSet_pcs, ct_u32);

                OvlSet_pcs = OvlSet_pcs->Next_pst;
            }
        }
    }
    return;
}

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
/**
 *********************************************************************
 * rba_Dme_OvlCalDisableCurrentCore.
 *
 * Deactivates all overlays on current core.
 * Function must not be called, if Overlay is inactive in rba_Dme driver
 * Function is only available on IFX architecture which implements local overlay mapping
 *
 * \param   void
 * \return  no return value (void)
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_OvlCalDisableCurrentCore(void)
{
    uint32 regOVCCON_u32 = 0;

    /* set start flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_OVSTP_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags */
    regOVCCON_u32 |= 1uL << rba_BswSrv_GetPhysCore();

    /* disable overlay areas of current core */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);

    return;
}

/**
 *********************************************************************
 * rba_Dme_EnableOverlayAreaCurrentCore - enable/disable Overlay Areas for current core.
 *
 * Activate and disable Overlay areas. OLDA overlay area is enabled if required.
 * Function must not be called, if Overlay is inactive in rba_Dme driver
 * Function is only available on IFX architecture which implements local overlay mapping
 *
 * \param   uint32 stOvlEnable_u32 - bits for new overlay active state.
 * \return
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_EnableOverlayAreaCurrentCore(uint32 stOvlEnable_u32)
{
    uint32 regOVCCON_u32 = 0;

    #if defined(RBA_MEMLAY_EDRAM_START) && defined(RBA_MEMLAY_OVERLAY_OLDA)
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        /* enable OLDA-area depending on global condition, as overlay for OLDA for can be disabled */
        stOvlEnable_u32 |= 1uL << (uint32)RBA_MEMLAY_OVERLAY_OLDA;
    }
    #endif

    /* it is ok to set OSEL bits for all cores, as concurrent set of overlay from other cores must be */
    /* prevented by spinlock to keep overlay setting active */
    RBA_DME_SET_ALL_OVC(OSEL, stOvlEnable_u32);

    /* set start flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_OVSTRT_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags */
    regOVCCON_u32 |= 1uL << rba_BswSrv_GetPhysCore();

    /* enable/disable overlay areas */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);

    return;
}
/* end #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif

/**
 *********************************************************************
 * rba_Dme_SetCalPageOvl.
 *
 * Activates overlays areas of selected calibration page.
 * If scheduling is active, the call must be protected by SchM_Enter_rba_Dme_SetCalPage()
 *
 * \param   const rba_Dme_tst* const Ram_cpcst - contains rba_Dme_pst for runtime reasons
 * \param   const uint32* ctCalPage_cu32 - requested page
 * \return  no return value
 * \retval  void
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_SetCalPageOvl(const rba_Dme_tst* const Ram_cpcst, const uint32 ctCalPage_cu32)
{
    if((Ram_cpcst->stEnable_u8 & RBA_DME_ENABLE_OVL) != 0u)
    {
        rba_Dme_EnableOverlayArea(Ram_cpcst->Ovl_st.stOvlEnable_au32[ctCalPage_cu32]);
    }
    return;
}

/**
 *********************************************************************
 * rba_Dme_EnableOverlayArea - enable/disable Overlay Areas.
 *
 * Activate and disable Overlay areas. OLDA overlay area is enabled if required.
 * On IFX also invalidates the data cache
 *
 * \param   uint32 stOvlEnable_u32 - bits for new overlay active state.
 * \return
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_EnableOverlayArea(uint32 stOvlEnable_u32)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    uint32 regOVCCON_u32 = 0;

    #if defined(RBA_MEMLAY_EDRAM_START) && defined(RBA_MEMLAY_OVERLAY_OLDA)
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        /* enable OLDA-area depending on global condition, as overlay for OLDA for can be disabled */
        stOvlEnable_u32 |= 1uL << (uint32)RBA_MEMLAY_OVERLAY_OLDA;
    }
    #endif

    RBA_DME_SET_ALL_OVC(OSEL, stOvlEnable_u32);

    /* set start flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_OVSTRT_POS;

    /* set DCACHE invalidation flag */
    regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

    /* set CPU select flags */
    regOVCCON_u32 |= (1uL << MCU_RB_NR_OF_AVL_CORES) - 1u;

    /* enable/disable overlay areas */
    RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);

    return;
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    uint32 regOvlEnable_u32 = 0;
    uint32 ctr_u32;

    /* swap order of enable bits as required by hardware */
    /* swap order of bits in each byte */
    for(ctr_u32 = 0; ctr_u32 < 8u; ctr_u32++)
    {
        regOvlEnable_u32 <<= 1u;
        regOvlEnable_u32 |= stOvlEnable_u32 & 0x01010101u;
        stOvlEnable_u32  >>= 1u;
    }
    /* swap order of bytes */
    regOvlEnable_u32 = rba_BswSrv_ByteOrderSwap32(regOvlEnable_u32);

    /* enable/disable overlay areas */
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    PFLASH_0.PFCRDE = regOvlEnable_u32;
    PFLASH_1.PFCRDE = regOvlEnable_u32;
    #else
    PFLASH.PFCRDE = regOvlEnable_u32;
    #endif
    rba_Dme_InvalidateDCache(); /* Todo: check, if synchronous invalidate for all cores is necessary */

    return;
}
#else
#error "Machine family not supported"
#endif

/**
 *********************************************************************
 * rba_Dme_ReadOvl - Copy Data from selected overlay page.
 *
 * Copy Data from selected overlay page.
 *   IFX: switch overlay setting to requested Core under spinlock protection.
 *   JDP: calculate RAM-redirection from configuration and use non-Overlay flash address for access.
 *
 * \param   UserData_pcst: data of user who requested copy action
 * \return  Request state out of RBA_DME_ST_.....
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
void rba_Dme_ReadOvl(const uint8* ReadData_pcu8, const uint32 ctCalPage_cu32, uint32 numRead_u32, uint8* DestBuffer_pu8)
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
{
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    while(numRead_u32 > 0u)
    {
        uint32 numISuspendData_u32;
        uint32 stEnable_u32;

        /* limit number of bytes to be copied with interrupts suspended */
        numISuspendData_u32 = RBA_DME_MIN(numRead_u32, 16u);

        /* next Block (if exist) */
        numRead_u32 -= numISuspendData_u32;
        /* BlockData_pu8 and DestBuffer_pu8 are updated by copy loop */

        /* Switch page and copy with interrupts suspended if any NOPTA emulation is configured */
        SchM_Enter_rba_Dme_SetCalPage(); /* Lock required to prevent race condition with setting Overlay */
        stEnable_u32 = Ram_cpst->stEnable_u8; /* stEnable has to be read under the same lock as rba_Dme_EnableOverlayAreaCurrentCore() */
        if((stEnable_u32 & RBA_DME_ENABLE_OVL) != 0u)
        {
            rba_Dme_EnableOverlayAreaCurrentCore(Ram_cpst->Ovl_st.stOvlEnable_au32[ctCalPage_cu32]);
        }

        /* copy content of computed block address and block length to buffer */
        /* numISuspendData_u32 is > 0 because numBlockData_u32 is always > 0 */
        /* rba_BswSrv_MemCopy8 is not used because it doesn't retain the modified values of DestBuffer_pu8 and BlockData_pu8. */
        do
        {
            *DestBuffer_pu8 = *ReadData_pcu8;
            DestBuffer_pu8++;
            ReadData_pcu8++;
            numISuspendData_u32--;
        } while(numISuspendData_u32 > 0u);

        if((stEnable_u32 & RBA_DME_ENABLE_OVL) != 0u)
        {
            rba_Dme_EnableOverlayAreaCurrentCore(Ram_cpst->Ovl_st.stOvlEnable_au32[Ram_cpst->ctCalPageEcu_u8]);
        }
        SchM_Exit_rba_Dme_SetCalPage();
    }
}
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
{
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    while(numRead_u32 > 0u)
    {
        rba_Dme_OvlSet_tst* OvlSet_pst;
        uint32              stOvlEnable_u32;
        uint32              numBlockData_u32;
        uint32              adrBlockData_u32;
        uint8*              BlockData_pcu8;

        OvlSet_pst       = &(Ram_cpst->Ovl_st.OvlSet_st);
        stOvlEnable_u32  = Ram_cpst->Ovl_st.stOvlEnable_au32[ctCalPage_cu32];
        numBlockData_u32 = numRead_u32;
        /* MISRA RULE 11.3 VIOLATION: cast of address required for function */
        adrBlockData_u32 = (uint32)ReadData_pcu8;

        /* Loop over allocated overlay sets. First set is always present */
        do
        {
            /* Address must fit and redirection address must not be zero */
            /* compare bits are set in OvlSet_pst->Mask_u32 */
            if(((stOvlEnable_u32 & 1u) != 0u) && (OvlSet_pst->adrRedirect_u32 != 0u))
            {
                uint32 numBlockLimit_u32;

                if((OvlSet_pst->Mask_u32 & adrBlockData_u32) < (OvlSet_pst->Mask_u32 & OvlSet_pst->adrTarget_u32))
                {
                    /* it is not overlayed, but Overlay areas are following */
                    numBlockLimit_u32 = (OvlSet_pst->Mask_u32 & OvlSet_pst->adrTarget_u32) - adrBlockData_u32;
                    /* limit block to the area for which the address calculation is valid */
                    numBlockData_u32  = RBA_DME_MIN(numBlockData_u32, numBlockLimit_u32);
                }
                else if((OvlSet_pst->Mask_u32 & adrBlockData_u32) == (OvlSet_pst->Mask_u32 & OvlSet_pst->adrTarget_u32))
                {
                    /* yes, it is overlayed */
                    adrBlockData_u32  = (OvlSet_pst->adrRedirect_u32 &  OvlSet_pst->Mask_u32) |
                                        (adrBlockData_u32            & ~OvlSet_pst->Mask_u32);
                    numBlockLimit_u32 = (~OvlSet_pst->Mask_u32 + 1u) -
                                        (adrBlockData_u32            & ~OvlSet_pst->Mask_u32);
                    /* limit block to the area for which the address calculation is valid */
                    numBlockData_u32  = RBA_DME_MIN(numBlockData_u32, numBlockLimit_u32);

                    break; /* first valid region is used */
                }
                else
                {
                    /* it is not overlayed, no action required */
                }
            }
            OvlSet_pst = OvlSet_pst->Next_pst;
            stOvlEnable_u32 >>= 1u;
        } while(OvlSet_pst != NULL_PTR);

        /* next Block (if exist) */
        numRead_u32   -= numBlockData_u32;
        ReadData_pcu8 += numBlockData_u32;
        /* DestBuffer_pu8 is updated by copy loop */

        /* ensure that flash is accessed without ouverlay-redirection */
        adrBlockData_u32 = rba_Dme_TranslateToNonOvl(adrBlockData_u32);
        /* MISRA RULE 11.3 VIOLATION: cast of address required for function */
        BlockData_pcu8 = (uint8*)adrBlockData_u32;

        /* copy content of computed block address and block length to buffer */
        /* numBlockData_u32 is > 0 because numRead_u32 is > 0 */
        /* rba_BswSrv_MemCopy8 is not used because it doesn't retain the modified values of DestBuffer_pu8. */
        do
        {
            *DestBuffer_pu8 = *BlockData_pcu8;
            DestBuffer_pu8++;
            BlockData_pcu8++;
            numBlockData_u32--;
        } while(numBlockData_u32 > 0u);
    }
}
#else
#error "Machine family not supported"
#endif

/**
 *********************************************************************
 * rba_Dme_WriteCopyOvl - Copy Flash Data to overlay RAM.
 *
 * Copy Flash Data to overlay RAM.
 * Must only be called from rba_Dme_Background_Proc().
 *
 * \param   UserData_pcst: data of user who requested copy action
 * \return  Request state out of RBA_DME_ST_.....
 * \retval  uint32
 * \seealso
 * \usedresources
 *********************************************************************
 */
uint32 rba_Dme_WriteCopyOvl(const rba_Dme_UserData_tst *UserData_pcst)
{
    uint32 stRequest_u32;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    stRequest_u32 = RBA_DME_ST_OUT_OF_RAM;

    if((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_OVL) != 0u)
    {
        uint32 ctCalPage_u32;
        uint32 adrBlockData_u32;

        ctCalPage_u32    = UserData_pcst->ctCalPage_u8;
        adrBlockData_u32 = UserData_pcst->adrRequest_u32 + UserData_pcst->numBytesProcessed_u32;

        /* vector table redirection to non-RAM is only used for variant dataset */
        #ifdef RBA_MEMLAY_VDS_START
        {
            rba_Dme_PtaGroup_tst PtaGroup_st;

            PtaGroup_st = rba_Dme_GetPtaGroup(adrBlockData_u32);

            if((PtaGroup_st.ctGroup_s32 >= 0) &&
               (PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
            {
                /* calculate pta block address: cached addresses only. */
                /* It can be safely assumed, that vector is not redirected to calibration RAM */
                adrBlockData_u32 = (adrBlockData_u32 - rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32]) +
                                   Ram_cpst->Pta_st.adrPage_apu32[ctCalPage_u32][PtaGroup_st.ctGroup_s32];
            }
        }
        #endif

        if(Ram_cpst->CopyDestStart_pu32 == NULL_PTR)
        {
            /* copying not yet started, allocate memory for calibration data */
            /* rba_Dme_OvlAlloc allocates non-cached LMU+EDRAM memory */
            if(rba_Dme_OvlAlloc(Ram_cpst, adrBlockData_u32) != 0u)
            {
                stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY_OVL;
            }
        }
        else
        {
            /* initialize overlay area */
            uint32  numCopy_u32;
            uint32  adrSrc_u32;
            uint32  adrDest_u32;

            stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COPY_OVL;

            /* align source address to size */
            adrBlockData_u32 = adrBlockData_u32 & ~(Ram_cpst->numCopy_u32 - 1u);

            /* allocation successful: copy elements which are not yet copied */
            numCopy_u32 = Ram_cpst->numCopy_u32 - Ram_cpst->numCopyDone_u32;

            /* MISRA RULE 11.3 VIOLATION: cast is required by function */
            adrDest_u32 = (uint32)Ram_cpst->CopyDestStart_pu32 + Ram_cpst->numCopyDone_u32;
            adrSrc_u32 = adrBlockData_u32 + Ram_cpst->numCopyDone_u32;

            if(adrSrc_u32 <= Ram_cpst->adrCopyFlashLimit_u32)
            {
                /* area before end of valid Flash content: copy data */
                uint32* Src_pu32;
                uint32* Dest_pu32;

                /* limit number of bytes to be copied to valid flash data (adrCopyFlashLimit_u32 is last readable address) */
                numCopy_u32 = RBA_DME_MIN(numCopy_u32, ((Ram_cpst->adrCopyFlashLimit_u32 + 1u) - adrSrc_u32));

                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                /* Use NonCached addresses for write accesses, as write flush would be more complicated */
                adrDest_u32 = rba_Dme_TranslateToNonCached(adrDest_u32);
                #endif

                #if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
                /* Using NonOvl source address */
                adrSrc_u32 = rba_Dme_TranslateToNonOvl(adrSrc_u32);
                #endif

                /* MISRA RULE 11.3 VIOLATION: cast is required by function */
                Dest_pu32 = (uint32*)adrDest_u32;
                Src_pu32  = (uint32*)adrSrc_u32;

                /* limit number of bytes to be copied */
                numCopy_u32 = RBA_DME_MIN(numCopy_u32, RBA_DME_NUM_MAX_COPY);

                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                SchM_Enter_rba_Dme_SetCalPage();
                /* RAM to RAM copy cannot happen, unless memory is released again (not yet implemented) */
                rba_Dme_OvlCalDisableCurrentCore();
                #endif

                /* copy data to RAM: 64 bit copy is possible, as minimum Overlay alignment is 0x20/32 bytes on all devices*/
                #if (RBA_DME_MIN_OVLSIZE < 8)
                #  error "rba_BswSrv_MemCopy64 requires RBA_DME_MIN_OVLSIZE >= 8"
                #endif
                /* MR12 RULE 11.5 VIOLATION: cast is required by function */
                rba_BswSrv_MemCopy64((void*)Dest_pu32, (void*)Src_pu32, numCopy_u32);

                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                rba_Dme_EnableOverlayAreaCurrentCore(Ram_cpst->Ovl_st.stOvlEnable_au32[Ram_cpst->ctCalPageEcu_u8]);
                SchM_Exit_rba_Dme_SetCalPage();
                #endif
            }
            else
            {
                /* area after end of valid Flash content: initialize RAM */
                uint32* Dest_pu32;

                #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
                /* Use NonCached addresses for write accesses, as write flush would be more complicated */
                adrDest_u32 = rba_Dme_TranslateToNonCached(adrDest_u32);
                #endif

                /* MISRA RULE 11.3 VIOLATION: cast is required by function */
                Dest_pu32 = (uint32*)adrDest_u32;

                /* limit number of bytes to be copied: Us higher limit, as no slow Flash read and no locking is required */
                numCopy_u32 = RBA_DME_MIN(numCopy_u32, RBA_DME_NUM_MAX_COPY * 4u);

                /* initialize RAM */
                rba_BswSrv_MemSet32(Dest_pu32, 0u, numCopy_u32);
            }

            Ram_cpst->numCopyDone_u32 += numCopy_u32;

            /* Open point: what happens, when there is a older, smaller block already overlayed
               in this memory area. Register and memory wasted! Trap on TC 1.6 architecture! Can only happen, when memory is
               released again (not yet implemented) */
            if(Ram_cpst->numCopyDone_u32 >= Ram_cpst->numCopy_u32)
            {
                /* allocate overlay register after block has been copied */
                /* both pages use the same overlay registers */
                uint32 stOvlEnable_u32;
                rba_Dme_OvlSet_tst* OvlSetPrev_ps = NULL_PTR;
                rba_Dme_OvlSet_tst* OvlSet_pst    = &(Ram_cpst->Ovl_st.OvlSet_st);

                stOvlEnable_u32 = Ram_cpst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_0] |
                                  Ram_cpst->Ovl_st.stOvlEnable_au32[RBA_DME_PAGE_1];

                /* ensure, that there is at least one overlay register set free */
                #if (RBA_MEMLAY_NUM_OVERLAY_CAL >= 32)
                if(stOvlEnable_u32 != 0xFFFFFFFFu)
                #else
                if(stOvlEnable_u32 < ((1uL << RBA_MEMLAY_NUM_OVERLAY_CAL) - 1u))
                #endif
                {
                    uint32 ctOvlArea_u32     = 0;
                    uint32 OvlEnableMask_u32 = 1;
                    /* Loop over allocated overlay sets. First set is always present */
                    do
                    {
                        if((stOvlEnable_u32 & OvlEnableMask_u32) == 0u)
                        {
                            /* current overlay area is available, but not yet used: use it! */
                            /* MISRA RULE 58 VIOLATION: break required to simplify code */
                            break;
                        }
                        OvlSetPrev_ps = OvlSet_pst;
                        OvlSet_pst    = OvlSet_pst->Next_pst;
                        ctOvlArea_u32++;
                        OvlEnableMask_u32 <<= 1u;
                    } while(OvlSet_pst != NULL_PTR);

                    /* allocate memory, if required */
                    if(OvlSet_pst == NULL_PTR)
                    {
                        /* MISRA RULE 11.4 VIOLATION: cast is required by function */
                        OvlSet_pst = (rba_Dme_OvlSet_tst*)rba_Dme_Alloc(sizeof(rba_Dme_OvlSet_tst));
                        if(OvlSet_pst != NULL_PTR)
                        {
                            /* add to link chain */
                            OvlSet_pst->Next_pst = NULL_PTR;
                            /* force init before adding to link chain */
                            RBA_BSWSRV_SET_SEQUENCE_POINT();
                            OvlSetPrev_ps->Next_pst = OvlSet_pst;
                        }
                    }

                    /* allocation not required or successful */
                    if(OvlSet_pst != NULL_PTR)
                    {
                        /* fill overlay register mirror */
                        /* redirected to: */
                        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
                        OvlSet_pst->adrRedirect_u32 = (uint32)Ram_cpst->CopyDestStart_pu32;
                        /* redirected from: */
                        OvlSet_pst->adrTarget_u32   = adrBlockData_u32; /* IFX: always segment 8 */
                                                                        /* JDP: always overlayed Flash address */
                        OvlSet_pst->Mask_u32        = ~(Ram_cpst->numCopy_u32 - 1u);

                        SchM_Enter_rba_Dme_SetCalPage(); /* Lock required to prevent race condition with other page switch actions */
                        /* Set new ovl area. DCACHE is invalidated */
                        rba_Dme_SetOvlArea(OvlSet_pst, ctOvlArea_u32);
                        /* force write order: register mirror must be set before area is activated */
                        RBA_BSWSRV_SET_SEQUENCE_POINT();
                        Ram_cpst->Ovl_st.stOvlEnable_au32[ctCalPage_u32] |= OvlEnableMask_u32;
                        /* immediately enable the new overlay area to get a consistent behaviour with parts already emulated in RAM */
                        rba_Dme_SetCalPageOvl(Ram_cpst, Ram_cpst->ctCalPageEcu_u8); /* may also invalidate data cache */
                        SchM_Exit_rba_Dme_SetCalPage();

                        /* OVL area is in RAM now, continue with compare */
                        stRequest_u32 = RBA_DME_ST_BUSY_WRITE_COMPARE;
                    }
                    else
                    {
                        /* OVL area cannot be used for emulation, as there is no memory free. */
                        /* Allocated memory is lost until next calibration reset */
                        #ifdef RBA_DME_DEBUG
                        RBA_BSWSRV_DEBUG_HALT();
                        #endif
                        stRequest_u32 = RBA_DME_ST_OUT_OF_RAM;
                    }
                }
                else
                {
                    /* OVL area cannot be used for emulation, as there is no overlay register set free. */
                    /* Allocated memory is lost until next calibration reset */
                    #ifdef RBA_DME_DEBUG
                    RBA_BSWSRV_DEBUG_HALT();
                    #endif
                    stRequest_u32 = RBA_DME_ST_OUT_OF_RAM;
                }
                Ram_cpst->CopyDestStart_pu32 = NULL_PTR;
            }
        }
    }

    #ifdef RBA_DME_DEBUG
    if(stRequest_u32 == RBA_DME_ST_OUT_OF_RAM)
    {
        RBA_BSWSRV_DEBUG_HALT();
    }
    #endif

    return stRequest_u32;
}
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/* end: #ifdef RBA_DME_OVL */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
