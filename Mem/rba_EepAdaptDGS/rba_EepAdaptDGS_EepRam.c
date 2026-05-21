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
 * Function which could be called before Eep_StoreEepram to decide if all blocks should be stored
 * while calling Eep_StoreEepram or only blocks with a configured WriteBackMoment (BEGPD, ENDPD,
 * BEGENDPD, PredriveSaving). This function will reset the block counter and the function call
 * of Eep_StoreEepram will be startet with the first block.
 *
 * \param   uint  xEepRamSavMode_ui ..... EEP_STORE_ALL_BLOCKS   all blocks will be stored, independent
 *                                                               of a configured WriteBackMoment (normal mode)
 *                                        EEP_STORE_SEL_BLOCKS   only blocks with a configured WriteBackMoment
 *                                                               will be stored
 *
 * \return  none
 ***************************************************************************************************
 */
void Eep_StoreAllEepRamBlocks(uint16 xEepRamSavMode_u16)
{
    Eep_StoreAllBlocks_u8 = (uint8)xEepRamSavMode_u16;
}
/**
 ***************************************************************************************************
 * Function for saving the eepram during drive-mode, e.g. used by a tester.
 * This function doesn't lock the order queue, this means that new orders are also accepted. In case
 * of many new orders, the time needed for saving the eepram increases
 * For the MDG1 adapter we do not report any error, because the error for wrong checksum of a block
 * in ram mirror could not be detected in the MDG1 adapter, because the ram mirror has no checksum
 * which could be checked, it has only a pattern which is in this case always set correct.
 *
 * \param   void
 *
 * \return  uint32 Status about saving the eepram or envram
 ***************************************************************************************************
 */
uint32 Eep_StoreEepram(void)
{
    uint32 xRetVal_u32 = EEP_EEP_ENV_CLEAR;

    if (Eep_StoreAllBlocks_u8 == EEP_STORE_ALL_BLOCKS)
	{
        if (Eep_PostDrive(EEP_STORE_ALL_BLOCK) != FALSE)
		{
            xRetVal_u32 |= EEP_EEP_ENV_FINISHED;
        }
    }
	else
	{
        if (Eep_PostDrive(EEP_STORE_WB_BLOCKS) != FALSE)
		{
            xRetVal_u32 |= EEP_EEP_ENV_FINISHED;
        }
    }
    return xRetVal_u32;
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
