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

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "rba_Gtm_PBcfg.h"
#include "rba_Reg.h"
#include RBA_REG_GTM_H
#include "rba_Gtm_Cfg_Prv.h"
#include "rba_Gtm_group_inv.h"
#include "rba_Gtm_Mcs_RamDef.h"

/* To indicate error found or not */
#define GTM_ERROR_FOUND                 (1)

#define RBA_GTM_START_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"
rba_Gtm_ConfigType const rba_Gtm_Config_4Cyl = rba_Gtm_Config_4Cyl_E;

#define RBA_GTM_STOP_SEC_CONST_ENUM
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_8
#include "rba_Gtm_MemMap.h"
struct TimChan_st const rba_Gtm_TimRslvr_acst[RBA_GTM_NUM_TIMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    { { 0, 1 },        },     // E_F_EPMCRSSENSADD
    { { 0, 4 },        },     // E_F_FETH
    { { 1, 7 },        },     // E_F_HFM1
    { { 0, 0 },        },     // E_P_KWDG1
    { { 0, 2 },        },     // E_P_NWGE
    { { 2, 6 },        },     // Fsc0_PinInt
    { { 2, 1 },        },     // GbxNPos_I_P
    { { 2, 3 },        },     // Gpta_GetTog
    { { 2, 7 },        },     // KnDet_Tim_WA
    { { 1, 5 },        },     // RST5_IN_GTM
    { { 1, 6 },        },     // rba_IoExtCj135_HtrCtrl
};


struct TomChan_st const rba_Gtm_TomRslvr_acst[RBA_GTM_NUM_TOMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{ //  rba_Gtm_Config_4Cyl,
    { { 0, 12 },       },    // Fan0_O_P
    { { 2, 14 },       },    // IoExtLibTom
    { { 1,  2 },       },    // KPE_O_P
    { { 0,  2 },       },    // P_TEV
    { { 0,  0 },       },    // PortPhaIntkB1
    { { 0,  9 },       },    // ThrVlv_O_T_B1
    { { 2,  0 },       },    // TrbCh_O_T_B1
    { { 3, 13 },       },    // rba_IoExtCj135_Clock
};


struct AtomChan_st const rba_Gtm_AtomRslvr_acst[RBA_GTM_NUM_ATOMIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    { { 4, 6 },       },    // Adc_Trigger_Background
    { { 0, 2 },       },    // EngSpd_O_P
    { { 3, 7 },       },    // EpmHCrS_TimeOut
    { { 7, 6 },       },    // EpmHCrS_dPllCor
    { { 5, 3 },       },    // IgnH_Chl00
    { { 1, 0 },       },    // IgnH_Chl01
    { { 4, 1 },       },    // IgnH_Chl02
    { { 6, 6 },       },    // IgnH_Chl03
    { { 2, 1 },       },    // InjHGdi_Chl00
    { { 1, 7 },       },    // InjHGdi_Chl01
    { { 2, 2 },       },    // InjHGdi_Chl02
    { { 2, 7 },       },    // InjHGdi_Chl03
    { { 0, 3 },       },    // KnDet_MeasWinCtl_Chl0
    { { 0, 5 },       },    // KnDet_MeasWinCtl_Chl1
    { { 1, 5 },       },    // MfH_Msv0Chl0
    { { 1, 3 },       },    // MfH_Msv0Chl1
    { { 0, 4 },       },    // rba_IoExtCj135_HtrCtrl0
};

#define RBA_GTM_STOP_SEC_CONST_8
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_16
#include "rba_Gtm_MemMap.h"
#if (RBA_GTM_NUM_MCSIDS > 0)
struct McsChan_st const rba_Gtm_McsRslvr_acst[RBA_GTM_NUM_MCSIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    // Gpta_TogEval
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_GPTA_TOGEVAL_STARTVARS, 0xFF, 3, 1},
    },
    // IgnH_Chl00
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL00_STARTVARS, 0xFF, 0, 0},
    },
    // IgnH_Chl01
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL01_STARTVARS, 0xFF, 0, 1},
    },
    // IgnH_Chl02
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL02_STARTVARS, 0xFF, 0, 2},
    },
    // IgnH_Chl03
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL03_STARTVARS, 0xFF, 0, 3},
    },
    // InjHGdi_Chl00
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL00_STARTVARS, 0xFF, 1, 0},
    },
    // InjHGdi_Chl01
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL01_STARTVARS, 0xFF, 1, 2},
    },
    // InjHGdi_Chl02
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL02_STARTVARS, 0xFF, 1, 1},
    },
    // InjHGdi_Chl03
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL03_STARTVARS, 0xFF, 1, 3},
    },
    // KnDet_MeasWinCtl_Chl0
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_KNDET_MEASWINCTL_CHL0_STARTVARS, 0xFF, 3, 3},
    },
    // KnDet_MeasWinCtl_Chl1
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_KNDET_MEASWINCTL_CHL1_STARTVARS, 0xFF, 3, 4},
    },
    // MfH_Msv0Chl0
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_MFH_MSV0CHL0_STARTVARS, 0xFF, 1, 5},
    },
    // MfH_Msv0Chl1
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_MFH_MSV0CHL1_STARTVARS, 0xFF, 1, 4},
    },
    // rba_IoExtCj135_HtrCtrl0
    {
        { LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_RBA_IOEXTCJ135_HTRCTRL0_STARTVARS, 0xFF, 3, 0},
    },
};

