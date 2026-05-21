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
 * $History___: 
 * 
 * 
 * $ 
 * 
 ************************************************************************* 
 </RBHead>*/

#ifndef _DEVLIB_PWRSTGSTATE_PRIV_H
#define _DEVLIB_PWRSTGSTATE_PRIV_H           /* Prevent this header from further inclusions.    */

/*
 ***************************************************************************************************
 * Type defenitions for the structures.
 ***************************************************************************************************
 */
/* Structure for hysterisis check on battery voltage correction factor */
typedef struct
{
    sint16 facLowHysLo_C;            /* Lower limit for battery voltage correction factor below 1 */
    sint16 facLowHysHi_C;            /* Upper limit for battery voltage correction factor below 1 */
    sint16 facHighHysLo_C;           /* Lower limit for battery voltage correction factor above 1 */
    sint16 facHighHysHi_C;           /* Upper limit for battery voltage correction factor above 1 */
} DevLib_HysBattCorFac_t;

/* Hysterisis check limits for battery voltage check */
typedef struct
{
    sint16 BattLoHysLo_C;       /* lower threshold for the low battery voltage hysterisis check   */
    sint16 BattLoHysHi_C;       /* higher threshold for the low battery voltage hysterisis check  */
    sint16 BattHiHysLo_C;       /* lower  threshold for the high battery voltage hysterisis check */
    sint16 BattHiHysHi_C;       /* higher threshold for the high battery voltage hysterisis check */
} DevLib_BattHysPar_t;

#endif
