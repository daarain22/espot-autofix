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

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
#include "rba_AdcDs.h"
#include "rba_AdcDs_Cfg.h"

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

/* includes for result buffers */
#include "kndet_pubconf.h"


/* Declaration of callback functions. */
/* MR12 RULE 8.5 VIOLATION: Callback functions declared for exclusive use inside this file. */
extern void KnDet_SubBlock_ISR(void);


// Filter data.
//------------------------------------------------------------------------------------------------------------------
#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
const rba_AdcDs_FilterParameters_tst rba_AdcDs_Filter_KnDet_AdcDs_FilterSet_cst =
{
    200,                                          /* decimation rate / oversampling rate */
    RBA_ADCDSIFX_FIR_FILTER_FIR12,                /* FIR filter settings */
    RBA_ADCDSIFX_COMB_FILTER_COMB3,               /* COMB filter setting */
    2,                                            /* FIR shift setting */
    3,                                            /* COMB shift setting */
};
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"


// Global settings for all ADCDS.
#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
static const rba_AdcDs_Cfg_Global_tst rba_AdcDs_Cfg_Global_st =
{
    RBA_ADCDSIFX_CLOCK_FLEXRAY
};
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"


// The overview to all result buffers.
#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
// hwUnit,  bufferSize_u32, {                        adcValue_puo,                        gtmValue_puo, },
//------------------------------------------------------------------------------------------------------------------
static const rba_AdcDs_ResultEntry_tst rba_AdcDs_Cfg_ResultBufferTable_4Cyl_ast[1] =
{
    {   2,             256, {                    KnDet_SigEvalMem,                            NULL_PTR, }, }, /* KnDet_AdcDs_Chn1 */
};
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"




// Resolve the unit index from the name offset.
#define RBA_ADCDS_START_SECTION_CONST_8
#include "rba_AdcDs_MemMap.h"
static const uint8 rba_AdcDs_UnitIndex_4Cyl_cu8[RBA_ADCDS_CFG_LAST_UNIT_NUMBER] =
{
       0, /* KnDet_AdcDs_Chn1 */
};
#define RBA_ADCDS_STOP_SECTION_CONST_8
#include "rba_AdcDs_MemMap.h"


#define AdcDs_NumHwUnitUsed_4Cyl (1)

#define rba_AdcDs_Cfg_Unit_KnDet_AdcDs_Chn1_4Cyl_st \
{ \
    RBA_ADCDS_HW_UNIT_2,                          /* HW unit ID */ \
    0x03,                                         /* Bit mask of the used input channels for this unit */ \
    0x00,                                         /* Bit mask of the biased input channels for this unit */ \
    RBA_ADCDS_DIFFERENTIAL_SIGNAL,                /* input type */ \
    RBA_ADCDS_REFERENCE_VCM,                      /* input reference for single ended signals */ \
    RBA_ADCDSIFX_MCLK_DIV_4,                      /* modulator clock divider */ \
    0x00u,                                        /* automatic synchronous start */ \
    RBA_ADCDS_GAIN_1,                             /* gain */ \
    RBA_ADCDS_CHANNEL_0,                          /* default channel */ \
    &rba_AdcDs_Filter_KnDet_AdcDs_FilterSet_cst,  /* filter settings for the Comb/FIR filter */ \
    RBA_ADCDS_BUFFER_MODE_CIRCULAR,               /* buffer mode */ \
    RBA_ADCDS_GATE_OFF,                           /* gate line for generation of service requests */ \
    RBA_ADCDS_GATE_LEVEL_HIGH,                    /* gate level for generation of service requests */ \
    85,                                           /* number of counts between SRN event triggers */ \
    RBA_ADCDS_OUTPUT_DMA,                         /* trigger and DMA output mode */ \
    RBA_GTM_NUM_TIMIDS_E,                         /* GTM TIM resource (unit & channel) */ \
    RBA_DMA_NUM_IDS_E,                            /* DMA resource (unit & channel) for GTM result */ \
    rba_Dma_KnDet_Dma_Chn1,                       /* DMA resource (unit & channel) for Adc-DS result */ \
    &KnDet_SubBlock_ISR,                          /* Callback function */ \
    RBA_ADCDS_CALIBRATION_NONE,                   /* Calibration mode */ \
}

#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"
static const rba_AdcDs_Cfg_Unit_tst rba_AdcDs_Cfg_Unit_4Cyl_ast[] =
{
    rba_AdcDs_Cfg_Unit_KnDet_AdcDs_Chn1_4Cyl_st,
};
#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"



//***************************************************************************************************
//! \brief Definitions of rba_AdcDs_ConfigType for each post build variant
//***************************************************************************************************

#define RBA_ADCDS_START_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"

const rba_AdcDs_ConfigType rba_AdcDsConfigSet_4Cyl =
{
    &rba_AdcDs_Cfg_Global_st,                     /* global config */
    rba_AdcDs_Cfg_Unit_4Cyl_ast,                  /* HW config */
    rba_AdcDs_Cfg_ResultBufferTable_4Cyl_ast,     /* result buffer table */
    1,                                            /* number of used HW units */
    rba_AdcDs_UnitIndex_4Cyl_cu8,                 /* index table */
};


#define RBA_ADCDS_STOP_SECTION_CONST_32
#include "rba_AdcDs_MemMap.h"


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
