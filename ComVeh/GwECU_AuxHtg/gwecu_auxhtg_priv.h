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

#ifndef _GWECU_AUXHTG_PRIV_H
#define _GWECU_AUXHTG_PRIV_H

/**
 ***************************************************************************************************
 * \compdesc
 *                      E D C / M E D - Private header file for atomic component GwECU_AuxHtg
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
/* Auxiliary heating status info to ASW for GW1 frame  */
static inline void   GWECU_AuxHtg_AuxHtgSt_GW1_inl(void) __attribute__ ((always_inline));
/* Auxiliary heating status info to ASW for AC1 frame  */
static inline void   GWECU_AuxHtg_AuxHtgSt_AC1_inl(void) __attribute__ ((always_inline));
/* Auxiliary heating status info to ASW for STH01 frame  */
static inline void   GWECU_AuxHtg_AuxHtgSt_STH01_inl(void) __attribute__ ((always_inline));
/* State of fuel pump request send to ASW */
static inline void   GWECU_AuxHtg_FlPmpReq_ESCU_inl(void) __attribute__ ((always_inline));
/* State of fuel pump request send to ASW  */
static inline void   GWECU_AuxHtg_FlPmpReq_inl(DSM_FIdType, DSM_FIdType) __attribute__ ((always_inline));
/* Water Pump Request status info to ASW for GW1 Frame */
static inline void   GWECU_AuxHtg_WtPmpReq_GW1_inl(void) __attribute__ ((always_inline));

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */


#endif /* _GWECU_AUXHTG_PRIV_H */
