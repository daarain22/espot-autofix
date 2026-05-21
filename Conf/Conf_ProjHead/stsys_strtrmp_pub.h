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
 
 
 

#ifndef _STSYS_STRTRMP_PUB_H                                  /* protect multiple includes        */
#define _STSYS_STRTRMP_PUB_H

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

/* state machine calculate starting torque, message StSys_stRmpMon */

enum
{
  STSYS_RAMP_DELAY,                     /* state starting torque - delay until eng temp valid */
  STSYS_RAMP_TEMP,                      /* state starting torque - choose temp parameter set */
  STSYS_RAMP_STRTLCK,                   /* state starting torque - start locking time */
  STSYS_RAMP_LCK,                       /* state starting torque - run locking time */
  STSYS_RAMP_CALC,                      /* state starting torque - calculate torque ramp */
  STSYS_RAMP_NUMSTATES                  /* number of states */
};



/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__stsys__LowSpeed__START

void StSys_StrtRmp_Proc_Ini(void);

__PRAGMA_USE__CODE__stsys__LowSpeed__END

__PRAGMA_USE__CODE__stsys__NormalSpeed__START

void StSys_StrtRmp_Proc(void);

__PRAGMA_USE__CODE__stsys__NormalSpeed__END

#endif                                                  /* _STSYS_STRTRMP_PUB_H                   */
