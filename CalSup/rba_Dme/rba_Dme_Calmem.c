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
#include "rba_BswSrv.h"
#include "rba_MemLay.h"
#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  include RBA_REG_SCU_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  include RBA_REG_PFLASH_H /* contains cal remap = overlay registers */
#endif

#ifdef RBA_MEMLAY_EDRAM_START
#  include "rba_Eec.h"
#endif
#ifdef RBA_DME_CFG_ETKS_ENABLE
#  include "rba_Etks.h"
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

/* MISRA RULE 8.8 VIOLATION: no external declarations, variables must only be accessed via pointer */
#define RBA_DME_START_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"
rba_Dme_tst rba_Dme_InternalRam_st;
#define RBA_DME_STOP_SEC_PROTRAM_UNSPECIFIED
#include "rba_Dme_MemMap.h"

#ifdef RBA_MEMLAY_EDRAM_START
/* MISRA RULE 8.8 VIOLATION: no external declarations, variables must only be accessed via pointer */
#  define RBA_DME_START_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
rba_Dme_tst rba_Dme_EdRam_st;
#  define RBA_DME_STOP_SEC_EDRAM_STANDBY
#  include "rba_Dme_MemMap.h"
#endif

#define RBA_DME_START_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"
/* Each array must have RBA_DME_NUM_CAL_RAM_FREE elements */
/* Non overlay capable memory must be specified first! Used in rba_Dme_Alloc and rba_Dme_OvlAlloc! */
/* The structure must be global, as it has to be patched by EHOOKS tool */
const rba_Dme_CalibrationRam_tst rba_Dme_CalibrationRam_cst =
{
    /* IntRam_ast */
    /* calibration RAM available in series ECU: use internal protected RAM only */
    /* calibration memory is not deleted at SW-Reset */
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    {
        /* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
        #ifdef RBA_MEMLAY_RAM0_START
        {
            (const uint32)__RAM0_FREE_START,
            (const uint32)__RAM0_FREE_END + 0x01u + RBA_DME_IS_OVL
        },
        #endif
        #ifdef RBA_MEMLAY_RAM1_START
        {
            (const uint32)__RAM1_FREE_START,
            (const uint32)__RAM1_FREE_END + 0x01u + RBA_DME_IS_OVL
        },
        #endif
        #ifdef RBA_MEMLAY_RAM2_START
        {
            (const uint32)__RAM2_FREE_START,
            (const uint32)__RAM2_FREE_END + 0x01u + RBA_DME_IS_OVL
        },
        #endif
        #ifdef RBA_MEMLAY_SYSRAM_START
        {
            (const uint32)__SYSRAM_FREE_START,
            (const uint32)__SYSRAM_FREE_END + 0x01u + RBA_DME_IS_OVL
        },
        #endif
        /* MISRA RULE 9.2 VIOLATION: default initialization is intended */
    },
    #elif(MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    /* core local RAM is not overlay capable */
    /* RAM0/RAM1/RAM2/OVRAM cannot be used for calibration on JDP, as this memories are not reliably valid after a reset */
    {
        /* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
        #if(RBA_MEMLAY_DS0_START >= RBA_DME_PFLASH_0_START)
        /* Dataset starts in PFLASH_0: only SYSRAM can be used for Overlay */
        {
            (const uint32)__SYSRAM2_FREE_START,
            (const uint32)__SYSRAM2_FREE_END + 0x01u
        },
        {
            (const uint32)__SYSRAM_FREE_START,
            (const uint32)__SYSRAM_FREE_END + 0x01u + RBA_DME_IS_OVL
        }
        #else
        /* Dataset starts in PFLASH_1: only SYSRAM2 can be used for Overlay */
        {
            (const uint32)__SYSRAM_FREE_START,
            (const uint32)__SYSRAM_FREE_END + 0x01u
        },
        {
            (const uint32)__SYSRAM2_FREE_START,
            (const uint32)__SYSRAM2_FREE_END + 0x01u + RBA_DME_IS_OVL
        }
        #endif
        /* MISRA RULE 9.2 VIOLATION: default initialization is intended */
    },
    #elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* core local RAM is not overlay capable */
    /* RAM0/RAM1/RAM2/OVRAM cannot be used for calibration on JDP, as this memories are not reliably valid after a reset */
    {
        /* IGNORE RULE 685,306: addresses are definitely constant expressions, cast is required for import of linker labels */
        #ifdef RBA_MEMLAY_SYSRAM_START
        {
            (const uint32)__SYSRAM_FREE_START,
            (const uint32)__SYSRAM_FREE_END + 0x01u + RBA_DME_IS_OVL
        }
        #elif (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV1)
        {
            (const uint32)__RAM0_FREE_START,
            (const uint32)__RAM0_FREE_END + 0x01u + RBA_DME_IS_OVL /* SYSRAM is renamed to RAM0 on JDP Dev1 and is overlay capable */
        }
        #else
        #  error "No valid memory layout"
        #endif
        /* MISRA RULE 9.2 VIOLATION: default initialization is intended */
    },
    #else
    #  error "Machine family not supported"
    #endif

    /* EdRam_ast */
    /* calibration RAM in case of ED present: use ED-RAM only */
    /* calibration data is retained over Power-On reset */
    #ifdef RBA_MEMLAY_EDRAM_START
    {
        /* MISRA RULE 11.3 VIOLATION: cast is required for import of linker labels */
        /* EDRAM areas must be specified with descending addresses for allocation from rba_Eec driver. */
        {
            (RBA_MEMLAY_EDRAM_START/2u) + ((RBA_MEMLAY_EDRAM_END + 1u)/2u),
            RBA_MEMLAY_EDRAM_DYN_END + 1u + RBA_DME_IS_OVL
        },
        {
            RBA_MEMLAY_EDRAM_DYN_START,
            (RBA_MEMLAY_EDRAM_START/2u) + ((RBA_MEMLAY_EDRAM_END + 1u)/2u) + RBA_DME_IS_OVL
        }
    },
    #endif
};
#define RBA_DME_STOP_SEC_CONST_UNSPECIFIED
#include "rba_Dme_MemMap.h"

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 ***************************************************************************************************
 * rba_Dme_CalMemSelect - select calibration memory.
 *
 * Select calibration memory .
 * Only one memory type is active at a time. Must only be called in DME init.
 * Priority in descending order:
 *  - Emulation Device (ED)
 *  - internal RAM (lowest priority)
 *
 * \return  pointer to calibration memory description
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
rba_Dme_tst* rba_Dme_CalMemSelect(void)
{
    rba_Dme_tst* Ram_pst;

    #ifdef RBA_MEMLAY_EDRAM_START
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        #ifdef RBA_DME_CFG_ETKS_ENABLE
        /* Todo: move to ETKS driver */
        if(rba_Etks_IsActive() != 0u)
        {
            if(rba_Eec_AllocateCalRam(RBA_MEMLAY_EDRAM_START) != RBA_MEMLAY_EDRAM_START)
            {
                /* break on invalid configuration: ED-RAM is not completely available */
                /* e.g. used by trace */
                RBA_BSWSRV_DEBUG_HALT();
            }
        }
        #endif

        /* Mark DME configuration in internal RAM as invalid to prevent future usage */
        rba_Dme_InternalRam_st.stReset_u8 = 1;
        /* Always use DME configuration in EDRAM if EDRAM is present. Even with ETKS present. */
        /* Same behaviour as for other external calibration hardware which do not support early detection at boot time (e.g. VX1000) */
        Ram_pst = &rba_Dme_EdRam_st;
    }
    else
    #endif
    {
        /* DME configuration in EDRAM is automatically invalidated by EDRAM initialization */
        /* Use DME configuration in internal RAM */
        Ram_pst = &rba_Dme_InternalRam_st;
    }

    return Ram_pst;
}

