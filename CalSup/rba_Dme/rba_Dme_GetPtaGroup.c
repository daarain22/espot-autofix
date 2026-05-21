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

/* Only PTA/OVL functionality is covered by this module.                  */
#ifdef RBA_DME_PTA_READ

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
 * rba_Dme_GetPtaGroup - find index and end of calibration group.
 *
 * If 32-bit table is sorted ascending, then a fast binary search algorithm can be used:
 *   The returned position meets the following condition (table begins at position 0):
 *     table[position] <= given value < table[position + 1]
 *
 * If 32-bit table is not sorted, then the linear search algorithm must be activated in configuration
 *
 * If the given value is smaller than the first value of the table, -1 is returned.
 * If the given value is greater than or equal to the last value in the table, the
 * size of the table (last position + 1) is returned.
 *
 * Remarks     : Maximum size of table = 65534
 *               Minimum size of table = 1
 *
 * \param   adrData_u32 - address to be searched
 * \return  vector table informations structure rba_Dme_PtaGroup_tst
 * \retval  sint32
 * \seealso
 * \usedresources
 *********************************************************************
 */

#ifndef RBA_DME_CFG_UNSORTED_VECTTAB
/* implementation for sorted vector table. */
rba_Dme_PtaGroup_tst rba_Dme_GetPtaGroup(uint32 adrData_u32)
{
    rba_Dme_PtaGroup_tst PtaGroup_st;

    if( adrData_u32 < rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0])
    {
        /* address before first PTA group */
        PtaGroup_st.ctGroup_s32     = -1L;
        PtaGroup_st.adNextGroup_u32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0];
    }
    else
    {
        uint32 Index_u32;
        uint32 LowerLimit_u32;                     /* Lower limit for index             */
        uint32 UpperLimit_u32;                     /* Upper limit for index             */
        uint32 adNextGroup_u32 = 0;                /* Not overwritten in case of address after end of PTA data. Overflow is used with intention. */

        /* Intialize limits of index with limits of table: */
        /* rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[rba_Dme_PtaConfig_cst.numVectTabElement_u32] is valid */
        /* UpperLimit_u32 is never reached */
        LowerLimit_u32 = 0;
        UpperLimit_u32 = rba_Dme_PtaConfig_cst.numVectTabElement_u32 + 1u;

        /* Place current index in the middle of table: */
        Index_u32 = UpperLimit_u32 / 2u;

        /* Binary search */
        do
        {
            if(adrData_u32 < rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[Index_u32])
            {
                /* Given value is smaller than current value in table */
                /* --> set upper limit to current index:              */
                UpperLimit_u32 = Index_u32;
                adNextGroup_u32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[Index_u32];
            }
            else
            {
                /* Given value is greater than or equal to current value in table */
                /* --> set lower limit to current index:                          */
                LowerLimit_u32 = Index_u32;
            }

            /* Place index in the middle between lower and upper limit: */
            Index_u32 = (UpperLimit_u32 + LowerLimit_u32) / 2u;

        }while(Index_u32 > LowerLimit_u32); /* Break off, if index reaches lower limit: */
        PtaGroup_st.ctGroup_s32     = (sint32)Index_u32;
        PtaGroup_st.adNextGroup_u32 = adNextGroup_u32;
    }

    return PtaGroup_st;
}
#else
/* implementation for unsorted vector table. */
rba_Dme_PtaGroup_tst rba_Dme_GetPtaGroup(uint32 adrData_u32)
{
    rba_Dme_PtaGroup_tst PtaGroup_st;

    /* MISRA RULE 11.3 VIOLATION: cast cannot be avoided here */
    uint32 adrDataStart_u32      = (uint32)__PTA_DATA_START;
    uint32 adrDataFollow_u32     = ((uint32)__PTA_DATA_END) + 1u;
    sint32 idxGroup_s32          = -1;

    if(adrData_u32 < adrDataStart_u32)
    {
        /* address before first PTA group */
        adrDataFollow_u32 = adrDataStart_u32;
    }
    else if(adrData_u32 < adrDataFollow_u32)
    {
        uint32 ctIndex_u32           = 0;
        uint32* adrVectTabFlash_pu32 = &(rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0]);

        /* loop over complete vector table and search for previous and following vector */
        do
        {
            uint32 adrCurrentVector_u32 = *adrVectTabFlash_pu32;
            adrVectTabFlash_pu32++;

            if(adrData_u32 >= adrCurrentVector_u32)
            {
                /* given address is after or equal current vector: check start vector */
                if(adrDataStart_u32 <= adrCurrentVector_u32)
                {
                    adrDataStart_u32 = adrCurrentVector_u32;
                    idxGroup_s32 = ctIndex_u32;
                }
            }
            else
            {
                /* given address is before current vector: check following vector */
                if(adrDataFollow_u32 > adrCurrentVector_u32)
                {
                    adrDataFollow_u32 = adrCurrentVector_u32;
                }
            }
            ctIndex_u32++;
        } while(ctIndex_u32 < rba_Dme_PtaConfig_cst.numVectTabElement_u32);
    }
    else
    {
        /* address after last PTA group */
        idxGroup_s32 = rba_Dme_PtaConfig_cst.numVectTabElement_u32;
        adrDataFollow_u32 = 0; /* uses overflow intentionally! */
    }

    PtaGroup_st.ctGroup_s32     = idxGroup_s32;
    PtaGroup_st.adNextGroup_u32 = adrDataFollow_u32;

    return PtaGroup_st;
}
#endif
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"
/* end #ifdef RBA_DME_PTA_READ */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
