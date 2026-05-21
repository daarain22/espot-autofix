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
 * ATS_CallBackFunc_monitoring - Checks the callback function monitoring.
 * If the callback function configured returns TRUE, the test status will be set to inactive
 * ATS_SETINTV_INACT_MON
 *
 * \param   numActrID - ID of the actuator
 * \retval  void
 ***************************************************************************************************
 */
void ATS_CallBackFunc_monitoring(uint8 numActrID)
{
    if (ATS_CfgCbkArray_p[numActrID] != NULL)             /* callback function configured or not */
    {
        if (ATS_CfgCbkArray_p[numActrID](numActrID) != FALSE)               /* monitoring failed */
        {
#if ATS_RCCACT_SC > 0
            ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_CBK;              /* update test status */
#else
            ATS_TstStatus[numActrID] = ATS_SETINTV_INACT_MON;
#endif
            ATS_tmpTstStatus[numActrID] = FALSE;                         /* callback test status */

        }
        else                                                    /* callback monitoring succeeded */
        {
            ATS_tmpTstStatus[numActrID] = TRUE;                          /* callback test status */
			if(ATS_TstStatus[numActrID] != ATS_ST_ACT)                  /* test inactive already */
			{
				ATS_TstStatus[numActrID]  = ATS_ST_INACT;                  /* update test status */				
			}
			else                                                               /* test is active */
			{
				/* do nothing */
			}
        }
    }
    else                                                               /* no callback configured */
    {
        ATS_tmpTstStatus[numActrID] = TRUE;                              /* callback test status */
    }
}


