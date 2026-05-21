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

#ifndef _AIRCECU_AIRC_PRIV_H
#define _AIRCECU_AIRC_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component AircECU_Ac1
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


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline void AirCECU_AirC_NIdlDem_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
static inline void AirCECU_AirC_Htg_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
static inline void AirCECU_AirC_NoHtgPwrDem_inl(void) __attribute__ ((always_inline));
static inline void AirCECU_AirC_ClgDem_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
static inline void AirCECU_AirC_VentLd_inl(void) __attribute__ ((always_inline));
static inline void AirCECU_AirC_ShOffVlvDiag_inl(void) __attribute__ ((always_inline));
static inline void AirCECU_AirC_WtPmpReq_inl(void) __attribute__ ((always_inline));
static void AirCECU_AirC_StrtStop(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);  
static void AirCECU_AirC_ThmMng(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _AIRCECU_AIRC_PRIV_H */
