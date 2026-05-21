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
#include "Mcu.h"
#include "rba_Emm_rba_Gtm.h"
#if ( MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1 )
#include "rba_Reg.h"
#include RBA_REG_SIUL2_H
#endif
#include "rba_Gtm_Cfg_Prv.h"


LOCAL_INLINE void rba_Gtm_TimInit     (void);
LOCAL_INLINE void rba_Gtm_TomInit     (void);
LOCAL_INLINE void rba_Gtm_AtomInit    (void);
LOCAL_INLINE void rba_Gtm_BrcInit     (void);
LOCAL_INLINE void rba_Gtm_SpeInit     (void);
LOCAL_INLINE void rba_Gtm_McsInit     (void);
LOCAL_INLINE void rba_Gtm_OutConnInit (void);
LOCAL_INLINE void rba_Gtm_FifoInit    (void);

// BEGIN: run time measurement variables
#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
uint32 rba_Gtm_tiSysTmp1_u32;
uint32 rba_Gtm_tiSysTmp_u32;
uint32 rba_Gtm_tiRunMid_Us;
uint32 rba_Gtm_tiRunEnd_Us;
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
// END: run time measurement variables


/* global GTM Pb variantS indicator variable */
#define RBA_GTM_START_SEC_VAR_CLEARED_ENUM
#include "rba_Gtm_MemMap.h"
rba_Gtm_ConfigType rba_Gtm_idxPbVar;
#define RBA_GTM_STOP_SEC_VAR_CLEARED_ENUM
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
uint32 rba_Gtm_Ticks2Us(uint32 const numTicks_cu32, uint8_least const idxClk_cqu8)
{
    uint32 tiUs_u32;
    tiUs_u32 = (numTicks_cu32 * (1u + rba_Gtm_Cmu_cst.regClkCtrl_au32[idxClk_cqu8])) / RBA_GTM_GCLK_F_MHZ;
    return tiUs_u32;
}


