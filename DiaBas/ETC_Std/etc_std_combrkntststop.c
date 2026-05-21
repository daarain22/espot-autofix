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
 *
 *************************************************************************
 </RBHead>*/

/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"


__PRAGMA_USE__etc__10ms__RAM__x8__START
bool    Etc_stComBrknTst_b;           /* status for ComBrknTst                                   */
__PRAGMA_USE__etc__10ms__RAM__x8__END



/**
 **************************************************************************************************
 * ComBrkn_ETC_Tststop - callback function for broken communication
 * This callback function was implemented with the intention of stopping all the engine test which
 * are torque increasing
 *
 * This callback function will be called by Diag_CommunicationBroken() (ComPtc\diagAppl\diagappl.c)
 * on broken communication.
 *
 * The call backfunction will stop all the running engine test depending on the configuration
 * If no configuration is available ,by default all test will be stopped.
 *
 * The array Etc_TstComBrkn_a will be used to decide if the engine test has to stopped or not.
 *
 * The call backfunction works as described below
 * - The call back function will loop over all the currently running and currently requested tests
 * - all currently requested test will be stopped
 * - and whenever the call back function finds a engine test running it acess the array
 *   Etc_TstComBrkn_a[] to decide if the currently running test has to be stopped or not
 *
 * The possible values inside the array Etc_TstComBrkn_a[] are 0 , 1 and 2 these values are
 * obtained from the configuration
 *
 * - 0 implies Test acts torque increasing and must be stopped on Communication Broken
 * - 1 Test acts not torque increasing and must be stopped on Communication Broken
 * - 2 Test acts not torque increasing and must not be stopped on Communication Broken
 * - by default if no configuration is available value 1 will be taken
 *
 * \param           void
 * \return          void
 **************************************************************************************************
 */

__PRAGMA_USE__CODE__etc__NormalSpeed__START
void ETC_ComBrkn_Tststop (void)
{

    Etc_TstId_t TstId;
    uint8       i;
    uint8       numTst;

    /** intialise the variables                                                                  */

    /** number of ETC tests = numTst + 1 dynamic test                                            */
    numTst = Etc_NumTst_u8+1;


    /**Loop over all the engine tests                                                            */
    /** Check if the test is currently running or requested                                      */
    for(i = 0;i < numTst ; i++)
    {
        TstId.id = i;
        if( (Etc_TstCurRun_a[TstId.id] != FALSE) || (Etc_ReqTstId_a[TstId.id] != 0) )
        {

                /** Check if the test has to be stopped on broken communication                  */
                if((ETC_TST_TRQ_INCRSNG == Etc_TstComBrkn_a[TstId.id]) ||
                     (ETC_TST_NON_TRQ_INCRSNG == Etc_TstComBrkn_a[TstId.id]))
                {


                    Etc_stComBrknTst_b = TRUE;
                    if(ETC_TST_STOP_OK_U8 == Etc_TstStop(&TstId))
                    {
                        /*Do nothing , to remove warning*/;
                    }
                    else
                    {
                        /*Do nothing , to remove warning*/;
                    }


                }
                else
                {
                   Etc_stComBrknTst_b = FALSE;
                 /* This means Etc_TstComBrkn_a[i] = 2,means engine test need not be stopped     */
                 /* No action acquired                                                           */

                }

        }
        else
        {

            /*The test is neither running nor requested so nothing to be done                    */

        }



    }

    Etc_stComBrknTst_b = FALSE;

    return;
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
