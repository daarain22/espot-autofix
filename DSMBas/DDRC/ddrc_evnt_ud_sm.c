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



/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - predebouncing of fault checks: function Time up/down debouncing with
 *                                                   small (16bit) RAM .
 *
 * \scope       INTERN
 **************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "ddrc_inf.h"

#ifndef DDRC_DTRFRZINFHEALDEB_SY
  #error >>>> 'DDRC_DTRFRZINFHEALDEB_SY' undefined!
#endif

#ifndef DDRC_DTRUPDSUP_SY
  #error >>>> 'DDRC_DTRUPDSUP_SY' undefined!
#endif

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Up/Down event debouncing with small debounce RAM.
 *
 *  This function debounces the test result and
 *  reports the new fault state informations to the DSM,
 *  via the native interface.
 *  This routine is normally called throug the switch of a common interface and has the same
 *  parameters. It may be called direct to avoid the overhead of the switch.
 *
 *  The programm code ist optimized for the state no fault, because this is the state of more
 *  than 99 percent of all calls.
 *
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 ok, 15 defect, >8 FCM entry)
 * \param            stAttrib = tested recognition behaviour, test conditions
 * \param            tiDiff = used to vary the event size used in debouncing based on stAttrib
 * \return           void
 * \retval
 * \retval
 * \seealso          DSM-API Description
 * \usedresources    status word in status array of fault check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_DebEvntUDSm
    (
        DSM_DFCType CName, /* Reference for Check */
        uint        stResult,
        uint        stAttrib,
        uint32      tiDiff
    )
{
#if (DDRC_NUM_DFC_EVTUD_SML > 0)
    uint    stFaultAct;        /* actual fault status (= Bit 4 of stResult)                       */
    uint    stFaultDeb;        /* debounced fault status                                          */
    #if ( (DDRC_DTRFRZINFHEALDEB_SY > 0) && (DDRC_DTRUPDSUP_SY > 0) )
    uint    stFaultDebOld;     /* debounced fault status from last cycle                          */
    #endif
    uint    stReturn;          /* Buffer for the Return value                                     */

    uint    ctDeb;             /* Actual Time Value In Sw Timer Resolution                        */
    uint    ctOffs;            /* Offset to be added                                              */
    uint    stDeb;             /* debounce status of the fault                                    */
    uint    ctLimit;           /* actual time limit                                               */
    uint    stTst;             /* Test status                                                     */
    uint    numCheck;          /* buffer for Check number                                         */
    uint16  stDdrcNew;         /* local buffer for the static status/timer value to speed up acces*/
    uint16  stDdrcOld;
    uint32  myCnt;
    bool    stUpdt;


    numCheck = CName.id;       /* copy value into loacal variable for quick access                */

    /* Reduce Result to information needed for debouncing */
    stFaultAct = DSM_GetRepBoolCheckRes(stResult);

    /* init Return value with default value */
    stReturn = DSM_ST_DEB_STAGE_OK_VALUE;

    /* default state is 0 % debounced = simply all the time ok = 99 % of all calls!               */
    stDeb = 0;

    /* Event size is limited to the maximum of 255 */
    if ((stAttrib & DSM_ATTR_EVT_SIZE) > 0u)
    {
        ctOffs = (uint)SrvB_RangeLimiter_U32(tiDiff,1u,255u);
    }
    else
    {
        ctOffs = 1u;
    }


    myCnt = 0;
    stUpdt = FALSE;
    while (stUpdt == FALSE)
    {
    /* loop body without indent on purpose */

    /* get a copy of the 16 bit static Ram */
    stDdrcOld = ctPreDebSmall(numCheck);
    /* init new debounce status */
    stDdrcNew = stDdrcOld;

    /* handle external tested recognition */
    if ((stAttrib & (DSM_ATTR_NON_AUTO|DSM_ATTR_TESTED)) == (DSM_ATTR_NON_AUTO|DSM_ATTR_TESTED))
    {
        SetDebSmTst(stDdrcNew);
    }

    /* Get the last debounced Result from Ram time/status value                                   */
    stFaultDeb = (uint) GetDebSmLastRes(stDdrcNew);
    #if ( (DDRC_DTRFRZINFHEALDEB_SY > 0) && (DDRC_DTRUPDSUP_SY > 0) )
    stFaultDebOld = stFaultDeb;
    #endif

    /* Get timer part into temporary variable */
    ctDeb = (uint) GetDebSmTi(stDdrcNew);

    if(stFaultAct != stFaultDeb)    /* Debounced state differs from actual state */
    {
        if
        (
            (ctDeb == DSM_CHECK_DEBSM_TI_MAX)   /* Counter is not active                          */
        ||  (GetDebSmTstAct(stDdrcNew) > 0u)      /* or timer used for tested debouncing            */
        )
        {
            /* reset tested debouncing in progress flag */
            ClrDebSmTstAct(stDdrcNew);

            /* reset the counter */
            ctDeb = 0;
        }

        if(stFaultDeb > 0u)  /* debounced status == fault == now healing */
        {
            /* Add time difference since last call.*/
            ctDeb = ctDeb + ctOffs;
        }
        else                /* defect debouncing */
        {
            /* Add time difference since last call. multiplied with assymmetrie ratio */
            ctDeb = ctDeb + (uint) ((uint32)GetDebRatio(numCheck) * ctOffs);
        }

        if(stFaultDeb > 0u)  /* debounced status == fault == now healing */
        {
            /* handle the infinite application */
            if(GetDebToOk(numCheck) == 0xFFFFu) /*infinite debouncing */
            {
                /* return finally defect */
                stReturn = DSM_ST_DEB_DEFECT_MSK;

                /* set tested status */
                SetDebSmTst(stDdrcNew);

                /* set debounce status to fault completed */
                stDeb = DSM_ST_CHECK_ST_FAULT_MAX;

                /* set timer to inactive */
                ctDeb = DSM_CHECK_DEBSM_TI_MAX;
            }
            else            /* no infinite debouncing for healing */
            {
                /* Check if healing time elapsed   */
                ctLimit = GetDebToOk(numCheck);
                if(   (ctDeb >= ctLimit)
                   || (ctDeb >= DSM_CHECK_DEBSM_TI_MAX)) /* of range limit reached? */
                {
                    /* Set timer to inactive */
                    ctDeb = DSM_CHECK_DEBSM_TI_MAX;

                    /* return healed defect */
                    stReturn = DSM_ST_DEB_STAGE_OK_VALUE;

                    /* set tested status */
                    SetDebSmTst(stDdrcNew);

                    /* Clear Debounced Test Result */
                    ClrDebSmLastRes(stDdrcNew);                    

                    /* set debounce status to no fault completed */
                    stDeb = 0;
                }
                else
                {
                    /* return healing in progress */
                    stReturn = DSM_ST_DEB_PRELIM_HEAL_MSK;

                    /* calculation of debounce state based on defect time */
                    stDeb = (uint)DSM_ST_CHECK_ST_FAULT_MAX -
                                  ((ctDeb * (uint)DSM_ST_CHECK_ST_FAULT_MAX) /
                                   ctLimit);
                }
            }
        }
        else        /* stored status == no fault == now fault debouncing */
        {
            /* handle the infinite application */
            if(GetDebToDef(numCheck) == 0xFFFFu) /* infinite debouncing */
            {
                /* return ok */
                stReturn = DSM_ST_DEB_STAGE_OK_VALUE;

                /* set tested status */
                SetDebSmTst(stDdrcNew);

                /* set debounce status to no fault completed */
                stDeb = 0;

                /* set timer to inactive */
                ctDeb = DSM_CHECK_DEBSM_TI_MAX;
            }
            else    /* no infinite debouncing for healing */
            {
                /* Check if defect time elapsed   */
                ctLimit = GetDebToDef(numCheck);

                /* multiply the limit with the assymmetrie ratio */
                ctLimit *= (uint)GetDebRatio(numCheck);

                if(   (ctDeb >= ctLimit)
                   || (ctDeb >= DSM_CHECK_DEBSM_TI_MAX) /* timer range limit reached? */
                  )
                {
                    /* Set timer to inactive */
                    ctDeb = DSM_CHECK_DEBSM_TI_MAX;

                    /* return healed defect */
                    stReturn = DSM_ST_DEB_DEFECT_MSK;

                    /* set tested status */
                    SetDebSmTst(stDdrcNew);

                    /* Set Debounced Test Result */
                    SetDebSmLastRes(stDdrcNew);

                    /* set debounce status to fault completed */
                    stDeb = DSM_ST_CHECK_ST_FAULT_MAX;
                }
                else
                {
                    /* return fault debouncing is in progress */
                    stReturn = DSM_ST_DEB_PRELIM_DEF_MSK;

                    /* calculation of debounce state based on defect time */
                    stDeb = (ctDeb * (uint)DSM_ST_CHECK_ST_FAULT_MAX) / ctLimit;
                }
            }
        }

        /* Write timer value back to array */
        CpyDebSmTi(stDdrcNew, ctDeb);
    }
    else    /* Debounced state == actual state ==> no healing or defect debouncing is necessary */
    {
        /* if Timer is active, then it must be handled */
        if(ctDeb != DSM_CHECK_DEBSM_TI_MAX)
        {
            /* if tested debouncing is active */
            if(GetDebSmTstAct(stDdrcNew) > 0u)
            {
                /* if debounced state is fault, set return value */
                if(stFaultDeb > 0u)
                {
                    stReturn = DSM_ST_DEB_DEFECT_MSK;

                    /* debounce state is 100 % debounced */
                    stDeb = DSM_ST_CHECK_ST_FAULT_MAX;
                }

                /* Add time difference since last call.*/
                ctDeb = ctDeb + ctOffs;

                /* Check Time limit for tested recongintion */
                if(   (ctDeb >= (uint)GetDebToDef(numCheck))
                   || (ctDeb >= DSM_CHECK_DEBSM_TI_MAX))   /* of range limit reached? */
                {
                    /* set status to tested and reset test active */
                    SetDebSmTst(stDdrcNew);
                    ClrDebSmTstAct(stDdrcNew);

                    /* set timer to inactive */
                    ctDeb = DSM_CHECK_DEBSM_TI_MAX;
                }
            }
            else
            {
                /* no tested debouncing, decrement time and handle limit */
                /* convert time difference to resolution of this debouncing function */
                tiDiff = ctOffs;

                if(stFaultDeb > 0u)
                {
                    /* "healing" of preliminary healed ==> direction fault */
                    /* for this direction the downwards count happens with acceleration */
                    tiDiff = ((uint32)GetDebRatio(numCheck) * ctOffs);

                    if(tiDiff < ctDeb)
                    {
                        /* do decrement */
                        ctDeb -= (uint) tiDiff;

                        /* set return state to preliminary heal */
                        stReturn = DSM_ST_DEB_PRELIM_HEAL_MSK;

                        /* get the suitable limit (without acceleration because its the ok limit!)*/
                        ctLimit = GetDebToOk(numCheck);

                        /* calculation of debounce state based on defect time */
                        stDeb = (uint)DSM_ST_CHECK_ST_FAULT_MAX -
                                      ((ctDeb * (uint)DSM_ST_CHECK_ST_FAULT_MAX) /
                                       ctLimit);

                        /* Due to rounding errors in the above statement, it is possible that
                           stDeb = 15 resulting in DA flag being reset where as the return value of
                           this function will still indicate as preliminary heal. To avoid this
                           inconsistency, stDeb must be less than the maximum possible debounce
                           level of 15 */
                        stDeb = (uint)SrvB_Min_U32((uint32)stDeb, (DSM_ST_CHECK_ST_FAULT_MAX - 1u));
                    }
                    else
                    {
                        /* reached 0, set timer to inactive, return status is handled later */
                        ctDeb = DSM_CHECK_DEBSM_TI_MAX;
                    }
                }
                else
                {
                    /* Healing of preliminary defekt == direction no fault */
                    /* for this direction the downwards count happens without acceleration */
                    if(tiDiff < ctDeb)
                    {
                        /* do decrement */
                        ctDeb -= (uint) tiDiff;

                        /* set return state to preliminary heal */
                        stReturn = DSM_ST_DEB_PRELIM_DEF_MSK;

                        /*get the suitable limit (with acceleration because its the defect limit!)*/
                        ctLimit = GetDebToDef(numCheck);
                        ctLimit *= (uint)GetDebRatio(numCheck);

                        /* calculation of debounce state based on defect time */
                        stDeb = (ctDeb * (uint)DSM_ST_CHECK_ST_FAULT_MAX) / ctLimit;

                        /* Due to rounding errors in the above statement, it is possible that stDeb
                           becomes 0 resulting in DA flag being reset where as the return value
                           of this function will still indicate as preliminary defect. To avoid
                           this inconsistency, stDeb must be non-zero */
                        stDeb = (uint)SrvB_Max_U32((uint32)stDeb, 1u);

                    }
                    else
                    {
                        /* reached 0, set timer to inactive, return status is handled later */
                        ctDeb = DSM_CHECK_DEBSM_TI_MAX;
                    }
                }
            }

            /* Write timer value back to array */
            CpyDebSmTi(stDdrcNew, ctDeb);
        }

        /* check again whether timer is passive (because it may have been stopped now
           so it is not necessary to handle the final states above */
        if(ctDeb == DSM_CHECK_DEBSM_TI_MAX)
        {
            /* if debounced state is fault, set return value */
            if(stFaultDeb > 0u)
            {
                stReturn = DSM_ST_DEB_DEFECT_MSK;

                /* debounce state is 100 % debounced */
                stDeb = DSM_ST_CHECK_ST_FAULT_MAX;
            }

            /* check whether tested debouncing must be started */

            /* if we are here timer is not running and no fault debouncing is necessary */

            /* if Test not finished, start it now */
            if(GetDebSmTst(stDdrcNew) == 0u)
            {
                /* get a copy of the defect debounce time with original resolution */
                ctLimit = GetDebToDef(numCheck);

                /* if test period > 0  and not infinite (0XFFFF) */
                if((ctLimit > ctOffs) && (ctLimit != 0xFFFFu))
                {
                    /* set flag that test is active now */
                    SetDebSmTstAct(stDdrcNew);

                    /* set timer to start value = activate it */

                    /* and write timer value back to buffer */
                    CpyDebSmTi(stDdrcNew, ctOffs);
                }
                else
                {   /* simply set to tested */
                    SetDebSmTst(stDdrcNew);
                }
            }
        }
    }               /* End of Fault act. == debounced */

    /* DDRC status contains tested status for automatic and external tested recognition */
    stTst = (uint) GetDebSmTst(stDdrcNew);

    /* set tested in return value */
    if(stTst > 0u)
    {
        stReturn |= DSM_ST_DEB_TST_MSK;
    }


    /* For debouncing over multiple driving cycles. A new test has to be started every time.
       Hence clear the tested flag in the internal debounce ram to start the test afresh    */
    if((stAttrib & DSM_ATTR_MUL_TST) > 0u)
    {
        /* Clear tested flag */
        ClrDebSmTst(stDdrcNew);
    }

    /* call now the low level report routine (maybe this can made conditional later,
       but the condition will cost also runtime and in case of a change the runtime
       will be higher then?  */
    if((stAttrib & DSM_ATTR_NON_REPORT) == 0u)
    {
        /* stLstRprtEveOld, stLstRprtEveNew are irrelevant for DDRC debounce methods and set to "0" */
        stUpdt = DSM_RepCheckInt(CName, stResult, stTst, stDeb, stAttrib, TRUE, stDdrcOld, stDdrcNew, 0, 0);

        #if (DDRC_DTRUPDSUP_SY > 0)
        /* calculate DTR update; tested set AND no debouncing active AND no disable active */
        if (  ((stReturn & DSM_ST_DEB_TST_MSK) > 0)
            &&((stReturn & (DSM_ST_DEB_PRELIM_DEF_MSK|DSM_ST_DEB_PRELIM_HEAL_MSK)) == 0 )
            &&((DSM_GetDFCDisblSt(numCheck) &
                    (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK|DSM_ST_DFC_FLTCLS_DISBL_MSK)) == 0 )
            #if (DDRC_DTRFRZINFHEALDEB_SY > 0)
            /* with infinite heal debounce freeze after 1st fault report */
            /* assuming reset at ini is set so stFaultDebOld starts with 0 each cycle */
            && !(  (GetDebToOk(numCheck) == 0xFFFF)
                 &&(stFaultDebOld > 0)
                )
            #endif
            )
        {
            stReturn |= DSM_ST_DEB_DTR_MSK;
        }
        #endif
    }
    else
    {
        /* write back the local buffered and updated static ram value, but do not report DFC */
        DSM_LCK_START();
        if (ctPreDebSmall(numCheck) == (uint16)stDdrcOld)
        {
            ctPreDebSmall(numCheck) = (uint16) stDdrcNew;
            stUpdt = TRUE;
        }
        DSM_LCK_END();
    }

    if (stUpdt == FALSE)
    {

        DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)numCheck);

        if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
        {
            /* drop the event by leaving the loop */
            stUpdt = TRUE;
            DFES_MON(DSM_ROLLBACK_LIMIT, numCheck, 0);

        }
    }

    } /* end of while loop */

    /* return the evaluated status */
    return(stReturn);

#else
    PARAM_UNUSED(CName.id);
    PARAM_UNUSED(stResult);
    PARAM_UNUSED(stAttrib);
    PARAM_UNUSED(tiDiff);

    return(0u);
#endif /* DDRC_NUM_DFC_EVTUD_SML */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
