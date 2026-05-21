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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include "SchM_Port.h"
#include "rba_Reg.h"
#include RBA_REG_PORT_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Code
 *-------------------------------------------------------------------------------------------------------------------*/

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Enable / Disable Port Emergency Stop mode for a given PortPin
 *
 * \param[in] pinId_uo  Symbolic name of the PortPin
 * \param[in] state_en  PES state (Possible values: PORT_PES_ENABLE, PORT_PES_DISABLE)
 *
 * \retval E_OK         Port Pin PES setting was changed successfully (pinId_uo was valid)
 * \retval E_NOT_OK     Port Pin PES setting was NOT changed successfully (pinId_uo was invalid)
 *
 * \rba_example
 * \code
 * #include "Port.h"
 * void main(void)
 * {
 *      Port_Rb_SetPinPES(PortConf_PortPin_I_D_BrakePedal, PORT_PES_DISABLE);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType Port_Rb_SetPinPES(Port_PinType pinId_uo, Port_PES_ten state_en)
{
    Std_ReturnType stReturn_uo = E_NOT_OK;

#if (PORT_NUM_PES_PINS > 0)
    Port_RegMap_t*   adPortReg_ps;  // Port base address
    uint32 i_u32;                   // Loop counter variable
    uint32 idxPort_u32;             // Port index into PB Port Address array
    uint32 pin_u32;                 // Pin number of currently selected pin

    /* Loop over all PES pins in this PB configuration */
    for (i_u32 = 0; i_u32 < PORT_NUM_PES_PINS; i_u32++)
    {
        /* check if passed pinId is found */
        if (pinId_uo == Port_Prv_PESpins_au16[Port_Prv_PbCfg_en][i_u32])
        {
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Lookup port index for this pin ID in PortPin config array */
            idxPort_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
            /* Lookup port base address in PortAddress array */
            adPortReg_ps = Port_Prv_Address_acpo[idxPort_u32];

            Mcu_Rb_ResetEndInit();
            SchM_Enter_Port_SetIocr();

            if (state_en == PORT_PES_ENABLE)
            {
                /* Set ESR bit */
                adPortReg_ps->ESR |= (uint32)(0x1 << pin_u32);
            }
            else // (state_en == PORT_PES_DISABLE)
            {
                /* Clear ESR bit */
                adPortReg_ps->ESR &= (uint32)~(0x1 << pin_u32);
            }

            SchM_Exit_Port_SetIocr();
            Mcu_Rb_SetEndInit();

            stReturn_uo = E_OK;
            break;
        }
        else
        {
            /* Ignore this PES table entry: Pin is not valid in this PB configuration */
        }
    }

#else
    PORT_PARAM_UNUSED(pinId_uo);
    PORT_PARAM_UNUSED(state_en);
#endif

    return stReturn_uo;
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
