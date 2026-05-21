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

#ifndef _GBXECU_INTV_PRIV_H
#define _GBXECU_INTV_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component GbxECU_Co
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

#define GBX_STASTNPL_BITCPLERR_BP   0       /* Bit complement error for Com_nASTDes */
#define GBX_STASTNPL_NASTERR_BP     1       /* Error pattern for Com_nASTDes received */
#define GBX_STASTNPL_TIASTERR_BP    2       /* Error pattern for Com_tiASTDes received */
#define GBX_STASTNPL_CANERR_BP      3       /* Preliminary CAN error active */

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

#if (GBXPRTVAR_SY == 0)
static inline void GbxECU_Prt_inl(void) __attribute__ ((always_inline));
#else
static inline void GbxECU_TrqPrt_inl(void) __attribute__ ((always_inline));
#endif
static inline void GbxECU_TSCIntv_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_TSCLead_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_TIIIntv_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_TIILead_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_TrqAdv_inl(void) __attribute__ ((always_inline));
static inline void GbxECU_ASTIntv_inl(void) __attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _GBXECU_INTV_PRIV_H */
