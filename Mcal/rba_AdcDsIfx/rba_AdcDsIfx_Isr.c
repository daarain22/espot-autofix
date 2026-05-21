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

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

#include "Std_Types.h"
#include "rba_AdcDs.h"
#include "rba_AdcDsIfx_Isr.h"
//#include "SchM_rba_AdcDs.h"
//#include "rba_Reg.h"

//- Macros --------------------------------------------------------------------


//- File checks ---------------------------------------------------------------


//- Typedefs ------------------------------------------------------------------


//- Variables -----------------------------------------------------------------


//- Declarations --------------------------------------------------------------

#define RBA_ADCDS_START_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"
static void rba_AdcDsIfx_ConversionCompleteISR(rba_AdcDs_HwUnitType hwUnit_en);

//- Local functions -----------------------------------------------------------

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
static void rba_AdcDsIfx_ConversionCompleteISR(rba_AdcDs_HwUnitType hwUnit_en)
{
#if (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
    if (rba_AdcDsIfx_infoTable_st[hwUnit_en].state_en == RBA_ADCDS_STATE_CALIBRATION)
    {
        /* MR12 RULE 10.5 VIOLATION:
           Info-table unit_u32 is filled with enumeration constants during startup.
           These constants start with 0 for the first entry.
           Therefore it is possible to cast them back to their original type. */
        rba_AdcDsIfx_Prv_RuntimeCalibrationCallback(RBA_ADCDSIFX_GET_LOGICAL_UNIT(hwUnit_en));
    }
    else
#endif // (RBA_ADCDS_CFG_CALIBRATION_RUNTIME == STD_ON)
    {
        // Perform callback if available.
        if (rba_AdcDsIfx_Config_pcst->unitConfig_pcst[rba_AdcDsIfx_infoTable_st[hwUnit_en].unit_u32].unitNotification_pfct != NULL_PTR)
        {
            (*rba_AdcDsIfx_Config_pcst->unitConfig_pcst[rba_AdcDsIfx_infoTable_st[hwUnit_en].unit_u32].unitNotification_pfct)();
        }
    }
}

//- Functions -----------------------------------------------------------------

// Service interrupts for unit 0
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit0_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_0);
}

// Service interrupts for unit 1
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit1_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_1);
}

#if (RBA_ADCDSIFX_NUM_UNITS > 2)

// Service interrupts for unit 2
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit2_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_2);
}

#if (RBA_ADCDSIFX_NUM_UNITS > 3)

// Service interrupts for unit 3
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit3_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_3);
}

// Service interrupts for unit 4
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit4_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_4);
}

// Service interrupts for unit 5
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit5_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_5);
}

#if (RBA_ADCDSIFX_NUM_UNITS > 6)

// Service interrupts for unit 6
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit6_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_6);
}

// Service interrupts for unit 7
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit7_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_7);
}

// Service interrupts for unit 8
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit8_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_8);
}

// Service interrupts for unit 9
/////////////////////////////////
void rba_AdcDsIfx_ConversionCompleteISR_Unit9_SRM(void)
{
    rba_AdcDsIfx_ConversionCompleteISR(RBA_ADCDS_HW_UNIT_9);
}

#endif
#endif
#endif

#define RBA_ADCDS_STOP_SECTION_CODE_FAST
#include "rba_AdcDs_MemMap.h"

//- End of Code ---------------------------------------------------------------

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