#endif

#if (RBA_GTM_NUM_FIFOIDS > 0)
const struct FifoChan_st rba_Gtm_FifoRslvr_acst[RBA_GTM_NUM_FIFOIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    //   Mod,   Ch,   ARU   RAM   RAM    
    //               comm, Strt,  End    
};

#endif
#define RBA_GTM_STOP_SEC_CONST_16
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
const struct BrcChan_st rba_Gtm_BrcRslvr_acst[RBA_GTM_NUM_BRCIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    // DEST,       SRC,    IDX     
    { {0x00000001, 0x100F, 0x00}, },    // rba_IoExtCj135_HtrCtrlBrc
};


#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_8
#include "rba_Gtm_MemMap.h"
const uint8 rba_Gtm_BrcOutRslvr_acu8[RBA_GTM_NUM_BRCOUTIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
    {   97, },    // rba_IoExtCj135_HtrCtrl0
};


#if (RBA_GTM_NUM_CMPIDS > 0)
const uint8 rba_Gtm_CmpRslvr_acu8[RBA_GTM_NUM_CMPIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
};

#endif

#define RBA_GTM_STOP_SEC_CONST_8
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
rba_Gtm_EClk_tst const rba_Gtm_EClk_acst[RBA_GTM_NUM_PB_VRNT_E] =
{
    {
        { {50, 1}, {0, 0}, {0, 0}, },
        0x00020000,
    },
};



rba_Gtm_Cmu_tst const rba_Gtm_Cmu_cst = 
{
    0x00802AAA,        // CMU_CLK_EN register value
    0x00000005,        // GCLK numerator
    0x00000002,        // GCLK denominator
    {
        0x00000000,    // CLK0, T = 25 ns, Dvtn: 0
        0x00000001,    // CLK1, T = 50 ns, Dvtn: 0
        0x0000000F,    // CLK2, T = 400 ns, Dvtn: 0
        0x00000000,    // CLK3, T = 25 ns, Dvtn: 0
        0x0000FFFF,    // CLK4, T = 1638400 ns, Dvtn: 0
        0x000FFFFF,    // CLK5, T = 26214400 ns, Dvtn: 0
        0x000009C3,    // CLK6, T = 62500 ns, Dvtn: 0
        0x01000000,    // CLK7, T = DPLL ns, Dvtn: na
    },
};


#if (RBA_GTM_NUM_SPEIDS > 0)
const struct SpeChan_st rba_Gtm_SpeRslvr_acst[RBA_GTM_NUM_SPEIDS_E][RBA_GTM_NUM_PB_VRNT_E] =
{
};

#endif




