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
#include "rba_Reg.h"
#include RBA_REG_SIUL2_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

/*!
 ***************************************************************************************************
 * \brief Check if all configured PES pins of the current post build configuration have the expected
 *        configuration
 *
 * \param[in] state_en          Expected PES state (Possible values: PORT_PES_ENABLE, PORT_PES_DISABLE)
 *
 * \retval E_OK                 All pins have the expected PES configuration or no PES pins configured
 * \retval E_NOT_OK             At least one pin does not have the expected PES configuration setting
 *
 * \rba_example
 * \code
 * #include "Port.h"
 * void main(void)
 * {
 *      if(Port_Rb_GetPES(PORT_PES_DISABLE) == E_OK)
 *      {
 *          ...
 *      }
 * }
 * \endcode
 *
 * \note Will always (for PORT_PES_ENABLE and PORT_PES_DISABLE) return E_OK if no PES pin is configured
 ***************************************************************************************************
 */
Std_ReturnType Port_Rb_GetPES(Port_PES_ten state_en)
{
#if (PORT_NUM_PES_PINS > 0)
    volatile uint32* adPortBase_Pvu32;  // Port base address of current port
    volatile uint32* adPortReg_Pvu32;   // Port register address of current port SFR
    uint32           i_u32;             // Loop counter variable
    uint32           idxPort_u32;       // Port index into PB Port Address array
    uint32           pin_u32;           // Pin number of currently selected pin
    Port_PinType     pinId_uo;          // PinID index

    /* Loop over all PES pins in this PB configuration */
    for (i_u32 = 0; i_u32 < PORT_NUM_PES_PINS; i_u32++)
    {
        pinId_uo = Port_Prv_PESpins_au16[Port_Prv_PbCfg_en][i_u32];
        /* Is this PES pin valid in this PB config */
        if (pinId_uo < (PORT_PIN_MAX_ID + 1))
        {
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Lookup port index for this pin ID in PortPin config array */
            idxPort_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
            /* Lookup port base address in PortAddress array */
            adPortBase_Pvu32 = Port_Prv_Address_acpo[idxPort_u32];

#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV4_ALL)
            /* Apply correction in case of machine type specific deviations (from logic MSCR numbering scheme) */
            PORT_PRV_WORKAROUND_JDP(adPortBase_Pvu32, pin_u32)
#endif
            /* Calculate MSCR SFR address for this pin: port base address + pin offset */
            adPortReg_Pvu32 = adPortBase_Pvu32 + pin_u32;

            // Get PES register setting
            if((*adPortReg_Pvu32 & (uint32)(0x1 << RBA_REG_SIUL2_MSCRx_SMC_POS)) > 0)
            {
                // PES setting is inactive in register
                if(state_en == PORT_PES_ENABLE)
                {
                    // Expected PORT_PES_ENABLE --> Return E_NOT_OK
                    return E_NOT_OK;
                }
            }
            else
            {
                // PES setting is active in register
                if(state_en == PORT_PES_DISABLE)
                {
                    // Expected PORT_PES_DISABLE --> Return E_NOT_OK
                    return E_NOT_OK;
                }
            }
        }
        else
        {
            /* Ignore this PES table entry: Pin is not valid in this PB configuration */
        }
    }

#else
    PORT_PARAM_UNUSED(state_en);
#endif

    return E_OK;
}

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
