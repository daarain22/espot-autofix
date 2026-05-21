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
#include "etc_msg.h"
#include "etc_inf.h"
#include "etc_priv.h"

/**
 ***************************************************************************************************
 * Etc_Co_Proc - Coordination process
 *
 * Coordination process for the modul. This process has several tasks. It monitors the time between
 * two tester requests (start, stop...). If the time has reached "Etc_MaxReqTO_C" the active tests
 * will be disabled.
 * Another task is to coordinate the communication between asynchronous requests from the diagnostic
 * tester and the synchronous component test processes. In Etc_Co_Proc the release for the processes
 * is given. This follows that the component processes first are executed if this release is given
 * through the Engine test coordinator.
 *
 * \param           void
 * \return          void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
void Etc_Co_Proc(void)
{
    __PRAGMA_USE__etc__10ms__RAM__s32__START
    static      SrvB_SWTmrS16 Etc_tiTstrReqTmr;     /* Timer variable                             */
    __PRAGMA_USE__etc__10ms__RAM__s32__END

    Etc_TstId_t TstId;                              /* Temporary variable for test ID             */
    uint8       i;                                  /* Loop variable                              */


    /* Check whether the timer must be reset                                                      */
    if (Etc_ResetTimer_b != FALSE)
    {
        /* Reset timer and start by copying the content of the regarding reference timer */
        SrvB_StartSWTmrS16(&Etc_tiTstrReqTmr);
        Etc_ResetTimer_b = FALSE;
    }


    /* Check whether the timer is active and the timeout is reached */
    /* MISRA RULE 33 VIOLATION: if the first condition returns FALSE, it doesn't matter whether */
    /* the second condition is fullfilled " */
    if ((Etc_MaxReqTO_C != 0) &&(!SrvB_TestSWTmrS16(&Etc_tiTstrReqTmr))
            && (SrvB_DiffSWTmrS16(&Etc_tiTstrReqTmr) > Etc_MaxReqTO_C))
    {
        /* dynamical test (ID is 0) is running and will be stopped, further tests don't           */
        /* must be checked                                                                        */
        if (Etc_TstCurRun_a[0] != 0)
        {
            TstId.id = 0;
            if(ETC_TST_STOP_OK_U8 == Etc_TstStop(&TstId))
            {
                /*Do nothing , to remove warning*/;
            }
            else
            {
                /*Do nothing , to remove warning*/;
            }
            #if(DIABAS_ETCINTSTATE_SC != 0)
            Etc_ReqTstStat_a[TstId.id] = ETC_TST_ST_STOP_ETCTO_U8;
            #endif
        }
        else
        {
            /* Time out - stop all tests that are currently running                               */
            for (i = 1; i <= Etc_NumTst_u8; i++)
            {
                if(Etc_TstCurRun_a[i] != 0)
                {
                    TstId.id = i;
                    if(ETC_TST_STOP_OK_U8 == Etc_TstStop(&TstId))
                    {
                        /*Do nothing , to remove warning*/;
                    }
                    else
                    {
                        /*Do nothing , to remove warning*/;
                    }
                    #if(DIABAS_ETCINTSTATE_SC != 0)
                    Etc_ReqTstStat_a[TstId.id] = ETC_TST_ST_STOP_ETCTO_U8;
                    #endif
                }
            }
        }
    }

    /* Check if any tests are requested to start                                                   */
    if(Etc_ReqTstNum_u8 > 0)
    {
        /* Set all requested tests to active through introducing the test number                   */
        for (i = 1; i <= Etc_NumTst_u8 ; i++)
        {
            /* Check if the test ID is requested at all                                            */
            if(Etc_ReqTstId_a[i] > 0)
            {
                /* Countdown of the delay time for each test                                       */
                Etc_ReqTstId_a[i]--;

                /* Test was requested, now check if the delaytime has run out                      */
                if(Etc_ReqTstId_a[i] == 0)
                {
                    /* Delay time for this test has run out, set the test state to running         */
                    Etc_TstCurRun_a[i] = TRUE;

                    /* Increment the number of currenty running tests                              */
                    Etc_NumCurRun_u8++;

                    /* Now decrement the number of requested                                       */
                    Etc_ReqTstNum_u8--;
                }
            }
        }
    }
    /*
        Copy the number of running tests to the public message.
        This is done right here, as etc_tststop changes Etc_NumCurRun_u also
    */
    Etc_ctCurRunTst = Etc_NumCurRun_u8;

}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
