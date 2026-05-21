/*<RBHead>
 ***************************************************************************************************
 *
 * (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
 *
 ***************************************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 ***************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Filename__:$
 * $Author____:$
 * $Function__:$
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $FDEF______:$
 *
 * List of changes
 * $History$
 ***************************************************************************************************
 </RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"
#include "etc_inf.h"
#include "etc_priv.h"


/**
 ***************************************************************************************************
 * Etc_TstStop - Stop the test
 *
 * With this function the application can give a request to stop the through TstId_u8
 * specified test. For TstId_u8 it is only allowed to use the auto generated constants in
 * etc_auto_conf.h. The return value gives the application the information whether it was possible
 * to stop the test. A test can not be stopped if a environment condition is not correct.
 *
 * \param           TstId                       Pointer to test id
 * \return          Status of the start request
 * \retval          ETC_TST_STOP_OK             Request is for stop test was successfull
 * \retval          ETC_TST_STOP_CNCL_ID_NS     ID is not supported
 * \retval          ETC_TST_STOP_CNCL_ENV       Environment conditions allow not to stop the test
 * \retval          ETC_TST_STOP_CNCL_NA        Requested test is not active
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint16 Etc_TstStop(const Etc_TstId_t *TstId)
{
    uint32  idxTstDatTab_u32;               /* To the test "TstId_u8" correspondig array index    */
    uint16  stTstStop_u16;                  /* Status of the request (return value)               */
    uint8   i;                              /* Loop variable                                      */



    /* Initialize return value */
    stTstStop_u16 = ETC_ST_RET_INI_U8;

    if(TstId->id != 0)
    {
        /*
         *******************************************************************************************
         Normal test
         *******************************************************************************************
        */
        /* Check whether the requested test TstId_u8 is supported. */
        if(TstId->id > Etc_NumTst_u8)
        {
            stTstStop_u16 = ETC_TST_STOP_CNCL_ID_NS_U8;
        }
        else
        {
            /* Test id is supported, go ahead                                                     */
            if((Etc_TstCurRun_a[TstId->id] == FALSE) && (Etc_ReqTstId_a[TstId->id] == 0))
            {
                /* Requested test isn't running currently...                                      */
                stTstStop_u16 = ETC_TST_STOP_CNCL_NA_U8;
            }
            else
            {
                /* Test is currently running or requested, try to stop it                         */
                /* Compute the to the test TstId_u8 corresponding array index (TstId_u8 - 1)      */
                idxTstDatTab_u32 = TstId->id;

                /* Check if a test function is available for test with use case LEGACY            */
                if( (idxTstDatTab_u32 < Etc_NumTstLegacy_u8)
                  && ( Etc_TstDatTab_ca[idxTstDatTab_u32].TstStop_pfn != NULL) )
                {
                    stTstStop_u16 = Etc_TstDatTab_ca[idxTstDatTab_u32].TstStop_pfn();
                }
                /* Check if a test function is available for test with use case Normal            */
                else if(idxTstDatTab_u32 >= Etc_NumTstLegacy_u8)
                {
                    /* Call the start message function to get the start permission            	  */
                    stTstStop_u16 = ETC_TST_STOP_OK_U8;
                }
                else
                {
                }

                /* If either no function is available or it did return a positive
                   answer -> stop test   														  */
				/* If communication is broken , stop the engine test depending on the configuration
				   the status of communication broken is available in the flag Etc_stComBrknTst_b */

                if((stTstStop_u16 != ETC_TST_STOP_CNCL_ENV_U8) || (Etc_stComBrknTst_b == TRUE))
                {
                    /* This point will be reached, if a test is running or requested              */
                    /* Set the requested test ID to zero -> stop test 							  */
			        if (Etc_TstCurRun_a[TstId->id] != FALSE)
                    {
                        /* if a test is running it should be stopped, and the number of running   */
                        /* tests will be decremented                                              */
                        Etc_TstCurRun_a[TstId->id] = FALSE;
                        Etc_NumCurRun_u8--;
                    }
                    else
                    {
                        /* if a test isn't running but requested, the request will be deleted and */
                        /* the test will not started                                              */
                        Etc_ReqTstId_a[TstId->id] = 0;
                        if(Etc_DelTstFromLst(TstId->id))
                        {
                            /*Do nothing , to remove warning*/;
                        }
                        else
                        {
                            /*Do nothing , to remove warning*/;
                        }
                    }

                    stTstStop_u16 = ETC_TST_STOP_OK_U8;

                }
            }
        }
    }
    else
    {
        /*
         *******************************************************************************************
         Dynamical test
         *******************************************************************************************
        */


        if(Etc_DynTstRdy_b == FALSE)
        {
            /* Dynamical test isn't ready to start yet                                            */
            stTstStop_u16 = ETC_TST_STOP_CNCL_NA_U8;
        }
        else
        {
            /* First step - check all tests if they are allowed to stop                           */
            i = 0;
            while(i < Etc_DynTstNumTst_u8)
            {
                /* Get the array index for each test ID                                           */
                idxTstDatTab_u32 = Etc_DynTstIds_a[i].id;

                if((Etc_TstCurRun_a[idxTstDatTab_u32] == FALSE) && (Etc_ReqTstId_a[idxTstDatTab_u32] == 0))
                {
                    /* Requested test isn't running currently and not requested...                */
                    stTstStop_u16 = ETC_TST_STOP_CNCL_NA_U8;
                    i = Etc_DynTstNumTst_u8;
                }
                else
                {
                    /* Check if a test function is available for test with use case Normal */
                    if( (idxTstDatTab_u32 < Etc_NumTstLegacy_u8)
                        && ( Etc_TstDatTab_ca[idxTstDatTab_u32].TstStop_pfn != NULL) )
                    {
                        stTstStop_u16 = Etc_TstDatTab_ca[idxTstDatTab_u32].TstStop_pfn();
                    }
                    /* Check if a test function is available for test with use case Normal                     */
                    else if(idxTstDatTab_u32 >= Etc_NumTstLegacy_u8)
                    {
                        stTstStop_u16 = ETC_TST_STOP_OK_U8;
                    }
                    else
                    {
                    }


                    /* If either no function/message is available or it did return a positive
                      answer -> stop test                                                         */
                    if(stTstStop_u16 == ETC_TST_STOP_CNCL_ENV_U8)
                    {
                        i = Etc_DynTstNumTst_u8;
                    }
                }
                i++;
            }

            if(stTstStop_u16 != ETC_TST_STOP_CNCL_ENV_U8)
            {
                /* All test gave stop permission - stop all */
                for (i = 0; i < Etc_DynTstNumTst_u8; i++)
                {
                    /* Get the array index for each test ID */
                    idxTstDatTab_u32 = Etc_DynTstIds_a[i].id;

                    if(Etc_TstCurRun_a[idxTstDatTab_u32] != FALSE)
                    {
                        /* Set the requested test ID to zero -> stop test */
                        Etc_TstCurRun_a[idxTstDatTab_u32] = FALSE;
                        Etc_NumCurRun_u8--;
                    }
                    else if(Etc_ReqTstId_a[idxTstDatTab_u32] > 0)
                    {
                        Etc_ReqTstId_a[idxTstDatTab_u32] = 0;
                    }
                    else
                    {
                    }

                    if(Etc_DelTstFromLst(TstId->id))
                    {
                        /*Do nothing , to remove warning*/;
                    }
                    else
                    {
                        /*Do nothing , to remove warning*/;
                    }

                }

                /* set flag dynymical test stopped                                                */
                Etc_TstCurRun_a[0] = FALSE;

                stTstStop_u16 = ETC_TST_STOP_OK_U8;
            }
        }

    }
	#if(DIABAS_ETCINTSTATE_SC != 0)
    /* set status of stop request */
       if (stTstStop_u16 == ETC_TST_STOP_OK_U8)
       {
           Etc_ReqTstStat_a[TstId->id] = ETC_TST_ST_STOP_ETCINT_U8;
       }
	#endif
    return (stTstStop_u16);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END