/**
 ***************************************************************************************************
 * rba_Dme_CalMemInitList - generate free list of calibration memory.
 *
 * generate free list of calibration memory depending on memory type (internal, ED).
 * rba_Dme_CalMemInitList is only available, if any serial calibration is configured
 *
 * \param   CalibrationRamFree_pst: pointer to start of free list
 * \param   stEnable_u32: calibration enable flags
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
void rba_Dme_CalMemInitList(rba_Dme_CalibrationRamArea_tst* CalibrationRamFree_pst, uint32 stEnable_u32)
{
    /* Initialize free-list depending on enable flags */
    if((stEnable_u32 & (RBA_DME_ENABLE_OVL | RBA_DME_ENABLE_PTA)) != 0u)
    {
        /* at least one calibration method is available */
        #ifdef RBA_MEMLAY_EDRAM_START
        if((stEnable_u32 & RBA_DME_ENABLE_EDRAM) != 0u)
        {
            /* Emulation Device RAM available */
            /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32((uint32*)CalibrationRamFree_pst,
                                 (const uint32*)&rba_Dme_CalibrationRam_cst.EdRam_ast[0],
                                 sizeof(rba_Dme_CalibrationRam_cst.EdRam_ast));
        }
        else
        #endif
        {
            /* use internal Ram */
            /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
            rba_BswSrv_MemCopy32((uint32*)CalibrationRamFree_pst,
                                 (const uint32*)&rba_Dme_CalibrationRam_cst.IntRam_ast[0],
                                 sizeof(rba_Dme_CalibrationRam_cst.IntRam_ast));
        }
    }
    else
    {
        /* Do not provide CALMEM if all calibration methods are disabled */
        /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
        rba_BswSrv_MemSet32((uint32*)CalibrationRamFree_pst, 0, sizeof(rba_Dme_CalibrationRam_cst.IntRam_ast));
    }
    return;
}
#endif

