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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _GBXECU_GBX_PRIV_H
#define _GBXECU_GBX_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component GbxECU_Gbx
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* gear lever CAN init value (for V4/V6) or intermediate position (V4 only) */
#define COM_STGEARLVR_INIT      0

/* gear lever intermediate position */
#define COM_STGEARLVR_ITMPOS    1

/* maximal valid gear raw value for V4 */
#define COM_STGEAR_MAX_V4       10


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static void GbxECU_Gbx_GbxAcs(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static void GbxECU_Gbx_tOil(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_DrvRstn(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_OvrRstrtActv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_ConvLos(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, sint16 trqConvLos, uint8 FrmBitIdx);
static void GbxECU_Gbx_PreCtl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, sint16 trqPreCtl, bool stFlag, uint8 FrmBitIdx);
static void GbxECU_Gbx_GbxTrqFrcAdap(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_GbxShftActv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool ShftActv_b, uint8 FrmBitIdx);
static void GbxECU_Gbx_ConvClth(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_Gear(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool bErrPat);
static void GbxECU_Gbx_GearLvr(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_TrqRat(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_IdlDes(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static void GbxECU_Gbx_NDynReq(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static void GbxECU_Gbx_PTTraTypePlaus(void);

static inline void GbxECU_Gbx_GbxAMax_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 dFrmId) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_LnchCtlActv_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_GbxEngCod_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_GbxShft_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_GbxConvPrt_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_stClth_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_GbxFadeOutPhd_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_RevGear_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_NTrbn_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
#if (STSP_SY > 0)
static inline void GbxECU_Gbx_StrtStop_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
#endif
static inline void GbxECU_Gbx_GbxHtgReq_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static inline void GbxECU_Gbx_Sail_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_Gbx_AuthLosImb_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx)__attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _GBXECU_GBX_PRIV_H */
