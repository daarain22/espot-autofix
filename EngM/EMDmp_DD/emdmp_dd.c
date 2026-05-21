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
 

#define __EMDMP_DD_C

/**************************************************************************************************/
/*                                                                                                */
/* FUNCTIONAL DESCRIPTION: This is the device driver functionality for                            */
/*                         engine mount damper control actuator for EDC17                         */
/*                                                                                                */
/**************************************************************************************************/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
/* global types */
#include "common.h"

/* module interface */
#include "emdmp_dd_inf.h"              /* EMDmp interface header                                  */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**************************************************************************************************/
/* Process Name     : EMDmp_DD_Proc_Ini()                                                         */
/* Process description : This process performs the following actions                              */
/*                       - Initialisation of output duty cycle to the actuator                    */
/*                       - Initialisation of variables for variant                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/**************************************************************************************************/
__PRAGMA_USE__CODE__engdev__LowSpeed__START
void EMDmp_DD_Proc_Ini(void)
{
    EMDmp_DDInit_DigOut();     /* Initialise output status     */

}                              /* Initialization completed     */
__PRAGMA_USE__CODE__engdev__LowSpeed__END

/**************************************************************************************************/
/* Process Name     : EMDmp_DD_Proc_ReIni()                                                         */
/* Process description : This process performs the following actions                              */
/*                       - Reinitialisation of output duty cycle to the actuator                    */
/*                       - Reinitialisation of variables for variant                                */
/* Input parameters    : Name                 Description                                         */
/*                                                                                                */
/*                                                                                                */
/* Return value        : Name                 Description                                         */
/*                                                                                                */
/**************************************************************************************************/
#if (POSTDRV_SOFTRST_SY == 0)
__PRAGMA_USE__CODE__engdev__LowSpeed__START
void EMDmp_DD_Proc_ReIni(void)
{
    EMDmp_DDInit_DigOut();     /* Initialise output status     */

}                              /* Initialization completed     */
__PRAGMA_USE__CODE__engdev__LowSpeed__END
#endif

/**************************************************************************************************/
/* Process Name     : EMDmp_DD_Proc()                                                             */
/* Process description : This process performs the following actions                              */
/*                       -- Obtaining control value                                               */
/*                       -- Conversion from control value to status/dutycycle                     */
/*                       -- Error handling of powerstages                                         */
/*                       -- Battery correction (PWM only)                                         */
/*                       -- Duty cycle limitation (PWM only)                                      */
/*                       -- Signal quality evaluation (PWM only)                                  */
/*                                                                                                */
/* Input parameters    : Name                        Description                                  */
/*                       DevLib_stPwrStgEnaCond      Engine and battery  conditions               */
/*                       BattU_facCor                Battery correction factor                    */
/*                       EMDmp_r[%]                  Actuator setpoint value                      */
/*                                                                                                */
/* Return value        : Name                        Description                                  */
/*                                                                                                */
/*                       EMDmp_rPs[%]                Duty cycle to the actuator after limitation  */
/*                                                   and error handling (PWM)                     */
/*                       EMDmp_stPs[%]               Status output to powerstage (DIGITAL)        */
/**************************************************************************************************/
__PRAGMA_USE__CODE__engdev__LowSpeed__START
void EMDmp_DD_Proc(void)
{
    EMDmp_DDSet_DigOut();

}         /* process end */
__PRAGMA_USE__CODE__engdev__LowSpeed__END
