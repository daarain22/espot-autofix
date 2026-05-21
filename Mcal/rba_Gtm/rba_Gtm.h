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

#ifndef RBA_GTM_H
#define RBA_GTM_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "Mcu.h"
#include "rba_Reg.h"
#include RBA_REG_GTM_H
#include "rba_Gtm_Types.h"
#include "rba_Gtm_Mcs_RamDef.h"
#include "rba_Gtm_PBcfg.h"
#include "rba_Gtm_Cfg.h"
#include "rba_Gtm_PBcfg_DioFastOff.h"
#include "rba_Gtm_DioFastOff.h"
#include "rba_Gtm_PBcfg_PinIntr.h"
#include "rba_Gtm_PBcfg_SyncPwm.h"
#include "rba_Gtm_SyncPwm.h"
#define RBA_GTM_START_SEC_VAR_CLEARED_ENUM
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_ConfigType rba_Gtm_idxPbVar;
#define RBA_GTM_STOP_SEC_VAR_CLEARED_ENUM
#include "rba_Gtm_MemMap.h"
#include "rba_Gtm_Inl.h"

/* Vendor and module identification */
#define RBA_GTM_VENDOR_ID   (6)
#define RBA_GTM_MODULE_ID   (254)
#define RBA_GTM_INSTANCE_ID (36)

/* Autosar version information */
#define RBA_GTM_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_GTM_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_GTM_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define RBA_GTM_SW_MAJOR_VERSION (4)
#define RBA_GTM_SW_MINOR_VERSION (22)
#define RBA_GTM_SW_PATCH_VERSION (0)
#define RBA_GTM_SW_VERSION       ( (RBA_GTM_SW_MAJOR_VERSION * 100000) + (RBA_GTM_SW_MINOR_VERSION * 1000) + (RBA_GTM_SW_PATCH_VERSION) )

/* clear RF_PROT bitfield to allow FORCINT function */
/* create an empty macro if RF_PROT is cleard in rba_Gtm_Init() */
/* MISRA RULE 19.4 VIOLATION: unbalanced brackets are used intentionally here */
#if (RBA_GTM_FORCINT == STD_OFF)
#define rba_Gtm_UnlockForcint()  \
{                                \
    GTM.CTRL &= (~(0x1ul << RBA_REG_GTM_CTRL_RF_PROT_POS));
#else
#define rba_Gtm_UnlockForcint()
#endif

/* set RF_PROT bitfield to lock FORCINT function */
/* create an empty macro if RF_PROT is cleard in rba_Gtm_Init() */
/* MISRA RULE 19.4 VIOLATION: unbalanced brackets are used intentionally here */
#if (RBA_GTM_FORCINT == STD_OFF)
#define rba_Gtm_LockForcint()    \
    GTM.CTRL |= (0x1ul << RBA_REG_GTM_CTRL_RF_PROT_POS);             \
}
#else
#define rba_Gtm_LockForcint()
#endif

/* general macros */
#define RBA_GTM_MAX_TBU_TS0_TICKS   0x00FFFFFFuL
#define RBA_GTM_MAX_TBU_TS0X_TICKS  0x07FFFFFFuL
#define RBA_GTM_MAX_TBU_TS1_TICKS   0x00FFFFFFuL
#define RBA_GTM_MAX_TBU_TS2_TICKS   0x00FFFFFFuL
#define RBA_GTM_MAX_TIM_TICKS       0x00FFFFFFuL
#define RBA_GTM_MAX_TOM_TICKS       0x0000FFFFuL
#define RBA_GTM_MAX_ATOM_TICKS      0x00FFFFFFuL
#define RBA_GTM_CH_ENABLE           0x2u
#define RBA_GTM_CH_DISABLE          0x1u

