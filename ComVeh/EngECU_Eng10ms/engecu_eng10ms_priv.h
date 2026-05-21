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

#ifndef _ENGECU_ENG10MS_PRIV_H
#define _ENGECU_ENG10MS_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_Eng10ms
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

#define COM_GEARPOS_INITVAL     0xE
#define COM_GEARPOS_ERRVAL      0xF


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline uint8  EngECU_Eng10ms_dSumTrqErr_inl(void)__attribute__ ((always_inline));
static inline bool   EngECU_Eng10ms_APPLowIdl_inl(void)__attribute__ ((always_inline));
static inline bool   EngECU_Eng10ms_KD_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_TRQ_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_InrEng_inl(sint16 trqInr)__attribute__ ((always_inline));
static inline sint16 EngECU_Eng10ms_rAPP_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_stAPPErr_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_trqFrc_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_DrvDem_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_InrEngNoExtDem_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_trqLim_inl(void)__attribute__ ((always_inline));
static inline bool   EngECU_Eng10ms_DFESEntry_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_GbxDes_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_GbxCurr_inl(void)__attribute__ ((always_inline));
static inline uint8  EngECU_Eng10ms_EGT_inl(void)__attribute__ ((always_inline));
static inline sint16 EngECU_Eng10ms_EngDes_inl(sint16 nEngMin)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_GetRtrqMin_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_GbxIntvLeadActv_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_IntrLck_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_GbxGearPos_inl(void)__attribute__ ((always_inline));
static inline sint16 EngECU_Eng10ms_EngMin_inl(void)__attribute__ ((always_inline));
static        sint16 EngECU_Eng10ms_trqWoIncLd(uint8 bitpos_u8);

#if (HEVTYP_SY > 0)
static inline sint16 EngECU_Eng10ms_trqElMOfs_inl(void)__attribute__ ((always_inline));
static inline void   EngECU_Eng10ms_trqOfsElMECl_inl(sint16 trqClth)__attribute__ ((always_inline));
static inline sint16 EngECU_Eng10ms_trqInrEngHEV_inl(sint16 trqClth)__attribute__ ((always_inline));
static inline sint16 EngECU_Eng10ms_ClthHEV_inl(void)__attribute__ ((always_inline));
#endif

#if (WNTR_SY == 1)
static inline void   EngECU_Eng10ms_DrvPrgSwt_inl(void)__attribute__ ((always_inline));
#endif

#if (CMBTYP_SY == CMBTYP_DS)
static inline bool   EngECU_Eng10ms_CylShOff_inl(void)__attribute__ ((always_inline));
#endif

#if(CAN_TRQLAMCOR_SY == CAN_TRQLAMCOR_ENA)
static inline sint16 EngECU_Eng10ms_LamCor_inl(void)__attribute__ ((always_inline));
#endif

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
static inline sint16 EngECU_Eng10ms_MSTrqCalc(sint16 trqIn, sint16 trqSlvRx, sint16 *trqSlvTx)__attribute__ ((always_inline));
#endif

static inline void EngECU_Eng10ms_AirFltDsplLmp_inl(void)__attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#endif /* _ENGECU_ENG10MS_PRIV_H */