/**
 ***************************************************************************************************
 * rba_Dme_CalcMemFree - calculate number of bytes available for calibration.
 *
 * Calculate number of bytes available for calibration.
 * \param   CalibrationRamFree_pst: pointer to start of free list
 * \return  free calibration memory in Bytes
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
void rba_Dme_CalcMemFree(const rba_Dme_CalibrationRamArea_tst* CalibrationRamFree_pcst)
{
    uint32 numBytesAvailable_u32    = 0;
    #ifdef RBA_DME_OVL
    uint32 numBytesAvailableOvl_u32 = 0;
    #endif
    uint32 ct_u32;

    for(ct_u32 = 0; ct_u32 < RBA_DME_NUM_CAL_RAM_FREE; ct_u32++)
    {
        uint32 adrNext_u32;

        /* clear Overlay bit(s) */
        adrNext_u32 = CalibrationRamFree_pcst->adrNext_u32 & ~RBA_DME_IS_OVL;

        /* sum amount of free memory */
        numBytesAvailable_u32 += adrNext_u32 - CalibrationRamFree_pcst->adrStart_u32;

        #ifdef RBA_DME_OVL
        /* Overlay bit is set: memory can be used for Overlay */
        if(adrNext_u32 != CalibrationRamFree_pcst->adrNext_u32)
        {
            numBytesAvailableOvl_u32 += adrNext_u32 - CalibrationRamFree_pcst->adrStart_u32;
        }
        #endif

        CalibrationRamFree_pcst++;
    }

    rba_Dme_numBytesAvailable    = numBytesAvailable_u32;
    #ifdef RBA_DME_OVL
    rba_Dme_numBytesAvailableOvl = numBytesAvailableOvl_u32;
    #endif
}
#endif

/**
 *********************************************************************
 * rba_Dme_Alloc - allocates memory for pta.
 *
 * Searches in all memory areas for free memory and returns the start
 * address of this free memory. It also updates the free memory list.
 * Allocation of Overlay RAM starts at the upper address of the block.
 * the blocks are searched in descending order.
 * Must only be called from rba_Dme_Background_Proc().
 * Returns noncached LMU+EDRAM addresses.
 *
 * \param   uint32 numReqSize_u32: number of requested bytes
 * \return  start address of free memory (4 Byte aligned) or zero if not enough mem avail.
 * \retval  uint32
 * \seealso rba_Dme_OvlAlloc
 * \usedresources
 *********************************************************************
 */
