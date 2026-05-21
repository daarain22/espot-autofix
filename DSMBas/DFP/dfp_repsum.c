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
 *             DSM - Legacy interface: Get copy of fault path status
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/* local defines */
/* in order to be robust against data faults (missing DFP_ZZZ as termination) limit list size     */
/* documentation problem - might be changed to configurable value                                 */
#define SF_MAXLENGTH  15u

/* replacement for missing DFP-IDs in current project configuration -
    had been  0 = DFP_AAA (DAMOS 2.x), now -999 (DAMOS 3.x)                                       */
#define DAMOS_MISSING_VERB   0xFC19u

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "dfp_inf.h"


/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * compute (and store) accumulated fault path (given by list of DFPs).
 *
 * If all DFPs in list are computed (Z-Flag set) the resulting DFP's Z-Flag is set
 * If any DFP in list has an E-Flag set the the resulting DFP's E-Flag is set
 * The first DFP in the list is the resulting DFP
 * The DFP list is DFP_ZZZ terminated (0 or DFP_AAA have no effect).
 *
 *
 * \param           list of DFPs
 * \return          void
 * \retval
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void dfp_repSum(const uint16 *pSFArray)
{
    uint sfIndex;
    uint dfpLoc;
    bool eLoc, zLoc;
/* MISRA RULE 110 VIOLATION: Data types of legacy interface can not be changed
                             whithout losing compatibility. A mask realisation of the macros
                             is not possible, because the typ field is used also for writing.
                             This is not possible with masks and macros                           */
    SfpType sfpLoc;
    eLoc = FALSE;
    zLoc = TRUE;


    for (sfIndex=1; sfIndex<SF_MAXLENGTH; sfIndex++)
    {
        dfpLoc = pSFArray[sfIndex];
        /* break on SF end condition: DFP_ZZZ or higher */
        if (dfpLoc >=  ((uint)DSM_ctCfgDFPMax-1u))  /* DFP_ZZZ = DSM_ctCfgDFPMax-1  > 0 i.e. uint  */
        {
            if (dfpLoc != DAMOS_MISSING_VERB)
            {
                /* MISRA RULE 58 VIOLATION: usage of break operator to leave loop in a fast way */
                break;
            }
        }
        else    /* DFP_AAA == 0 has no special meaning - no treated via  DAMOS_MISSING_VERB       */
        {
            /* generating local error (by OR) and cycle (by AND) flag */
            if (0u != (uint)getErf(dfpLoc))
            {
                eLoc = TRUE;
            }
            if (0u == (uint)getZyf(dfpLoc))
            {
                zLoc = FALSE;
            }
        }
    }
    /* preparing repSfp for summary DFP */
    dfpLoc = pSFArray[0];
    sfpLoc = getSfp(dfpLoc);
    if (FALSE != eLoc)
    {
        /* MISRA RULE 42 VIOLATION: usage of comma operator to allow multiple
           operations within a simple instruction */
        setErfMax(sfpLoc);

    }
    else
    {
        /* MISRA RULE 42 VIOLATION: usage of comma operator to allow multiple
           operations within a simple instruction */
        clrErfTyp(sfpLoc);      /* all partial fault are represented by max-fault type            */
    }
    if (FALSE != zLoc)
    {
        setSfpZyf(sfpLoc);
    }
    else
    {
        clrSfpZyf(sfpLoc);      /* at least try to reset the tested information (ignored by DFES) */
    }
    repSfp(dfpLoc, sfpLoc);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