/**
 ***************************************************************************************************
 * \brief Interface to switch a GTM ECLK on or off.
 *
 * This function is used to switch a GTM ECLK on or off depending on the second parameter swtOnOff_b.
 * The first parameter idxEClk_u8 is used to select which ECLK should be altered. The return value
 * is E_OK in case the first parameter is selecting a valid ECLK number, else E_NOT_OK. Multiple
 * switching on or off will not result in E_NOT_OK.
 *
 * \param[in]       idxEClk_u8   Number of selected ECLK output to be changed.
 * \param[in]       swtOnOff_b   switch direction, TRUE is on, FALSE is off.
 *
 * \return       Std_ReturnType  E_OK if switching was successful, else E_NOT_OK
 *
 * Long function description can be added here. So the parameter description above will stay close
 * to the function header
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void main(void)
 * {
 *     rba_Gtm_Init(ConfigPtr->ModuleInitPtrPB.rba_GtmInitConfigPtr);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_SwtEClk (uint8 idxEClk_u8, boolean swtOnOff_b)
{
    Std_ReturnType xRet         = E_NOT_OK;
    uint32         regClkEn_u32 = 2;        // default to enable clock
    // check if disable is required
    if (swtOnOff_b == FALSE)
    {
        regClkEn_u32 = 1;
    }
    // check for valid ECLK number
    if (idxEClk_u8 < 3)
    {
        regClkEn_u32 = regClkEn_u32 << (16 + (2 * idxEClk_u8));
        GTM.CMU.CLK_EN = regClkEn_u32;
        xRet = E_OK;
    }
    return xRet;
}

//                                      CODE2, CODE1, CODE0, MAJOR, MINOR,   NO, STEP/YEAR
// IFX Dev2 B:   GTM_REV = 0x103155A1       1,     2,     2,     1,     5,    5,   0xA1
// IFX Dev3 C:   GTM_REV = 0x103155A1       1,     0,     3,     1,     5,    5,   0xA1
// IFX Dev3 D:   GTM_REV = 0x103155A1       1,     0,     3,     1,     5,    5,   0xA1
// IFX Dev4 B:   GTM_REV = 0x104155A1       1,     0,     4,     1,     5,    5,   0xA1
// JDP Dev2 2.0: GTM_REV = 0x122155A1       1,     2,     2,     1,     5,    5,   0xA1
// JDP Dev3 2.0: GTM_REV = 0x103155A1       1,     0,     3,     1,     5,    5,   0xA1
// JDP Dev4 2.0: GTM_REV = 0x104155A1       1,     0,     4,     1,     5,    5,   0xA1
// ST Dev3+ 1.0: GTM_REV = 0x303303A2       3,     0,     3,     3,     0,    3,   0xA2
rba_Gtm_Rvsn_tst rba_Gtm_GetRvsn (void)
{
    uint32 regRvn_u32 = GTM.REV;
    rba_Gtm_Rvsn_tst xReturn_st;
    xReturn_st.xYear_u8 = (uint8)(regRvn_u32 & 0x000000FFu);
    xReturn_st.xStep_u8 = (uint8)(regRvn_u32 & 0x000000FFu);
    xReturn_st.xVersion_u8[0] = (uint8)((regRvn_u32 & 0x000F0000u) >> RBA_REG_GTM_REV_MAJOR_POS);
    xReturn_st.xVersion_u8[1] = (uint8)((regRvn_u32 & 0x0000F000u) >> RBA_REG_GTM_REV_MINOR_POS);
    xReturn_st.xVersion_u8[2] = (uint8)((regRvn_u32 & 0x00000F00u) >> RBA_REG_GTM_REV_NO_POS);
    xReturn_st.xVersion_f32 =           ((float32)(xReturn_st.xVersion_u8[0])) +
                              (0.01f   * (float32)(xReturn_st.xVersion_u8[1])) +
                              (0.0001f * (float32)(xReturn_st.xVersion_u8[2]));
    xReturn_st.xVersion_u32 = (uint32)( 10000u * xReturn_st.xVersion_u8[0]) +
                                      (   100u * xReturn_st.xVersion_u8[1]) +
                                      (          xReturn_st.xVersion_u8[2]);
    xReturn_st.xConfig_u8[0] = (uint8)((regRvn_u32 & 0xF0000000u) >> RBA_REG_GTM_REV_DEV_CODE2_POS);
    xReturn_st.xConfig_u8[1] = (uint8)((regRvn_u32 & 0x0F000000u) >> RBA_REG_GTM_REV_DEV_CODE1_POS);
    xReturn_st.xConfig_u8[2] = (uint8)((regRvn_u32 & 0x00F00000u) >> RBA_REG_GTM_REV_DEV_CODE0_POS);
    xReturn_st.xConfig_f32   =           ((float32)(xReturn_st.xConfig_u8[0])) +
                               (0.01f   * (float32)(xReturn_st.xConfig_u8[1])) +
                               (0.0001f * (float32)(xReturn_st.xConfig_u8[2]));
    return xReturn_st;
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

/**
 ***************************************************************************************************
 * \brief Main GTM initialisation function
 *
 * This function initialises the GTM hardware module.
 *
 * \param[in]       argPbVar_cpc   Pointer to the selected post build configuration variant.
 *
 * \return void
 *
 * Long function description can be added here. So the parameter description above will stay close
 * to the function header
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void main(void)
 * {
 *     rba_Gtm_Init(ConfigPtr->ModuleInitPtrPB.rba_GtmInitConfigPtr);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
void rba_Gtm_Init (rba_Gtm_ConfigType const * const argPbVar_cpc)
{
    rba_Gtm_tiSysTmp1_u32 = Mcu_Rb_GetSysTicks();
    // initialise global Pb variant variable
    rba_Gtm_idxPbVar = *argPbVar_cpc;
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    // enable GTM, wait until bit DISR is actually reset
    Mcu_Rb_ResetEndInit();
    GTM.CLC = 0x0;
    Mcu_Rb_SetEndInit();
    /* MR12 RULE 14.2 VIOLATION: loop control variable is a register */
    while ((GTM.CLC & (1uL << RBA_REG_GTM_CLC_DISR_POS)) != 0x0u)
    {
        // left blank because there is nothing to do here
    }
