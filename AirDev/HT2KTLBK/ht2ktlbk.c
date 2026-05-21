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

#define     HT2KTLBK_ModId                /* module identifier */

/************************************************************************/
/* Include Headerfiles                                                  */
/************************************************************************/
#include   PROJECT_H       /* project specific header file              */
                           /*  (defined in MAK- or PSB-file)            */
#include    <dio.h>

#include    <ht2ktlbk_msg.h> 

/************************************************************************/
#include   <ht2ktlbk.d>    /* DAMOS definitions and declarations:       */
                           /*  - definitions of local RAMs, exported    */
                           /*    RAMs and Application Parameters        */
                           /*  - declarations of imported RAMs and      */
                           /*    Application Parameters                 */
/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
#ifndef SY_LBK
  #error >>>> SY_LBK undefined!
#elif (SY_LBK != 1) && (SY_LBK != 2)
  #error >>>>   SY_LBK value only ( 1 or 2 ) !
#endif

#if ((SY_LBK == 1) || (SY_LBK == 2))
#include 	"syc.h"
#endif

#if ((SY_LBK == 1) || (SY_LBK == 2))

void ht2ktlbk_Proc_20ms(void);

#endif  /* SY_LBK = 1 or SY_LBK = 2 */


/*{system_constant_check...}*/
/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/
/* Define-Constants                                                     */
/************************************************************************/

/*{constant_definition...}*/
/************************************************************************/
/* Macros Local To This Module                                          */
/************************************************************************/
/*{macro_definition...}*/
/************************************************************************/
/*                 Definitions for statemachine                         */
/************************************************************************/
/*{statemachine}*/

/************************************************************************/
/*                Process Definitions                                   */
/************************************************************************/

#if ((SY_LBK == 1) || (SY_LBK == 2))
/************************************************************************/
/* process: Proc_20ms                                                       */
/* purpose:                                                             */
/************************************************************************/
#define START_SECTION_Task_r20ms
#include "pragma.h"
void ht2ktlbk_Proc_20ms(void)
{
    if (SyC_stSub == SYC_DRIVE)
	{
		Dio_Set(P_LBK, GET_B_lbk_msg);
	}
	else if (SyC_stSub == SYC_POSTDRIVE)
	{
		Dio_Set(P_LBK, FALSE);
	}
	else
	{
		return;
	}
}
#define STOP_SECTION_Task_r20ms
#include "pragma.h"

/*{processes...}*/
/************************************************************************/

#endif  /* SY_LBK = 1 or SY_LBK = 2 */
/***** end of file ******************************************************/
