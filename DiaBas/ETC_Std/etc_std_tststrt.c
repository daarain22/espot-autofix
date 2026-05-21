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
#include "etc_inf.h"
#include "etc_priv.h"
#include "srvb.h"

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__etc__10ms__RAM__x16__START
uint16  Etc_NumCurUsdResc_u16;      /* Currently used resources                                   */
__PRAGMA_USE__etc__10ms__RAM__x16__END

__PRAGMA_USE__etc__10ms__RAM__x8__START
uint8   Etc_ReqTstNum_u8;           /* Number of currently requested tests                        */
uint8   Etc_NumCurRun_u8;           /* Number of currently running tests                          */
__PRAGMA_USE__etc__10ms__RAM__x8__END

__PRAGMA_USE__etc__10ms__RAM__x32__START
uint8   *Etc_RetValBufPtr_pu8;      /* Pointer to last offset in the return value array           */
__PRAGMA_USE__etc__10ms__RAM__x32__END

__PRAGMA_USE__etc__10ms__RAM__x8__START
bool    Etc_ResetTimer_b;           /* Reset the timer because of a tester request                */
__PRAGMA_USE__etc__10ms__RAM__x8__END
/**
 ***************************************************************************************************
 * Start the engine test.
 *
 * With this function the application can give a request to start the through TstId_u8
 * specified test. For TstId_u8 it is only allowed to use the auto generated constants in
 * etc_auto_conf.h. The return value gives the application the information whether it was possible
 * to start the test. A test can not be started if a environment condition is not correct, not
 * enough resources available to execute the test or the test is locked because another test is
 * already active and the tests can not run in parallel (locking matrix is given through
 * configuration).
 * The following checks will be executed before the test will be started:
 *
 * - Test ID valid?
 * - Is the dynamical test running?
 * - NULL pointer passed as parameter argument?
 * - Test already running?
 * - Is another test running that is locked to the reqiured one?
 * - Has the test a start permission function and does it return a positive answer?
 * - Are enough resources available for handling the test results?
 *
 * \param           TstId                       Pointer to test id
 * \param           Par_pu8                     Pointer to the buffer with the function parameters
 * \return          uint16  stTstStrt_u16       Status of the start request
 * \retval          ETC_TST_STRT_OK             Request is for start test was successfull
 * \retval          ETC_TST_STRT_CNCL_ID_NS     ID is not supported
 * \retval          ETC_TST_STRT_CNCL_ENV       Environment conditions allow not to start the test
 * \retval          ETC_TST_STRT_CNCL_LCK       Requested test is locked through another active test
 * \retval          ETC_TST_STRT_CNCL_ACTV      Test is already active
 * \retval          ETC_TST_STRT_CNCL_NULLPTR   Given pointer was a NULL pointer
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint16 Etc_TstStrt(const Etc_TstId_t *TstId,uint8 *Par_pu8)
{
    uint16      stTstStrt_u16;              /* Status of the request (return value)               */
    uint8       idxId_u8;                   /* To the test "TstId_u8" correspondig array index    */
    uint8       numPar_u8;                  /* Number of parameter bytes for the test "TstId_u8"  */
    uint8       i;                          /* Loop variable                                      */

    /* Initialize to avoid compiler warning                                                       */
    idxId_u8 = 0;

    /* Give Etc_Co_Proc the command to reset the timer                                            */
    Etc_ResetTimer_b = TRUE;

    /* Initialize return value                                                                    */
    stTstStrt_u16 = ETC_ST_RET_INI_U8;

    /* First check is, if the requested test is the dynamical                                     */
    if(TstId->id != 0)
    {

        /* Check whether the requested test TstId_u8 is supported.                                */
        if( (Etc_NumTst_u8 < TstId->id) )
        {
            stTstStrt_u16 = ETC_TST_STRT_CNCL_ID_NS_U8;
        }
        /* Check whether the dynamical test is not running                                        */
        else if(Etc_TstCurRun_a[0] != FALSE)
        {
            stTstStrt_u16 = ETC_TST_STRT_CNCL_LCK_U8;
        }
        /*  Check whether a NULL pointer was given for the parameter and the test
             actually was configured for having them                                              */
        /* .only tests with use case LEGACY (ID <= Etc_NumTstLegacy_u8) could contain parameter */
        else if((TstId->id < Etc_NumTstLegacy_u8) && (NULL == Par_pu8) && (0 != Etc_TstDatTab_ca[TstId->id].numPar_u8))
        {
            stTstStrt_u16 = ETC_TST_STRT_CNCL_NULLPTR_U8;
        }
        else
        {
            /**************************************************************************************/
            /* Results of the checks so far:                                                      */
            /* - Requested test TstId_u8 is supported                                             */
            /* - Pointer is not a NULL pointer                                                    */
            /**************************************************************************************/
            /* Compute the to the test TstId_u8 corresponding array index (TstId_u8 - 1)          */
            idxId_u8 = TstId->id;

            /* Check if currently a test is active?                                               */
            if(Etc_NumCurRun_u8 != 0)
            {
                /* First check if the requested test itself is running already                    */
                if(Etc_TstCurRun_a[idxId_u8] != FALSE)
                {
                    /* Requested test is already active -> change return value                    */
                    stTstStrt_u16 = ETC_TST_STRT_CNCL_ACTV_U8;
                }

                if(stTstStrt_u16 == ETC_ST_RET_INI_U8)
                {
                    /* No error found so far - check for locking of currently running tests       */
                    i = 0;
                    while(i <= Etc_NumTst_u8)
                    {
                        if(Etc_TstCurRun_a[i] != FALSE)
                        {
                            /* Check locking for all tests that are running at the moment         */
                            if(Etc_TstGetLck(TstId->id, i) != FALSE)
                            {
                                /* A test is already ative that is locked for the new one         */
                                stTstStrt_u16 = ETC_TST_STRT_CNCL_LCK_U8;
                                /* Stop search                                                    */
                                i = Etc_NumTst_u8;
                            }
                        }
                        i++;
                    }
                }
            }
        }
        /******************************************************************************************/
        /* So far, everything was fine. We are now sure, that the requested test isn't running    */
        /* already and that no other running test is locked to the requested one                  */
        /* No call the start permission function of the engine test (if available) and finally    */
        /* check if enough ressources are present for starting the test                           */
        /******************************************************************************************/
        if(ETC_ST_RET_INI_U8 == stTstStrt_u16)
        {
            /* The previous checks resulted in no error, proceed with the next checks             */
            /* Before calling the component start function, check if it's available at all        */
            /* Tests with use case LEGACY could have a pointer to a start function, tests with use case Normal could */
            /* have pointer to a start message */
            if( (TstId->id < Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[idxId_u8].TstStrt_pfn != NULL) )
            {
                /* Get the number of parameter bytes for the test TstId_u8                        */
                numPar_u8 = Etc_TstDatTab_ca[idxId_u8].numPar_u8;

                /* Call the function <comp>_TstGetStrtPrms to get the start permission            */
                stTstStrt_u16 = Etc_TstDatTab_ca[idxId_u8].TstStrt_pfn( numPar_u8, Par_pu8);
            }
            /* index "-Etc_NumTstLegacy_u8" because tests with use case LEGACY get the first ids. */
            /* The following ids will be assigned */
            /* to tests with use case Normal but the data table for use case Normal starts with index 0*/
            else if( (TstId->id >= Etc_NumTstLegacy_u8)
                     && (Etc_TstDatNormalTab_ca[idxId_u8-Etc_NumTstLegacy_u8].TstStrtMsg_pu16 != NULL) )
            {
                /* Call the start message function to get the start permission            */
                stTstStrt_u16 = *Etc_TstDatNormalTab_ca[idxId_u8-Etc_NumTstLegacy_u8].TstStrtMsg_pu16;
            }
            else
            {
                /* A NULL pointer to the component start function was given                       */
                stTstStrt_u16 = ETC_TST_STRT_OK_U8;
            }

            /**************************************************************************************/
            /* Final check: Check if enough result resources are left and add the test ID to the  */
            /* result buffer control list, only execute this check if no other check failed so far*/
            /**************************************************************************************/
            if(ETC_TST_STRT_OK_U8 == stTstStrt_u16)
            {
                /* Try to add test to list                                                        */
                if(Etc_AddTst2Lst(TstId->id) == FALSE)
                {
                    /* Test could not be added to list - not enough resources                     */
                    stTstStrt_u16 = ETC_TST_STRT_CNCL_NORESS_U8;
                }
            }

            /**************************************************************************************/
            /* Allright, all checks have been executed, if the start permission is still          */
            /* ETC_TST_STRT_OK_U8, then the test ID will be added to the requested list and will  */
            /* then be started by Etc_CoProc in the next time slot                                */
            /**************************************************************************************/
            if(ETC_TST_STRT_OK_U8 == stTstStrt_u16)
            {
                /* Start test immediately (not in Etc_Co_Proc()), set the test state to running */
                /* only tests started by a dynamic test need to be started in Etc_Co_Proc().
                   A single test can/must be started on request immediately to avoid inconsistency
                   between Tester and engine test. */
                Etc_TstCurRun_a[TstId->id] = TRUE;
                /* Increment the number of currently running tests */
                Etc_NumCurRun_u8++;
            }
        }
    }
    else
    {
        /******************************************************************************************/
        /* Dynamical test...                                                                      */
        /******************************************************************************************/
        if( (Etc_NumCurRun_u8 != 0) || (Etc_TstCurRun_a[0] != FALSE) )
        {
            /* Another test or the dyn test is already running, stop proceeding                   */
            stTstStrt_u16 = ETC_TST_STRT_CNCL_LCK_U8;
        }
        else
        {
            if(Etc_DynTstRdy_b == FALSE)
            {
                /* Dynamical test isn't ready to start yet                                        */
                stTstStrt_u16 = ETC_TST_STRT_CNCL_DYN_PAR_U8;
            }
            else
            {
                /* No other test blocks the start of the dynamical test - go ahead                */
                /* Loop for all tests that are in the dyn test and try to start them              */
                i = 0;
                while(i < Etc_DynTstNumTst_u8)
                {
                    /* Get array index from test id                                               */
                    idxId_u8 = Etc_DynTstIds_a[i].id;

                    /* Before calling the component start function, check if it's available at all*/


                    if( (idxId_u8 < Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[idxId_u8].TstStrt_pfn != NULL) )
                    {
                        /* Call the function <comp>_TstGetStrtPrms to get the start permission    */
                        stTstStrt_u16 = Etc_TstDatTab_ca[idxId_u8].TstStrt_pfn(
                                            Etc_TstDatTab_ca[idxId_u8].numPar_u8,
                                            &Etc_ArgBuf_a[Etc_DynTstReqLst_a[idxId_u8].ArgOfs_u16]);

                        if (stTstStrt_u16 == ETC_TST_STRT_OK_U8)
                        {
                            /* The test should be started. The Communication between ETC and Comp
                               must be synchronized to avoid data inconsistency.                  */
                            /* Set the requested test ID                                          */
                            Etc_ReqTstId_a[idxId_u8] =
                                                 SrvB_Max_U16(1, Etc_DynTstReqLst_a[idxId_u8].DelT_u16);

                            Etc_ReqTstNum_u8++;
                        }
                        else
                        {
                            /* One test did return a negative response - stop starting all test   */
                            /* Stop the loop                                                      */
                            i = Etc_DynTstNumTst_u8;
                        }
                    }
                    /* index "-Etc_NumTstLegacy_u8" because tests with use case LEGACY get the first ids. The following ids will be assigned */
                    /* to tests with use case Normal but the data table for use case Normal starts with index 0*/
                    else if( (idxId_u8 >= Etc_NumTstLegacy_u8) && (Etc_TstDatNormalTab_ca[idxId_u8-Etc_NumTstLegacy_u8].TstStrtMsg_pu16 != NULL) )
                    {
                        /* Call the start message function to get the start permission            */
                        /* Use Case Normal has no arguments and no parameters              */
                        stTstStrt_u16 = *Etc_TstDatNormalTab_ca[idxId_u8-Etc_NumTstLegacy_u8].TstStrtMsg_pu16;

                        if (stTstStrt_u16 == ETC_TST_STRT_OK_U8)
                        {
                            /* The test should be started. The Communication between ETC and Comp */
                            /* must be synchronized to avoid data inconsistency.                  */
                            /* Set the requested test ID                                          */
                            Etc_ReqTstId_a[idxId_u8] =
                                                SrvB_Max_U16(1, Etc_DynTstReqLst_a[idxId_u8].DelT_u16);

                            Etc_ReqTstNum_u8++;
                        }
                        else
                        {
                            /* One test did return a negative response - stop starting all test   */
                            /* Stop the loop                                                      */
                            i = Etc_DynTstNumTst_u8;
                        }
                    }
                    else
                    {
                        /* A NULL pointer to the component start function was given               */
                        stTstStrt_u16 = ETC_TST_STRT_OK_U8;
                        /* The test should be started. The Communication between ETC and Comp must
                           be synchronized to avoid data incosistency.                            */
                        /* Set the requested test ID                                              */
                        Etc_ReqTstId_a[idxId_u8] = SrvB_Max_U16(1, Etc_DynTstReqLst_a[idxId_u8].DelT_u16);
                        Etc_ReqTstNum_u8++;
                    }

                    /* check whether enough resources are available to start dynamical test       */
                    if( Etc_AddTst2Lst(idxId_u8) == FALSE )
                    {
                        /* Set a negative answer                                                  */
                        stTstStrt_u16 = ETC_TST_STRT_CNCL_ENV_U8;
                        /* Stop above loop                                                        */
                        i = Etc_DynTstNumTst_u8;
                    }
                    i++;
                }

                /**********************************************************************************/
                /* Now, all checks are done. If they were positive, we set the dyn test active    */
                /**********************************************************************************/
                if (stTstStrt_u16 == ETC_TST_STRT_OK_U8)
                {
                    /* set flag dynamical test running                                            */
                    Etc_TstCurRun_a[0] = TRUE;
                }
                else
                {
                    /******************************************************************************/
                    /* At least one condition failed.                                             */
                    /* Remove all entries in all lists that werde done in the previous loop       */
                    /******************************************************************************/
                    for (i = 0; i < Etc_NumTst_u8; i++)
                    {
                        /* Clean the entries in the result control list                           */
                        Etc_RetValBufLst_a[i].BufCnt_u8     = 0;
                        Etc_RetValBufLst_a[i].BufStrt_u16   = 0;
                        Etc_RetValBufLst_a[i].TstId_u8      = 0;

                        /* Clean the entries in the request list                                  */
                        Etc_ReqTstId_a[i] = 0;
                    }
                    /* Reset the number of requested tests                                        */
                    Etc_ReqTstNum_u8 = 0;
                    /* reset flag dynamical test running                                          */
                    Etc_TstCurRun_a[0] = FALSE;
                }
            }
        }
    }
    #if(DIABAS_ETCINTSTATE_SC != 0)
        /* set status of start request */
        if (stTstStrt_u16 != ETC_TST_STRT_CNCL_ID_NS_U8)
        {
            Etc_ReqTstStat_a[TstId->id] = (uint8)stTstStrt_u16;
        }
    #endif

    return (stTstStrt_u16);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