#if(DIABAS_ETCINTSTATE_SC != 0)
/**
 ***************************************************************************************************
 * Etc_TstStopBySrvReq - Stop the test by diagnostic service request
 *
 * With this function a diagnostic service request can give a request to stop the through TstId_u8
 * specified test. For TstId_u8 it is only allowed to use the auto generated constants in
 * etc_auto_conf.h. The return value gives the application the information whether it was possible
 * to stop the test. A test can not be stopped if a environment condition is not correct.
 *
 * \param           TstId                       Pointer to test id
 * \return          Status of the start request
 * \retval          ETC_TST_STOP_OK             Request is for stop test was successfull
 * \retval          ETC_TST_STOP_CNCL_ID_NS     ID is not supported
 * \retval          ETC_TST_STOP_CNCL_ENV       Environment conditions allow not to stop the test
 * \retval          ETC_TST_STOP_CNCL_NA        Requested test is not active
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint16 Etc_TstStopBySrvReq(const Etc_TstId_t *TstId)
{
    uint16  stTstStop_u16;                  /* Status of the request (return value)               */

    /* call test stop function */
    stTstStop_u16 = Etc_TstStop(TstId);

    /* set status of stop request */
    if (stTstStop_u16 == ETC_TST_STOP_OK_U8)
    {
        Etc_ReqTstStat_a[TstId->id] = ETC_TST_ST_STOP_TSTR_U8;
    }

    return (stTstStop_u16);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END

/**
 ***************************************************************************************************
 * Etc_SessTimeout - Stop the tests on session timeout
 *
 * With this function all running routines can be stopped on session timeout.
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
void Etc_SessTimeout(void)
{
    Etc_TstId_t TstId;                              /* Temporary variable for test ID             */
    uint8       i;                                  /* Loop variable                              */

    /* dynamical test (ID is 0) is running and will be stopped, further tests don't           */
    /* must be checked                                                                        */
    if (Etc_TstCurRun_a[0] != 0)
    {
        TstId.id = 0;

        /* clear all start status for all tests */
        for (i = 0; i <= Etc_NumTst_u8; i++)
        {
            Etc_ReqTstStat_a[i] = ETC_TST_STRT_CNCL_NVRSTRT_U8;
        }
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
            }
            Etc_ReqTstStat_a[i] = ETC_TST_STRT_CNCL_NVRSTRT_U8;
        }
    }
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
#endif
