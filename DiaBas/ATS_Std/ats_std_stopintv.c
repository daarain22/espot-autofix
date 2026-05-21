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


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "ats_inf.h"
#include "ats_priv.h"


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



/**
 ***************************************************************************************************
 * ATS_Stopintv - The function stops all the active interventions of the particular element
                    It makes the test status of the element as ATS_ST_INACT_DEM

                       
 * \param   uint8     numActrID     - ID of the element. Used to access test-specific array values.
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ATS_Stopintv (uint8 numActrID)
{
    if (numActrID <= ATS_Max_Tst_Num)
	{
    	ATS_TstStatus[numActrID] = ATS_ST_INACT_DEM;              /* make test status as inactive */
		ATS_TstStatus_mp = ATS_TstStatus[numActrID];
		#if ATS_SPCTMR_SUPPORT > 0
		if(numActrID < ATS_borderSensorGen)                                  /* if Specific timer */
		{
		    SrvB_StopSWTmrS32(&ATS_SpcTmr[numActrID]);                              /* Stop timer */
		}
		#endif
	}
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
