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

#ifndef RBA_GTM_TYPES_H
#define RBA_GTM_TYPES_H

typedef unsigned long long rba_Gtm_uint64;

// GTM revision
typedef struct
{
    float32 xVersion_f32;
    uint8   xVersion_u8[3];
    uint32  xVersion_u32;
    float32 xConfig_f32;
    uint8   xConfig_u8[3];
    uint8   xStep_u8;
    uint8   xYear_u8;
} rba_Gtm_Rvsn_tst;

/*
 ***************************************************************************************************
 * Public Type Definitions
 ***************************************************************************************************
 */
// define list of TIM/TOM/ATOM registers in their natural order
// order was chaned with introduction of GTM v1.5.0
#if (    (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)           \
      || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)           \
    )
// TIM list
typedef enum
{
  RBA_GTM_TIM_CH_CTRL,
  RBA_GTM_TIM_CH_FLT_RE,
  RBA_GTM_TIM_CH_FLT_FE,
  RBA_GTM_TIM_CH_TDU,
  RBA_GTM_TIM_CH_GPR0,
  RBA_GTM_TIM_CH_GPR1,
  RBA_GTM_TIM_CH_CNT,
  RBA_GTM_TIM_CH_CNTS,
  RBA_GTM_TIM_CH_IRQ_NOTIFY,
  RBA_GTM_TIM_CH_IRQ_EN,
  RBA_GTM_TIM_CH_IRQ_FORCINT,
  RBA_GTM_TIM_CH_IRQ_MODE
} rba_Gtm_TimRegs_ten;

// TOM list
typedef enum
{
  RBA_GTM_TOM_CH_CTRL,
  RBA_GTM_TOM_CH_CN0,
  RBA_GTM_TOM_CH_CM0,
  RBA_GTM_TOM_CH_SR0,
  RBA_GTM_TOM_CH_CM1,
  RBA_GTM_TOM_CH_SR1,
  RBA_GTM_TOM_CH_STAT,
  RBA_GTM_TOM_CH_IRQ_NOTIFY,
  RBA_GTM_TOM_CH_IRQ_EN,
  RBA_GTM_TOM_CH_IRQ_FORCINT,
  RBA_GTM_TOM_CH_IRQ_MODE
} rba_Gtm_TomRegs_ten;


// ATOM list
typedef enum
{
  RBA_GTM_ATOM_CH_CTRL,
  RBA_GTM_ATOM_CH_STAT,
  RBA_GTM_ATOM_CH_RDADDR,
  RBA_GTM_ATOM_CH_CN0,
  RBA_GTM_ATOM_CH_CM0,
  RBA_GTM_ATOM_CH_SR0,
  RBA_GTM_ATOM_CH_CM1,
  RBA_GTM_ATOM_CH_SR1,
  RBA_GTM_ATOM_CH_IRQ_NOTIFY,
  RBA_GTM_ATOM_CH_IRQ_EN,
  RBA_GTM_ATOM_CH_IRQ_FORCINT,
  RBA_GTM_ATOM_CH_IRQ_MODE
} rba_Gtm_AtomRegs_ten;

#else

// TIM list
typedef enum
{
    RBA_GTM_TIM_CH_GPR0,
    RBA_GTM_TIM_CH_GPR1,
    RBA_GTM_TIM_CH_CNT,
    RBA_GTM_TIM_CH_ECNT,
    RBA_GTM_TIM_CH_CNTS,
    RBA_GTM_TIM_CH_TDUC,
    RBA_GTM_TIM_CH_TDUV,
    RBA_GTM_TIM_CH_FLT_RE,
    RBA_GTM_TIM_CH_FLT_FE,
    RBA_GTM_TIM_CH_CTRL,
    RBA_GTM_TIM_CH_ECTRL,
    RBA_GTM_TIM_CH_IRQ_NOTIFY,
    RBA_GTM_TIM_CH_IRQ_EN,
    RBA_GTM_TIM_CH_IRQ_FORCINT,
    RBA_GTM_TIM_CH_IRQ_MODE,
    RBA_GTM_TIM_CH_EIRQ_EN
} rba_Gtm_TimRegs_ten;

// TOM list
typedef enum
{
  RBA_GTM_TOM_CH_CTRL,
  RBA_GTM_TOM_CH_SR0,
  RBA_GTM_TOM_CH_SR1,
  RBA_GTM_TOM_CH_CM0,
  RBA_GTM_TOM_CH_CM1,
  RBA_GTM_TOM_CH_CN0,
  RBA_GTM_TOM_CH_STAT,
  RBA_GTM_TOM_CH_IRQ_NOTIFY,
  RBA_GTM_TOM_CH_IRQ_EN,
  RBA_GTM_TOM_CH_IRQ_FORCINT,
  RBA_GTM_TOM_CH_IRQ_MODE
} rba_Gtm_TomRegs_ten;

// ATOM list
typedef enum
{
  RBA_GTM_ATOM_CH_RDADDR,
  RBA_GTM_ATOM_CH_CTRL,
  RBA_GTM_ATOM_CH_SR0,
  RBA_GTM_ATOM_CH_SR1,
  RBA_GTM_ATOM_CH_CM0,
  RBA_GTM_ATOM_CH_CM1,
  RBA_GTM_ATOM_CH_CN0,
  RBA_GTM_ATOM_CH_STAT,
  RBA_GTM_ATOM_CH_IRQ_NOTIFY,
  RBA_GTM_ATOM_CH_IRQ_EN,
  RBA_GTM_ATOM_CH_IRQ_FORCINT,
  RBA_GTM_ATOM_CH_IRQ_MODE
} rba_Gtm_AtomRegs_ten;

#endif

// list of error codes reported to Det
typedef enum
{
    RBA_GTM_E_PARAM_CONFIG        = 0x0A,
    RBA_GTM_E_PARAM_CHANNEL       = 0x0B,
    RBA_GTM_E_PARAM_ACTIVATION    = 0x0C,
    RBA_GTM_E_ALREADY_INITIALIZED = 0x17,
    RBA_GTM_E_PARAM_VINFO         = 0x19
} rba_Gtm_ErrCode_ten;


// MCS monitoring
typedef struct
{
    const    uint32* adrFlashStart_pcu32;
    volatile uint32* adrRamStart_pvu32;
    uint16           xMemSize_u16;
    uint16           xOffs_u16;
    uint32           xChksFlash_u32;
} rba_Gtm_McsMon_tst;

// ARU round trip time measurement
typedef struct
{
    uint32 tiArttNs_u32;
    uint32 tiArttTicks_u32;
    uint32 cntrLimitVltn_u32;
} rba_Gtm_Artt_tst;

/* RBA_GTM_TYPES_H */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
