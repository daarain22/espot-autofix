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

#include "rba_MemLay.h"


#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"


/* Function for cache activation. */
void rba_MemLay_ValidateCB(void)
{
#ifdef RBA_MEMLAY_CB_SYSRAM_SIZE
    uint32 ret_state_u32;
    uint32 *rba_MemLay_adCBSize_pu32;
    uint32 rba_MemLay_CBSize_u32;
    rba_MemLay_InfoTable_tst *rba_MemLay_Ptr_2_InfoTable;

    ret_state_u32 = rba_MemLay_GetInfTabEntry(RBA_MEMLAY_IB_CB0_SUBID,RBA_MEMLAY_CB_SIZE_SYSRAM,&rba_MemLay_Ptr_2_InfoTable);
    if (ret_state_u32 == 0)
    {
        rba_MemLay_adCBSize_pu32 =  rba_MemLay_GetAddresPtrFromInfotableEntry(rba_MemLay_Ptr_2_InfoTable);
        rba_MemLay_CBSize_u32 = *rba_MemLay_adCBSize_pu32;
        if(rba_MemLay_CBSize_u32 != RBA_MEMLAY_CB_SYSRAM_SIZE )
        {
            rba_Reset_Request(RBA_RESET_RBA_MEMLAY_E, RBA_RESET_RBA_MEMLAY_CB_SIZE_E, (uint32)rba_MemLay_CBSize_u32);
        }
    }
    else
    {
        rba_Reset_Request(RBA_RESET_RBA_MEMLAY_E, RBA_RESET_RBA_MEMLAY_CB_SIZE_E, (uint32)0);
    }
#endif
}


#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