#endif
#if ( MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1 )
    GTM.MCR = 0x0;
    while ((GTM.MCR & (1uL << 14u)) != 0x0u)
    {
        // left blank because there is nothing to do here
    }
#endif
    // reset GTM setting all registers to default values, first disable CTRL.RF_PROT
    GTM.CTRL = 0x0;
    GTM.RST  = 0x1;

    // at first, trigger DPLL RAM initialisation
    // call rba_Emm interface as a workaround for GTM-IP-133
    rba_Emm_MtuGtmWorkaroundDisableEccAddrErr();
    GTM.DPLL_RAM_INI = 0x00000010;

    /* optionally clear RF_PROT bitfield within GTM_CTRL register dependinf on configuration */
#if RBA_GTM_FORCINT == STD_ON
    GTM.CTRL = 0x0;
#endif

    // then trigger MCS RAM init in each module
    {
        uint8_least i;
        for (i = 0; i < RBA_GTM_NUM_MCS_MODULES; i++)
        {
            // bit RAM_RST is RF_PROT protected, use rba_Gtm official interfaces to unlock ..
            rba_Gtm_UnlockForcint();
            // erase register, final contents are initialised in rba_Gtm_McsInit()
#if ( MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL )
            // check if bit is already set, if yes then skip this completely
            if ((GTM.MCS[i].GC.CTRL_STAT & (0x1uL << RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST_POS)) == 0u)
            {
                GTM.MCS[i].GC.CTRL_STAT = 0x1u << RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST_POS;
            }
#else
            // check if bit is already set, if yes then skip this completely
            if ((GTM.MCS[i].GC.CTRL & (0x1uL << RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS)) == 0u)
            {
                GTM.MCS[i].GC.CTRL = 0x1u << RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS;
            }
#endif
            // .. and to lock the bit RF_PROT if not configured to '0' (handled by the macros)
            rba_Gtm_LockForcint()
        }
    }
    // initialise TIMs
    rba_Gtm_TimInit();
    // initialise TOMs
    rba_Gtm_TomInit();
    // initialise ATOMs
    rba_Gtm_AtomInit();
    // initialise BRC channels
    rba_Gtm_BrcInit();
    // initialise SPE modules
    rba_Gtm_SpeInit();
    // initialise MCS RAM
    rba_Gtm_McsInit();
    // initialise TOM and ATOM output connections
    rba_Gtm_OutConnInit();
    // initialise FIFO channels
    rba_Gtm_FifoInit();

    // last step, init and activate GTM clock bus system
    {
        uint8_least i;
        // deactivate all clock bus lines
        GTM.CMU.CLK_EN = 0x00555555;
        // init GCLK registers (write NUM register twice according to GTM manual)
        GTM.CMU.GCLK.NUM = rba_Gtm_Cmu_cst.regGClkNum_u32;
        GTM.CMU.GCLK.NUM = rba_Gtm_Cmu_cst.regGClkNum_u32;
        GTM.CMU.GCLK.DEN = rba_Gtm_Cmu_cst.regGClkDen_u32;
        // init ECLK registers if configured and present
#if (RBA_GTM_NUM_ECLK > 0)
        for (i = 0; i < 3u; i++)
        {
            GTM.CMU.ECLK[i].NUM = rba_Gtm_EClk_acst[rba_Gtm_idxPbVar].regEClk[i].regNum_u32;
            GTM.CMU.ECLK[i].NUM = rba_Gtm_EClk_acst[rba_Gtm_idxPbVar].regEClk[i].regNum_u32;
            GTM.CMU.ECLK[i].DEN = rba_Gtm_EClk_acst[rba_Gtm_idxPbVar].regEClk[i].regDen_u32;
        }
#endif
        // init eight clock bus registers
        for (i = 0; i < 8u; i++)
        {
            GTM.CMU.CLK_CTRL[i] = rba_Gtm_Cmu_cst.regClkCtrl_au32[i];
        }
        // configure TBU
        GTM.TBU_CH0_CTRL  = ( ((uint32)RBA_GTM_TBU0_CLKSRC << RBA_REG_GTM_TBU_CH0_CTRL_CH_CLK_SRC_POS)
                            | ((uint32)RBA_GTM_TBU0_MODE   << RBA_REG_GTM_TBU_CH0_CTRL_LOW_RES_POS)
                            );
        GTM.TBU_CH1_CTRL  = ( ((uint32)RBA_GTM_TBU1_CLKSRC << RBA_REG_GTM_TBU_CH1_CTRL_CH_CLK_SRC_POS)
                            | ((uint32)RBA_GTM_TBU1_MODE   << RBA_REG_GTM_TBU_CH1_CTRL_CH_MODE_POS)
                            );
        GTM.TBU_CH2_CTRL  = ( ((uint32)RBA_GTM_TBU2_CLKSRC << RBA_REG_GTM_TBU_CH2_CTRL_CH_CLK_SRC_POS)
                            | ((uint32)RBA_GTM_TBU2_MODE   << RBA_REG_GTM_TBU_CH2_CTRL_CH_MODE_POS)
                            );
        // init CMU_FXCLK_CTRL
        GTM.CMU.FXCLK_CTRL = RBA_GTM_CMU_FXCLK_CTRL;
        // enable TBU lines if requested
        GTM.TBU_CHEN = RBA_GTM_TBU_CHEN;
        // finally enable all configured clock lines
#if (RBA_GTM_NUM_ECLK > 0)
        GTM.CMU.CLK_EN = (rba_Gtm_Cmu_cst.regClkEn_u32 | rba_Gtm_EClk_acst[rba_Gtm_idxPbVar].regClkEn_u32);
#else
        GTM.CMU.CLK_EN = rba_Gtm_Cmu_cst.regClkEn_u32;
#endif
    }

    rba_Gtm_tiSysTmp_u32 = Mcu_Rb_GetSysTicks();
    rba_Gtm_tiRunMid_Us  = MCU_RB_TIM0TICKS_TO_US(rba_Gtm_tiSysTmp_u32 - rba_Gtm_tiSysTmp1_u32);

    // now check if (wait until) DPLL RAM init is finished, indicated through DPLL_RAM_INI = 0 (is required because GTM-IP-123)
    {
        uint32 regTemp_u32;
        do
        {
            // read DPLL_RAM status, mask bit INIT_1B
            regTemp_u32 = GTM.DPLL_RAM_INI & (1uL << RBA_REG_GTM_DPLL_RAM_INI_INIT_1B_POS);
        } while (regTemp_u32 != 0x0u);
    }
    // do workaround for GTM-IP-133, second part after DPLL RAM init is finished
    rba_Emm_MtuGtmWorkaroundEnableEccAddrErr();

    // set DPLL & other interrupt mode depending on machine family
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    {
        uint8_least i;
        GTM.ARU_IRQ_MODE  = 0x2;
        GTM.BRC_IRQ_MODE  = 0x2;
        GTM.CMP_IRQ_MODE  = 0x2;
        GTM.DPLL_IRQ_MODE = 0x2;
        GTM.SPE0_IRQ_MODE = 0x2;
        GTM.SPE1_IRQ_MODE = 0x2;
        // all eight FIFO0 channels have own IRQ_MODE registers
        for (i = 0; i < 8u; i++)
        {
            GTM.F2A_AFD_FIFO[0].FIFO.CH[i].IRQ_MODE = 0x2;
            // GTM-IP-1xy: special treatment after mode switching, clear all bits
            GTM.F2A_AFD_FIFO[0].FIFO.CH[i].IRQ_NOTIFY = 0xF;
#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
            GTM.F2A_AFD_FIFO[1].FIFO.CH[i].IRQ_MODE = 0x2;
            // GTM-IP-1xy: special treatment after mode switching, clear all bits
            GTM.F2A_AFD_FIFO[1].FIFO.CH[i].IRQ_NOTIFY = 0xF;
#endif
        }
    }
