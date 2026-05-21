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

#ifndef RBA_ADCJDP_H
#define RBA_ADCJDP_H

//- Includes ------------------------------------------------------------------

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include "rba_AdcJdp_Types.h"
#include "rba_Reg.h"
#include RBA_REG_SARADC_H

//- Macros --------------------------------------------------------------------

//! \brief Vendor ID
#define RBA_ADCJDP_VENDOR_ID                        6

//! \brief Module ID
#define RBA_ADCJDP_MODULE_ID                        255

//! \name AUTOSAR version 4.02
//! The version of this non-AUTOSAR component is equivalent to AUTOSAR 4.02.
//! @{
#define RBA_ADCJDP_AR_RELEASE_MAJOR_VERSION         4 //!< Major version
#define RBA_ADCJDP_AR_RELEASE_MINOR_VERSION         0 //!< Minor version
#define RBA_ADCJDP_AR_RELEASE_REVISION_VERSION      2 //!< Revision version
//! @}

//! \name Software version
//! Version of the vendor specific implementation of the module.
//! @{
#define RBA_ADCJDP_SW_MAJOR_VERSION                 4  //!< Software major version
#define RBA_ADCJDP_SW_MINOR_VERSION                 22 //!< Software minor version
#define RBA_ADCJDP_SW_PATCH_VERSION                 0  //!< Software patch version
//! @}


// Use human readable names instead of abbreviations from register definition.
#define RBA_ADCJDP_NUM_UNITS                        (uint32)RBA_REG_SARADC_NUM_UNIT
#define RBA_ADCJDP_NUM_CHANNELS                     (uint32)RBA_REG_SARADC_NUM_CHL

// Use this for debugging ST DEV3PLUS
#define RBA_ADCJDP_DEBUG_ST_DEV3PLUS                STD_OFF  // Must be STD_OFF for delivery!

//- Typedefs ------------------------------------------------------------------

// NOTE:
// This naming is not CodingGuideline conform and is used to get access to the HW unit registers like
// implemented in IFX. This is good to produce human readable code.
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
typedef struct
{
    rba_Reg_SARADC_tst* UNIT[2*RBA_REG_SARADC_NUM_UNIT];
} rba_AdcJdp_SARADC_Dev2_Unit_tst;
#endif

//- Variables -----------------------------------------------------------------


// Give local access to unit addressing array.
#define ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
#if (MCU_RB_MACHINE_DEV == MCU_RB_JDP_UC1_DEV2_ALL)
extern const rba_AdcJdp_SARADC_Dev2_Unit_tst rba_AdcJdp_Units_cst;
#else
extern const rba_Reg_SARADC_Unit_tst rba_AdcJdp_Units_cst;
#endif
#define ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"

///////////////////////////////////////////////////////////////////////////////
// Helper structures.
///////////////////////////////////////////////////////////////////////////////

//! \brief The current converted group and (maybe) a suspended group is filled in here.
//! (Inplementation is done in Adc.c, but do not declare in Adc.h)
#define ADC_START_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"
extern Adc_Prv_ConversionInfoType Adc_Prv_conversionInfo_st[];
#define ADC_STOP_SECTION_VAR_CLEARED_32
#include "Adc_MemMap.h"


//- Inline functions ----------------------------------------------------------

// Counting bits set, Brian Kernighan's way (first published by Peter Wegner in 1960).
// Brian Kernighan's method goes through as many iterations as there are set bits. So if we have a 32-bit word with
// only the high bit set, then it will only go once through the loop.
LOCAL_INLINE uint32 rba_AdcJdp_Prv_CountBitsSet(uint32 bitField_u32)
{
//    // The original code:
//    uint32 count_u32;
//    for (count_u32 = 0; bitField_u32 != 0; count_u32++)
//    {
//        bitField_u32 &= bitField_u32 - 1;                   // clear the least significant bit set
//    }
//    return count_u32;

    // The MISRA conform code:
    uint32 count_u32 = 0uL;
    while (bitField_u32 != 0uL)
    {
        bitField_u32 &= bitField_u32 - 1u;                  // clear the least significant bit set
        count_u32++;
    }
    return count_u32;
}

//- Functions -----------------------------------------------------------------

#define ADC_START_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

extern void             rba_AdcJdp_Init(const Adc_ConfigType* actualConfig_pcst);
extern void             rba_AdcJdp_DeInit(void);
extern void             rba_AdcJdp_StartGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern void             rba_AdcJdp_StopGroupConversion(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern Std_ReturnType   rba_AdcJdp_ReadGroup(Adc_ValueGroupType* resultBuffer_puo, const Adc_Cfg_GroupConfigType* groupConfig_pcst, Adc_ValueGroupType* dataBuffer_puo);
extern void             rba_AdcJdp_EnableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst);
extern void             rba_AdcJdp_DisableHardwareTrigger(const Adc_Cfg_GroupConfigType* groupConfig_pcst);

#if (ADC_CFG_ENABLE_MEDC17_LEGACY == STD_ON)
// Special functions for legacy adapters.
extern Std_ReturnType   rba_AdcJdp_StartForceLow(Adc_Cfg_SignalNumber_ten signalNumber_en);
extern void             rba_AdcJdp_StopForceLow(void);
#endif

#if (ADC_CFG_ENABLE_SAFETY_CHECK == STD_ON)
// Special functions for safety features.
extern Std_ReturnType   rba_AdcJdp_GetSafetyCheckResult(void);
#endif

// Special functions for complex drivers.
extern Std_ReturnType   rba_AdcJdp_SetChannelConversion(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8);
extern Std_ReturnType   rba_AdcJdp_SetupDmaChannel(const Adc_Cfg_SignalEntry_tst* signalEntry_pcst, uint8 value_u8);

#define ADC_STOP_SECTION_CODE_NORMAL
#include "Adc_MemMap.h"

#endif // (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#endif // RBA_ADCJDP_H

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/

