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

#if (PORT_SET_PIN_DIRECTION_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Sets the direction of a port pin which is configured as pin direction changeable
 *
 * \param[in] PinId             Signal name
 * \param[in] Direction         Port direction (Possible values: PORT_PIN_IN, PORT_PIN_OUT)
 *
 * \return                      void
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      // Use signal O_D_FluxCompensator
 *      Port_SetPinDirection(PortConf_PortPin_O_D_FluxCompensator, PORT_PIN_OUT);
 * }
 * \endcode
 *
 * \note This function will only be available if the configuration parameter PortSetPinDirectionApi
 * is set to true.
 * This function will only change the direction of pins which have the configuration tag
 * PortPinDirectionChangeable set.
 *
 ***************************************************************************************************
 */
void Port_SetPinDirection(Port_PinType pinId_uo, Port_PinDirectionType dir_en)
{
    volatile uint32* adPortBase_Pvu32;                          // Port base address of current port
    volatile uint32* adPortReg_Pvu32;                           // Port register address of current port SFR
    uint8_least      idxPort_qu8;                               // Port index into PB Port Address array
    uint8_least      bitMap_qu8;                                // Bitmap of additional data
    uint8_least      bitField_qu8;                              // ODC Bitfield
    uint8_least      pin_qu8;                                   // Pin number of currently selected pin

    /* Check if PostBuild config pointer is initialised */
    if (Port_Prv_PortPinCfg_pcpcu8 != NULL_PTR)
    {
        /* Check if pin ID is in valid range and pin is valid in this PostBuild configuration */
        if ( (pinId_uo <= Port_Prv_MaxPortPinId_uo) &&
             (Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN] != 0xFF) )
        {
    #ifdef PORT_DEBUG
            Port_Prv_DebugHandler(PORT_SERVICE_ID_SET_PIN_DIRECTION, pinId_uo);
    #endif
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* If PortPinDirectionChangeable then also Bit position PORT_PIN_IDX_CHARACTERISTIC is set in Bitmap */
            bitMap_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_BITMAP];
            if ((bitMap_qu8 & (1uL << PORT_PIN_IDX_CHARACTERISTIC)) != 0uL)
            {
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

                /* Suspend interrupts/Lock semaphore:
                 * In order to avoid data inconsistency when function is interrupted
                 */
                SchM_Enter_Port_SetMscr();

                /* Clear ODC bitfield */
                *adPortReg_Pvu32 &= (uint32)~(0x7uL << RBA_REG_SIUL2_MSCRx_ODC_POS);

                if (dir_en == PORT_PIN_OUT)
                {
                    /* Load Characteristic data */
                    bitField_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_CHARACTERISTIC];
                    /* Extract ODC bits xxx0000 from Characteristic data and shift them down */
                    bitField_qu8 = (0x70uL & bitField_qu8) >> 4uL;
                    /* Set bitfield */
                    *adPortReg_Pvu32 |= (uint32)(bitField_qu8 << RBA_REG_SIUL2_MSCRx_ODC_POS);
                }
                else // (dir_en == PORT_PIN_IN)
                {
                    /* Nothing to do for Input direction besides clearing of the ODC bitfield */
                }

                /* Resume interrupts/Unlock semaphore */
                SchM_Exit_Port_SetMscr();
            }
            else
            {
                /* Error: PortPinDirection is not changeable */
        #if (PORT_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_DIRECTION, PORT_E_DIRECTION_UNCHANGEABLE);
        #endif
            }
        }
        else
        {
            /* Error: pinId invalid */
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_DIRECTION, PORT_E_PARAM_PIN);
    #endif
        }
    }
    else
    {
        /* Error: PostBuild config pointer invalid */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_DIRECTION, PORT_E_PARAM_CONFIG);
#endif
    }
}
#endif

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
