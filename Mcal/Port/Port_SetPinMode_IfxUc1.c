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

#if (PORT_SET_PIN_MODE_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Sets the output mode of a port pin
 *
 * \param[in] PinId             Signal name
 * \param[in] Mode              Port output mode (e.g. PORT_PIN_MODE_OUTPUT_ADC - see Port_IfxUc1.h
 *                              for a full list of possible output modes)
 *
 * \return                      void
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      // Use signal O_D_FluxCompensator
 *      Port_SetPinMode(PortConf_PortPin_O_D_FluxCompensator, PORT_PIN_MODE_OUTPUT_SPI);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter PortSetPinModeApi is set to true
 *
 ***************************************************************************************************
 */
void Port_SetPinMode(Port_PinType pinId_uo, Port_PinModeType pinMode_u8)
{
    Port_RegMap_t* adPortReg_ps;                                // Port base address
    uint32         modeMask_u32;                                // Mode mask for currently selected pin
    uint8_least    pin_qu8;                                     // Pin number of currently selected pin
    uint8_least    idxPort_qu8;                                 // Port index into PB Port Address array
    uint8_least    bitMap_qu8;                                  // Bitmap of additional data
    uint8_least    muxPos_qu8 = 0;                              // Start position of Mux Array
    uint8_least    dataIdx_qu8 = 0;                             // Current position in Mux Array
    uint8_least    mode_qu8;                                    // Current pin mode entry in Mux Array
    uint8_least    numIocr_qu8;                                 // IOCRx register number for currently selected pin
    uint8_least    bitPos_qu8;                                  // Start position of PCx bitfield of currently selected pin in IOCRx register

    /* Check if PostBuild config pointer is initialised */
    if (Port_Prv_PortPinCfg_pcpcu8 != NULL_PTR)
    {
        /* Check if pin ID is in valid range and pin is valid in this PostBuild configuration */
        if ( (pinId_uo <= Port_Prv_MaxPortPinId_uo) &&
             (Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN] != 0xFF) )
        {
    #ifdef PORT_DEBUG
            Port_Prv_DebugHandler(PORT_SERVICE_ID_SET_PIN_MODE, pinId_uo);
    #endif
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Lookup port index for this pin ID in PortPin config array */
            idxPort_qu8  = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
            /* Lookup port base address in PortAddress array */
            /* MR12 RULE 11.5 VIOLATION: cast is necessary here by design */
            adPortReg_ps = (Port_RegMap_t*)Port_Prv_Address_acpo[idxPort_qu8];
            /* Get IOCR register for currently selected pin */
            numIocr_qu8  = (pin_qu8 - (pin_qu8 % 4uL)) >> 2uL;
            /* Get start position of mode bitfield in PCx bitfield of currently selected pin in IOCR register
             *       Pos =               (PCx start bit           ) */
            bitPos_qu8   = (uint8_least) (((pin_qu8 % 4uL) << 3uL) + 3uL);

#if (PORT_DEV_ERROR_DETECT == STD_ON)
            /* Check if mode changeable is set */
            /* (As each mode info needs at least two bytes load PORT_PIN_DATA_BITMAP and test
             *  whether there are at least 2 bits set */
            bitMap_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_BITMAP];
            if (Port_Prv_Bitcount(bitMap_qu8) < 2uL)
            {
                /* Use dataIdx_qu8 setting to signal mode not changeable */
                dataIdx_qu8 = 0xFE;
            }
            /* Check pin mode parameter */
            else if (pinMode_u8 > PORT_PIN_MODE_MAX_OUTPUT)
            {
                /* Use dataIdx_qu8 setting to signal invalid pin mode */
                dataIdx_qu8 = 0xFF;
            }
            else
#endif
            /* Check current direction */
            if ((adPortReg_ps->IOCR[numIocr_qu8] & (uint32)(1uL << (4uL + bitPos_qu8))) == 0uL)
            {
                /* Use muxPos_qu8 setting to signal wrong direction
                 * (Set Direction to Output before calling SetPinMode API!) */
                muxPos_qu8 = 0xFF;
            }
            else if (pinMode_u8 > PORT_PIN_MODE_LOOKUP_OUTPUT)
            {
                /* Load PORT_PIN_DATA_BITMAP */
                bitMap_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_BITMAP];
                /* Calculate position of PORT_PIN_DATA_MUX_ARRAY
                 * (position depends on availability of PORT_PIN_DATA_CHARACTERISTIC byte) */
                muxPos_qu8 = PORT_PIN_DATA_BITMAP + (bitMap_qu8 & (1uL << PORT_PIN_IDX_CHARACTERISTIC)) + 1uL;
                dataIdx_qu8 = 0;
                /* Search for pinMode_u8 in PORT_PIN_DATA_MUX_ARRAY and return corresponding mux setting
                 * (Mux Array is sorted from lower to higher Pin mode numbers) */
                while (dataIdx_qu8 < PORT_PIN_IDX_MUX_MAX)      // Valid range for dataIdx_qu8 = 0..6
                {
                    if ((bitMap_qu8 & (uint8_least)(1uL << (PORT_PIN_IDX_MUX_ARRAY + dataIdx_qu8))) != 0uL)
                    {
                        /* Lookup pin mode */
                        mode_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][muxPos_qu8 + (dataIdx_qu8 * 2uL) + 0uL];
                        if (mode_qu8 == pinMode_u8)
                        {
                            /* Load pin mode mux value */
                            pinMode_u8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][muxPos_qu8 + (dataIdx_qu8 * 2uL) + 1uL];
                            /* Mode found, exit while loop */
                            break;
                        }
                        else if (mode_qu8 > pinMode_u8)
                        {
                            /* Pin mode not found: Sorted array does not contain pinMode_u8
                             * Use dataIdx_qu8 setting to signal mode not found */
                            dataIdx_qu8 = 0xFF;
                            /* Exit while loop */
                            /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. Because this increases code readability and decreases CPU runtime */
                            break;
                        }
                        else
                        {
                            /* current mode in sorted array still too small -> skip this entry */
                        }
                    }
                    else
                    {
                        /* Pin mode not found: No more array entries
                         * Use dataIdx_qu8 setting to signal mode not found */
                        dataIdx_qu8 = 0xFF;
                        /* Exit while loop */
                        /* MR12 RULE 15.4 VIOLATION: More than one break statement is being used to terminate an iteration statement. Because this increases code readability and decreases CPU runtime */
                        break;
                    }
                    /* Increment to set index to next mode */
                    dataIdx_qu8++;
                }
            }
            else
            {
                /* Pin mode smaller than PORT_PIN_MODE_LOOKUP_OUTPUT -> no lookup necessary */
            }
