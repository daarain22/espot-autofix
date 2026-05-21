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
 *             DSM - Legacy interface: Report of fault path status
 *
 *
 * \scope      API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfp_inf.h"
/*
 ***************************************************************************************************
 * Interface functions
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Report status of fault path
 *
 * The reported path status is mapped to the assigned checks. Path gloabal flags are set in all
 * assigned checks. For not available informations defaults are assigned. The logical fault
 * state is translated in fault levels 0 and 15 and the debounce level is set to the same value.
 *
 * If fault types are set for which no check is assigned, they will get lost
 *
 * \param            number of fault path which is reported
 * \param            status of the reported fault path
 * \return           void
 * \retval           void
 * \retval
 * \seealso
 * \usedresources    assigned checks and their fault code memory entries
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepSfp(uint numPath, DSM_SfpType stPath)
/* MISRA RULE 110 VIOLATION: Data types of legacy interface can not be changed
                             whithou losing compatibility. A mask realisation of the macros
                             is not possible, because the typ field is used also for writing.
                             This is not possible with masks and macros                           */
{
    uint        stTyp;                  /* buffer for fault types                                 */
    uint        stCyf;                  /* buffer for cycle flag                                  */
    uint        ctTyp;                  /* counter for type loop                                  */
    uint        numFltLvl;              /* fault level to report                                  */
    DSM_DFCType numCheck;               /* number of the assigned check                           */


    /* extract type and test state into local variable to speed up loop                           */
    stTyp = stPath.Typ;
    stCyf = stPath.Zyf;

    for(ctTyp = 0; ctTyp < 4u; ctTyp++)  /* scan all assigned checks                              */
    {
        /* get the assigned check number for type */
        numCheck.id = DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if((uint)numCheck.id > 0u)             /* only if really a check is assigned              */
        {
            numFltLvl = 0;              /* set fault level to default value                       */
            if((stTyp & 0x01u) > 0u)      /* if actual fault type is defect report fault level 15 */
            {
                numFltLvl = 15;
            }

            /* report the fault check with result and tested state:                               */
            DSM_RepCheck(   numCheck     /* Check reference                                       */
                          , numFltLvl    /* stResult                                              */
                          , stCyf        /* stTst                                                 */
                          , numFltLvl    /* stDeb                                                 */
                          , 0            /* stAttrib                                              */
                        );
        }

        stTyp = stTyp >> 1u;              /* brings next fault type into test position             */
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
