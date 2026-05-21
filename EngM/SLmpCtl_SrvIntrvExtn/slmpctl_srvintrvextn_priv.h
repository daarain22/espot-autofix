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

#ifndef _SLMPCTL_SRVINTRVEXTN_PRIV_H
#define _SLMPCTL_SRVINTRVEXTN_PRIV_H

/**
 ***************************************************************************************************
 *
 *      file:   slmpctl_srvintrvextn_priv.h
 *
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
 * Prototypes
 ***************************************************************************************************
 */

/* Protoypes only for according WIV version */

#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))
LOCAL_INLINE void  SLmpCtl_SrvIntrvExtn_SotEquiv_inl(void);
LOCAL_INLINE void  SLmpCtl_SrvIntrvExtn_EquivAvl_inl(void);
#endif

#if (((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL))&&(CMBTYP_SY == CMBTYP_DS))
LOCAL_INLINE void  SLmpCtl_SrvIntrvExtn_WearEquiv_inl(void);
#endif

/* Check additionally if the engine type is Gasoline */
#if ((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_WIV_V4 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)) && (CMBTYP_SY == CMBTYP_GS)
LOCAL_INLINE void  SLmpCtl_SrvIntrvExtn_ConsEquiv_inl(void);
#endif /* Engine Type endif */

#if ((OILLVL_INDCRCALC_SC == 0)&&((SLMPCTL_WIV_V3 == SLMPCTL_SWTWIV_SY) || (SLMPCTL_SWTWIV_SY == SLMPCTL_WIV_SEL)))
LOCAL_INLINE void  SLmpCtl_SrvIntrvExtn_ShrtTAvrg_inl(void);
#endif

#if(COMVERS_SC == COMVERS_MLBEVO)
/* Local Inline func. to get Interval Wmin                                                     */
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_lIntrvMin_inl(void);
/* Local Inline func. to get Interval Wmax                                                     */
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_lIntrvMax_inl(void);
/* Local Inline func. to get Minimum Time Interval before Service                              */
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_tiIntrvMin_inl(void);
/* Local Inline func. to get Maximum Time Interval before Service                              */
LOCAL_INLINE uint8 SLmpCtl_SrvIntrvExtn_tiIntrvMax_inl(void);
#endif

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

#endif /* _SLMPCTL_SRVINTRVEXTN_PUB_H */
