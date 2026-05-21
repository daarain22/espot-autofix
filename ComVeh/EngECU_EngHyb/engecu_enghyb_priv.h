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

#ifndef _ENGECU_ENGHYB_PRIV_H
#define _ENGECU_ENGHYB_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_EngHyb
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
#if(HEVTYP_SY > 0 )

static inline sint16 EngECU_EngHyb_trqClthCmbEngNoExtDem_inl(void) __attribute__ ((always_inline));
static inline uint8  EngECU_EngHyb_CmbEngActv_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_stHEV_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_stHybTxt_inl(void) __attribute__ ((always_inline));
static inline uint8  EngECU_EngHyb_stElmActv_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_stECl_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_nCmbEng_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_stExtdElecDrvStgy_inl(void) __attribute__ ((always_inline));
static inline void   EngECU_EngHyb_stBMSInfoVld_inl(void) __attribute__ ((always_inline));

#endif
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _ENGECU_ENGHYB_PRIV_H */
