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

#if (PORT_REFRESH_PORT_DIRECTION_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Resets direction of all Pins which are not configured as pin direction changeable
 *
 * \param                       void

 * \return                      void
 *
 * \rba_example
 * \code
 * #include "port.h"
 * void main(void)
 * {
 *      Port_RefreshPortDirection();
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter PortRefreshPortDirectionApi
 * is set to true.
 * This function will only change the direction of pins which NOT have the configuration tag
 * PortPinDirectionChangeable set.
 * This function will also reset the input/output characteristic configuration and the output mode
 * of the pins because of HW restrictions
 *
 ***************************************************************************************************
 */
void Port_RefreshPortDirection(void)
{
    Port_RegMap_t*   adPortReg_ps;                              // Port register address of current port SFR
    uint32           initVal_u32;                               // Init value for IOCRx register
    uint32           dirMask_u32;                               // Direction mask for PCy bitfield in IOCRx register
    uint8_least      idxPort_qu8;                               // Port index into PB Port Address array
    uint8_least      idxArray_qu8;                              // Register index into PB Port Config array
    uint8_least      numIocr_qu8;                               // IOCRx register number for currently selected pin
    uint8_least      bitPos_qu8;                                // Start position of PCx bitfield of currently selected pin in IOCRx register
    uint8_least      pin_qu8;                                   // Pin number of currently selected pin
    Port_PinType     pinId_uo;                                  // PinID index
    uint8            bitMap_u8;                                 // Input bitmap for Bitcount function

    /* Check if PostBuild config pointer is initialised */
    if(Port_Prv_PortPinCfg_pcpcu8 != NULL_PTR)
    {
        /* Loop over all pins in this PB configuration */
        for (pinId_uo = 0; pinId_uo <= Port_Prv_MaxPortPinId_uo; pinId_uo++)
        {
    #ifdef PORT_DEBUG
            Port_Prv_DebugHandler(PORT_SERVICE_ID_REFRESH_PORT_DIRECTION, pinId_uo);
    #endif
            /* Lookup pin number for this pin ID in PortPinId array */
            pin_qu8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_PIN];
            /* Check if pin is valid in this PostBuild configuration */
            if (pin_qu8 != 0xFFuL)
            {
                /* If not PortPinDirectionChangeable then also Bit position
                 * PORT_PIN_IDX_CHARACTERISTIC is not set in PortPinCfg Bitmap */
                bitMap_u8 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_BITMAP];
                if ((bitMap_u8 & (1uL << PORT_PIN_IDX_CHARACTERISTIC)) == 0uL)
                {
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

                    /* Find storage position of IOCRx register */
#if PORT_REG_IDX_IOCR12 > 7
    #error Current implementation relies on 8 bit Bitmap variable!
#endif
                    /* 1. Load bitmap */
                    bitMap_u8 = (uint8)Port_Prv_RegInitCfg_pcst[idxPort_qu8].regBitmap_u16;
                    /* 2. Shift out bits of higher register bit positions */
                    bitMap_u8 = bitMap_u8 << (PORT_REG_IDX_IOCR12 - (PORT_REG_IDX_IOCR0 + numIocr_qu8));
                    /* 3. Test if bit of wanted register is set */
                    if ((bitMap_u8 & (1uL << PORT_REG_IDX_IOCR12)) != 0uL)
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
                    /* Mask over PCy init value in IOCRx register */
                    dirMask_u32 = initVal_u32 & (uint32)(0x1FuL << bitPos_qu8);

                    /* Suspend interrupts/Lock semaphore:
                     * In order to avoid data inconsistency when function is interrupted
                     */
                    SchM_Enter_Port_SetIocr();

                    /* Highest bit in IOCR PCx pin bitfield determines the direction:
                     *   0 = Input direction
                     *   1 = Output direction
                     * But for consistency reasons the input / output characteristics will be reloaded too! */

                    /* Clear PCx bitfield  */
                    adPortReg_ps->IOCR[numIocr_qu8] &= (uint32)~(0x1FuL << bitPos_qu8);
                    /* Set PCx bitfield */
                    adPortReg_ps->IOCR[numIocr_qu8] |= dirMask_u32;

                    /* Resume interrupts/Unlock semaphore */
                    SchM_Exit_Port_SetIocr();
                }
                else
                {
                    /* No else path (pins whose direction is not changeable have to be ignored) */
                }
            }
            else
            {
                /* No else path (pins which are not valid in this PostBuild configuration have to be ignored) */
            }
        }
    }
    else
    {
        /* Error: PostBuild config pointer invalid */
#if (PORT_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(PORT_MODULE_ID, PORT_INSTANCE_ID, PORT_SERVICE_ID_REFRESH_PORT_DIRECTION, PORT_E_PARAM_CONFIG);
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
