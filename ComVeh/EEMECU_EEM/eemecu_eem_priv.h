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

#ifndef _EEMECU_EEM_PRIV_H
#define _EEMECU_EEM_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EemECU_Eem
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
#define COM_STNIDLINCR_STG1       0x01
#define COM_STNIDLINCR_STG2       0x02
#define COM_STNIDLINCR_STG3       0x03

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

static void EEMECU_EEM_IdlDem(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
static inline void EEMECU_EEM_ACShOff_inl(void);
static inline void EEMECU_EEM_FanSwtOn_inl(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static void EEMECU_EEM_PwrAltDes(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static void EEMECU_EEM_WtHtrStp(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static inline void EEMECU_EEM_StrtPrms_inl(void) __attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _EEMECU_EEM_PRIV_H */