#endif
    // enable ARU round trip time measurement if channel is configured
#ifdef RBA_GTM_MCS_CHAN_ARUROUNDTRIPTIME_CONF
    // discard return value
    (void)rba_Gtm_EnableMcsCh(rba_Gtm_Mcs_AruRoundTripTime);
#endif

    // optionally set bit MSK_WR_RSP in register GTM_BRIDGE_MODE
#if (RBA_GTM_MSK_WR_RSP == STD_ON)
    // GTM-IP-62: workaround 1 followed (no 2 consecutive write commands to the BRIDGE_MODE)
    // GTM-IP-128/129/130: writing to BRIDGE_MODE, but not to bit BRG_RST -> no action necessary
    // GTM-IP-143: no bus bridge reset is done before writing to BRIDGE_MODE -> no action necessary
    GTM.BRIDGE_MODE |= 1uL << RBA_REG_GTM_BRIDGE_MODE_MSK_WR_RSP_POS;
#endif

    // run time measurement
    rba_Gtm_tiSysTmp_u32 = Mcu_Rb_GetSysTicks();
    rba_Gtm_tiRunEnd_Us  = MCU_RB_TIM0TICKS_TO_US(rba_Gtm_tiSysTmp_u32 - rba_Gtm_tiSysTmp1_u32);
}
#define RBA_GTM_STOP_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"