/* user macros for (A)TOM interfaces */
#define RBA_GTM_XOM_ENABLE          RBA_GTM_CH_ENABLE
#define RBA_GTM_XOM_DISABLE         RBA_GTM_CH_DISABLE
#define RBA_GTM_XOM_ENDIS_ENABLE    RBA_GTM_CH_ENABLE
#define RBA_GTM_XOM_ENDIS_DISABLE   RBA_GTM_CH_DISABLE
#define RBA_GTM_XOM_FUPD_ENABLE     RBA_GTM_CH_ENABLE
#define RBA_GTM_XOM_FUPD_DISABLE    RBA_GTM_CH_DISABLE
#define RBA_GTM_XOM_OUTEN_ENABLE    RBA_GTM_CH_ENABLE
#define RBA_GTM_XOM_OUTEN_DISABLE   RBA_GTM_CH_DISABLE
#define RBA_GTM_XOM_UPEN_ENABLE     RBA_GTM_CH_ENABLE
#define RBA_GTM_XOM_UPEN_DISABLE    RBA_GTM_CH_DISABLE

/* bit manipulation macros */
#define RBA_GTM_SWT_ATOM 0
#define RBA_GTM_SWT_TOM  1

#define RBA_GTM_CALC_TCGNUM(idxChan)                     ((idxChan) / 8)
#define RBA_GTM_CALC_TGCNUM(idxChan)                     ((idxChan) / 8)
#define RBA_GTM_CALC_GLB_CTRL_UPEN_CTRL_POS(idxChan)     (16 + (2 * ((idxChan) % 8)))
#define RBA_GTM_CALC_GLB_CTRL_RST_POS(idxChan)           ( 8 + ((idxChan) % 8))
#define RBA_GTM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS(idxChan)  (2 * ((idxChan) % 8))
#define RBA_GTM_CALC_ENDIS_STAT_ENDIS_STAT_POS(idxChan)  (2 * ((idxChan) % 8))
#define RBA_GTM_CALC_OUTEN_CTRL_OUTEN_CTRL_POS(idxChan)  (2 * ((idxChan) % 8))
#define RBA_GTM_CALC_OUTEN_STAT_OUTEN_STAT_POS(idxChan)  (2 * ((idxChan) % 8))
#define RBA_GTM_CALC_FUPD_CTRL_FUPD_CTRL_POS(idxChan)    (2 * ((idxChan) % 8))
#define RBA_GTM_CALC_FUPD_CTRL_RSTCN0_POS(idxChan)       (16 + (2 * ((idxChan) % 8)))
#define RBA_GTM_CALC_INT_TRIG_INT_TRIG_POS(idxChan)      (2 * ((idxChan) % 8))

#define RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(idxChan, swtXom)     ( ((swtXom) == RBA_GTM_SWT_ATOM) ? (16 + (2 * (idxChan))) : (16 + (2 * ((idxChan) % 8))))
#define RBA_GTM_XOM_CALC_GLB_CTRL_RST_POS(idxChan, swtXom)           ( ((swtXom) == RBA_GTM_SWT_ATOM) ? ( 8 + (idxChan))       : ( 8 + ((idxChan) % 8))      )
#define RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS(idxChan, swtXom)  ( ((swtXom) == RBA_GTM_SWT_ATOM) ? (2 * (idxChan))        : (2 * ((idxChan) % 8))       )
#define RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(idxChan, swtXom)  RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS((idxChan), (swtXom))
#define RBA_GTM_XOM_CALC_OUTEN_CTRL_OUTEN_CTRL_POS(idxChan, swtXom)  RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS((idxChan), (swtXom))
#define RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(idxChan, swtXom)  RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS((idxChan), (swtXom))
#define RBA_GTM_XOM_CALC_FUPD_CTRL_FUPD_CTRL_POS(idxChan, swtXom)    RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS((idxChan), (swtXom))
#define RBA_GTM_XOM_CALC_FUPD_CTRL_RSTCN0_POS(idxChan, swtXom)       ( ((swtXom) == RBA_GTM_SWT_ATOM) ? (16 + (2 * (idxChan))) : (16 + (2 * ((idxChan) % 8))))
#define RBA_GTM_XOM_CALC_INT_TRIG_INT_TRIG_POS(idxChan, swtXom)      RBA_GTM_XOM_CALC_ENDIS_CTRL_ENDIS_CTRL_POS((idxChan), (swtXom))

