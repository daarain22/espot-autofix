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


#ifndef _SRVX_CONF_H
#define _SRVX_CONF_H


/**
 ***********************************************************************************************************************
 * \moduledescription
 *                          Configuration part of the extended service library.
 *
 * \scope                   CONF
 ***********************************************************************************************************************
*/

/* Macro for code location */
/* Do not change these macros */

#define SRVX_LOCATION_CACHED            1
#define SRVX_LOCATION_INLINE            2
#define SRVX_LOCATION_SPRAM             3

/*
 ***********************************************************************************************************************
 * Users Configuration
 ***********************************************************************************************************************
 */

/**
    The below switches are used only for FIR filter function(SrvX_FirFilterCalc_S16) and 
    no other service is affected by these switches.
    SRVX_MPCZ425_ASM_ENABLE: definition of MPC controller assembler code specific to core e425n3
    Values:     0  -  MPC assembler code is disabled 
                1  -  MPC assembler code is enabled
*/
#define SRVX_MPCZ425_ENABLE   0

/* definition of location of selected services                                                    */
/* values:     SRVX_LOCATION_CACHED  -  this service can only be called                           */
/*                                 and is located to the cached segment (0x8*)                    */
/*             SRVX_LOCATION_INLINE  -  this service will be inlined (and                         */
/*                                 there is no possibility for calling)                           */
/*             SRVX_LOCATION_SPRAM   -  this service can only be called                           */
/*                                 and is located to the SPRAM segment (0xD4)                     */


/**************************************************************************************************/
/* New DGS-SRV services                                                                           */
/**************************************************************************************************/

/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVX_LOCATION_CACHED or SRVX_LOCATION_INLINE or SRVX_LOCATION_SPRAM                            */
/**************************************************************************************************/
#define SRVX_IPOCURVEGROUP_S32_LOCATION         SRVX_LOCATION_CACHED

#define SRVX_IPOMAPGROUP_S32_LOCATION           SRVX_LOCATION_CACHED

#define SRVX_IPOCURVEGROUPS8_S16_LOCATION       SRVX_LOCATION_INLINE
#define SRVX_IPOMAPGROUPS8_S16_LOCATION         SRVX_LOCATION_INLINE
#define SRVX_IPOMAP_U16S16S8_S16_LOCATION       SRVX_LOCATION_CACHED

/* Controller: Auxiliary Functions */
#define SRVX_CALCTEQ_S32_LOCATION               SRVX_LOCATION_CACHED

/* Extended services */
#define SRVX_DEBOUNCEBOOLEANINIT_LOCATION       SRVX_LOCATION_INLINE
#define SRVX_DEBOUNCEBOOLEANSETPARAM_LOCATION   SRVX_LOCATION_INLINE
#define SRVX_DEBOUNCEBOOLEAN_B_LOCATION         SRVX_LOCATION_CACHED
#define SRVX_TRNONDLYBOOLEAN_B_LOCATION         SRVX_LOCATION_CACHED
#define SRVX_TRNONDLYBOOLEANINIT_LOCATION       SRVX_LOCATION_INLINE
#define SRVX_TRNOFFDLYBOOLEAN_B_LOCATION        SRVX_LOCATION_CACHED
#define SRVX_TRNOFFDLYBOOLEANINIT_LOCATION      SRVX_LOCATION_INLINE

/* Filter services */
#define SRVX_FILTERCALCK_U16_LOCATION           SRVX_LOCATION_CACHED
#define SRVX_FILTERCALCKAPP_U16_LOCATION        SRVX_LOCATION_CACHED

#define SRVX_LPFILTERSCALC_LOCATION             SRVX_LOCATION_CACHED
#define SRVX_LPFILTERSOUT_S16_LOCATION          SRVX_LOCATION_INLINE
#define SRVX_LPFILTERSOUT_S8_LOCATION           SRVX_LOCATION_INLINE
#define SRVX_LPFILTERSSETSTATE_LOCATION         SRVX_LOCATION_INLINE

#define SRVX_LPFILTERUCALC_LOCATION             SRVX_LOCATION_CACHED
#define SRVX_LPFILTERUOUT_U16_LOCATION          SRVX_LOCATION_INLINE
#define SRVX_LPFILTERUOUT_U8_LOCATION           SRVX_LOCATION_INLINE
#define SRVX_LPFILTERUSETSTATE_LOCATION         SRVX_LOCATION_INLINE

#define SRVX_HPFILTERSCALC_LOCATION             SRVX_LOCATION_CACHED
#define SRVX_HPFILTERSOUT_S16_LOCATION          SRVX_LOCATION_INLINE
#define SRVX_HPFILTERSOUT_S8_LOCATION           SRVX_LOCATION_INLINE
#define SRVX_HPFILTERSSETSTATE_LOCATION         SRVX_LOCATION_INLINE

#define SRVX_HPFILTERUCALC_LOCATION             SRVX_LOCATION_CACHED
#define SRVX_HPFILTERUOUT_U16_LOCATION          SRVX_LOCATION_INLINE
#define SRVX_HPFILTERUOUT_U8_LOCATION           SRVX_LOCATION_INLINE
#define SRVX_HPFILTERUSETSTATE_LOCATION         SRVX_LOCATION_INLINE

