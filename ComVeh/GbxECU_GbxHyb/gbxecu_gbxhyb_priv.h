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

#ifndef _GBXECU_GBXHYB_PRIV_H
#define _GBXECU_GBXHYB_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component GbxECU_GbxHyb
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

/* gear lever CAN init value (for V4/V6) or intermediate position (V4 only) */
#define COM_STGEARLVR_INIT      0

/* gear lever intermediate position */
#define COM_STGEARLVR_ITMPOS    1


/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

#if (HEVTYP_SY > 0)
static inline void GbxECU_GbxHyb_GbxHyb1_inl(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx) __attribute__ ((always_inline));
static inline void GbxECU_GbxHyb_GbxNEngPrdc_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_GbxHyb_GbxTrqElmIntv_inl(void) __attribute__ ((always_inline));
static        void GbxECU_GbxHyb_SlipStrtSpdIntv(DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef, uint8 FrmBitIdx);
#endif

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _GBXECU_GBXHYB_PRIV_H */