LOCAL_INLINE void rba_Gtm_TimInit (void)
{
    uint8_least i;
    uint8_least j;
    // loop through the Tim (sub-)array based on the given post build index
    // outer loop through all TOM modules
    for (i = 0; i < RBA_GTM_NUM_TIM_MODULES; i++)
    {
        // inner loop through TIM channels
        for (j = 0; j < RBA_GTM_NUM_TIM_CHANS; j++)
        {
            // check if TIM is configured, if not continue
            if (rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regTimChan_ast[j].regCtrl_u32 != RBA_GTM_CH_UNUSED)
            {
                GTM.TIM[i].CH[j].FLT_RE = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regTimChan_ast[j].regFltRe_u32;
                GTM.TIM[i].CH[j].FLT_FE = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regTimChan_ast[j].regFltFe_u32;
                GTM.TIM[i].CH[j].TDUV   = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regTimChan_ast[j].regTdu_u32;
#               if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                GTM.TIM[i].CH[j].IRQ_MODE = 0x2;
#               endif
                // init CTRL as last register as the channel might be enabled by TIM_EN = 1
                GTM.TIM[i].CH[j].CTRL   = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regTimChan_ast[j].regCtrl_u32;
            }
        }
        // initialise TIMx_AUX_IN_SRC register (only available from v.1.5.x on)
        GTM.TIMx_AUX_IN_SRC[i] = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regAuxInSrc_u32;
        // initialise TIMx_IN_SRC register (not present in older GTMs)
        GTM.TIM[i].GC.IN_SRC = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regInSrc_u32;
#       if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
        // initialise TIMINSEL register, one register per TIM
        GTM.TIMINSEL[i] = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][i].regInsel_u32;
#       endif
    }
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    // init DSADCINSEL registers in TIM0, TIM1 and TIM2 only, do this outside the loops
    GTM.DSADCINSEL0 = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][0].regDsadcInsel_u32;
    GTM.DSADCINSEL1 = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][1].regDsadcInsel_u32;
    GTM.DSADCINSEL2 = rba_Gtm_TimCfg_acst[rba_Gtm_idxPbVar][2].regDsadcInsel_u32;
#endif
}

