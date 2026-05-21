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

/**
 ***************************************************************************************************
 * Etc_TstGetSt - Get the current state of the test
 *
 * With this function the application can request the state of the through "TstId_u8"
 * specified test. For TstId_u8 it is only allowed to use the auto generated constants in
 * etc_auto_conf.h. The return value gives the application the information about the current
 * state of the engine test and to Check whether the test was started once before in current
 * diagnostic session.
 *
 * \param           TstId                     Pointer to test id
 * \return          Status of the test
 * \retval          ETC_TST_ST_CNCL_ID_NS     ID is not supported
 * \retval          ETC_TST_ST_NA             Requested test is not active
 * \retval          ETC_TST_ST_ACTIV_NO_VAL   Test is activ, no results available
 * \retval          ETC_TST_ST_ACTIV_ITM_VAL  Test is activ, intermidiate results available
 * \retval          ETC_TST_ST_SUCCESS        Test was successfull, results available
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint16 Etc_TstGetSt(const Etc_TstId_t *TstId)
{
    uint16  stTstGetSt_u16;                 /* Status of the request (return value) */
    uint8   i;                              /* Loop variable                                      */
    uint8   tmpTstID_u8;                    /* Temporary test ID                                  */
    uint8   stActNVal_u8;                   /* Counter for state active, no values                */
    uint8   stActItmVal_u8;                 /* Counter for state active, intermediate values      */
    uint8   stSucc_u8;                      /* Counter for state success                          */
    uint8   stAbrt_u8;                      /* Counter for state aborted                          */
    uint8   stNotAct_u8;                    /* Counter for state not active                       */
    uint8   stHold_u8;                      /* Counter for state hold                             */

    /* Init the counter                                                                           */
    stActNVal_u8    =   0;
    stActItmVal_u8  =   0;
    stSucc_u8       =   0;
    stAbrt_u8       =   0;
    stNotAct_u8     =   0;
    stHold_u8       =   0;
    stTstGetSt_u16  =   ETC_TST_ST_CNCL_ID_NS_U8;

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    if(TstId->id != 0)
    {
        /*
         *******************************************************************************************
         Normal test
         *******************************************************************************************
        */
        /* Compute the to test "TstId_u8" corresponding array index (TstId_u8 - 1)                */
        tmpTstID_u8 = TstId->id;

        /* Check whether the requested test "TstId->id" is supported. */
        if(tmpTstID_u8 > Etc_NumTst_u8)
        {
            /* Requested test is not supported */
            stTstGetSt_u16 = ETC_TST_ST_CNCL_ID_NS_U8;
        }
     #if(DIABAS_ETCINTSTATE_SC != 0)
        else if (Etc_ReqTstStat_a[tmpTstID_u8] == ETC_TST_STRT_CNCL_NVRSTRT_U8)
        {
           /* test has never been started */
           stTstGetSt_u16 = ETC_TST_ST_NVRSTRT_U8;
        }
	    /* Check whether the test was requested to start but failed */
	    else if ((Etc_ReqTstStat_a[tmpTstID_u8] != ETC_TST_STRT_CNCL_NVRSTRT_U8) &&
			     (Etc_ReqTstStat_a[tmpTstID_u8] != ETC_TST_STRT_OK_U8)           &&
			     (Etc_ReqTstStat_a[tmpTstID_u8] <  ETC_TST_ST_STOP_ETCINT_U8))
	    {
		  /* Requested test failed to start */
		  stTstGetSt_u16 = ETC_TST_ST_STARTFAILED_U8;
	    }
     #endif
        /* Is <comp>_TstGetSt for test with use case LEGACY supported? */
        else if( (tmpTstID_u8 < Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[tmpTstID_u8].TstGetSt_pfn != NULL) )
        {
            /* Get the status from the component status function */
            stTstGetSt_u16 = Etc_TstDatTab_ca[tmpTstID_u8].TstGetSt_pfn();
        }
        /* read status message of engine test with use case Normal (always available) */
        /* index "-Etc_NumTstLegacy_u8" because tests with use case LEGACY get the first ids. */
        /* The following ids will be assigned */
        /* to tests with use case Normal but the data table for use case Normal starts with index 0*/
        else if( (tmpTstID_u8 >= Etc_NumTstLegacy_u8) )
        {

            /* state message from asw is running */
            /* abort reason message from asw is hold */
            if ( (*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstStMsg_pu16 == ETC_TST_ST_ACTIV_NO_VAL_U8)
                && (*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstAbrtReason_pu16
                ==  ETC_TST_ABORT_HOLD_U8) )
            {
                stTstGetSt_u16 = (uint16)ETC_TST_ST_HOLD_U8;
            }
            else
            {
                /* hand over state of diagnosis function to tester */
                stTstGetSt_u16 = (uint16)*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstStMsg_pu16;
            }
        }
        else
        {
            /* GetStatus function from test, try to get the status without help                   */
            if(Etc_TstCurRun_a[tmpTstID_u8] != FALSE)
            {
                /* Test is activ */
                stTstGetSt_u16 = ETC_TST_ST_ACTIV_NO_VAL_U8;
            }
            else
            {
                /* Test is not activ */
                stTstGetSt_u16 = ETC_TST_ST_NA_U8;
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
            /* Dynamical test isn't ready to start yet                                             */
            stTstGetSt_u16 = ETC_TST_ST_NA_U8;
        }
        else
        {
            for (i = 0; ((i < Etc_DynTstNumTst_u8)); i++)
            {
                /* Get the array index for each test ID                                           */
                tmpTstID_u8 = Etc_DynTstIds_a[i].id;

                if( (tmpTstID_u8 < Etc_NumTstLegacy_u8) && (Etc_TstDatTab_ca[tmpTstID_u8].TstGetSt_pfn != NULL) )
                {
                    /* Get the status from the component status function */
                    stTstGetSt_u16 = Etc_TstDatTab_ca[tmpTstID_u8].TstGetSt_pfn();
                }
                /* index "-Etc_NumTstLegacy_u8" because tests with use case LEGACY get the first ids. */
                /* The following ids will be assigned */
                /* to tests with use case Normal but the data table for use case Normal starts with index 0*/
                else if( (tmpTstID_u8 >= Etc_NumTstLegacy_u8) )
                {
                    /* state message from asw is running */
                    /* abort reason message from asw is hold */
                    if ( (*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstStMsg_pu16
                        == ETC_TST_ST_ACTIV_NO_VAL_U8)
                        && (*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstAbrtReason_pu16
                        ==  ETC_TST_ABORT_HOLD_U8) )
                    {
                        stTstGetSt_u16 = (uint16)ETC_TST_ST_HOLD_U8;
                    }
                    else
                    {
                        /* hand over state of diagnosis function to tester */
                        stTstGetSt_u16 = (uint16)*Etc_TstDatNormalTab_ca[tmpTstID_u8-Etc_NumTstLegacy_u8].TstStMsg_pu16;
                    }
                }
                else
                {
                    /* GetStatus function from test, try to get the status without help           */
                    if(Etc_TstCurRun_a[tmpTstID_u8] != FALSE)
                    {
                        /* Test is activ */
                        stTstGetSt_u16 = ETC_TST_ST_ACTIV_NO_VAL_U8;
                    }
                    else
                    {
                        /* Test is not activ */
                        stTstGetSt_u16 = ETC_TST_ST_NA_U8;
                    }

                }
                if(stTstGetSt_u16 == ETC_TST_ST_ACTIV_NO_VAL_U8)
                {
                    stActNVal_u8++;
                }
                else if(stTstGetSt_u16 == ETC_TST_ST_ACTIV_ITM_VAL_U8)
                {
                    stActItmVal_u8++;
                }
                else if(stTstGetSt_u16 == ETC_TST_ST_SUCCESS_U8)
                {
                    stSucc_u8++;
                }
                else if  (stTstGetSt_u16 == ETC_TST_ST_ABORT_U8)
                {
                    stAbrt_u8++;
                }
                else if (stTstGetSt_u16 == ETC_TST_ST_NA_U8)
                {
                    stNotAct_u8++;
                }
                else if (stTstGetSt_u16 == ETC_TST_ST_HOLD_U8)
                {
                    stHold_u8++;
                }
                else
                {
                    /* No definitions for this case as it must never happen                       */
                }
            }

            /* Loop is done, now calculate the correct respone                                    */
            if(stHold_u8 > 0)
            {
                /* One or more tests did return ETC_TST_ST_HOLD_U8 (hold)                        */
                stTstGetSt_u16 = ETC_TST_ST_HOLD_U8;
            }
            else if(stNotAct_u8 > 0)
            {
                /* One or more tests did return ETC_TST_ST_NA_U8 (not active)                     */
                stTstGetSt_u16 = ETC_TST_ST_NA_U8;
            }
            else if(stAbrt_u8 > 0)
            {
                /* One ore more tests did return ETC_TST_ST_ABORT_U8 (aborted)                   */
                stTstGetSt_u16 = ETC_TST_ST_ABORT_U8;
            }
            else if(stActNVal_u8 == Etc_DynTstNumTst_u8)
            {
                /* All tests did return ETC_TST_ST_ACTIV_NO_VAL_U8 as answer                     */
                stTstGetSt_u16 = ETC_TST_ST_ACTIV_NO_VAL_U8;
            }
            else if(stSucc_u8 == Etc_DynTstNumTst_u8)
            {
                /* All tests did return ETC_TST_ST_ACTIV_ITM_VAL_U8 as answer                    */
                stTstGetSt_u16 = ETC_TST_ST_SUCCESS_U8;
            }
            else
            {
                /* Either all test die return ETC_TST_ST_ACTIV_ITM_VAL_U8 or the answers where not
                    consistent, so return active, intermediate values                             */
                stTstGetSt_u16 = ETC_TST_ST_ACTIV_ITM_VAL_U8;
            }
        }
    }
    return (stTstGetSt_u16);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END

#if(DIABAS_ETCINTSTATE_SC != 0)
/**
 ***************************************************************************************************
 * Returns the ETC status of a test.
 *
 * Returns the internal ETC status of a test.
 *
 * \param           TstId   Pointer to test ID structure
 * \return          ETC status of a test
 * \retval          in case wrong TstId or dynamic test ETC_TST_STRT_CNCL_ID_NS_U8
 * \retval          in all other cases value stored in Etc_ReqTstStat_a:
 *                  ETC_TST_STRT_CNCL_NULLPTR_U8
 *                  ETC_TST_STRT_CNCL_LCK_U8
 *                  ETC_TST_STRT_CNCL_ENV_U8
 *                  ETC_TST_STRT_OK_U8
 *                  ETC_TST_STRT_CNCL_ACTV_U8
 *                  ETC_TST_STRT_CNCL_DYN_PAR_U8
 *                  ETC_TST_STRT_CNCL_NORESS_U8
 *                  ETC_TST_STRT_CNCL_PARAM_U8
 *                  ETC_TST_ST_STOP_ETCINT_U8
 *                  ETC_TST_ST_STOP_ETCTO_U8
 *                  ETC_TST_ST_STOP_TSTR_U8
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__etc__NormalSpeed__START
uint8 Etc_TstGetETCStat(const Etc_TstId_t *TstId)
{
    uint8       stTstETCStat_u8;            /* Return value */

    /* Give Etc_Co_Proc the command to reset the timer */
    Etc_ResetTimer_b = TRUE;

    if((TstId->id > 0) && (TstId->id <= Etc_NumTst_u8))
    {
        /* Return the ETC abort reason */
        stTstETCStat_u8 = Etc_ReqTstStat_a[TstId->id];
    }
    else
    {
        /* Dynamical test, or TstId not supported */
        stTstETCStat_u8  = ETC_TST_STRT_CNCL_ID_NS_U8;
    }

    return(stTstETCStat_u8);
}
__PRAGMA_USE__CODE__etc__NormalSpeed__END
#endif