rba_Gtm_TimModCfg_tst const rba_Gtm_TimCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_TIM_MODULES] =
{
    // rba_Gtm_Config_4Cyl
    {
        // TIM0 rba_Gtm_TimModCfg_tst
        {
            {
                {     0x30405,        0x50,        0x50,           0 }, // TIM0_CH0, user: E_P_KWDG1
                {    0x148548,        0x50,        0x50,           0 }, // TIM0_CH1, user: E_F_EPMCRSSENSADD
                {     0x30405,        0x50,        0x50,           0 }, // TIM0_CH2, user: E_P_NWGE
                {  0x10000000,           0,           0,           0 }, // TIM0_CH3
                {   0x2510f01,       0x7d0,       0x7d0,           0 }, // TIM0_CH4, user: E_F_FETH
                {  0x10000000,           0,           0,           0 }, // TIM0_CH5
                {  0x10000000,           0,           0,           0 }, // TIM0_CH6
                {  0x10000000,           0,           0,           0 }, // TIM0_CH7
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x00050B0BuL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
        // TIM1 rba_Gtm_TimModCfg_tst
        {
            {
                {  0x10000000,           0,           0,           0 }, // TIM1_CH0
                {  0x10000000,           0,           0,           0 }, // TIM1_CH1
                {  0x10000000,           0,           0,           0 }, // TIM1_CH2
                {  0x10000000,           0,           0,           0 }, // TIM1_CH3
                {  0x10000000,           0,           0,           0 }, // TIM1_CH4
                {         0x5,           0,           0,           0 }, // TIM1_CH5, user: RST5_IN_GTM
                {       0xc04,        0x50,        0x50,           0 }, // TIM1_CH6, user: rba_IoExtCj135_HtrCtrl
                {    0x510f01,       0x7d0,       0x7d0,           0 }, // TIM1_CH7, user: E_F_HFM1
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x16200000uL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
        // TIM2 rba_Gtm_TimModCfg_tst
        {
            {
                {  0x10000000,           0,           0,           0 }, // TIM2_CH0
                {    0x512f01,       0x190,       0x190,           0 }, // TIM2_CH1, user: GbxNPos_I_P
                {  0x10000000,           0,           0,           0 }, // TIM2_CH2
                {    0xf12f04,       0x190,       0x190,           0 }, // TIM2_CH3, user: Gpta_GetTog
                {  0x10000000,           0,           0,           0 }, // TIM2_CH4
                {  0x10000000,           0,           0,           0 }, // TIM2_CH5
                {         0x5,           0,           0,           0 }, // TIM2_CH6, user: Fsc0_PinInt
                {      0x2005,           0,           0,           0 }, // TIM2_CH7, user: KnDet_Tim_WA
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x08008070uL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
        // TIM3 rba_Gtm_TimModCfg_tst
        {
            {
                {  0x10000000,           0,           0,           0 }, // TIM3_CH0
                {  0x10000000,           0,           0,           0 }, // TIM3_CH1
                {  0x10000000,           0,           0,           0 }, // TIM3_CH2
                {  0x10000000,           0,           0,           0 }, // TIM3_CH3
                {  0x10000000,           0,           0,           0 }, // TIM3_CH4
                {  0x10000000,           0,           0,           0 }, // TIM3_CH5
                {  0x10000000,           0,           0,           0 }, // TIM3_CH6
                {  0x10000000,           0,           0,           0 }, // TIM3_CH7
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x00000000uL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
        // TIM4 rba_Gtm_TimModCfg_tst
        {
            {
                {  0x10000000,           0,           0,           0 }, // TIM4_CH0
                {  0x10000000,           0,           0,           0 }, // TIM4_CH1
                {  0x10000000,           0,           0,           0 }, // TIM4_CH2
                {  0x10000000,           0,           0,           0 }, // TIM4_CH3
                {  0x10000000,           0,           0,           0 }, // TIM4_CH4
                {  0x10000000,           0,           0,           0 }, // TIM4_CH5
                {  0x10000000,           0,           0,           0 }, // TIM4_CH6
                {  0x10000000,           0,           0,           0 }, // TIM4_CH7
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x00000000uL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
        // TIM5 rba_Gtm_TimModCfg_tst
        {
            {
                {  0x10000000,           0,           0,           0 }, // TIM5_CH0
                {  0x10000000,           0,           0,           0 }, // TIM5_CH1
                {  0x10000000,           0,           0,           0 }, // TIM5_CH2
                {  0x10000000,           0,           0,           0 }, // TIM5_CH3
                {  0x10000000,           0,           0,           0 }, // TIM5_CH4
                {  0x10000000,           0,           0,           0 }, // TIM5_CH5
                {  0x10000000,           0,           0,           0 }, // TIM5_CH6
                {  0x10000000,           0,           0,           0 }, // TIM5_CH7
            },
            0x00000000uL, // TIMx_AUX_IN_SRC
            0x00000000uL, // TIMx_IN_SRC
            0x00000000uL, // TIMINSEL
            0x00000000uL  // DSADCINSEL
        },
    }, // end rba_Gtm_Config_4Cyl
};



rba_Gtm_TomChanCfg_tst const rba_Gtm_TomCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_TOM_MODULES][RBA_GTM_NUM_TOM_CHANS] =
{
    // rba_Gtm_Config_4Cyl
    {
        // TOM0:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1
        {
            {  0x1001000,          0,     0x2710,     0x2710,          0,          0 },  // TOM0_CH0, user: PortPhaIntkB1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH1
            {  0x1002000,          0,      0xc35,      0xc35,          0,          0 },  // TOM0_CH2, user: P_TEV
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH3
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH4
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH5
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH6
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH7
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH8
            {  0x1000800,          0,     0x4e20,     0x4e20,          0,          0 },  // TOM0_CH9, user: ThrVlv_O_T_B1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH10
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH11
            {  0x1002800,          0,     0x186a,     0x186a,          0,          0 },  // TOM0_CH12, user: Fan0_O_P
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH13
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH14
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM0_CH15
        },
        // TOM1:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1
        {
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH0
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH1
            {  0x1002800,          0,     0x1e84,     0x1e84,          0,          0 },  // TOM1_CH2, user: KPE_O_P
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH3
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH4
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH5
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH6
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH7
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH8
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH9
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH10
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH11
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH12
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH13
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH14
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM1_CH15
        },
        // TOM2:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1
        {
            {  0x1000800,          0,     0x4e20,     0x4e20,          0,          0 },  // TOM2_CH0, user: TrbCh_O_T_B1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH2
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH3
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH4
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH5
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH6
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH7
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH8
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH9
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH10
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH11
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH12
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH13
            {  0x4001000,          0,          0,          0,          0,          0 },  // TOM2_CH14, user: IoExtLibTom
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM2_CH15
        },
        // TOM3:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1
        {
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH0
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH2
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH3
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH4
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH5
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH6
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH7
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH8
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH9
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH10
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH11
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH12
            {  0x1000000,          0,       0x28,       0x28,          0,       0x14 },  // TOM3_CH13, user: rba_IoExtCj135_Clock
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH14
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM3_CH15
        },
        // TOM4:    CTRL,        CN0,        CM0,        SR0,        CM1,        SR1
        {
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH0
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH1
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH2
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH3
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH4
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH5
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH6
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH7
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH8
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH9
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH10
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH11
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH12
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH13
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH14
            { 0x10000000,          0,          0,          0,          0,          0 },  // TOM4_CH15
        },
    }, // end rba_Gtm_Config_4Cyl
};



rba_Gtm_AtomChanCfg_tst const rba_Gtm_AtomCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_ATOM_MODULES][RBA_GTM_NUM_ATOM_CHANS] =
{
    // rba_Gtm_Config_4Cyl
    {
        // ATOM0:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM0_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM0_CH1
            {  0x1000802,          0,    0x11940,    0x11940,          0,     0x8ca0,          0 },  // ATOM0_CH2, user: EngSpd_O_P
            {          0,          0,          0,          0,          0,          0,       0xbf },  // ATOM0_CH3, user: KnDet_MeasWinCtl_Chl0
            {     0x2002,          0,     0xffff,     0xffff,          0,          0,       0xc1 },  // ATOM0_CH4, user: rba_IoExtCj135_HtrCtrl0
            {          0,          0,          0,          0,          0,          0,       0xc0 },  // ATOM0_CH5, user: KnDet_MeasWinCtl_Chl1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM0_CH6
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM0_CH7
        },
        // ATOM1:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            {          0,          0,          0,          0,          0,          0,       0x78 },  // ATOM1_CH0, user: IgnH_Chl01
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM1_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM1_CH2
            {          0,          0,          0,          0,          0,          0,       0x94 },  // ATOM1_CH3, user: MfH_Msv0Chl1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM1_CH4
            {          0,          0,          0,          0,          0,          0,       0x93 },  // ATOM1_CH5, user: MfH_Msv0Chl0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM1_CH6
            {          0,          0,          0,          0,          0,          0,       0x90 },  // ATOM1_CH7, user: InjHGdi_Chl01
        },
        // ATOM2:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM2_CH0
            {          0,          0,          0,          0,          0,          0,       0x8f },  // ATOM2_CH1, user: InjHGdi_Chl00
            {          0,          0,          0,          0,          0,          0,       0x91 },  // ATOM2_CH2, user: InjHGdi_Chl02
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM2_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM2_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM2_CH5
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM2_CH6
            {          0,          0,          0,          0,          0,          0,       0x92 },  // ATOM2_CH7, user: InjHGdi_Chl03
        },
        // ATOM3:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH2
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH5
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH6
            {          0,          0,          0,          0,          0,          0,          0 },  // ATOM3_CH7, user: EpmHCrS_TimeOut
        },
        // ATOM4:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH0
            {          0,          0,          0,          0,          0,          0,       0x79 },  // ATOM4_CH1, user: IgnH_Chl02
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH2
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH5
            {  0x1000002,          0,     0x9c40,     0x9c40,          0,     0x4e20,          0 },  // ATOM4_CH6, user: Adc_Trigger_Background
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM4_CH7
        },
        // ATOM5:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH2
            {          0,          0,          0,          0,          0,          0,       0x77 },  // ATOM5_CH3, user: IgnH_Chl00
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH5
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH6
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM5_CH7
        },
        // ATOM6:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH2
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH5
            {          0,          0,          0,          0,          0,          0,       0x7a },  // ATOM6_CH6, user: IgnH_Chl03
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM6_CH7
        },
        // ATOM7:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH2
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH5
            {          0,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH6, user: EpmHCrS_dPllCor
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM7_CH7
        },
        // ATOM8:   CTRL,        CN0,        CM0,        SR0,        CM1,        SR1,        RDADDR
        {
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH0
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH1
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH2
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH3
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH4
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH5
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH6
            { 0x10000000,          0,          0,          0,          0,          0,          0 },  // ATOM8_CH7
        },
    }, // end rba_Gtm_Config_4Cyl
};



rba_Gtm_McsCfg_tst const rba_Gtm_McsCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_MCS_MODULES] =
{
    // rba_Gtm_Config_4Cyl
    {
        // MCS0
        {
            &rba_Gtm_Config_4Cyl_Mcs0Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32,
            1,
            {
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL00_STARTVARS), 0 },  // IgnH_Chl00
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL01_STARTVARS), 0 },  // IgnH_Chl01
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL02_STARTVARS), 0 },  // IgnH_Chl02
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32_IGNH_CHL03_STARTVARS), 0 },  // IgnH_Chl03
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
        // MCS1
        {
            &rba_Gtm_Config_4Cyl_Mcs1Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32,
            1,
            {
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL00_STARTVARS), 0 },  // InjHGdi_Chl00
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL02_STARTVARS), 0 },  // InjHGdi_Chl02
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL01_STARTVARS), 0 },  // InjHGdi_Chl01
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_INJHGDI_CHL03_STARTVARS), 0 },  // InjHGdi_Chl03
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_MFH_MSV0CHL1_STARTVARS), 0 },  // MfH_Msv0Chl1
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32_MFH_MSV0CHL0_STARTVARS), 0 },  // MfH_Msv0Chl0
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
        // MCS2
        {
            &rba_Gtm_Config_4Cyl_Mcs2Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS2RAM_ACU32,
            1,
            {
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
        // MCS3
        {
            &rba_Gtm_Config_4Cyl_Mcs3Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32,
            1,
            {
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_RBA_IOEXTCJ135_HTRCTRL0_STARTVARS), 0 },  // rba_IoExtCj135_HtrCtrl0
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_GPTA_TOGEVAL_STARTVARS), 0 },  // Gpta_TogEval
                {0uL, 0uL},
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_KNDET_MEASWINCTL_CHL0_STARTVARS), 0 },  // KnDet_MeasWinCtl_Chl0
                { (uint32)(4 * LABEL_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32_KNDET_MEASWINCTL_CHL1_STARTVARS), 0 },  // KnDet_MeasWinCtl_Chl1
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
        // MCS4
        {
            &rba_Gtm_Config_4Cyl_Mcs4Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS4RAM_ACU32,
            1,
            {
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
        // MCS5
        {
            &rba_Gtm_Config_4Cyl_Mcs5Ram_acu32[0],
            SIZE_RBA_GTM_CONFIG_4CYL_MCS5RAM_ACU32,
            1,
            {
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
                {0uL, 0uL},
            },
        },
    },
};



