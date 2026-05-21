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

#ifndef _BRKECU_BRK_PRIV_H
#define _BRKECU_BRK_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component brkecu_brk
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
#define COM_STEPBDEM_ERR  0x03
#define COM_BRKCLSD       0x01

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */

static inline void BrkECU_Brk_BrkStCom_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_BrkBstPrs_inl(void) __attribute__ ((always_inline));
static        void BrkECU_Brk_BrkACC(uint8);
static        void BrkECU_Brk_BrkEmgcy(void);
static        void BrkECU_Brk_BrkSys(uint8);
static        void BrkECU_Brk_EPBActv(void);
static inline void BrkECU_Brk_BrkBstLP_inl (uint8 FrmBitIdx,
                                            DSM_FIdType FIdDefTmp,
                                            DSM_FIdType FIdDef) __attribute__ ((always_inline));
static inline void BrkECU_Brk_BrkBstLPSt_inl (uint8 FrmBitIdx,
                                              DSM_FIdType FIdDefTmp,
                                              DSM_FIdType FIdDef) __attribute__ ((always_inline));
static        void BrkECU_Brk_EPBClsd(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static inline void BrkECU_Brk_HDCActv_inl(uint8 FrmBitIdx,
                                          DSM_FIdType FIdDefTmp,
                                          DSM_FIdType FIdDef) __attribute__ ((always_inline));
static inline void BrkECU_Brk_HydAutoHld(uint8 FrmBitIdx,
                                         DSM_FIdType FIdDefTmp,
                                         DSM_FIdType FIdDef) __attribute__ ((always_inline));
static        void BrkECU_Brk_StrtStop(DSM_FIdType FIdDefTmp,
                                           DSM_FIdType FIdDef, uint8 FrmBitIdx);
static inline void BrkECU_Brk_bASPActv_inl(uint8 FrmBitIdx,
                                           DSM_FIdType FIdDefTmp,
                                           DSM_FIdType FIdDef) __attribute__ ((always_inline));
static inline void BrkECU_Brk_bAWV2Actv_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_bADSActv_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_HydHllHld_inl(void) __attribute__ ((always_inline));
static        void BrkECU_Brk_EPBMov(uint8 swtSigSrc);
static        void BrkECU_Brk_Halt(uint8 FrmBitIdx, DSM_FIdType FIdDefTmp, DSM_FIdType FIdDef);
static inline void BrkECU_Brk_bRevDrv_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_stHndBrk_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_HDCLmp_inl (void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_ESPIntvTrq_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_ESPDrvDem_inl(void) __attribute__ ((always_inline));
static inline void BrkECU_Brk_ESPOffrdMode_inl(void) __attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _BRKECU_BRK_PRIV_H */