#define RBA_GTM_DTM_CALC_CTRL2_POL0_POS(idxChan) ((idxChan) * 8 + 0)
#define RBA_GTM_DTM_CALC_CTRL2_OC0_POS(idxChan)  ((idxChan) * 8 + 1)
#define RBA_GTM_DTM_CALC_CTRL2_SL0_POS(idxChan)  ((idxChan) * 8 + 2)
#define RBA_GTM_DTM_CALC_CTRL2_DT0_POS(idxChan)  ((idxChan) * 8 + 3)
#define RBA_GTM_DTM_CALC_CTRL2_POL1_POS(idxChan) ((idxChan) * 8 + 4)
#define RBA_GTM_DTM_CALC_CTRL2_OC1_POS(idxChan)  ((idxChan) * 8 + 5)
#define RBA_GTM_DTM_CALC_CTRL2_SL1_POS(idxChan)  ((idxChan) * 8 + 6)
#define RBA_GTM_DTM_CALC_CTRL2_DT1_POS(idxChan)  ((idxChan) * 8 + 7)

/* user macros for FIFO/F2A access */
#define RBA_GTM_F2A_ENABLE                           RBA_GTM_CH_ENABLE
#define RBA_GTM_F2A_DISABLE                          RBA_GTM_CH_DISABLE
#define RBA_GTM_CALC_F2A_ENABLE_STR_EN_POS(idxChan)  (2 * (idxChan))


/* CSCRM00595526: rba_Gtm_SyncPwm, keep compatibility to old interface names */
#define rba_Gtm_SyncPwm_SetDly   rba_Gtm_SyncPwm_SetChDly
#define rba_Gtm_SyncPwm_SetPls   rba_Gtm_SyncPwm_SetChPls
#define rba_Gtm_SyncPwm_SetPer   rba_Gtm_SyncPwm_SetChPer
#define rba_Gtm_SyncPwm_SetMode  rba_Gtm_SyncPwm_SetGroupMode
LOCAL_INLINE Std_ReturnType rba_Gtm_SyncPwm_GetTimeStamp(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                                         uint32 *               const tiStamp_pu32);
LOCAL_INLINE Std_ReturnType rba_Gtm_SyncPwm_GetTimeStamp(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                                         uint32 *               const tiStamp_pu32)
{
    return rba_Gtm_SyncPwm_GetGroupTimeStamp(idGroup_cen,
                                             tiStamp_pu32,
                                             NULL_PTR);
}

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
extern uint32 rba_Gtm_Ticks2Us(uint32 const numTicks_cu32, uint8_least const idxClk_cqu8);
extern Std_ReturnType rba_Gtm_SwtEClk (uint8 idxEClk_u8, boolean swtOnOff_b);
extern rba_Gtm_Rvsn_tst rba_Gtm_GetRvsn (void);
extern Std_ReturnType rba_Gtm_GetMcsFlashAdr (rba_Gtm_McsMon_tst* xResult_past);
extern Std_ReturnType rba_Gtm_ChkCmuClkEn (void);
extern Std_ReturnType rba_Gtm_GetAruRoundTripTime (rba_Gtm_Artt_tst* dataReturn_pst);
extern Std_ReturnType rba_Gtm_GetBrcOutDestAdr (rba_Gtm_BrcOutId_ten xBrcOutId_en, uint16* adrDest_pu16);
extern Std_ReturnType rba_Gtm_SetUpAruTestTransfer(void);
extern void rba_Gtm_TriggerAruTestTransfer(uint32 dataDebugLow_u32, uint32 dataDebugHigh_u32);
extern void rba_Gtm_GetTestTransferResult(uint32* dataDebugLow_pu32, uint32* dataDebugHigh_pu32);
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

/* RBA_GTM_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
