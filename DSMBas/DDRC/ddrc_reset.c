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
 *              DSM - predebouncing of fault checks: function switch.
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "ddrc_inf.h"           /* Interface header                                               */


/**
 ***************************************************************************************************
 *  Reset predebouncing of check.
 *
 *  This function resets the timer of the predebouncing to inactive. The debounce function
 *  will then start the timer new and handle the states if necessary during the next call.
 *
 *  The function uses the dfc status for synchronization. So it can synchronize the debouncing
 *  after a low level report has changed the fault status.
 *
 *  This function can not be used for checks with Mode NO_DEBOUNCE !!!
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \return           void
 * \seealso          DSM-API Description
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_ResetDebounce(DSM_DFCType CName)   /* Reference for Check */
{
    uint    numCheck;   /* local buffer for the check number */
    uint    stDFC;      /* buffer for DFC status             */
    uint32  stDebNew;   /* buffer for state bits             */
    uint32  stDebOld;
    uint32  stClbDisblMsk;
    uint32  myCnt;
    uint    stDebRep;   /* Debounce state to report          */
    uint8   dfcDebTyp;
    bool    stUpdt;


    /* at the moment no correct timer handling. this will be added as soon as coding of debounce
       method in the upper id bits is available */
    numCheck = CName.id;

    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numCheck);

    if ( /* ignore reports from static unused dfcs completely */
	   (!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
       &&(numCheck != 0u)
       )
    {
        dfcDebTyp = DFC_GetDfcDebType((uint16)numCheck);

        myCnt = 0;
        stUpdt = FALSE;
        while (stUpdt == FALSE)
        {
            stDebRep = 0;
            stDebNew = 0;

            switch(dfcDebTyp)
            {
                /* get the status of this fault check
                 * this status defines the desired DDRC_st transition.
                 * A change on DDRC_st from now on blocks the update.
                 * DSM_ResetDebounce() does not intend to change DFC_st,
                 * but the global DFC_st could change before DSM_RepCheckInt() reads it.
                 * The source which changed the global DFC_st must take care of consistency to DDRC_st.
                 * */

                /* lock provides:
                 * multi variable consistency (DFC_st + DDRC_st)
                 * */
                case DSM_DEB_LARGE:
                {
                    DSM_LCK_START();
                    stDFC = DFC_st[numCheck];
                    stDebOld = ctPreDeb(numCheck);
                    DSM_LCK_END();

                    break;
                }

                case DSM_DEB_SMALL:
                {
                    DSM_LCK_START();
                    stDFC = DFC_st[numCheck];
                    stDebOld = ctPreDebSmall(numCheck);
                    DSM_LCK_END();

                    break;
                }

                case DSM_DEB_AUTOSAR:
                case DSM_DEB_NATIVE:
                default:
                {
                    return;
                }
            }

            if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
            {
                /* set last state fault */
                SetDebLastRes(stDebNew);
                stDebRep = DSM_DEBOUNCE_PERCENT_100;
            }

            if((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u)
            {
                /* set last state fault */
                SetDebTst(stDebNew);
            }

            switch(dfcDebTyp)
            {
                case DSM_DEB_LARGE:
                {
                    /* set all timer bits in the debounce ram and set all status bits according to last
                       reported fault state */
                    stDebNew = stDebNew | DSM_CHECK_DEB_TI_MAX;
                    
                    break;
                }

                case DSM_DEB_SMALL:
                {
                    /* set all timer bits in the debounce ram and set status bits according to reported
                       fault state, shift by 16 because status bits are from 32 bit value   */
                    stDebNew = ((stDebNew >> 16u) | DSM_CHECK_DEBSM_TI_MAX);
                    
                    break;
                }

                case DSM_DEB_AUTOSAR:
                case DSM_DEB_NATIVE:
                default:
                {
                    return;
                }
            }

            /* report check, with debounce level set to last finished state, tested flag must not be
               handled, because no reset will happen, only fault level must be transfered from the
               present status
               Use attribute "DSM_ATTR_NO_RUN" to prevent setting of run flag
               DSM_ResetDebounce is no indication for a active diagnostic function, not at all */
            stUpdt = DSM_RepCheckInt(CName
                        , DSM_GetSFCExtFL(stDFC)
                        , 0
                        , stDebRep
                        , DSM_ATTR_NO_RUN
                        , TRUE
                        , stDebOld
                        , stDebNew
                        , 0  // stLstRprtEveOld is irrelevant for DDRC debounce
                        , 0  // stLstRprtEveNew is irrelevant for DDRC debounce
                        );

            if (stUpdt == FALSE)
            {

                DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

                if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
                {
                    /* drop the event by leaving the loop */
                    stUpdt = TRUE;
                    DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 *  Reset predebouncing of check based on fault level
 *
 *  This function will reset the debounce based on fault level. If reported fault level < 50% then
 *  debounce state is set to debounced OK and if fault level >= 50% then debounce state is set
 *  to debounced defect . By default tested flag is set. The stAttrib == DSM_ATTR_NON_AUTO option
 *  can be used to override default tested flag setting. This function resets the timer
 *  of the predebouncing to inactive. The debounce function will then start the timer new and
 *  handle the states if necessary during the next call.
 *
 *  This function can not be used for checks with Mode NO_DEBOUNCE !!!
 *
 * \param            CName    = Name of fault check = reference constant of DSM_DFCType
 * \param            stResult = defect status 0 - 15 (0 to 7 ok, 8 to 15 defect)
 * \param            stAttrib = test conditions
 * \return           void
 * \seealso          DSM-API Description
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_ResetDebRep
    (
        DSM_DFCType CName        /* Reference for Check */
        ,uint        stResult    /* defect status       */
        ,uint        stAttrib    /* Attribute parameter */
    )
{
    uint32  stDebNew;   /* buffer for state bits             */
    uint32  stDebOld;
    uint32  stClbDisblMsk;
    uint    numCheck;   /* local buffer for the check number */
    uint    stDebRep;   /* Debounce state to report          */
    uint    stTst;      /* Tested status                     */
    uint8   dfcDebTyp;
    bool    stUpdt;
    bool    writeDdrc;
    uint32 myCnt;


    numCheck = CName.id;
    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numCheck);

    if ( /* ignore reports from static unused DFCs completely */ 
        (!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
        &&(numCheck != 0u)
       )
    {
        stTst    = DSM_TST_NOT_READY;         /* Initialise tested flag           */
        stDebRep = DSM_DEBOUNCE_PERCENT_00;   /* Initialise to debounce 0%        */
        stDebNew = 0;                         /* Initialise state bit buffer to 0 */

        dfcDebTyp = DFC_GetDfcDebType((uint16)numCheck);

        if (stResult >= DSM_FAULT_PERCENT_50)
        {
            /* Reset debounce to defect if reported fault level is >= 50% */
            stDebRep = DSM_DEBOUNCE_PERCENT_100;
            /* Set last debounced flag to fault in debounce ram */
            SetDebLastRes(stDebNew);
        }

        /* handle tested flag */
        if((stAttrib & DSM_ATTR_NON_AUTO) > 0u)
        {
            /* non automatic recognition, take the handled result */
            if ((stAttrib & DSM_ATTR_TESTED) > 0u)
            {
                stTst = DSM_TST_READY;
                /* Set tested flag in debounce ram */
                SetDebTst(stDebNew);
            }
        }
        else
        {
            /* Set tested flag by default if non auto recognition is not set */
            stTst = DSM_TST_READY;
            /* Set tested flag in debounce ram */
            SetDebTst(stDebNew);
        }

        myCnt = 0;
        stUpdt = FALSE;
        while (stUpdt == FALSE)
        {
            uint32  stDebNewUpdt;
            uint    stTstUpdt;


            stDebNewUpdt = stDebNew;
            stTstUpdt = stTst;

            switch(dfcDebTyp)
            {
                /* get the status of this fault check
                 * this status defines the desired DDRC_st transition.
                 * We do not detect an interfering change which is restricted to DFC_st before RepCheck() reads.
                 * However a change on DDRC_st from now on blocks the update.
                 * */
                case DSM_DEB_LARGE:
                {
                    stDebOld = ctPreDeb(numCheck);

                    /* If tested flag was already set it cannot be reset even by non-auto report */
                    if ((GetDebTst(stDebOld)) > 0uL)
                    {
                        stTstUpdt = DSM_TST_READY;
                        /* Set tested flag in debounce ram */
                        SetDebTst(stDebNewUpdt);
                    }

                    /* set all timer bits in the debounce ram, test active bit is reset, last debounced
                       flag is set based on reported fault level, tested flag is set based on stAttrib
                       option */
                    stDebNewUpdt = stDebNewUpdt | DSM_CHECK_DEB_TI_MAX;
                    writeDdrc = TRUE;

                    break;
                }

                case DSM_DEB_SMALL:
                {
                    stDebOld = ctPreDebSmall(numCheck);

                    /* If tested flag was already set it cannot be reset even by non-auto report */
                    if ((GetDebSmTst(stDebOld)) > 0u)
                    {
                        stTstUpdt = DSM_TST_READY;
                        /* Set tested flag in debounce ram */
                        SetDebTst(stDebNewUpdt);
                    }

                    /* set all timer bits in the debounce ram, test active bit is reset, last debounced
                       flag is set based on reported fault level, tested flag is set based on stAttrib
                       option. Shift by 16 because status bits are from 32 bit value */
                    stDebNewUpdt = ((stDebNewUpdt >> 16u) | DSM_CHECK_DEBSM_TI_MAX);
                    writeDdrc = TRUE;

                    break;
                }

                case DSM_DEB_AUTOSAR:
                case DSM_DEB_NATIVE:
                default:
                {
                    /* trigger at least a native report, as this API did before multicore */
                    stDebOld = 0;
                    stDebNewUpdt = 0;
                    writeDdrc = FALSE;
                    break;
                }
            }

            /* Low level report with debounced reset to ok or defect state along with new fault level */
            stUpdt = DSM_RepCheckInt(CName
                        , stResult
                        , stTstUpdt
                        , stDebRep
                        , stAttrib
                        , writeDdrc
                        , stDebOld
                        , stDebNewUpdt
                        , 0  // stLstRprtEveOld is irrelevant for DDRC debounce
                        , 0  // stLstRprtEveNew is irrelevant for DDRC debounc
                        );

            if (stUpdt == FALSE)
            {

                DFC_CntCllsn(&DFC_nrCllsnReport, &myCnt, (uint16)CName.id);

                if (myCnt > DFC_REPORT_ROLLBACK_LIMIT)
                {
                    /* drop the event by leaving the loop */
                    stUpdt = TRUE;
                    DFES_MON(DSM_ROLLBACK_LIMIT, CName.id, 0);
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
