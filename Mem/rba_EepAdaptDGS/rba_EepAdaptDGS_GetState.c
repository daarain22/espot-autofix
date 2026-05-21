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
/** ********************************************************************************************************************
 * Publish internal state of the Eeprom-Driver to the driving SW using this interface
 *
 * \param   void
 * \retval  uint32  Bit coded return value, splitted into 2 parts:
 *                  - Bit [0-15] independent of memory media
 *                  - Bit [16-21] depending of memory media
 *
 *                                   +-------------------------------- EEP_INIT_MSK
 *                                   | +------------------------------ EEP_READ_MSK
 *                                   | | +---------------------------- EEP_WRITE_MSK
 *                                   | | | +-------------------------- EEP_REINIT_INI_MSK
 *                                   | | | | +------------------------ EEP_ENVRAM_INI_MSK
 *                                   | | | | | +---------------------- EEP_RAM_INI_MSK
 *                                   | | | | | | +-------------------- EEP_FIRSTINIT_INI_MSK
 *                                   | | | | | | | +------------------ EEP_PREDRV_RUN_MSK
 *                                   | | | | | | | | +---------------- EEP_PREDRV_REQUEST_MSK
 *                                   | | | | | | | | | +-------------- EEP_ENDPD_RUN_MSK
 *                                   | | | | | | | | | | +------------ EEP_ENDPD_REQUEST_MSK
 *                                   | | | | | | | | | | | +---------- EEP_BEGPD_RUN_MSK
 *                                   | | | | | | | | | | | | +-------- EEP_BEGPD_REQUEST_MSK
 *                                   | | | | | | | | | | | | | +------ EEP_NORMAL_RUN_MSK
 *                                   | | | | | | | | | | | | | | +---- EEP_SHUTDWN_RUN_MSK
 *                                   | | | | | | | | | | | | | | | +-- EEP_INI_RUN_MSK
 *        memorymedia specific       | | | | | | | | | | | | | | | |
 *  |<----------------------------->|V V V V V V V V V V V V V V V V
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |X|X|X|X|X|X|X|X|X|X|X|X|X|X| | | | | | | | | | | | | | | | | | |
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *                               A A|<----------------------------->|
 *                               | |     memorymedia independent
 *                               | |
 *                               | +-- EEP_SECTOR_CHANGE_MSK (only in case of eeprom-emulation)
 *                               +---- EEP_SECTOR_ERASE_MSK (only in case of eeprom-emulation)
 *
 *  X ... reserved for further usage
 *
 *  All memorymedia specific bits are set in the functions of the low-level driver.
 *  Currently this is done only in the emulation part, because the serial eeprom has no important
 *  internal state to publish.
 *
 ******************************************************************************************************************** */
uint32 Eep_GetState(void)
{
    uint32  xRetVal_u32 = 0;

    /* or the global states from the HAL-Layer */
    xRetVal_u32 |= (uint32)(1u << Eep_stMain);

    switch (Fee_Rb_WorkingState_en)
    {
        case FEE_RB_SECTOR_ERASE_E:
        {
            xRetVal_u32 |= EEP_SECTOR_ERASE_MSK;
        }
        break;

        case FEE_RB_SOFT_SECTOR_REORG_MODE_E:
        case FEE_RB_HARD_SECTOR_REORG_MODE_E:
        {
            xRetVal_u32 |= EEP_SECTOR_CHANGE_MSK;
        }
        break;

        case FEE_RB_WRITE_MODE_E:
        {
            xRetVal_u32 |= EEP_WRITE_MSK;
        }
        break;

        case FEE_RB_READ_MODE_E:
        {
            xRetVal_u32 |= EEP_READ_MSK;
        }
        break;

        case FEE_RB_IDLE_E:
        default:
        {
            ;
        }
        break;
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