#if defined(RBA_DME_OVL) || defined(RBA_DME_PTA_WRITE)
uint32* rba_Dme_Alloc(uint32 numReqSize_u32)
{
    uint32  adrAlloc_u32;
    uint32  ct_u32;
    rba_Dme_CalibrationRamArea_tst* RamFree_pst;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    /* round up size to full 4 bytes */
    numReqSize_u32 = (numReqSize_u32 + 3u) & ~3uL;

    adrAlloc_u32 = 0u;

    RamFree_pst = &(Ram_cpst->RamFree_ast[0]);

    /* Ram for PTA is used from the beginning whereas Ram for Overlay is used from the end. */
    /* However, both use the memory blocks in ascending order  */
    /* Non overlay capable memory is specified first in rba_Dme_CalMemInitList! */
    /* Checking for non OVL-RAM first therefore only requires checking from first entry */
    for(ct_u32 = 0; ct_u32 < RBA_DME_NUM_CAL_RAM_FREE; ct_u32++)
    {
        uint32 adrStart_u32 = RamFree_pst->adrStart_u32;
        uint32 adrNext_u32;
        uint32  numBytesAvailable_u32;

        /* Allocation of EDRAM from rba_Eec: ensure compatibility to debugger trace */
        #ifdef RBA_MEMLAY_EDRAM_START
        if((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_EDRAM) != 0u)
        {
            if((Ram_cpst->adrEdramAllocStart_u32 == 0u) ||
               (Ram_cpst->adrEdramAllocStart_u32 > adrStart_u32))
            {
                Ram_cpst->adrEdramAllocStart_u32 = rba_Eec_AllocateCalRam(adrStart_u32);
                if(Ram_cpst->adrEdramAllocStart_u32 > adrStart_u32)
                {
                    break; /* break after allocation has failed, adrAlloc_u32 is still 0 */
                }
            }
        }
        #endif

        /* Do allocation from free RAM available for Dme */
        adrNext_u32 = RamFree_pst->adrNext_u32 & ~0x01uL;
        numBytesAvailable_u32 = adrNext_u32 - adrStart_u32;
        if(numBytesAvailable_u32 >= numReqSize_u32)
        {
            adrAlloc_u32 = adrStart_u32;
            RamFree_pst->adrStart_u32 = adrAlloc_u32 + numReqSize_u32;

            /* calculate amount of free RAM. There is no alignment loss like in OVL */
            #ifdef RBA_DME_OVL
            /* last bit is set: memory can be used for Overlay -> reduce Overlay RAM */
            if(adrNext_u32 != RamFree_pst->adrNext_u32)
            {
                rba_Dme_numBytesAvailableOvl -= numReqSize_u32;
            }
            #endif
            rba_Dme_numBytesAvailable -= numReqSize_u32;

            /* MISRA RULE 14.6 VIOLATION: second break statement is required for readable code here */
            break; /* break after allocation is stored in adrAlloc_u32 */
        }
        RamFree_pst++;
    }

    /* MISRA RULE 11.3 VIOLATION: cast required by interface */
    return (uint32*)adrAlloc_u32;
}
#endif

