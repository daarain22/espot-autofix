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

#ifndef _ENGECU_ENG20MS_PRIV_H
#define _ENGECU_ENG20MS_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_Eng20ms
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


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline bool   EngECU_Eng20ms_Clth_inl(void);
static inline bool   EngECU_Eng20ms_BrkTOut_inl(void);
static inline bool   EngECU_Eng20ms_BrkIntvErr_inl(void);
static inline sint16 EngECU_Eng20ms_NOvrd_inl(void);
static inline sint16 EngECU_Eng20ms_IncrRmn_inl(void);
static inline bool   EngECU_Eng20ms_FlConsOvrFlw_inl(void);
static inline void   EngECU_Eng20ms_GetEngSt_inl(void);
static inline sint16 EngECU_Eng20ms_CACDs_inl(void);
static inline uint8  EngECU_Eng20ms_stCrCtlDspl_inl(void);
static inline bool   EngECU_Eng20ms_stGapChngDspl_inl(void);
static inline void   EngECU_Eng20ms_SysLmp_inl(void);
static inline uint8  EngECU_Eng20ms_stSoundActr_inl(void);

#if (CMBTYP_SY == CMBTYP_DS)
static inline uint8  EngECU_Eng20ms_stGlwLmp_inl(void) __attribute__ ((always_inline));
#endif


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _ENGECU_ENG20MS_PRIV_H */
