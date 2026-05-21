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

#ifndef _ENGECU_ENG100MS_PRIV_H
#define _ENGECU_ENG100MS_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_Eng100ms
 *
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

#define COM_HTGPMPFANCTLAR_BP 0
#define COM_HTGPMP1AR_BP 1
#define COM_HTGPMP2AR_BP 2
#define COM_HTGPMP3AR_BP 3

__PRAGMA_USE__frm__10ms__constant__x32__START

extern const sint32 Frm_0x01_cs32;
extern const sint32 Frm_tTempCels_60;

__PRAGMA_USE__frm__10ms__constant__x32__END


#if((HEVTYP_SY != 0) && (CMBTYP_SY == CMBTYP_GS))
#ifndef b_BBasT
#define b_BBasT   uint8
#endif
#endif


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline void   EngECU_Eng100ms_Trq_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng100ms_numCyl_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_ENGCOD01_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng100ms_dOilTOut_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng100ms_stAirCIntv_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stDrvCycl_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stNrmTrp_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_WrmCycl_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_DblTrq_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_SpdWarn_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stOBDMinTrp_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_tiHtgPmpPostDrv_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stEvapCycl_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stGearShftDsplEco_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_tEngT_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng100ms_stEngTQBit_inl(void)__attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _ENGECU_ENG100MS_PRIV_H */