#if (PORT_DEV_ERROR_DETECT == STD_ON)
            /* Check for mode not changeable error */
            if (dataIdx_qu8 == 0xFEuL)
            {
                /* Error: Mode unchangeable */
                (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_MODE, PORT_E_MODE_UNCHANGEABLE);
            }
            /* Check for lookup error */
            else if (dataIdx_qu8 == 0xFFuL)
            {
                /* Error: pinMode invalid */
                (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_MODE, PORT_E_PARAM_INVALID_MODE);
            }
            else if (muxPos_qu8 == 0xFFuL)
            {
                /* Error: Called with an Output pin mode while direction is set to input */
                (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_MODE, PORT_E_DIRECTION_WRONG);
            }
            else
#endif
            {
                /* Suspend interrupts/Lock semaphore:
                 * In order to avoid data inconsistency when function is interrupted
                 */
                SchM_Enter_Port_SetIocr();

                /* Initialise last 3 bits of PCx bitfield to desired mode (0-7) */
                modeMask_u32 = pinMode_u8 << bitPos_qu8;
                /* Clear mode bits 00xxx */
                adPortReg_ps->IOCR[numIocr_qu8] &= (uint32)~(0x07uL << bitPos_qu8);
                /* Apply mode bits */
                adPortReg_ps->IOCR[numIocr_qu8] |= modeMask_u32;

                /* Resume interrupts/Unlock semaphore */
                SchM_Exit_Port_SetIocr();
            }
        }
        else
        {
            /* Error: pinId invalid */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_MODE, PORT_E_PARAM_PIN);
#endif
        }
    }
    else
    {
        /* Error: PostBuild config pointer invalid */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_SET_PIN_MODE, PORT_E_PARAM_CONFIG);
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
