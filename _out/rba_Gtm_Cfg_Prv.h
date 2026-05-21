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

#ifndef RBA_GTM_CFG_PRV_H
#define RBA_GTM_CFG_PRV_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* macros for CMU register initialisation */

#define RBA_GTM_DEV_ERROR_DETECT STD_OFF



/* macros for (A)TOM output connection register init */
#define RBA_GTM_NUM_MSC      3u    // number of connected MSCs
#define RBA_GTM_NUM_MSCSET   6u    // number of MSC connection nodes (SETs)
#define RBA_GTM_NUM_TOUTSEL  17u   // number of Port output registers 


#define RBA_GTM_MAXUINT16        0xFFFFu

#define RBA_GTM_ARU_ACCESS       0x000u
#define RBA_GTM_ARU_EMPTY_ADDR   0x1FEu
#define RBA_GTM_ARU_FULL_ADDR    0x1FFu

// Timer channel (TIM, TOM and ATOM) unused pattern, bit 28 is unused all three CTRL registers
#define RBA_GTM_CH_UNUSED 0x10000000u

// Service IDs
#define RBA_GTM_SERVICE_ID_SETTIMREG          0x01
#define RBA_GTM_SERVICE_ID_GETTIMREG          0x02
#define RBA_GTM_SERVICE_ID_RESETTIMCHAN       0x03
#define RBA_GTM_SERVICE_ID_SETTOMOUTENSTAT    0x04
#define RBA_GTM_SERVICE_ID_GETTOMOUTENSTAT    0x05
#define RBA_GTM_SERVICE_ID_SETTOMENDISSTAT    0x051
#define RBA_GTM_SERVICE_ID_SETTOMUPENCTRL     0x052
#define RBA_GTM_SERVICE_ID_SETTOMFUPDCTRL     0x053
#define RBA_GTM_SERVICE_ID_SETTOMREG          0x06
#define RBA_GTM_SERVICE_ID_GETTOMREG          0x07
#define RBA_GTM_SERVICE_ID_RESETTOMCHAN       0x08
#define RBA_GTM_SERVICE_ID_SETATOMOUTENSTAT   0x04
#define RBA_GTM_SERVICE_ID_GETATOMOUTENSTAT   0x05
#define RBA_GTM_SERVICE_ID_SETATOMREG         0x06
#define RBA_GTM_SERVICE_ID_GETATOMREG         0x07
#define RBA_GTM_SERVICE_ID_RESETATOMCHAN      0x08

/* MCS RAM locations */
#define RBA_GTM_MCS0_MEMORY_OFFS  0x00038000u
#define RBA_GTM_MCS1_MEMORY_OFFS  0x00040000u
#define RBA_GTM_MCS2_MEMORY_OFFS  0x00048000u
#define RBA_GTM_MCS3_MEMORY_OFFS  0x00050000u
#define RBA_GTM_MCS4_MEMORY_OFFS  0x00058000u
#define RBA_GTM_MCS5_MEMORY_OFFS  0x00060000u
#define RBA_GTM_MCS6_MEMORY_OFFS  0x00068000u
#define RBA_GTM_MCSx_RAM_OFFS     0x00008000u


// TIM Resolver structure
struct TimChan_st
{
    uint8 idxTim_u8;
    uint8 idxChan_u8;
};

// TOM Resolver structure
struct TomChan_st
{
    uint8 idxTom_u8;
    uint8 idxChan_u8;
};

// ATOM Resolver structure
struct AtomChan_st
{
    uint8 idxAtom_u8;
    uint8 idxChan_u8;
};

// MCS Resolver structure
struct McsChan_st
{
    uint16 offsVars_u16;
    uint16 offsGlobVars_u16;
    uint8  idxMcs_u8;
    uint8  idxChan_u8;
};

// BRC Resolver structure
struct BrcChan_st
{
    uint32 regDest_u32;
    uint16 adrAruSrc_u16;
    uint8  idxBrcCh_u8;
};

