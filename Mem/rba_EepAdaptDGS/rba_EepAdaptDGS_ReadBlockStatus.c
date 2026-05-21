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

#include "Eep.h"
#include "rba_EepAdaptDGS_Prv.h"
#include "Fee.h"


#if (EEP_ADAPTER_USED == 1)
#define RBA_EEPADAPTDGS_START_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
/**
 ***************************************************************************************************
 * Reads status of a block.
 *
 * The block status encloses information about writing of a block to EEPRAM and writing back to the
 * memory media. Eep_ReadBlockStatus should be used at least in initialization, to check if a block
 * in EEPRAM is valid or not.
 * No special fault operations are implemented.
 * The configuration tool generates defines with logical names for following parameters:
 * blkIdx_u16, offset_u16 and numBytes_u16.
 * In this function offset_u16 and numBytes_u16 are not used parameters.
 * Call this function only by using a generated block define.
 *
 * \param   xBlkIdx_u16     Index of the block
 * \param   xNotUsed1_u16   not used
 * \param   xNotUsed2_u16   not used
 *
 * \return                  A bitfield is returned.
 ***************************************************************************************************
 */
uint16 Eep_ReadBlockStatus(uint16 xBlkIdx_u16, uint16 xNotUsed1_u16, uint16 xNotUsed2_u16)
{
    (void)xNotUsed1_u16;
    (void)xNotUsed2_u16;

    return Eep_stBlk[xBlkIdx_u16];
}
#define RBA_EEPADAPTDGS_STOP_SEC_CODE
#include "rba_EepAdaptDGS_MemMap.h"
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
