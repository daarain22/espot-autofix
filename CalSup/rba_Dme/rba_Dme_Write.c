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
 * rba_Dme_Write - write calibration data
 *
 * The function tests if writing of calibration data is possible. This depends on the
 * available RAM and/or the available overlay registers.
 * If it is possible and all pta or ovl groups are already in RAM, it writes the data immediately to
 * RAM. If one or more groups have to be copied, it starts a background process. This is indicated
 * by a return value of RBA_DME_ST_BUSY. The caller has to check the result next time by the function
 * rba_Dme_GetState(). rba_Dme_GetState can still return an error. Therefore protocol handlers must wait
 * for a return value of RBA_DME_ST_FINISHED until they can send a positive response.
 * Only segment 8/A addresses can be processed. Segment A addresses are translated to Segment 8
 *
 *
 * \param       uint32 adrWrite_u32         - start address (label) of data to be changed
 * \param       uint32 ctCalPage_u32        - page to write
 * \param       uint32 numWrite_u32         - number of Bytes to be changed
 * \param       uint8* SourceBuffer_pu8     - pointer to buffer with new values
 * \param       uint32 ctUser_u32           - calling user. Value fits into uint8.
 * \return  return state of DME routine. Value fits into uint8.
 * \retval        RBA_DME_ST_FINISHED         Requested action completed successfully
 * \retval        RBA_DME_ST_REJECTED         a DME driver function is already in use
 * \retval        RBA_DME_ST_OUT_OF_RAM       Not enough RAM/registers available for requested action
 * \retval        RBA_DME_ST_PAGE_NOT_VALID   selected page is not available
 * \retval        RBA_DME_ST_BUSY             process started but not finished, further check by
 *                                            rba_Dme_GetState() necessary
 *
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
uint32 rba_Dme_Write(uint32 adrWrite_u32, uint32 ctCalPage_u32, uint32 numWrite_u32,
                     uint8* SourceBuffer_pu8, uint32 ctUser_u32)
{
    uint32 stRequest_u32;
    rba_Dme_UserData_tst* UserData_pst = &rba_Dme_UserData_ast[ctUser_u32];

    /* write, when page is valid */
    if(ctCalPage_u32 < (uint32)RBA_DME_NUM_PAGE)
    {
        /* Calibration is only possible if the address is in a valid range and no Tuning Protection is active */
        /* Todo: Use address range check provided by memlay */
        /* MISRA RULE 11.3 VIOLATION: cast is required for import of linker labels */
        if((rba_Dme_pst->stEnable_u8 != 0u) &&
           (    ((adrWrite_u32 >= RBA_MEMLAY_DS0_START) && (adrWrite_u32 <= (uint32)__DS0_EPILOG_END))
        #ifdef RBA_MEMLAY_DS1_START
             || ((adrWrite_u32 >= RBA_MEMLAY_DS1_START) && (adrWrite_u32 <= (uint32)__DS1_EPILOG_END))
        #endif
           )
          )
        {
            /* atomic activation of background write action */
            if(rba_Dme_SetAction(adrWrite_u32, ctCalPage_u32, numWrite_u32, SourceBuffer_pu8,
                             (uint32)RBA_DME_ST_BUSY_WRITE_COMPARE, UserData_pst) != 0u)
            {
                /* if activation was successful, stInhibitBackground_u8 is set. */
                /* a reset is not processed until stInhibitBackground_u8 is cleared */
                rba_Dme_MemoryBlock_tst   MemBlock_st;

                /* get block info */
                MemBlock_st = rba_Dme_GetCurrentBlock(UserData_pst);

                /* compare data */
                rba_Dme_WriteCompare(MemBlock_st, UserData_pst);

                /* copy data if copy is next action */
                if(UserData_pst->stRequest_u8 == RBA_DME_ST_BUSY_WRITE_DO)
                {
                    rba_Dme_WriteDo(UserData_pst, MemBlock_st);
                }

                UserData_pst->stInhibitBackground_u8 = 0; /* continue processing in background if necessary */
                stRequest_u32 = rba_Dme_GetState(ctUser_u32); /* atomic end of action, also flushes data cache */
            }
            else
            {
                /* a DME driver function is already in use */
                #ifdef RBA_DME_DEBUG
                RBA_BSWSRV_DEBUG_HALT();
                #endif
                stRequest_u32 = RBA_DME_ST_REJECTED;
            }
        }
        else
        {
            /* address range is not valid, so calibration is not possible */
            /* Calibration is not possible if Tuning Protection is active, i.e. all bits of stEnable cleared */
            #ifdef RBA_DME_DEBUG
            RBA_BSWSRV_DEBUG_HALT();
            #endif
            stRequest_u32 = RBA_DME_ST_OUT_OF_RAM;
        }
    }
    else
    {
        /* page not valid */
        #ifdef RBA_DME_DEBUG
        RBA_BSWSRV_DEBUG_HALT();
        #endif
        stRequest_u32 = RBA_DME_ST_PAGE_NOT_VALID;
    }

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
