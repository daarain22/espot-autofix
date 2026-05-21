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

#if (PORT_REFRESH_PORT_DIRECTION_API == STD_ON)

#define  PORT_START_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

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
 * This function might also reset the output characteristic configuration because of HW restrictions
 *
 ***************************************************************************************************
 */
void Port_RefreshPortDirection(void)
{
    volatile uint32* adPortBase_Pvu32;                          // Port base address of current port
    volatile uint32* adPortReg_Pvu32;                           // Port register address of current port SFR
    uint32           bitMap_u32;                                // Input bitmap for Bitcount function
    uint32           initVal_u32;                               // Init value for IOCRx register
    uint32           dirMask_u32;                               // Direction mask for ODC bitfield in MSCRx register
    uint8_least      idxPort_qu8;                               // Port index into PB Port Address array
    uint8_least      idxArray_qu8;                              // Register index into PB Port Config array
    Port_PinType     pinId_uo;                                  // PinID index
    uint8_least      pin_qu8;                                   // Pin number of currently selected pin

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
                bitMap_u32 = Port_Prv_PortPinCfg_pcpcu8[pinId_uo][PORT_PIN_DATA_BITMAP];
                if ((bitMap_u32 & (1uL << PORT_PIN_IDX_CHARACTERISTIC)) == 0uL)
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

                    /* Find storage position of MSCRx register */
                    /* 1. Load bitmap */
                    bitMap_u32 = Port_Prv_RegInitCfg_pcst[idxPort_qu8].regBitmap_u32;
                    /* 2. Shift out bits of higher register bit positions */
                    bitMap_u32 = bitMap_u32 << (31uL - (pin_qu8 + 1uL));
                    /* 3. Test if bit of wanted register is set */
                    if ((bitMap_u32 & (1uL << 31uL)) != 0uL)
                    {
                        /* Get register position in register array and decrement one because the array index starts at 0 */
                        idxArray_qu8 = Port_Prv_Bitcount(bitMap_u32) - 1uL;
                        /* Get init value of MSCRx register */
                        initVal_u32 = Port_Prv_RegInitCfg_pcst[idxPort_qu8].data_Pau32[idxArray_qu8];
                    }
                    else
                    {
                        /* Init value is not stored in RegInitCfg therefore use MSCR RESETVALUE */
                        initVal_u32 = 0x00009800;
                    }
                    /* Mask over ODC init value in MSCRx register */
                    dirMask_u32 = initVal_u32 & (0x7uL << RBA_REG_SIUL2_MSCRx_ODC_POS);

                    /* Suspend interrupts/Lock semaphore:
                     * In order to avoid data inconsistency when function is interrupted
                     */
                    SchM_Enter_Port_SetMscr();

                    /* Clear ODC bitfield */
                    *adPortReg_Pvu32 &= (uint32)~(0x7uL << RBA_REG_SIUL2_MSCRx_ODC_POS);
                    /* Set bitfield */
                    *adPortReg_Pvu32 |= dirMask_u32;

                    /* Resume interrupts/Unlock semaphore */
                    SchM_Exit_Port_SetMscr();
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

#define  PORT_STOP_SEC_NORMAL_CODE
#include "Port_Cfg_MemMap.h"

// PORT_REFRESH_PORT_DIRECTION_API == STD_ON
#endif

// MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1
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
