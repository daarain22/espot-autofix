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
 * global variables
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
 * rba_Dme_GetCurrentBlock - gets address and size of DME-block.
 *
 * Calculates the physical address of the memory block requested by the given UserData_pcst
 * according to the current PTA and OVL setting. Also returns whether the resulting
 * address is relocated to RAM.
 * TriCore:
 *   All address calculations and comparisons are done on segment 8.
`*   UserData_pcst->adrRequest_u32 must use segment 8 addresses only.
 *
 * \param       const rba_Dme_UserData_tst* UserData_pcst
 * \retval      rba_Dme_MemoryBlock_tst - Cached flash segment or RAM address
 * \seealso
 * \usedresources
 *********************************************************************
 */
rba_Dme_MemoryBlock_tst rba_Dme_GetCurrentBlock(const rba_Dme_UserData_tst* UserData_pcst)
{
    rba_Dme_MemoryBlock_tst MemBlock_st;
    uint32 adrBlockData_u32  = UserData_pcst->adrRequest_u32 + UserData_pcst->numBytesProcessed_u32;
    uint32 numBlockData_u32 = UserData_pcst->numBytes_u32  - UserData_pcst->numBytesProcessed_u32;
    uint32 ctCalPage_u32    = UserData_pcst->ctCalPage_u8;
    uint32 stIsRAM_u32 = 0u;
    rba_Dme_tst* const Ram_cpst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */

    #ifdef RBA_DME_CYCLIC_CALIBRATION
    uint32 stIsPtaArea = 0u;
    #endif

    #ifdef RBA_DME_PTA_READ
    {
        rba_Dme_PtaGroup_tst PtaGroup_st;
        uint32 numPtaData_u32;

        PtaGroup_st = rba_Dme_GetPtaGroup(adrBlockData_u32);
        numPtaData_u32 = PtaGroup_st.adNextGroup_u32 - adrBlockData_u32;

        if((PtaGroup_st.ctGroup_s32 >= 0) &&
           (PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
        {
            /* index is a valid index of a PTA group */
            uint32 adrPtaGroup_u32 = Ram_cpst->Pta_st.adrPage_apu32[ctCalPage_u32][PtaGroup_st.ctGroup_s32];
            adrBlockData_u32 = (adrBlockData_u32 - rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32]) +
                               adrPtaGroup_u32;

            #if defined(RBA_DME_PTA_WRITE)
            if(Ram_cpst->Pta_st.adrVectTabReference_pu32[PtaGroup_st.ctGroup_s32] != adrPtaGroup_u32)
            {
                /* RAM is already emulated by PTA_WRITE */
                stIsRAM_u32 = 1u;
            }

            #ifdef RBA_DME_CYCLIC_CALIBRATION
            #ifdef RBA_MEMLAY_DS1_START
            /* additional vector for unused area between DS0 and DS1 cannot be emulated by PTA */
            /* this vector is generated in locate.inv by LONG(__PTA_DATA0_END + 1) */
            if(rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32] != ((uint32)__PTA_DATA0_END + 1u))
            #endif
            {
                /* remember, if data could be emulated by PTA */
                stIsPtaArea = 1;
            }
            #endif

            /* RBA_DME_PTA_WRITE */
            #endif
        }

        /* limit block to the area for which the address calculation is valid */
        numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, numPtaData_u32);
    }
    /* end: ifdef RBA_DME_PTA_READ */
    #endif

    #ifdef RBA_DME_OVL
    if(stIsRAM_u32 == 0u)
    {
        rba_Dme_OvlSet_tst* OvlSet_pst;
        uint32              stOvlEnable_u32;

        OvlSet_pst      = &(Ram_cpst->Ovl_st.OvlSet_st);
        stOvlEnable_u32 = Ram_cpst->Ovl_st.stOvlEnable_au32[ctCalPage_u32];

        /* Loop over allocated overlay sets. First set is always present */
        do
        {
            uint32 numBlockLimit_u32;

            /* Address must fit and redirection address must not be zero */
            /* compare bits are set in OvlSet_pst->Mask_u32 */
            if(((stOvlEnable_u32 & 1u) != 0u) && (OvlSet_pst->adrRedirect_u32 != 0u))
            {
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
                    numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, numBlockLimit_u32);

                    #ifdef RBA_DME_CYCLIC_CALIBRATION
                    /* detect active overlay emulation if:                  */
                    /*  - cyclic calibration is not requested or            */
                    /*  - address is not in DSERAP area or                  */
                    /*  - ECU is not in general cyclic calibration mode     */
                    if((UserData_pcst->stRequestCyclicCal_u8 == FALSE) ||
                       (stIsPtaArea == 0u) ||
                       (Ram_cpst->stCyclicCal_u8 == FALSE) ||
                       (Ram_cpst->stCyclicCalOvl_u8 != FALSE))
                    #endif
                    {
                        stIsRAM_u32 = 1u;
                    }
                    /* first valid region is used */
                    break;
                }
                else 
                {
                    /* it is not overlayed, no action required */
                }
            }
            OvlSet_pst = OvlSet_pst->Next_pst;
            stOvlEnable_u32 >>= 1u;
        } while(OvlSet_pst != NULL_PTR);
    }
    /* end: ifdef RBA_DME_OVL */
    #endif

    /* Limit size to a 16 Bit value. This allows to use an efficient 64 bit return structure */
    numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, 0xffffu);

    /* If stIsRAM_u16 != 0 then adrData_u32 must be a RAM address, else it is the link address. */
    /* Overlay must be disabled to get Flash data */
    MemBlock_st.adrData_u32 = adrBlockData_u32; /* Cached flash segment or RAM address */
    MemBlock_st.numData_u16 = (uint16)numBlockData_u32;
    MemBlock_st.stIsRam_u16 = (uint16)stIsRAM_u32;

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
