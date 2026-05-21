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
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* variant dataset support is automatically enabled with presence of VDS block in memlay configuration */
#ifdef RBA_MEMLAY_VDS_START

/* check configuration */
#ifndef RBA_DME_PTA_READ
#  error "PTA is required for dataset variants"
#endif

#ifdef RBA_MEMLAY_DS1_START
#  error "dataset variants are not supported for more than one dataset. Check memlay configuration!"
#endif

#ifdef RBA_DME_CFG_UNSORTED_VECTTAB
#  error "dataset variants require sorted PTA/DSERAP vector table. Check DME configuration!"
#endif

/* pattern for checking dataset variant memory */
#define RBA_DME_VARIANT_PATTERN 0x28144182UL


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* Info block for variant management: see type definition for explanation of content. */
/* Must be located in VDS MemLay Infoblock. */
/* Hexmod uses this dependency to get the address of this table */
#define RBA_DME_START_SEC_CONST_VDS_INFOBLOCK
#include "rba_Dme_MemMap.h"
const volatile rba_Dme_VariantInfoBlock_tst rba_Dme_VariantInfoBlock_cst =
{
    /* VariantPattern_u32           */
    RBA_DME_VARIANT_PATTERN,
    /* InfoBlockVersion_u32         */
    1,
    /* KeepAlignment_u32            */
    8,
    /* adrVectTabFlashStart_u32     */
    /* IGNORE RULE 685,306: addresses are definitely constant expressions, pointer cast cannot be avoided here */
    (uint32)__PTA_STARTVECT,
    /* adrVectTabFlashEnd_u32       */
    (uint32)__PTA_ENDVECT,
    /* adrVectTabVariantStart_u32   */
    (uint32)__VDS_FREE_START,
    /* adrDataVariantEnd_u32        */
    (uint32)__VDS_FREE_END,
    /* numVectTab_u8: Number is set by HEXMOD when generating dataset variants */
    1
};
#define RBA_DME_STOP_SEC_CONST_VDS_INFOBLOCK
#include "rba_Dme_MemMap.h"

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */

#define RBA_DME_START_SEC_CODE
#include "rba_Dme_MemMap.h"
/**
 ***************************************************************************************************
 * rba_Dme_LocateCalData - calculate logical address of calibration data.
 *
 * Calculate logical address of calibration data. This function can be called at any time.
 *
 * \param       adrData_cu32:    address to be converted
 * \param       adrCalData_cpst:  address of the structure, which contains the converted address
 * \return
 * \seealso     rba_Dme_GetAdrCalDataByVariant
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_LocateCalData(uint32 adrData_u32, rba_Dme_adrCalData_tst* const adrCalData_cpst)
{
    rba_Dme_PtaGroup_tst PtaGroup_st;

    /* get PTA Group */
    PtaGroup_st = rba_Dme_GetPtaGroup(adrData_u32);
    adrCalData_cpst->ctVectTabIndex_s32 = PtaGroup_st.ctGroup_s32;

    if((adrCalData_cpst->ctVectTabIndex_s32 >= 0L) &&
       (adrCalData_cpst->ctVectTabIndex_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
    {
        /* inside PTA area */
        adrCalData_cpst->ctStructOffset_u32 = adrData_u32 - rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[adrCalData_cpst->ctVectTabIndex_s32];
    }
    else
    {
        /* Outside PTA area (includes already calibrated memory) */
        adrCalData_cpst->ctVectTabIndex_s32 = -1L;
        adrCalData_cpst->ctStructOffset_u32 = adrData_u32;
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_Dme_GetAdrCalDataByVariant - calculates physical address of calibration data.
 *
 * Calculates true address of PTA data from location data (structure with index and offset)
 * and variant dataset number. The location data must be calculated by rba_Dme_LocateCalData.
 * This function can be called at any time.
 *
 * \param       ctVariant_u32: dataset number, range checking is done internal
 * \arg             0:    reference (original) dataset
 * \arg             else: variant dataset
 * \param       CalData_cpcs:  pointer to location data, filled by rba_Dme_LocateCalData
 * \return      physical address of variant encoded calibration data
 * \seealso     rba_Dme_LocateCalData
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Dme_GetAdrCalDataByVariant(const sint32 ctVariant_cs32,
                                     const rba_Dme_adrCalData_tst* const adrCalData_cpcst)
{
    uint32 adrData_u32;

    if(adrCalData_cpcst->ctVectTabIndex_s32 >= 0L)
    {
        /* inside PTA area */
        uint32* adrVectTab_pu32;

        /* calculate address of active variant vector table */
        if((ctVariant_cs32 <= 0L) ||
           (ctVariant_cs32 >= (sint32)rba_Dme_VariantInfoBlock_cst.numVectTab_u8) ||
           (rba_Dme_VariantInfoBlock_cst.VariantPattern_u32 != RBA_DME_VARIANT_PATTERN))

        {
            /* variant 0 (master dataset), variant number invalid or invalid infoblock */
            adrVectTab_pu32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32;
        }
        else
        {
            /* Calculate required offset for selection of the variant vector table: */
            /* MISRA RULE 11.3 VIOLATION: pointer arithmetic cannot be avoided here */
            adrVectTab_pu32 = (uint32*)(rba_Dme_VariantInfoBlock_cst.adrVectTabVariantStart_u32 +
                                        (((uint32)__PTAVECT_SIZE) * ((uint32)ctVariant_cs32 - 1UL)));
        }

        /* calculate physical address */
        adrData_u32 = adrVectTab_pu32[adrCalData_cpcst->ctVectTabIndex_s32] +
                      adrCalData_cpcst->ctStructOffset_u32;
    }
    else
    {
        /* outside PTA area */
        adrData_u32 = adrCalData_cpcst->ctStructOffset_u32;
    }

    return adrData_u32;
}

/**
 ***************************************************************************************************
 * rba_Dme_GetSizeCalData - calculates remaining size of physical block.
 *
 * Calculates the remaining size of PTA data from location data (structure with index and offset)
 * The location data must be calculated by rba_Dme_LocateCalData.  The maximum size returned is
 * (4 GByte - 1). This function can be called at any time.
 *
 * \param       CalData_cpcs:  pointer to location data, filled by rba_Dme_LocateCalData
 * \return      block size of variant encoded calibration data
 * \seealso     rba_Dme_LocateCalData
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Dme_GetSizeCalData(const rba_Dme_adrCalData_tst* const adrCalData_cpcst)
{
    uint32 numData_u32;

    if(adrCalData_cpcst->ctVectTabIndex_s32 < 0L)
    {
        /* outside PTA area */
        numData_u32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[0] - adrCalData_cpcst->ctStructOffset_u32;
    }
    else
    {
        /* valid PTA-address */
        numData_u32 =
            (rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[adrCalData_cpcst->ctVectTabIndex_s32 + 1L] -
            rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[adrCalData_cpcst->ctVectTabIndex_s32]) -
            adrCalData_cpcst->ctStructOffset_u32;
    }

    return numData_u32;
}

/**
 ***************************************************************************************************
 * rba_Dme_GetVariantByIdentifier - searches for variant identifier.
 *
 * Get dataset variant with the given identifier. Variant identifier is searched in all dataset
 * variants. If no valid variant is found, -1 is returned as variant. This function can be called
 * at any time.
 *
 * \param       VariantId_cpcu32:   pointer to variant identifier.
 * \param       VariantId_cu32:     Variant identifier to be searched for
 * \param       VariantIdMask_cu32: Bit mask for variant identifier to be searched for
 * \return      resulting dataset variant number, -1 when no valid Identifier was found
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
sint32 rba_Dme_GetVariantByIdentifier(const uint32* const VariantId_cpcu32,
                                      const uint32 VariantId_cu32,
                                      const uint32 VariantIdMask_cu32)
{
    sint32 ctVariantResult_s32;
    sint32 ctVariant_s32;
    uint32 adrVariantId_u32;
    rba_Dme_adrCalData_tst adrDataVariantId_st;

    /* MISRA RULE 11.3 VIOLATION: pointer cast cannot be avoided here */
    rba_Dme_LocateCalData((uint32)VariantId_cpcu32, &adrDataVariantId_st);
    ctVariantResult_s32 = -1L;

    ctVariant_s32 = (sint32)rba_Dme_VariantInfoBlock_cst.numVectTab_u8;
    do
    {
        ctVariant_s32--;

        adrVariantId_u32 = rba_Dme_GetAdrCalDataByVariant(ctVariant_s32, &adrDataVariantId_st);

        /* compare bit when mask bit = 1 */
        /* MISRA RULE 11.3 VIOLATION: pointer cast cannot be avoided here */
        if(((*(uint32*)adrVariantId_u32 ^ VariantId_cu32) & VariantIdMask_cu32) == 0u)
        {
            ctVariantResult_s32 = ctVariant_s32;
        }
    } while(ctVariant_s32 > 0L);

    return ctVariantResult_s32;
}