LOCAL_INLINE void rba_Gtm_TomInit (void)
{
    uint8_least i;
    uint8_least j;
    // loop through the Tom (sub-)array based on the given post build index
    // outer loop through all TOM modules
    for (i = 0; i < RBA_GTM_NUM_TOM_MODULES; i++)
    {
        // inner loop through TOM channels
        for (j = 0; j < RBA_GTM_NUM_TOM_CHANS; j++)
        {
            // check if TOM is configured, if not continue
            if (rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regCtrl_u32 != RBA_GTM_CH_UNUSED)
            {
                uint8_least idxTgc_qu8  = (j / 8u);
                uint8_least idxChan_qu8 = (j % 8u);
                GTM.TOM[i].CH[j].CTRL = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regCtrl_u32;
                GTM.TOM[i].CH[j].CN0  = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regCn0_u32;
                GTM.TOM[i].CH[j].CM0  = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regCm0_u32;
                GTM.TOM[i].CH[j].SR0  = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regSr0_u32;
                GTM.TOM[i].CH[j].CM1  = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regCm1_u32;
                GTM.TOM[i].CH[j].SR1  = rba_Gtm_TomCfg_acst[rba_Gtm_idxPbVar][i][j].regSr1_u32;
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                GTM.TOM[i].CH[j].IRQ_MODE = 0x2;
#endif
                // trigger data update (this does not enable the channel output)
                GTM.TOM[i].TGC[idxTgc_qu8].GLB_CTRL = 0x2uL << ((idxChan_qu8*2u)+16u);
            }
        }
    }
}

LOCAL_INLINE void rba_Gtm_AtomInit (void)
{
    uint8_least i;
    uint8_least j;
    // loop through the Atom (sub-)array based on the given post build index
    // outer loop through all ATOM modules
    for (i = 0; i < RBA_GTM_NUM_ATOM_MODULES; i++)
    {
        // inner loop through ATOM channels
        for (j = 0; j < RBA_GTM_NUM_ATOM_CHANS; j++)
        {
            // check if ATOM is configured, if not continue
            if (rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regCtrl_u32 != RBA_GTM_CH_UNUSED)
            {
                uint8_least idxChan_qu8 = (j % 8u);
                GTM.ATOM[i].CH[j].CTRL   = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regCtrl_u32;
                GTM.ATOM[i].CH[j].CN0    = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regCn0_u32;
                GTM.ATOM[i].CH[j].CM0    = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regCm0_u32;
                GTM.ATOM[i].CH[j].SR0    = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regSr0_u32;
                GTM.ATOM[i].CH[j].CM1    = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regCm1_u32;
                GTM.ATOM[i].CH[j].SR1    = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regSr1_u32;
                GTM.ATOM[i].CH[j].RDADDR = rba_Gtm_AtomCfg_acst[rba_Gtm_idxPbVar][i][j].regRdAddr_u32;
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                GTM.ATOM[i].CH[j].IRQ_MODE = 0x2;
#endif
                // trigger data update (this does not enable the channel output)
                GTM.ATOM[i].AGC.GLB_CTRL = 0x2uL << ((idxChan_qu8*2u)+16u);
            }
        }
    }
}

LOCAL_INLINE void rba_Gtm_BrcInit (void)
{
    uint8_least i;
    // loop through the Brc  array based on the given post build index
    for (i = 0; i < (uint8_least)RBA_GTM_NUM_BRCIDS_E; i++)
    {
        // check if BRC is configured in this Pb variant, if not continue
        if (rba_Gtm_BrcRslvr_acst[i][rba_Gtm_idxPbVar].idxBrcCh_u8 < RBA_GTM_NUM_BRC_SRC)
        {
            // get index of BRC channel (maximum range 0 .. 11)
            uint8_least idxBrc_qu8 = rba_Gtm_BrcRslvr_acst[i][rba_Gtm_idxPbVar].idxBrcCh_u8;
            // initialise ADDR register first because it is only writable when no destination is enabled
            GTM.BRC_SRC[idxBrc_qu8].ADDR = (uint32)rba_Gtm_BrcRslvr_acst[i][rba_Gtm_idxPbVar].adrAruSrc_u16;
            // then enable all configured destinations
            GTM.BRC_SRC[idxBrc_qu8].DEST = rba_Gtm_BrcRslvr_acst[i][rba_Gtm_idxPbVar].regDest_u32;
        }
    }
}