/**
 \api
 ***************************************************************************************************
 * rba_Dme_Shutdown - shutdown calibration memory for data retention.
 *
 * shutdown calibration memory for data retention. Must only be called in shutdown case with interrupts disabled.
 * No rba_Dme services or processes must be called after this point.
 * Calibration data is switched back to Flash Reference.
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_Shutdown(void)
{
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    #ifdef RBA_MEMLAY_EDRAM_START
    /* if available, EDRAM is used for rba_Dme_pst */
    if(rba_Eec_EdRamAvailable() != 0u)
    {
        /* data retention is only implemented for EDRAM */
        #ifdef RBA_DME_DATA_RETENTION_RAM
        uint32* Check_pu32;

        /* only calculate data retention checksum if EDRAM is really used. */
        /* This provides compatibility to debugger trace and external calibration tools */
        if((Ram_cpst->stEnable_u8 & RBA_DME_ENABLE_EDRAM) != 0u)
        {
            if(Ram_cpst->adrEdramAllocStart_u32 != 0u)
            {
                /* calculate checksum of data memory if memory was allocated  */
                uint32 numCheckBytes_u32 = (RBA_MEMLAY_EDRAM_DYN_END + 1u) - Ram_cpst->adrEdramAllocStart_u32;
                /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
                Check_pu32 = (uint32*)(Ram_cpst->adrEdramAllocStart_u32);
                Ram_cpst->DataRetentionChecksum_u32 = rba_Dme_FastCheckSum32(Check_pu32, numCheckBytes_u32, 0xFFFFFFFFu);
            }
        }
        else
        {
            Ram_cpst->stReset_u8 = 1u; /* ensure proper reset */
            RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */
        }

        /* calculate checksum of DME ram structure. */
        /* BlockRetentionChecksum_u32 is set to 0 during rba_Dme_Core0_Init */
        /* Do calculation even if RBA_DME_ENABLE_EDRAM is not set to keep this information in EDRAM */
        /* MISRA RULE 11.4 VIOLATION: cast cannot be avoided here */
        Check_pu32 = (uint32*)Ram_cpst;
        Ram_cpst->BlockRetentionChecksum_u32 = rba_Dme_FastCheckSum32(Check_pu32, sizeof(rba_Dme_tst), 0xFFFFFFFFu);

        #else
        Ram_cpst->stReset_u8 = 1u; /* ensure proper reset */
        #endif

        /* Calculate checksum for standby areas in EDRAM. */
        /* This standby areas must always be present and are therefore not depending on RBA_DME_DATA_RETENTION_RAM */
        /* MISRA RULE 11.3 VIOLATION: cast required for linker label import */
        RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */
        rba_Dme_EdRamStandbyCs_u32 = rba_Dme_FastCheckSum32(__EDRAM_STANDBY_START, (uint32)__EDRAM_STANDBY_SIZE, 0xFFFFFFFFu);

        #ifdef RBA_MEMLAY_EDRAM_FIXCAL_START
        /* MISRA RULE 11.3 VIOLATION: cast required for linker label import */
        RBA_BSWSRV_SET_SEQUENCE_POINT(); /* ensure that write order is not changed by the compiler */
        rba_Dme_EdRamFixCalCs_u32  = rba_Dme_FastCheckSum32(__EDRAM_FIXCAL_START, (uint32)__EDRAM_FIXCAL_SIZE, 0xFFFFFFFFu);
        #endif
    }
    #endif

    /* Switch all calibration redirection back to FLASH contents to prevent traps at following calibration data accesses. */
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    /* Disable all overlay areas. This is valid for overlay used by DME, ETKS or any other calibration interface. */
    /* Measurement points redirected by overlay are read only again! */
    /* Set DCACHE invalidation flag */
    /* All SHOVENx bits are 0 */
    {
        uint32 regOVCCON_u32 = 1uL << RBA_REG_SCU_OVCCON_OVSTP_POS;

        /* set DCACHE invalidation flag */
        regOVCCON_u32 |= 1uL << RBA_REG_SCU_OVCCON_DCINVAL_POS;

        /* set CPU select flags */
        regOVCCON_u32 |= (1uL << MCU_RB_NR_OF_AVL_CORES) - 1u;

        /* disable all overlay areas */
        RBA_DME_SET_SCU_OVCCON(regOVCCON_u32);
    }
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
    /* disable all overlay areas */
    #if (MCU_RB_MACHINE_TYPE == MCU_RB_ST_UC1_DEV3PLUS_C1)
    PFLASH_0.PFCRDE = 0u;
    PFLASH_1.PFCRDE = 0u;
    #else
    PFLASH.PFCRDE = 0u;
    #endif

    /* make changes definitely available */
    rba_Dme_InvalidateDCache();
#else
#error "Machine family not supported"
#endif

    /* Disable all PTA calibration redirections. */
    #ifdef RBA_DME_PTA_INIT
    {
        uint32 adrVectTab_u32;

        /* switch to reference vector table during reset for fast reset reaction. */
        /* MISRA RULE 11.3 VIOLATION: cast is required by function */
        adrVectTab_u32 = (uint32)Ram_cpst->Pta_st.adrVectTabReference_pu32;

        #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
        {
            uint32 PswTemp_u32;
            /* redirect segment 8/9 access to segment A/B to disable cache or data read buffer. This is better for runtime */
            adrVectTab_u32 = rba_Dme_TranslateToNonCached(adrVectTab_u32);

            /* MR12 RULE 9.1,1.2 VIOLATION: Misra checker doesn't know assembler */
            PswTemp_u32 = RBA_BSWSRV_IFX_MFCR(RBA_REG_CSFR_PSW_MXCR_OFFSET);                                     /* save PSW     */
            RBA_BSWSRV_IFX_MTCR(RBA_REG_CSFR_PSW_MXCR_OFFSET, (PswTemp_u32 | (1uL << RBA_REG_CSFR_PSW_GW_POS))); /* set bit GW   */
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
    }
    #endif

    /* EDRAM is not any more accessible after following rba_Eec_Shudown: ensure same behaviour in series device as in emulation devices. */
    rba_Dme_pst = NULL_PTR;

    return;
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
