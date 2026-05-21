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

#ifndef _ENGECU_ENG5_PRIV_H
#define _ENGECU_ENG5_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_Eng5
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

/* mask for blinking and permanent system lamp*/
#define ENGECU_SVS_MSK     (DFES_ST_LAMP_OUT_SVS | DFES_ST_LAMP_OUT_SVS_BLINK)
 
 __PRAGMA_USE__frm__10ms__constant__x32__START
 extern const sint32 Frm_0x01_cs32;
 extern const sint32 Frm_0x00_cs32;
__PRAGMA_USE__frm__10ms__constant__x32__END


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline bool  EngECU_Eng5_IsFrmEna_inl(void)__attribute__ ((always_inline));
static inline uint8 EngECU_Eng5_GetMuxCode_inl(void)__attribute__ ((always_inline));
static inline uint8 EngECU_Eng5_GetMuxInfo_inl(void)__attribute__ ((always_inline));
static inline uint8 EngECU_Eng5_EngTxt_inl(void)__attribute__ ((always_inline));


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _ENGECU_ENG5_PRIV_H */