LOCAL_INLINE void rba_Gtm_FifoInit (void)
{
#if (RBA_GTM_NUM_FIFOIDS > 0)
    uint8_least i;
    // loop through the Fifo array based on the given post build index
    // outer loop through all ATOM modules
    for (i = 0; i < (uint8_least)RBA_GTM_NUM_FIFOIDS_E; i++)
    {
        // check if ATOM is configured, if not continue
        if (rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].idxFifo_u8 < RBA_GTM_NUM_FIFO_MODULES)
        {
            uint16 adrAruRead_u16 = rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].adrAruRead_u16;
            // get index of the BRC channel (maximum range 0 .. 11)
            uint8_least idxFifo_qu8   = rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].idxFifo_u8;
            uint8_least idxFifoCh_qu8 = rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].idxFifoCh_u8;
            // init IRQ registers
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.F2A_AFD_FIFO[idxFifo_qu8].FIFO.CH[idxFifoCh_qu8].IRQ_MODE = 0x2;
            // GTM-IP-1xy: special treatment after mode switching, clear all bits
            GTM.F2A_AFD_FIFO[idxFifo_qu8].FIFO.CH[idxFifoCh_qu8].IRQ_NOTIFY = 0xF;
#endif
            // check if a read address is configured
            if (adrAruRead_u16 < RBA_GTM_ARU_EMPTY_ADDR)
            {
                GTM.F2A_AFD_FIFO[idxFifo_qu8].F2A.CH.ARU_RD[idxFifoCh_qu8] = adrAruRead_u16;
            }
            // initialise ADDR register first because it is only writable when no destination is enabled
            GTM.F2A_AFD_FIFO[idxFifo_qu8].FIFO.CH[idxFifoCh_qu8].START_ADDR = (uint32)rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].adrStart_u16;
            GTM.F2A_AFD_FIFO[idxFifo_qu8].FIFO.CH[idxFifoCh_qu8].END_ADDR   = (uint32)rba_Gtm_FifoRslvr_acst[i][rba_Gtm_idxPbVar].adrEnd_u16;
        }
    }
#endif
}

LOCAL_INLINE void rba_Gtm_SpeInit (void)
{
#if (RBA_GTM_NUM_SPEIDS > 0)
    uint8_least i;
    // loop through the Spe array based on the given post build index
    for (i = 0; i < (uint8_least)RBA_GTM_NUM_SPEIDS_E; i++)
    {
        // get index of SPE module
        uint8_least idxSpeModule_qu8 = rba_Gtm_SpeRslvr_acst[i][rba_Gtm_idxPbVar].idxSpeMod_u8;
        // get SPE base address
        volatile uint32 * adrSpeBase_pvu32 = &GTM.SPE0_CTRL_STAT;
        // check if SPE is configured in this Pb variant, if not continue
        if (idxSpeModule_qu8 < RBA_GTM_NUM_SPE_MODULES)
        {
            // initialise SPE[x]_CTRL_STAT register
            adrSpeBase_pvu32[idxSpeModule_qu8 * 32u] = rba_Gtm_SpeRslvr_acst[i][rba_Gtm_idxPbVar].regCtrlStat_u32;
        }
    }
#endif
}


LOCAL_INLINE void rba_Gtm_McsInit (void)
{
    uint8_least i;
    uint32 const* ptrSrc_pcu32;
    // loop through all MCS modules
    for (i = 0; i < RBA_GTM_NUM_MCS_MODULES; i++)
    {
        uint16_least j;
        uint16_least size = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].xSize_u16;
        ptrSrc_pcu32 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].ptrArr_pcu32;

        // wait until RAM reset is finished
        /* MR12 RULE 14.2 VIOLATION: loop control variable is a register */