// FIFO Resolver structure
struct FifoChan_st
{
    uint8  idxFifo_u8;
    uint8  idxFifoCh_u8;
    uint16 adrAruRead_u16;
    uint16 adrStart_u16;
    uint16 adrEnd_u16;
};

// SPE Resolver structure
struct SpeChan_st
{
    uint8  idxSpeMod_u8;
    uint32 regCtrlStat_u32;
};


// structure for TIM register storage
typedef struct
{
    struct
    {
        uint32 regCtrl_u32;
        uint32 regFltRe_u32;
        uint32 regFltFe_u32;
        uint32 regTdu_u32;
    } regTimChan_ast[8];
    uint32 regAuxInSrc_u32;
    uint32 regInSrc_u32;
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
    uint32 regInsel_u32;
    uint32 regDsadcInsel_u32;
#endif
} rba_Gtm_TimModCfg_tst;

typedef struct
{
    uint32 regCtrl_u32;
    uint32 regCn0_u32;
    uint32 regCm0_u32;
    uint32 regSr0_u32;
    uint32 regCm1_u32;
    uint32 regSr1_u32;
} rba_Gtm_TomChanCfg_tst;

typedef struct
{
    uint32 regCtrl_u32;
    uint32 regCn0_u32;
    uint32 regCm0_u32;
    uint32 regSr0_u32;
    uint32 regCm1_u32;
    uint32 regSr1_u32;
    uint32 regRdAddr_u32;
} rba_Gtm_AtomChanCfg_tst;

typedef struct
{
    uint32 const* ptrArr_pcu32;
    uint16        xSize_u16;
    uint16        regCtrl_u16;
    struct
    {
        uint32 dataR5_u32;
        uint32 dataR7_u32;
    } xChan_ast[8];
} rba_Gtm_McsCfg_tst;


// structure to store CMU register initialisation values
typedef struct
{
    uint32 regClkEn_u32;
    uint32 regGClkNum_u32;
    uint32 regGClkDen_u32;
    uint32 regClkCtrl_au32[8];
} rba_Gtm_Cmu_tst;

typedef struct
{
    struct
    {
        uint32 regNum_u32;
        uint32 regDen_u32;
    } regEClk[RBA_GTM_NUM_ECLK];
    uint32 regClkEn_u32;
} rba_Gtm_EClk_tst;

#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
typedef struct
{
    uint32 regAdcTrig0Out0;
    uint32 regAdcTrig1Out0;
#if ( MCU_RB_MACHINE_DEV != MCU_RB_IFX_UC1_DEV2_ALL )
    uint32 regAdcTrig0Out1;
    uint32 regAdcTrig1Out1;
#endif
    uint32 regDsAdcOutSel00;
    uint32 regDsAdcOutSel10;
#if ( MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL )
    uint32 regDsAdcOutSel01;
    uint32 regDsAdcOutSel11;
#endif
    struct
    {
        uint32 InLCon;
        uint32 InHCon;
    } regMsc[RBA_GTM_NUM_MSC];
    struct
    {
        uint32 Con[4];
    } regMscSet[RBA_GTM_NUM_MSCSET];
    uint32 regPsi5OutSel0;
    uint32 regPsi5SOutSel;
    uint32 regTOutSel[RBA_GTM_NUM_TOUTSEL];
    uint32 regTTCanOutSel;
} rba_Gtm_OutConn_tst;
#endif

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS0
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs0Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS0RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS0
#include "rba_Gtm_MemMap.h"

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS1
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs1Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS1RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS1
#include "rba_Gtm_MemMap.h"

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS2
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs2Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS2RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS2
#include "rba_Gtm_MemMap.h"

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS3
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs3Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS3RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS3
#include "rba_Gtm_MemMap.h"

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS4
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs4Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS4RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS4
#include "rba_Gtm_MemMap.h"

