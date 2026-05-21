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

#ifndef _ACCECU_ENG_PRIV_H
#define _ACCECU_ENG_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component ACCECU_Eng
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

#define ACCECU_ENG_TXACCDISBL    0
#define ACCECU_ENG_TXACCGRA      1
#define ACCECU_ENG_TXACCGRAPLUS  2
#define COM_DEMENBRKDEMRLS_BP    1

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

/* This function returns the type of ACC1 selected, GRA or GRA+. */
static inline uint8  ACCECU_Eng_stACC1Sel_inl(void) __attribute__ ((always_inline));
/* This function returns Release demand information. */
static inline uint8  ACCECU_Eng_stACCDecDemTx_inl(void) __attribute__ ((always_inline));
/* This function returns the ACC deceleration demand. */
static inline sint16 ACCECU_Eng_aACCDecDemTx_inl(void) __attribute__ ((always_inline));
/* This function returns the ACC desired gearbox demand. */
static inline sint16 ACCECU_Eng_aACCGbxDesTx_inl(void) __attribute__ ((always_inline));
/* This function returns ESP-Influence information. */
static inline uint8  ACCECU_Eng_stACCESPInflTx_inl(void) __attribute__ ((always_inline));
/* This function returns gear information. */
static inline uint8  ACCECU_Eng_stGearInfoMT1_inl(void) __attribute__ ((always_inline));


/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _ACCECU_ACC_PRIV_H */
