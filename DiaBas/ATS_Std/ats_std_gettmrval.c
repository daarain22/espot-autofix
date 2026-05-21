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
 * ATS_Gettmrval - The function gives the timer value of the element in milliseconds


 * \param   uint8     numActrID     - ID of the actuator.
 * \retval  sint32    timervalue of the actuator
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
sint32 ATS_Gettmrval (uint8 numActrID)
{
    sint32 retval=NULL;
    if (numActrID <= ATS_Max_Tst_Num)
	{
		#if ATS_SPCTMR_SUPPORT > 0
		if (numActrID < ATS_borderSensorGen)                       /* element with Specific timer */
		{
		    if ((SrvB_TestSWTmrS32(&ATS_SpcTmr[numActrID])) != FALSE )     /* timer isn't running */
		    {
				retval = ATS_NO_TSTACTIVE;                                  /* test is not active */
		    }
		    else
		    {
			    retval=(uint16)SrvB_DiffSWTmrS32(&ATS_SpcTmr[numActrID]);
		    }
		}
		else                                                        /* Element with Generic timer */
		{
		#endif		
            if ((SrvB_TestSWTmrS16(&ATS_tiTstrReqTmr)) != FALSE )      /* timer isn't started yet */
            {   
				retval = ATS_NO_TSTACTIVE;                                  /* test is not active */
            }
            else
            {
		    retval=(uint16)SrvB_DiffSWTmrS16(&ATS_tiTstrReqTmr);
            }
		#if ATS_SPCTMR_SUPPORT > 0	
		}
		#endif
	}
    return retval;
}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
