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
 * \brief Resets the output mode of a port pin to its init value
 *
 * \param[in] PinId         Signal name
 *
 * \return                  E_OK, E_NOT_OK
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      // Use signal O_D_FluxCompensator
 *      Port_Rb_ResetPinMode(PortConf_PortPin_O_D_FluxCompensator);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType Port_Rb_ResetPinMode(Port_PinType pinId_uo)
{
    Port_RegMap_t*   adPortReg_ps;                              // Port base address
    uint32           initVal_u32;                               // Init value for IOCRx register
    uint32           modeMask_u32;                              // Mode mask for currently selected pin
    uint8_least      idxPort_qu8;                               // Port index into PB Port Address array
    uint8_least      idxArray_qu8;                              // Register index into PB Port Config array
    uint8_least      numIocr_qu8;                               // IOCRx register number for currently selected pin
    uint8_least      bitPos_qu8;                                // Start position of PCx bitfield of currently selected pin in IOCRx register
    uint8_least      pin_qu8;                                   // Pin number of currently selected pin
    uint8            bitMap_u8;                                 // Input bitmap for Bitcount function
    Std_ReturnType   retVal = E_OK;                             // Return value

    /* Check if PostBuild config pointer is initialised */
    if(Port_Prv_PortPinCfg_pcpcu8 != NULL_PTR)
    {
        /* Check if pin ID is in valid range and pin is valid in this PostBuild configuration */
        if ( (pinId_uo <= Port_Prv_MaxPortPinId_uo) &&
             (Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN] != 0xFF) )
        {
    #ifdef PORT_DEBUG
            Port_Prv_DebugHandler(PORT_SERVICE_ID_RESET_PIN_MODE, pinId_uo);
    #endif
            /* Lookup pin number for this pin ID in PortPin config array */
            pin_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Lookup port index for this pin ID in PortPin config array */
            idxPort_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PORT_IDX];
            /* Lookup port base address in PortAddress array */
            /* MR12 RULE 11.5 VIOLATION: cast is necessary here by design */
            adPortReg_ps = (Port_RegMap_t*)Port_Prv_Address_acpo[idxPort_qu8];
            /* Get IOCRx register for currently selected pin */
            numIocr_qu8 = (pin_qu8 - (pin_qu8 % 4uL)) >> 2uL;
            /* Get start position of PCx bitfield of currently selected pin in IOCRx register
             *     Pos =               (PCx start bit           ) */
            bitPos_qu8 = (uint8_least) (((pin_qu8 % 4uL) << 3uL) + 3uL);

            /* Check current direction */
            if ((adPortReg_ps->IOCR[numIocr_qu8] & (uint32)(1uL << (4uL + bitPos_qu8))) == 0uL)
            {
                /* Error: Called while direction is set to input */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
                (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_RESET_PIN_MODE, PORT_E_DIRECTION_WRONG);
#endif
            }
            else
            {
                /* Find storage position of IOCRx register */
                /* 1. Load bitmap */
                bitMap_u8 = (uint8)Port_Prv_RegInitCfg_pcst[idxPort_qu8].regBitmap_u16;
                /* 2. Shift out bits of higher register bit positions */
                bitMap_u8 = bitMap_u8 << (7uL - (numIocr_qu8 + PORT_REG_IDX_IOCR0));
                /* 3. Test if bit of wanted register is set */
                if ((bitMap_u8 & (1uL << 7uL)) != 0uL)
                {
                    /* Get register position in register array and decrement one because the array index starts at 0 */
                    idxArray_qu8 = Port_Prv_Bitcount(bitMap_u8) - 1uL;
                    /* Get init value of IOCRx register */
                    initVal_u32 = Port_Prv_RegInitCfg_pcst[idxPort_qu8].data_Pau32[idxArray_qu8];
                }
                else
                {
                    /* Init value is not stored in RegInitCfg therefore use IOCR RESETVALUE */
                    initVal_u32 = 0x10101010;
                }
                /* Mask over mode bitfield in PCy init value of IOCRx register */
                modeMask_u32 = initVal_u32 & (uint32)(0x7uL << bitPos_qu8);

                /* Suspend interrupts/Lock semaphore:
                 * In order to avoid data inconsistency when function is interrupted
                 */
                SchM_Enter_Port_SetIocr();

                /* Reset mode by restoring last 3 bits of PCx bitfield to initial settings */
                /* Clear mode bits */
                adPortReg_ps->IOCR[numIocr_qu8] &= (uint32)~(0x7uL << bitPos_qu8);
                /* Apply mode bits */
                adPortReg_ps->IOCR[numIocr_qu8] |= modeMask_u32;

                /* Resume interrupts/Unlock semaphore */
                SchM_Exit_Port_SetIocr();
#if (PORT_DEV_ERROR_DETECT == STD_ON)
            }
#endif
        }
        else
        {
            /* Error: pinId invalid */
    #if (PORT_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_RESET_PIN_MODE, PORT_E_PARAM_PIN);
    #endif
            retVal = E_NOT_OK;
        }
    }
    else
    {
        /* Error: PostBuild config pointer invalid */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_RESET_PIN_MODE, PORT_E_PARAM_CONFIG);
#endif
        retVal = E_NOT_OK;
    }
    return retVal;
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
