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
 * ComBrkn_ATS_TestStop - Interface that stops all active interventions based on the whether
 * the intervention is configured to stop on a communication break between the tester and ECU

 *
 * The function sets the status of all active torque relavant interventions  to Inactive when there
 * is a Communication break between the tester and ECU  (ATS_ST_INACT_COMBRKN)
 * \param       void
 * \retval      void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__ats__NormalSpeed__START
void ComBrkn_ATS_TestStop (void)
{
    uint8  LoopIndex;                       /* index to loop the  ATS elements  */
    uint8  indexVal;                        /* index number of the ATS_TstComBrkn_a array          */
    uint8  bitPos;                          /* Bit position of the array		        */

    if(ATS_Max_Tst_Num != 0)				/* Check if any ATS element is  there or not */
    {
        for(LoopIndex = 1; LoopIndex < (ATS_Max_Tst_Num + 1); LoopIndex++)
        {
            if( ATS_TstStatus[LoopIndex] == ATS_ST_ACT )
            {
                /* To get the index value of the array */

                  indexVal = SrvB_Div_U32U32_U8((LoopIndex - 1),8);

                /* To get the bit position in the  array */

                  bitPos = SrvB_Mod_U32U32_U8((LoopIndex - 1),8);

                  if (( SrvB_GetBitU8_B(ATS_TstComBrkn_a[indexVal],bitPos) ) ==  ATS_COMBRKN_TEST_STOP )
                  {
					/* Make test status as inactive due to Communication break between the tester and ECU */
                      ATS_TstStatus[LoopIndex]  = ATS_ST_INACT_COMBRKN;  
                      ATS_TstStatus_mp = ATS_TstStatus[LoopIndex];
                  }
                  else
                  {
                      /* Test is non torque increasing , do not stop the test */
                  }
            }
			else
			{
				/* Test in not Active */
			}
        }
    }
    else
    {
       /* No ATS elements configured */
    }


}
__PRAGMA_USE__CODE__ats__NormalSpeed__END
