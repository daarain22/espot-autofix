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
    Port_RegMap_t* adPortReg_ps;                                // Port base address
    uint8_least    idxPort_qu8;                                 // Port index into PB Port Address array
    uint8_least    bitMap_qu8;                                  // Bitmap of additional data
    uint8_least    bitField_qu8;                                // PCx Bitfield
    uint8_least    numIocr_qu8;                                 // IOCRx register number for currently selected pin
    uint8_least    bitPos_qu8;                                  // Start position of PCx bitfield of currently selected pin in IOCRx register
    uint8_least    pin_qu8;                                     // Pin number of currently selected pin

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
                uint32 regIOCR_u32;

                 /* Lookup port index for this pin ID in PortPin config array */
                idxPort_qu8  = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
                /* Lookup port base address in PortAddress array */
                /* MR12 RULE 11.5 VIOLATION: cast is necessary here by design */
                adPortReg_ps = (Port_RegMap_t*)Port_Prv_Address_acpo[idxPort_qu8];
                /* Get IOCR register for currently selected pin */
                numIocr_qu8  = (pin_qu8 - (pin_qu8 % 4uL)) >> 2uL;

                /* Get bit position of PCx bitfield of currently selected pin in IOCR register
                 *     Pos =               ( PCx start bit          ) */
                bitPos_qu8 = (uint8_least) (((pin_qu8 % 4uL) << 3uL) + 3uL);

                /* Suspend interrupts/Lock semaphore:
                 * In order to avoid data inconsistency when function is interrupted
                 */
                SchM_Enter_Port_SetIocr();
                regIOCR_u32 = adPortReg_ps->IOCR[numIocr_qu8];

                /* Prepare bitfield */
                if (dir_en == PORT_PIN_IN)
                {
#if PORT_NUM_DIR_CHG_SIG > 0
                    /* only save alternate function of output mode if pin is currently direction output */
                    if(((regIOCR_u32 >> bitPos_qu8) & 0x10uL) == 0x10uL)
                    {
                        uint32 idxDirChg_u32;

                        /* lookup correct index for Port_Prv_DirChg array */
                        for (idxDirChg_u32=0uL; idxDirChg_u32 < PORT_NUM_DIR_CHG_SIG; idxDirChg_u32++)
                        {
                            if (Port_Prv_DirChgShortnameLookup_auo[idxDirChg_u32] == pinId_uo)
                            {
                                /* found the correct array index */
                                break;
                            }
                        }

                        /* save alternate function of output mode, will be restored when switched back to output */
                        Port_Prv_DirChg[idxDirChg_u32] = (uint8)((regIOCR_u32 >> bitPos_qu8) & 0x07uL);
                    }
#endif
                    /* Load Characteristic bits 000xx */
                    bitField_qu8 = 0x03uL & Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_CHARACTERISTIC];
                    /* Clear bits x00xx */
                    regIOCR_u32 &= (uint32)~(0x13uL << bitPos_qu8);

                    Mcu_Rb_ResetEndInit();

                    /* always activate hysteresis in PDR0 or PDR1 register since they are shared with driver strength*/
                    if (pin_qu8 <= 7uL)
                    {
                        uint32 regPDR0_u32 = adPortReg_ps->PDR0;

                        regPDR0_u32 &=  ~(uint32)(0x7uL << (pin_qu8 * 4uL));
                        regPDR0_u32 |=           (0x1uL << (pin_qu8 * 4uL));

                        adPortReg_ps->PDR0 = regPDR0_u32;
                    }
                    else
                    {
                        uint32 regPDR1_u32 = adPortReg_ps->PDR1;

                        regPDR1_u32 &=  ~(uint32)(0x7uL << ((pin_qu8-8uL) * 4uL));
                        regPDR1_u32 |=           (0x1uL << ((pin_qu8-8uL) * 4uL));

                        adPortReg_ps->PDR1 = regPDR1_u32;
                    }

                    Mcu_Rb_SetEndInit();
                }
                else // (dir_en == PORT_PIN_OUT)
                {
                    uint32 xCharData_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_CHARACTERISTIC];
                    /* Load Characteristic bit 0x000 */
                    bitField_qu8 = 0x08uL & xCharData_u32;
                    /* Set Direction bit 1xxxx */
                    bitField_qu8 |= (1uL << 4uL);
#if PORT_NUM_DIR_CHG_SIG > 0
                    /* restore old alternate function, saved while switching to IN direction */
                    {
                        uint32 idxDirChg_u32;

                        /* lookup correct index for Port_Prv_DirChg array */
                        for (idxDirChg_u32=0uL; idxDirChg_u32 < PORT_NUM_DIR_CHG_SIG; idxDirChg_u32++)
                        {
                            if (Port_Prv_DirChgShortnameLookup_auo[idxDirChg_u32] == pinId_uo)
                            {
                                /* found the correct array index */
                                break;
                            }
                        }

                        /* correct mask was applied while saving alternate function to Port_Prv_DirChg */
                        bitField_qu8 |= Port_Prv_DirChg[idxDirChg_u32];
                    }
#endif
                    /* Clear all bits PCx */
                    regIOCR_u32 &= (uint32)~(0x1FuL << bitPos_qu8);

                    /* Restore driver strength. Register bits are shared with hysteresis setting */
                    xCharData_u32 = (xCharData_u32 >> 5uL) & 0x7uL;

                    Mcu_Rb_ResetEndInit();

                    if (pin_qu8 <= 7uL)
                    {
                        uint32 regPDR0_u32 = adPortReg_ps->PDR0;

                        regPDR0_u32 &=  ~(uint32)(0x7uL << (pin_qu8 * 4uL));
                        regPDR0_u32 |= (xCharData_u32 << (pin_qu8 * 4uL));

                        adPortReg_ps->PDR0 = regPDR0_u32;
                    }
                    else
                    {
                        uint32 regPDR1_u32 = adPortReg_ps->PDR1;

                        regPDR1_u32 &=  ~(uint32)(0x7uL << ((pin_qu8-8uL) * 4uL));
                        regPDR1_u32 |= (xCharData_u32 << ((pin_qu8-8uL) * 4uL));

                        adPortReg_ps->PDR1 = regPDR1_u32;
                    }

                    Mcu_Rb_SetEndInit();
                }
                /* Set bitfield */
                regIOCR_u32 |= (uint32)(bitField_qu8 << bitPos_qu8);

                adPortReg_ps->IOCR[numIocr_qu8] = regIOCR_u32;

                /* Resume interrupts/Unlock semaphore */
                SchM_Exit_Port_SetIocr();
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
