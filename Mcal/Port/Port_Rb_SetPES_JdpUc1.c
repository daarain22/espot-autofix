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

/*!
 * \rba_comp Port
 *  @{
 */

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Port.h"
#include "Port_Prv.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#include "SchM_Port.h"
#include "rba_Reg.h"
#include RBA_REG_SIUL2_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Set Port Emergency Stop mode
 *
 * \param[in] State             PES state (Possible values: PORT_PES_ENABLE, PORT_PES_DISABLE)
 *
 * \return                      void
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      Port_Rb_SetPES(PORT_PES_DISABLE);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void Port_Rb_SetPES(Port_PES_ten state_en)
{
#if (PORT_NUM_PES_PINS > 0)
    volatile uint32* adPortBase_Pvu32;                          // Port base address of current port
    volatile uint32* adPortReg_Pvu32;                           // Port register address of current port SFR
    Port_PinType     pinId_uo;                                  // PinID index
    uint8_least      i;                                         // Loop counter variable
    uint8_least      idxPort_qu8;                               // Port index into PB Port Address array
    uint8_least      pin_qu8;                                   // Pin number of currently selected pin

    /* Suspend interrupts/Lock semaphore:
     * In order to avoid data inconsistency when function is interrupted
     */
    SchM_Enter_Port_SetMscr();

    /* Loop over all PES pins in this PB configuration */
    for (i = 0; i < PORT_NUM_PES_PINS; i++)
    {
        pinId_uo = Port_Prv_PESpins_au16[Port_Prv_PbCfg_en][i];
        /* Test for last PES pin */
        if (pinId_uo < (PORT_PIN_MAX_ID + 1))
        {
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Lookup port index for this pin ID in PortPin config array */
            idxPort_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
            /* Lookup port base address in PortAddress array */
            adPortBase_Pvu32 = Port_Prv_Address_acpo[idxPort_qu8];

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV4_ALL)
            /* Apply correction in case of machine type specific deviations (from logic MSCR numbering scheme) */
            PORT_PRV_WORKAROUND_JDP(adPortBase_Pvu32, pin_qu8)
#endif
            /* Calculate MSCR SFR address for this pin: port base address + pin offset */
            adPortReg_Pvu32 = adPortBase_Pvu32 + pin_qu8;

            if (state_en == PORT_PES_ENABLE)
            {
                /* Clear SMC bit */
                *adPortReg_Pvu32 &= (uint32)~(0x1 << RBA_REG_SIUL2_MSCRx_SMC_POS);
            }
            else // (state_en == PORT_PES_DISABLE)
            {
                /* Set SMC bit */
                *adPortReg_Pvu32 |= (uint32)(0x1 << RBA_REG_SIUL2_MSCRx_SMC_POS);
            }
        }
        else
        {
            /* Ignore this PES table entry: Pin is not valid in this PB configuration */
        }
    }

    /* Resume interrupts/Unlock semaphore */
    SchM_Exit_Port_SetMscr();
#else
    PORT_PARAM_UNUSED(state_en);
#endif
}

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

#endif

/*! @} */

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
