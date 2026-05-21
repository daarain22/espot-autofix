/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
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
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "Std_Types.h"
#include "rba_AdcDs.h"
#include "rba_AdcDsJdp_Isr.h"
//#include "SchM_rba_AdcDs.h"
#include "rba_Reg.h"
#include RBA_REG_DMA_H

//- Macros --------------------------------------------------------------------


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"
static void rba_AdcDsJdp_ConversionCompleteIsr(rba_AdcDs_HwUnitType hwUnit_en);

//- Local functions ------------------------------------------------------------

//-----------------------------------------------------------------------------
//! \brief ISR called from ADCDS conversion complete interrupt.
//! \note \bThis \bmust \bnot \bbe \bcalled \bfrom \bapplication \b!
//!
//! \param hwUnit_en - ADC HW unit for which interrupt has occurred.
//!
//! \pre The interrupt vector of the channel group must be available and the priority
//! must be configured above the level of the running system.
//!
//! \post AD conversion results are copied to the configured result buffer.
//! If there is a notification configured and enabled the dedicated function
//! will be called after the result buffer has been updated.
//!
//! \return None
//----------------------------------------------------------------------------
static void rba_AdcDsJdp_ConversionCompleteIsr(rba_AdcDs_HwUnitType hwUnit_en)
{
    // The logical number of the unit.
    uint32 unit_u32 = rba_AdcDsJdp_infoTable_st[hwUnit_en].unit_u32;
    uint8 dmaUnit_u8;
    uint8 dmaChannel_u8;

    const rba_AdcDs_Cfg_Unit_tst* unit_pcst = &rba_AdcDsJdp_Config_pcst->unitConfig_pcst[unit_u32];

    // Clear the interrupt source which is DMA. This may differ in dependency of the workaround.
    ///////////////////////////////////////////////////////////////////////////////////////////////

    ///////////////////////////////////////////////////////////////////////////////////////////////
    // NOTE: The link order has to been changed here depending on gate and workaround! This is
    //       required because the TIM does not support the requested gating function.
    //
    // Trigger order for workaround without gating:
    //       ADCDS --> TIM --> DMA(TIM) ==> DMA(DSADC)
    //
    // Trigger order for 1.) workaround with gating and 2.) normal function
    //       ADCDS --> TIM
    //         |
    //         ------> DMA(DSADC) ==> DMA(TIM)
    //
    ///////////////////////////////////////////////////////////////////////////////////////////////

    if (((uint32)unit_pcst->outputMode_en & (uint32)RBA_ADCDS_OUTPUT_TRIGGER_MASK) > 0uL)
    {
        // Clear DMA interrupt source for workaround without gating.
        if (rba_Dma_GetIdx(unit_pcst->dmaGtmId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
        {
            // Clear GTMs DMA interrupt source - for
            // 1.) gating mode
            // 2.) deprecated implementation without gating
            // 3.) compatibility with older versions.
            eDMA_PTR(dmaUnit_u8)->CINT = dmaChannel_u8 & 0x3Fu;       // clear interrupt request flag
        }
    }

    // For compatibility with older versions it is allowed to use every DMA as interrupt source.
    // Therefore all interrupt sources has to be reset independend of any workaround.

    if (rba_Dma_GetIdx(unit_pcst->dmaId_en, &dmaUnit_u8, &dmaChannel_u8) == E_OK)
    {
        // Clear AdcDs DMA interrupt source - for
        // 1.) implementation without GTM use
        // 2.) GTM: implementation without gating
        // 3.) GTM: compatibility with older versions.
        eDMA_PTR(dmaUnit_u8)->CINT = dmaChannel_u8 & 0x3Fu;           // clear interrupt request flag
    }

#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
    if (rba_AdcDsJdp_infoTable_st[hwUnit_en].state_en == RBA_ADCDS_STATE_CALIBRATION)
    {
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        rba_AdcDsJdp_Prv_RuntimeCalibrationCallback(RBA_ADCDSJDP_GET_LOGICAL_UNIT(hwUnit_en));
    }
    else
#endif // (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
    {
        // Perform callback if available.
        if (unit_pcst->unitNotification_pfct != NULL_PTR)
        {
            (*unit_pcst->unitNotification_pfct)();
        }
    }
}

//- Functions -----------------------------------------------------------------

// Service interrupts for unit 0
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit0(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_0);
}


// Service interrupts for unit 1
/////////////////////////////////
// Note: Unit1 is not available for K2 device (keep for test to have equal OS configuration).
void rba_AdcDsJdp_ConversionCompleteIsr_Unit1(void)
{
#if (MCU_RB_MACHINE_DEV != MCU_RB_JDP_UC1_DEV2_ALL)
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_1);
#else
    // Must never happen for K2 device.
    RBA_BSWSRV_DEBUG_HALT();
#endif
}

// Service interrupts for unit 2
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit2(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_2);
}

// Service interrupts for unit 3
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit3(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_3);
}

#if (RBA_ADCDSJDP_NUM_UNITS > 4)

// Service interrupts for unit 4
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit4(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_4);
}

// Service interrupts for unit 5
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit5(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_5);
}

#if (RBA_ADCDSJDP_NUM_UNITS > 6)

// Service interrupts for unit 6
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit6(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_6);
}

// Service interrupts for unit 7
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit7(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_7);
}

// Service interrupts for unit 8
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit8(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_8);
}

// Service interrupts for unit 9
/////////////////////////////////
void rba_AdcDsJdp_ConversionCompleteIsr_Unit9(void)
{
    rba_AdcDsJdp_ConversionCompleteIsr(RBA_ADCDS_HW_UNIT_9);
}

#endif
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"

//- End of Code ---------------------------------------------------------------

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