#if ( MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL )
        while ( (GTM.MCS[i].GC.CTRL_STAT & (0x1uL << RBA_REG_GTM_MCSx_CTRL_STAT_RAM_RST_POS)) != 0u )
        {
            // nothing to do here
        }
#else
        while ( (GTM.MCS[i].GC.CTRL & (0x1uL << RBA_REG_GTM_MCSx_CTRL_RAM_RST_POS)) != 0u )
        {
            // nothing to do here
        }
#endif
        // add MCS specific offset, ptrDst_pu32 now points to beginning of MCXx RAM
        for (j = 0; j < (size/4u); j++)
        {
            // GTM.MCS[i].MEM points to start of MCS RAM regardless its size
            GTM.MCS_MEM[i].MEM[j] = ptrSrc_pcu32[j];
        }

        // init data set pointer and IRQ_MODE register for each channel
        for (j = 0; j < RBA_GTM_NUM_MCS_CHANS; j++)
        {
            GTM.MCS[i].CH[j].R5 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].xChan_ast[j].dataR5_u32;
            GTM.MCS[i].CH[j].R7 = rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].xChan_ast[j].dataR7_u32;
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.MCS[i].CH[j].IRQ_MODE = 0x2;
#endif
        }
#if ( MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL )
        // write MCS control register (i.a. scheduling mode selection)
        // configure SCD_CH to 0x7 to have the same round-robin behaviour as in v1.5.x devices
        GTM.MCS[i].GC.CTRL_STAT = (uint32)(  rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].regCtrl_u16
                                          | (0x7uL << RBA_REG_GTM_MCSx_CTRL_STAT_SCD_CH_POS));
#else
        // write MCS control register (i.a. scheduling mode selection)
        GTM.MCS[i].GC.CTRL = (uint32)rba_Gtm_McsCfg_acst[rba_Gtm_idxPbVar][i].regCtrl_u16;
#endif
    }
}

LOCAL_INLINE void rba_Gtm_OutConnInit (void)
{
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    uint8_least i, j;
    // init all output connection registers based on Pb variant selection
    GTM.ADCTRIG0OUT0  = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regAdcTrig0Out0;
    GTM.ADCTRIG1OUT0  = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regAdcTrig1Out0;
#if ( MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL )
    GTM.ADCTRIG0OUT1  = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regAdcTrig0Out1;
    GTM.ADCTRIG1OUT1  = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regAdcTrig1Out1;
#endif
    GTM.DSADCOUTSEL00 = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regDsAdcOutSel00;
    GTM.DSADCOUTSEL10 = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regDsAdcOutSel10;
#if ( MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL )
    GTM.DSADCOUTSEL01 = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regDsAdcOutSel01;
    GTM.DSADCOUTSEL11 = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regDsAdcOutSel11;
#endif
    // loop through all MSC[i]IN[L/H]CON registers
    for (i = 0u; i < RBA_GTM_NUM_MSC; i++)
    {
        GTM.MSC[i].INLCON = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regMsc[i].InLCon;
        GTM.MSC[i].INHCON = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regMsc[i].InHCon;
    }
    // loop through all MSCSET[i]CON[j] registers
    for (i = 0u; i < (RBA_GTM_NUM_MSCSET); i++)
    {
        for (j = 0u; j < 4u; j++)
        {
            GTM.MSCSET[i].CON[j] = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regMscSet[i].Con[j];
        }
    }
    GTM.PSI5OUTSEL0  = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regPsi5OutSel0;
   // GTM.PSI5SOUTSEL  = rba_Gtm_OutConn_cast[rba_Gtm_idxPbVar].regPsi5SOutSel;
    // loop through all TOUT registers
    for (i = 0u; i < RBA_GTM_NUM_TOUTSEL; i++)
    {
        GTM.TOUTSEL[i] = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regTOutSel[i];
    }
    GTM.CANOUTSEL   = rba_Gtm_OutConn_acst[rba_Gtm_idxPbVar].regTTCanOutSel;
#endif
}


/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
