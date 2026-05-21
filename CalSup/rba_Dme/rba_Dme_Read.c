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
 ***************************************************************************************************
 * rba_Dme_Read - read calibration data.
 *
 * This function is used to read calibration data by address. The data is read from the specified
 * calibration page.
 * Cached/noncached access mode is preserved from parameter if access is not redirected for calibration.
 * If redirected for calibration, redirection address is used directly.
 *
 * \param       uint32 adrRead_u32          - address (label) of data to read
 * \param       uint32 ctCalPage_u32        - page to read from
 * \param       uint32 numRead_u32          - number of data (bytes) to read
 * \param       uint8* DestBuffer_pu8       - pointer to buffer where to put in the read data
 * \param       uint32 ctUser_u32           - calling user. Value fits into uint8.
 * \return  return state of DME routine. Value fits into uint8.
 * \retval        RBA_DME_ST_FINISHED         Requested action completed successfully
 * \retval        RBA_DME_ST_PAGE_NOT_VALID   selected page is not available
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Dme_Read(uint32 adrRead_u32, uint32 ctCalPage_u32, uint32 numRead_u32,
                    uint8* DestBuffer_pu8, uint32 ctUser_u32)
{
    uint32 stRequest_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    #ifdef RBA_DME_PTA_READ
    rba_Dme_tst* Ram_pst = rba_Dme_pst;  /* rba_Dme_pst is not modified after initial init */
    #endif

    /* ctUser_u32 is not yet used. Parameter is for future extensions without interface change */
    RBA_BSWSRV_PARAM_UNUSED(ctUser_u32);

    if(ctCalPage_u32 < (uint32)RBA_DME_NUM_PAGE)
    {
        #ifdef RBA_DME_PTA_READ
        rba_Dme_PtaGroup_tst PtaGroup_st;
        PtaGroup_st = rba_Dme_GetPtaGroup(adrRead_u32);
        #endif

        do
        {
            uint32 adrBlockStart_u32;
            uint8* BlockData_pu8;
            uint32 numBlockData_u32;
            #ifdef RBA_DME_PTA_READ
            uint32 numPtaData_u32;
            #endif

            adrBlockStart_u32 = adrRead_u32;
            /* limit number of bytes to be copied */
            numBlockData_u32 = RBA_DME_MIN(numRead_u32, RBA_DME_NUM_MAX_COPY);

            #ifdef RBA_DME_PTA_READ
            numPtaData_u32 = PtaGroup_st.adNextGroup_u32 - adrBlockStart_u32;
            numBlockData_u32 = RBA_DME_MIN(numBlockData_u32, numPtaData_u32);

            if((PtaGroup_st.ctGroup_s32 >= 0L ) &&
               (PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32))
            {
                /* ensure that the same value is used for all following calculations */
                uint32 adrPtaGroup_u32 = Ram_pst->Pta_st.adrPage_apu32[ctCalPage_u32][PtaGroup_st.ctGroup_s32];

                /* index is a valid index of a PTA group */
                adrBlockStart_u32 = (adrBlockStart_u32 - rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32]) + adrPtaGroup_u32;
            }
            #endif

            /* adrBlockStart_u32 is not modified after this line */
            /* MISRA RULE 11.3 VIOLATION: cast is required by function */
            BlockData_pu8 = (uint8*)adrBlockStart_u32;

            #ifdef RBA_DME_OVL
            rba_Dme_ReadOvl(BlockData_pu8, ctCalPage_u32, numBlockData_u32, DestBuffer_pu8);
            #else
            rba_BswSrv_MemCopy8(DestBuffer_pu8, BlockData_pu8, numBlockData_u32);
            #endif

            /* next Block (if exist) */
            numRead_u32    -= numBlockData_u32;
            adrRead_u32    += numBlockData_u32;
            DestBuffer_pu8 += numBlockData_u32;

            #ifdef RBA_DME_PTA_READ
            /* switch to next PTA group, if PTA group is processed completely */
            if( numBlockData_u32 >= numPtaData_u32)
            {
                #ifndef RBA_DME_CFG_UNSORTED_VECTTAB
                /* implementation for sorted vector table. */
                PtaGroup_st.ctGroup_s32++;
                if(PtaGroup_st.ctGroup_s32 < (sint32)rba_Dme_PtaConfig_cst.numVectTabElement_u32)
                {
                    PtaGroup_st.adNextGroup_u32 = rba_Dme_PtaConfig_cst.adrVectTabFlash_pu32[PtaGroup_st.ctGroup_s32 + 1];
                }
                else
                {
                    PtaGroup_st.adNextGroup_u32 = 0;
                }
                #else
                /* implementation for unsorted vector table. */
                PtaGroup_st = rba_Dme_GetPtaGroup(adrRead_u32);
                #endif
            }
            #endif
        }while(numRead_u32 > 0u);

        stRequest_u32 = RBA_DME_ST_FINISHED;
    }
    #ifdef RBA_DME_DEBUG
    else
    {
        /* page not valid */
        RBA_BSWSRV_DEBUG_HALT();
    }
    #endif

    return stRequest_u32;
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
