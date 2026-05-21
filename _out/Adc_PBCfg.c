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
#include "Adc.h"

/* declaration of callback functions */
#define ADC_START_SECTION_CODE_FAST
#include "Adc_MemMap.h"
/* MISRA RULE 8.8 VIOLATION: Callback functions declared for exclusive use inside this file. */
extern void rba_IoMcuCB_AdcGroup_Id00_4Cyl(void);
#define ADC_STOP_SECTION_CODE_FAST
#include "Adc_MemMap.h"


/* Global Config */
#define RBA_ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
static const Adc_Cfg_GlobalConfigType Adc_Cfg_GlobalConfig_st =
{
    (ADC_CFG_PRESCALER - 1u)
};
#define RBA_ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"


// Resolve the unit index from the name offset.
#define RBA_ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
/* MISRA RULE 11.3 VIOLATION: Pointer assignment to a register requires cast. */
static const Adc_Cfg_SignalEntry_tst Adc_SignalIndex_4Cyl_pcst[ADC_CFG_LAST_SIGNAL_NUMBER] =
{
  {       ADC_RB_HW_UNIT_BKG,     0,         6,                                                                   NULL_PTR,     0,}, /* APP1_I_A */
  {       ADC_RB_HW_UNIT_BKG,     0,         7,                                                                   NULL_PTR,     0,}, /* APP2_I_A */
  {       ADC_RB_HW_UNIT_BKG,     0,         5,                                                                   NULL_PTR,     0,}, /* BattURaw_I_A */
  {       ADC_RB_HW_UNIT_BKG,     8,         1,                                                                   NULL_PTR,     0,}, /* BrkMn_I_A */
  {       ADC_RB_HW_UNIT_BKG,    10,         7,                                                                   NULL_PTR,     0,}, /* E_A_DSBKV */
  {       ADC_RB_HW_UNIT_BKG,     3,         3,                                                                   NULL_PTR,     0,}, /* E_A_KND */
  {       ADC_RB_HW_UNIT_BKG,     5,         3,                                                                   NULL_PTR,     0,}, /* E_A_LBK */
  {       ADC_RB_HW_UNIT_BKG,     4,         0,                                                                   NULL_PTR,     0,}, /* E_A_LDF */
  {       ADC_RB_HW_UNIT_BKG,    10,         5,                                                                   NULL_PTR,     0,}, /* E_A_WG */
  {       ADC_RB_HW_UNIT_BKG,     8,         0,                                                                   NULL_PTR,     0,}, /* HEGO_adS2B1ADCSens */
  {       ADC_RB_HW_UNIT_BKG,     0,         0,                                                                   NULL_PTR,     0,}, /* I_A_CTS */
  {       ADC_RB_HW_UNIT_BKG,     2,         2,                                                                   NULL_PTR,     0,}, /* I_A_IATS1 */
  {       ADC_RB_HW_UNIT_BKG,     4,         1,                                                                   NULL_PTR,     0,}, /* I_A_IP1 */
  {       ADC_RB_HW_UNIT_BKG,     3,         2,                                                                   NULL_PTR,     0,}, /* I_A_IP2 */
  {       ADC_RB_HW_UNIT_BKG,     3,         1,                                                                   NULL_PTR,     0,}, /* I_A_RAILPS */
};
#define RBA_ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"


#define Adc_Cfg_ExtMuxConfigNum_4Cyl                  (0)


#define Adc_Cfg_AdcGroup_Id00_ChnNum_4Cyl             (15)

#define Adc_Rb_GroupConfig_AdcGroup_Id00_4Cyl_st \
{ \
    15,                                           /* number of used ports */ \
    {0x00e1,0x0000,0x0004,0x000e,0x0003,0x0008,0x0000,0x0000,0x0003,0x0000,0x00a0,}, /* channel list */ \
    ADC_PRV_RESOLUTION_12BIT,                     /* resolution */ \
    ADC_TRIGG_SRC_HW,                             /* trigger source */ \
    ADC_HW_TRIG_RISING_EDGE,                      /* trigger type */ \
    0,                                            /* logical HW Id */ \
    ADC_RB_HW_UNIT_BKG,                           /* physical HW Id (HW unit number) */ \
    ADC_PRV_PRIORITY_BKG,                         /* group priority */ \
    ADC_PRIORITY_NONE,                            /* priority implementation */ \
    ADC_GROUP_REPL_SUSPEND_RESUME,                /* replacement mode */ \
    ADC_ACCESS_MODE_STREAMING,                    /* access mode */ \
    ADC_CONV_MODE_ONESHOT,                        /* conversion mode */ \
    ADC_STREAM_BUFFER_CIRCULAR,                   /* buffer mode */ \
    1,                                            /* number of conversions */ \
    ADC_PRV_GROUP_GATE_EMPTY,                     /* gate signal */ \
    ADC_PRV_GROUP_TRIG1,                          /* trigger line */ \
    NULL_PTR,                                     /* multiplexer configuration */ \
    &rba_IoMcuCB_AdcGroup_Id00_4Cyl,              /* Callback */ \
    0x0000,                                       /* Bitmask for direct accessed channels */ \
    0x0000,                                       /* Bitmask for DMA handled channels */ \
    RBA_DMA_NUM_IDS_E,                            /* Shortname of DMA */ \
}

#define RBA_ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
static const Adc_Cfg_GroupConfigType Adc_Rb_GroupConfig_4Cyl_ast[] =
{
    Adc_Rb_GroupConfig_AdcGroup_Id00_4Cyl_st,
};
#define RBA_ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"



/****************************************************************************************************
 Definitions of Adc_ConfigType for each post build variant
****************************************************************************************************/
#define RBA_ADC_START_SECTION_CONST_32
#include "Adc_MemMap.h"
const Adc_ConfigType AdcConfigSet_4Cyl =
{
    &Adc_Cfg_GlobalConfig_st,                     /* global config ptr */
    Adc_Rb_GroupConfig_4Cyl_ast,                  /* group list ptr */
    1,                                            /* number of HW configs/unit entries */
    1,                                            /* number of group entries */
    0,                                            /* index of background group */
    Adc_SignalIndex_4Cyl_pcst,                    /* pointer to signal reference table */
};

#define RBA_ADC_STOP_SECTION_CONST_32
#include "Adc_MemMap.h"


/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
