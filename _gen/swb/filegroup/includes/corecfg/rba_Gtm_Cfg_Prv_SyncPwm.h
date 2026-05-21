#ifndef RBA_GTM_CFG_PRV_SYNCPWM_H
#define RBA_GTM_CFG_PRV_SYNCPWM_H

// TIM CTR register contents depending on filter configuration
// TIM_EN   = 0
// TIM_MODE = 010b (TIEM)
// ARU_EN   = 0
// TBU0_SEL = 0
// GPR0_SEL = 00b (TBU_TS0)
// GPR0_SEL = 01b (TBU_TS1)
// DSL      = 0   (falling edge)
#define RBA_GTM_SYNCPWM_PRV_NOTIMFLT_U32  0x000004A5
// additionally with enabled filter configuration
// FLT_EN      = 1
// FLT_CNT_FRQ = 00b (CMU_CLK0 is filter clock (25 ns))
// FLT_MODE_RE = 1   (rising edge input filter)
// FLT_MODE_FE = 1   (falling edge input filter)
// FLT_CTR_FE  = 0   (up/down counter)
#define RBA_GTM_SYNCPWM_PRV_TIMFLT_U32    0x005104A5

// TIM trigger edge
#define RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG 0
#define RBA_GTM_SYNCPWM_RISING_INPUT_TRIG  1

/* ATOM output (runtime) structure,
   one instance of this structure for each (ATOM) output */
typedef struct
{
    rba_Gtm_SyncPwm_OutId_ten const idOut_cen;           // SyncPwm Out ID
    rba_Gtm_SyncPwm_Mode_ten*       swtModeCurr_pen;     // current mode of group (points to input structure)
    uint32                          tiDlyUs_u32;         // programmed delay [us]
    uint32                          tiPlsUs_u32;         // programmed pulse length [us]
    uint32                          tiPerUs_u32;         // programmed period length for async mode [us]
    rba_Gtm_SyncPwm_Mode_ten        stModeOut_en;        // current mode of this output
    rba_Gtm_SyncPwm_ChNotif_ten     stNotif_en;          // notification status
    Std_ReturnType                  stInit;              // initialisation status
} rba_Gtm_SyncPwm_Out_tst;

/* TIM input (runtime) structure
   one instance of this structure for each configured SyncPwm */
typedef struct
{
    rba_Gtm_SyncPwm_Mode_ten swtModeCurr_en;     // current group mode, SYNC or ASYNC
    uint32                   tiSyncIntUs_u32;    // event time in SYNCINT mode
    boolean                  swtIrq_b;           // TIM IRQ enabled?
} rba_Gtm_SyncPwm_In_tst;

/* SyncPwm group structure */
typedef struct
{
    uint32                          regTimCtrl_u32;     // TIM register content
    rba_Gtm_SyncPwm_In_tst*         dataTim_pst;        // pointer to group / input runtime structure
    rba_Gtm_SyncPwm_Out_tst* const* dataAtom_pacpst;    // pointer into array of attached Atoms
    void (*adrIsr_pfct)(void);                          // pointer to configured call-back function
    rba_Gtm_TimId_ten               idxTim_en;          // TIM channel
    boolean                         swtIrqInAsync_b;    // generate an interrupt in ASYNC mode?
    uint8                           stDsl_u8;           // synchronise on which edge?
    uint8                           numOuts_u8;         // number of attached Atoms
} rba_Gtm_SyncPwm_tst;

/* SyncPwm output look-up structure */
typedef struct
{
    rba_Gtm_SyncPwm_Out_tst* dataOut_pst;         // pointer to output runtime structure
    void (*adrIsr_pfct)(void);                    // pointer to configured output call-back function
    rba_Gtm_SyncPwm_Id_ten   idSyncPwm_en;        // SyncPwm group ID
    rba_Gtm_AtomId_ten       idAtom_en;           // output ATOM ID
    rba_Gtm_McsId_ten        idMcsChan_en;        // output MCS ID
    rba_Gtm_BrcOutId_ten     idBrcOut_en;         // BRC output channel symbolic name
    uint8                    stSl_u8;             // output polarity
    uint8                    numSpan_u8;          // tells how many input cycles an output cycle spans
} rba_Gtm_SyncPwm_Lut_tst;

#if (RBA_GTM_NUM_SYNCPWMS > 0)

#define RBA_GTM_START_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwm_Out_ast[RBA_GTM_NUM_SYNCPWMOUT_E];
extern rba_Gtm_SyncPwm_In_tst rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_st;
extern rba_Gtm_SyncPwm_Out_tst* const rba_Gtm_SyncPwm_rba_IoExtCj135_HtrCtrl_acpst[RBA_GTM_NUM_PB_VRNT_E][1];
extern rba_Gtm_SyncPwm_Out_tst rba_Gtm_SyncPwmOut_rba_IoExtCj135_HtrCtrl0_st;

#define RBA_GTM_STOP_SEC_VAR_INIT_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"
// extern declarations for SyncPwm in & out ISR wrappers
extern void rba_Gtm_rba_IoExtCj135_HtrCtrl_ISR(void);

#define RBA_GTM_STOP_SEC_CODE_FAST
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CONST_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwm_tst     const rba_Gtm_SyncPwm_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMS_E];
extern rba_Gtm_SyncPwm_Lut_tst const rba_Gtm_SyncPwm_Lut_acst[RBA_GTM_NUM_PB_VRNT_E][RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_CONST_32
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"
extern rba_Gtm_SyncPwmMcs_tst*       rba_Gtm_SyncPwm_McsStruct_apst[RBA_GTM_NUM_SYNCPWMOUT_E];
#define RBA_GTM_STOP_SEC_VAR_CLEARED_32
#include "rba_Gtm_MemMap.h"

// (RBA_GTM_NUM_SYNCPWMS > 0)
#endif

// RBA_GTM_CFG_PRV_SYNCPWM_H
#endif

