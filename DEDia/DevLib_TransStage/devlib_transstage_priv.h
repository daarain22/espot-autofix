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

#ifndef _DEVLIB_TRANSSTAGE_PRIV_H
#define _DEVLIB_TRANSSTAGE_PRIV_H

/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */
#define DEVLIB_FIRST_CALL_BP               0x00   /* first call of the function                   */

#define DEVLIB_RAMP_DIR_INFO_BITS_START    0x05   /* starting position of ramp direction info     */
#define DEVLIB_RAMP_DIR_INFO_LEN           0x02   /* length of ramp direction information         */

#define DEVLIB_RISING_RAMP                 0x01   /* ramp is rising                               */
#define DEVLIB_FALLING_RAMP                0x02   /* ramp is falling                              */

#endif