rba_Gtm_OutConn_tst const rba_Gtm_OutConn_acst[RBA_GTM_NUM_PB_VRNT_E] =
{
    // rba_Gtm_Config_4Cyl
    {
        0x00000000u,  // ADCTRIG0OUT0
        0x00000000u,  // ADCTRIG1OUT0
        0x00000000u,  // ADCTRIG0OUT1
        0x00005000u,  // ADCTRIG1OUT1
        0x00000000u,  // DSADCOUTSEL00
        0x00000000u,  // DSADCOUTSEL10
        0x00000000u,  // DSADCOUTSEL01
        0x00000000u,  // DSADCOUTSEL11
        {
            { 0x00000000u, 0x00004000u },   // MSC0INLCON, MSC0INHCON
            { 0x00000000u, 0x00000000u },   // MSC1INLCON, MSC1INHCON
            { 0x00000000u, 0x00000000u },   // MSC2INLCON, MSC2INHCON
        },
        {
            { { 0x00009480u, 0x92000082u, 0x00000000u, 0x8C000000u } },   // MSCSET1CON0 .. MSCSET1CON3
            { { 0x00000000u, 0x82000000u, 0x00000000u, 0x00000000u } },   // MSCSET2CON0 .. MSCSET2CON3
            { { 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u } },   // MSCSET3CON0 .. MSCSET3CON3
            { { 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u } },   // MSCSET4CON0 .. MSCSET4CON3
            { { 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u } },   // MSCSET5CON0 .. MSCSET5CON3
            { { 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u } },   // MSCSET6CON0 .. MSCSET6CON3
        },
        0x00000000u,  // PSI5OUTSEL0
        0x00000000u,  // PSI5SOUTSEL
        {
            0x08000000u,   // TOUTSEL0
            0x028C8000u,   // TOUTSEL1
            0x00033000u,   // TOUTSEL2
            0x00000000u,   // TOUTSEL3
            0x00000000u,   // TOUTSEL4
            0x00003000u,   // TOUTSEL5
            0x08000000u,   // TOUTSEL6
            0x00000000u,   // TOUTSEL7
            0x00000000u,   // TOUTSEL8
            0x00000000u,   // TOUTSEL9
            0x00000000u,   // TOUTSEL10
            0x00000000u,   // TOUTSEL11
            0x00000000u,   // TOUTSEL12
            0x00000000u,   // TOUTSEL13
            0x00000000u,   // TOUTSEL14
            0x00000000u,   // TOUTSEL15
            0x00808000u,   // TOUTSEL16
        },
        0x00000000u   // TTCANOUTSEL
    },
};

#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_16
#include "rba_Gtm_MemMap.h"
const uint16 rba_Gtm_McsCodeOffs_acu16[RBA_GTM_NUM_MCS_MODULES][RBA_GTM_NUM_PB_VRNT_E] =
{
    { (uint16)(RBA_GTM_OFFSET_MCS0_PBVAR0), }, 
    { (uint16)(RBA_GTM_OFFSET_MCS1_PBVAR0), }, 
    { (uint16)(RBA_GTM_OFFSET_MCS2_PBVAR0), }, 
    { (uint16)(RBA_GTM_OFFSET_MCS3_PBVAR0), }, 
    { (uint16)(RBA_GTM_OFFSET_MCS4_PBVAR0), }, 
    { (uint16)(RBA_GTM_OFFSET_MCS5_PBVAR0), }, 
};


#define RBA_GTM_STOP_SEC_CONST_16
#include "rba_Gtm_MemMap.h"

/** @} */
