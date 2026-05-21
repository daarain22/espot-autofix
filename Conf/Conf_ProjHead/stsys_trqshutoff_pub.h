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

#ifndef _STSYS_TRQSHUTOFF_PUB_H                                  /* protect multiple includes     */
#define _STSYS_TRQSHUTOFF_PUB_H

/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * type defs and enums
 ***************************************************************************************************
 */
#define MXELEM_VBATAVRG 10
#define MNELEM_VBATAVRG 1

/*--- defines for Bit position -------------------------*/
#define STSYS_TRQSHUTOFFSIGOK_BP    0         /* torque shut off signal is OK */
#define STSYS_TRQSHUTOFFSIGDEF_BP   1         /* torque shut off signal is defektive */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__stsys__LowSpeed__START

void StSys_TrqShutOff_Proc_Ini(void);

__PRAGMA_USE__CODE__stsys__LowSpeed__END

__PRAGMA_USE__CODE__stsys__NormalSpeed__START

void StSys_TrqShutOff_Proc(void);

__PRAGMA_USE__CODE__stsys__NormalSpeed__END


#endif                                                  /* _STSYS_TRQSHUTOFF_PUB_H                */
