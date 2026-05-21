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

#ifndef _BRKECU_STBINTV_PRIV_H
#define _BRKECU_STBINTV_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component BrkECU_Co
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

/* bit positions for StbIntv_stTCSMsgNpl_mp */
#define STBINTV_STTCSMSGNPL_CANERR_BP   0
#define STBINTV_STTCSMSGNPL_NPLERR_BP   1

/* bit positions for StbIntv_stDCSMsgNpl_mp */
#define STBINTV_STDCSMSGNPL_CANERR_BP   0
#define STBINTV_STDCSMSGNPL_NPLERR_BP   1

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */

/* TCS/DCS functions for BRK1 frame */
static inline void BrkECU_StbIntv_GetIntvStatus_BRK1_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_StbIntv_CalcTrqTCS_BRK1_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_StbIntv_CalcTrqDCS_BRK1_inl(void) __attribute__ ((always_inline));

/* TCS/DCS functions for ESP01 frame */
static inline void BrkECU_StbIntv_GetIntvStatus_ESP01_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_StbIntv_CalcTrqTCS_ESP01_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_StbIntv_CalcTrqDCS_ESP01_inl(void) __attribute__ ((always_inline));

/* functions common for all CAN versions */
static  void BrkECU_StbIntv_ESPErr(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static  void BrkECU_StbIntv_ESPIntv(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static  void BrkECU_StbIntv_VehV(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _BRKECU_STBINTV_PRIV_H */
