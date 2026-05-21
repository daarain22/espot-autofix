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

#ifndef _ENGECU_SRVINTRVEXTN_PRIV_H
#define _ENGECU_SRVINTRVEXTN_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component EngECU_EngFlx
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
__PRAGMA_USE__frm__10ms__constant__x32__START

 extern const sint32 Frm_0x01_cs32;
 extern const sint32 Frm_0x00_cs32;

__PRAGMA_USE__frm__10ms__constant__x32__END

/*
 ***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************
 */

/*Static Inline func. to check if ENGFLX frame is enabled           */
static inline bool   EngECU_EngflxWIV01_IsFrmEna_inl(void);
/* Static Inline func. to get soot index information                */
static inline uint8 EngECU_SrvIntrvExtn_SotIdx_inl(void);
/* Static Inline func. to get wear index information                */
static inline uint8  EngECU_SrvIntrvExtn_WearIdx_inl(void);
/* Static Inline func. to get oil level threshold info.             */
static inline sint16 EngECU_SrvIntrvExtn_OilLvl_inl(void);
/* Static Inline func. to get fuel consumption/cylinder             */
static inline uint16 EngECU_SrvIntrvExtn_NrmConsCyl_inl(void);
/* Static Inline func. to get factor oil load                       */
static inline uint16 EngECU_SrvIntrvExtn_WgtWearIdx_inl(void);
/* Static Inline func. to get factor sootload or turbo              */
static inline uint16 EngECU_SrvIntrvExtn_WgtSotTrb_inl(void);
/* Static Inline func. to get slope of filling curve                */
static inline uint16 EngECU_SrvIntrvExtn_SlpFilgCrv_inl(void);
/* Static Inline func. to get Index soot load                       */
static inline uint16 EngECU_SrvIntrvExtn_SotEquiv_inl(void);
/* Static Inline func. to get Index oil load                        */
static inline uint16 EngECU_SrvIntrvExtn_WearCons_inl(void);
/* Static Inline func. to get Short Time Mean Value                 */
static inline uint8 EngECU_SrvIntrvExtn_ShrtTAvrg_inl(void);
/* Static Inline func. to get Oil Level Counter                     */
static inline uint8 EngECU_SrvIntrvExtn_OilLvlCnt_inl(void);
/* Static Inline func. to get TOS Sensor warning information        */
static inline void EngECU_SrvIntrvExtn_TOSSensWrn_inl(void);
/* Static Inline func. to get Number of oil level mean value        */
static inline uint16 EngECU_SrvIntrvExtn_AvrgOilLvl_inl(void);
/* Static Inline func. to get Oil level maximum offset              */
static inline sint16 EngECU_SrvIntrvExtn_OilOfsMax_inl(void);
/* Static Inline func. to get Oil overflow threshold hysteresis     */
static inline sint16 EngECU_SrvIntrvExtn_OvrFlwHys_inl(void);
/* Static Inline func. to get Oil Warning Threshold Offset          */
static inline sint16 EngECU_SrvIntrvExtn_ThresOfs_inl(void);
/* Static Inline func. to get Oil Warning Threshold Tolerance       */
static inline sint16 EngECU_SrvIntrvExtn_ThresTolc_inl(void);
/* Static Inline func. to get Interval Wmin                         */
static inline uint8 EngECU_SrvIntrvExtn_lIntrvMin_inl(void);
/* Static Inline func. to get Overflow detection active             */
static inline bool EngECU_SrvIntrvExtn_OvrFlwDet_inl(void);
/* Static Inline func. to get Interval Wmax                         */
static inline uint8 EngECU_SrvIntrvExtn_lIntrvMax_inl(void);
/* Static Inline func. to get Threshold for maximum oil level       */
static inline sint16 EngECU_SrvIntrvExtn_OilLvlMax_inl(void);
/* Static Inline func. to get Number of Averaging                   */
static inline uint8 EngECU_SrvIntrvExtn_LvlDiff_inl(void);
/* Static Inline func. to get Minimum Time Interval before Service  */
static inline uint8 EngECU_SrvIntrvExtn_tiIntrvMin_inl(void);
/* Static Inline func. to get Maximum Time Interval before Service  */
static inline uint8 EngECU_SrvIntrvExtn_tiIntrvMax_inl(void);
/* Static Inline func. to get Averaged Distance                     */
static inline uint8 EngECU_SrvIntrvExtn_EvalMin_inl(void);

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#endif /* _ENGECU_SRVINTRVEXTN_PRIV_H */
