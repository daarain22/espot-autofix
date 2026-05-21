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

#if((RBA_MEMLAY_MAKE_ENVIRONMENT != ECUSECU) && (RBA_MEMLAY_MAKE_ENVIRONMENT != HSM_)&& (RBA_MEMLAY_MAKE_ENVIRONMENT != BOOTCTRL))
/* Function for cache activation. */
uint8_least rba_MemLay_AddrIsData(uint32 CheckAddress_u32)
{
    uint8_least  RetVal_u8=E_NOT_OK;
    uint32 cntr_u32=0;
    const rba_MemLay_LayOutArr_tst* adrValidDataArr_pst;
    adrValidDataArr_pst = &rba_MemLay_LayOutDataArr_cas[0];

    for(cntr_u32 = 0; cntr_u32 < (sizeof(rba_MemLay_LayOutDataArr_cas)/sizeof(rba_MemLay_LayOutDataArr_cas[0])) ; cntr_u32++)
    {
        if((adrValidDataArr_pst->adrSecStart_u32 <= CheckAddress_u32 )&&(CheckAddress_u32 <= adrValidDataArr_pst->adrSecEnd_u32))
        {
            RetVal_u8=E_OK;
        }
        adrValidDataArr_pst++;
    }
    return(RetVal_u8);
}
#endif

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