/**
 \api
 ***************************************************************************************************
 * rba_Dme_SetDataVariant - Set dataset variant.
 *
 * Sets dataset variant. Range check is done. If the parameter is out of range or variant dataset is
 * not valid, the reference dataset is selected and the function returns -1.
 * This function must not be called after initialisation of DME. The selected variant can be read
 * back from rba_Dme_ctDataSetVariant after initialisation of DME.
 *
 * \param       ctVariant_cs32: dataset number, range checking is done internal
 * \arg         0:              reference (original) dataset
 * \arg         else:           variant dataset
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
void rba_Dme_SetDataVariant(sint32 ctVariant_s32)
{
    if(rba_Dme_stInit_vu8 == 0)
    {
        rba_Dme_ctDataSetVariant = (sint8)ctVariant_s32;
    }
    else
    {
        /* Initialisation already has finished! Therefore variant switching is not any more possible! */
        RBA_BSWSRV_DEBUG_HALT();
    }

    return;
}

/**
 ***************************************************************************************************
 * rba_Dme_SetDataVariantVecTab - Set dataset variant.
 *
 * Sets dataset variant. Range check is done. If the parameter is out of range or variant dataset is
 * not valid, the reference dataset is selected.
 *
 * \return      selected dataset vector table.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32* rba_Dme_GetDataVariantVecTab(void)
{
    uint32* adrVectTab_pu32;
    sint32  ctVariant_s32;

    ctVariant_s32 = rba_Dme_ctDataSetVariant;

    /* calculate address of active variant vector table */
    if((ctVariant_s32 < 0L) ||
       (ctVariant_s32 >= (sint32)rba_Dme_VariantInfoBlock_cst.numVectTab_u8) ||
       (rba_Dme_VariantInfoBlock_cst.VariantPattern_u32 != RBA_DME_VARIANT_PATTERN))
    {
        ctVariant_s32 = -1L;
        /* variant 0 (master dataset) */
        adrVectTab_pu32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32;
    }
    else if(ctVariant_s32 == 0L)
    {
        /* variant 0 (master dataset) */
        adrVectTab_pu32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32;
    }
    else
    {
        /* Calculate required offset for selection of the variant vector table: */
        /* MISRA RULE 11.3 VIOLATION: pointer arithmetic cannot be avoided here */
        adrVectTab_pu32 = (uint32*)(rba_Dme_VariantInfoBlock_cst.adrVectTabVariantStart_u32 +
                                    (((uint32)__PTAVECT_SIZE) * ((uint32)ctVariant_s32 - 1u)));
    }

    rba_Dme_ctDataSetVariant = (sint8)ctVariant_s32;

    return adrVectTab_pu32;
}
#define RBA_DME_STOP_SEC_CODE
#include "rba_Dme_MemMap.h"

/* RBA_MEMLAY_VDS_START */
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
