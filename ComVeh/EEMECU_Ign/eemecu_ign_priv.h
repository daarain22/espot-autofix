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

#ifndef _EEMECU_IGN_PRIV_H
#define _EEMECU_IGN_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EemECU_Ign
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

/*--- defines for selecting the CAN message used for Ign_bT75 -------------------------*/
#define COM_SELT75STIGN1    0  /* select CAN Botschaft ZAS1 (STIGN1) */
#define COM_SELT75ESCU      1  /* select CAN Botschaft BSG_Last (ESCU) */

/*--- defines for selecting the CAN message used for Ign_bT50 signal ------------------*/
#define COM_SELT50STIGN1    0  /* select CAN frame STIGN1 (ZAS1) */
#define COM_SELT50ESCU      1  /* select CAN frame ESCU (BSG_Last) */

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static inline void EEMECU_Ign_T15_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool STIGN1_Flag);
static inline void EEMECU_Ign_T75_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool stT75);
static inline void EEMECU_Ign_T50_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, bool stT50);

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _EEMECU_IGN_PRIV_H */