#define RBA_MEMLAY_START_SEC_PBVAR0_MCS5
#include "rba_Gtm_MemMap.h"
extern uint32 const rba_Gtm_Config_4Cyl_Mcs5Ram_acu32[SIZE_RBA_GTM_CONFIG_4CYL_MCS5RAM_ACU32/4];
#define RBA_MEMLAY_STOP_SEC_PBVAR0_MCS5
#include "rba_Gtm_MemMap.h"



// BEGIN: run time measurement variables
extern uint32 rba_Gtm_tiSysTmp1_u32;
extern uint32 rba_Gtm_tiSysTmp_u32;
extern uint32 rba_Gtm_tiRunMid_Us;
extern uint32 rba_Gtm_tiRunEnd_Us;
// END: run time measurement variables

// variable/constant external declarations
#define RBA_GTM_START_SEC_CONST_8
#include "rba_Gtm_MemMap.h"
extern struct TimChan_st  const rba_Gtm_TimRslvr_acst[RBA_GTM_NUM_TIMIDS_E][RBA_GTM_NUM_PB_VRNT_E];
extern struct TomChan_st  const rba_Gtm_TomRslvr_acst[RBA_GTM_NUM_TOMIDS_E][RBA_GTM_NUM_PB_VRNT_E];
extern struct AtomChan_st const rba_Gtm_AtomRslvr_acst[RBA_GTM_NUM_ATOMIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#define RBA_GTM_STOP_SEC_CONST_8
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CONST_16
#include "rba_Gtm_MemMap.h"
#if (RBA_GTM_NUM_MCSIDS > 0)
extern struct McsChan_st  const rba_Gtm_McsRslvr_acst[RBA_GTM_NUM_MCSIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#endif
#if (RBA_GTM_NUM_FIFOIDS > 0)
extern const struct FifoChan_st rba_Gtm_FifoRslvr_acst[RBA_GTM_NUM_FIFOIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#endif
#define RBA_GTM_STOP_SEC_CONST_16
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern struct BrcChan_st  const rba_Gtm_BrcRslvr_acst[RBA_GTM_NUM_BRCIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
#define RBA_GTM_START_SEC_CONST_8
#include "rba_Gtm_MemMap.h"
extern const uint8 rba_Gtm_BrcOutRslvr_acu8[RBA_GTM_NUM_BRCOUTIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#if (RBA_GTM_NUM_CMPIDS > 0)
extern const uint8 rba_Gtm_CmpRslvr_acu8[RBA_GTM_NUM_CMPIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#endif
#define RBA_GTM_STOP_SEC_CONST_8
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_Cmu_tst         const rba_Gtm_Cmu_cst;
#if (RBA_GTM_NUM_SPEIDS > 0)
extern const struct SpeChan_st rba_Gtm_SpeRslvr_acst[RBA_GTM_NUM_SPEIDS_E][RBA_GTM_NUM_PB_VRNT_E];
#endif
extern rba_Gtm_EClk_tst        const rba_Gtm_EClk_acst[RBA_GTM_NUM_PB_VRNT_E];
extern rba_Gtm_TimModCfg_tst   const rba_Gtm_TimCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_TIM_MODULES];
extern rba_Gtm_TomChanCfg_tst  const rba_Gtm_TomCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_TOM_MODULES][RBA_GTM_NUM_TOM_CHANS];
extern rba_Gtm_AtomChanCfg_tst const rba_Gtm_AtomCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_ATOM_MODULES][RBA_GTM_NUM_ATOM_CHANS];
extern rba_Gtm_McsCfg_tst      const rba_Gtm_McsCfg_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_MCS_MODULES];
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
extern rba_Gtm_OutConn_tst     const rba_Gtm_OutConn_acst[RBA_GTM_NUM_PB_VRNT_E];
#endif
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_16
#include "rba_Gtm_MemMap.h"
extern const uint16 rba_Gtm_McsCodeOffs_acu16[RBA_GTM_NUM_MCS_MODULES][RBA_GTM_NUM_PB_VRNT_E];
#define RBA_GTM_STOP_SEC_CONST_16
#include "rba_Gtm_MemMap.h"

/* RBA_GTM_CFG_PRV_H */
#endif