#define SRVX_FIRFILTERCALC_S16_LOCATION         SRVX_LOCATION_CACHED
#define SRVX_IIRFILTERCALC_S16_LOCATION         SRVX_LOCATION_CACHED

/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVX_LOCATION_CACHED or SRVX_LOCATION_SPRAM                                                    */
/**************************************************************************************************/
#define SRVX_SEARCHDISTR_S16_S32_LOCATION       SRVX_LOCATION_CACHED

#define SRVX_IPOCURVE_S16_S32_LOCATION          SRVX_LOCATION_CACHED

#define SRVX_IPOMAP_S16S16_S32_LOCATION         SRVX_LOCATION_CACHED

/**************************************************************************************************/
/* New services (adapter)                                                                         */
/**************************************************************************************************/

#define SRVX_ADAPTER_LOCATION                   SRVX_LOCATION_CACHED

/**************************************************************************************************/
/* Following services can be set to:                                                              */
/* SRVX_LOCATION_CACHED or SRVX_LOCATION_SPRAM                                                    */
/**************************************************************************************************/
#define SRVX_DEADTIME_LOCATION                  SRVX_LOCATION_SPRAM
#define SRVX_DEBOUNCE_LOCATION                  SRVX_LOCATION_SPRAM
#define SRVX_DT1S16_LOCATION                    SRVX_LOCATION_CACHED
#define SRVX_DT1CTRLS16_LOCATION                SRVX_LOCATION_CACHED
#define SRVX_DT1WINS16_LOCATION                 SRVX_LOCATION_CACHED
#define SRVX_EXP_LOCATION                       SRVX_LOCATION_CACHED
#define SRVX_INTU8_LOCATION                     SRVX_LOCATION_SPRAM
#define SRVX_INTS16_LOCATION                    SRVX_LOCATION_SPRAM
#define SRVX_INTLIMU8_LOCATION                  SRVX_LOCATION_SPRAM
#define SRVX_INTLIMS16_LOCATION                 SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVES16_LOCATION               SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVES16U8_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVES16S8_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVEU8_LOCATION                SRVX_LOCATION_SPRAM
#define SRVX_IPOGROUPCURVES16_LOCATION          SRVX_LOCATION_SPRAM
#define SRVX_IPOGROUPCURVEU8_LOCATION           SRVX_LOCATION_SPRAM
#define SRVX_IPOGROUPMAPU8_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_IPOGROUPMAPS8_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_IPOGROUPMAPS16_LOCATION            SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPS16U8_LOCATION               SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPS16S16U8_LOCATION            SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPS16S16S8_LOCATION            SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPS16S16_LOCATION              SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPU8S16_LOCATION               SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPU8U8_LOCATION                SRVX_LOCATION_SPRAM
#define SRVX_IWINS16_LOCATION                   SRVX_LOCATION_CACHED
#define SRVX_PIWINS16_LOCATION                  SRVX_LOCATION_CACHED
#define SRVX_PT1S16_LOCATION                    SRVX_LOCATION_CACHED
#define SRVX_PT1U8_LOCATION                     SRVX_LOCATION_CACHED
#define SRVX_PWINS16_LOCATION                   SRVX_LOCATION_CACHED
#define SRVX_RAMP_LOCATION                      SRVX_LOCATION_CACHED
#define SRVX_RAMPSWITCH_LOCATION                SRVX_LOCATION_CACHED

#define SRVX_DYNIPOCURVES16_LOCATION            SRVX_LOCATION_SPRAM
#define SRVX_DYNIPOMAPS16_LOCATION              SRVX_LOCATION_SPRAM
#define SRVX_DYNIPOMAPS16EXTD_LOCATION          SRVX_LOCATION_SPRAM
#define SRVX_IPOMAPS16S16S8EXTD_LOCATION        SRVX_LOCATION_SPRAM

#define SRVX_IPODELTAFACTORU8_POINTS_LOCATION   SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVES8_LOCATION                SRVX_LOCATION_SPRAM
#define SRVX_IPOCURVEU16_LOCATION               SRVX_LOCATION_SPRAM
#define SRVX_NOIPOCURVES16_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_NOIPOCURVES8_LOCATION              SRVX_LOCATION_SPRAM
#define SRVX_NOIPOCURVEU16_LOCATION             SRVX_LOCATION_SPRAM
#define SRVX_NOIPOCURVEU8_LOCATION              SRVX_LOCATION_SPRAM

#define SRVX_SST_S16_LOCATION                   SRVX_LOCATION_CACHED
#define SRVX_SST_U16_LOCATION                   SRVX_LOCATION_CACHED
#define GKF_IPOL_U16_LOCATION                   SRVX_LOCATION_CACHED
#define KF_IPOL_S16U16U16_LOCATION              SRVX_LOCATION_CACHED

/* _SRVX_CONF_H */
#endif
