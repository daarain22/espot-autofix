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
#include "dsmdur_inf.h"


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
 * DFES specific counter handling of DSMDUR.
 *
 * The eventual counter events are passed as parameters. For each DFES entry the enable conditions
 * are evaluated (and also the reset conditions). After that for each counter of the entry it is
 * checked whether an increment or reset is necessary.
 * This function is located within a library. If this function is not reffered to within the
 * dsmdur_conf.c it is not linked to the project and therefore the code will be automatically
 * omitted (at least this is the plan).
 *
 * !!! You may call this function only in context of central cooperative DSM actor !!!
 *
 * \param     uint stEvnt = actual eventtypes
 * \return    void
 * \usedresources
 ***************************************************************************************************
 */

#if (DSMDUR_NUM_DFES_CNT > 0)
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDur_HandleDFESCnt(uint stEvnt)
{
    uint     idxDFES;      /* loop index for DFES scan */
    uint     idx;          /* loop index for counters */
    uint     stEnCond;     /* status of enable conditions                                         */
    uint     stRstCond;    /* status of reset conditions                                          */
    uint     stEna;        /* buffer for new enable status                                        */
    uint     stRst;        /* buffer for actual rest status                                       */
    uint     stEntry;      /* buffer for entry status                                             */


    for(idxDFES = 0; idxDFES < (uint) DFES_numEntries; idxDFES++)
    {
        /* fetch status of entry  */
        stEntry = SrvB_GetBitField(DFES_stEntry[idxDFES]
                                  ,DFES_ST_ENTRY_POS
                                  ,DFES_ST_ENTRY_LEN);


        /* only if Entry is used */
        if(stEntry > (uint) DFES_ST_ENTRY_PRIV_ALLOC_FRZ)
        {

            /**************************************************************************************/
            /* evaluate entry specific enable conditions onditions                                */

            /* copy Tester visibility summary into lower byte */
            stEnCond  = (DFES_GetOutState(idxDFES) & 0x00FF);

            /* copy the lamp status into upper byte */
            stEnCond |= ((uint) DFES_OutLamps[idxDFES] << 8);


            /**************************************************************************************/
            /* Loop over all counters of the entry                                                */

            for(idx = 0; idx < (uint) DSMDur_numDFESCnt ; idx++)
            {
                /* evaluate the new enable status */
                stEna    =  (stEnCond & DSMDur_GetDFESEnaCal(idx)) > 0u;

                /* evaluate the counter specific reset conditions */
                stRstCond = 0;
                /* condition not enabled */
                if(stEna == (uint) FALSE)
                {
                    stRstCond  |= (uint) DSMDUR_RST_NO_ENA;
                }
                stRst = (stRstCond & DSMDur_GetDFESRstCal(idx)) > 0u;

                /* now handle evaluated status and count events */
                if(stRst > 0u)
                {
                    /* reset of counter necessary */
                    (DSMDur_adDFESCnt[idx])[idxDFES] = 0;
                }
                else if(  (stEna > 0u)                                     /* if enabled          */
                        &&((stEvnt & DSMDur_GetDFESEvntCal(idx)) > 0u))    /* and counter event   */
                {
                    /* counter increment */
                    if(((DSMDur_adDFESCnt[idx])[idxDFES]) < DSMDUR_LIM_DFES)
                    {
                        ((DSMDur_adDFESCnt[idx])[idxDFES]) ++;
                    }
                }
                else
                {
                    /* greetings to misra */
                    ;
                }
            }  /* end if entry status */
        }
    } /* end for all dfes entries */
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
#endif /* DSMDUR_NUM_DFES_CNT */
