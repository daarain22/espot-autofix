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
 * Get Status of fault path
 *
 * Get the status of all checks assigned to the handled fault path and combine them
 * to the legacy fault path status.
 *
 * param            fault path number
 * \return          Status of the fault path as DSM_SfpType (also alias SfpType for compatib. av.
 * \retval
 * \retval
 * \seealso
 * \usedresources    assigned check status
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
DSM_SfpType DSM_GetSfp(uint numPath)
{
    uint ctTyp;                  /* counter for type loop                                 */
    uint numCheck;               /* number of the assigned check                          */
    uint tested;                 /* DFC was tested in this driving cycle                  */
    uint err_tested = 0u;        /* DFC has found error in this driving cycle             */
    DSM_SfpType stPath;          /* buffer for assembling the status                      */


    /* init status to all bits not set  (except Zyf/Zpf)  */
    stPath.Erf      = 0u;
    stPath.Reserved = 0u;
    stPath.Be       = 0u;
    stPath.Ekd      = 0u;
    stPath.Zkd      = 0u;
    stPath.Bak      = 0u;
    stPath.Clr      = 0u;
    stPath.Typ      = 0u;
    stPath.Mem      = 0u;
    stPath.Run      = 0u;
    stPath.Chg      = 0u;

    stPath.Zyf      = 1u;      /* init Zyf                                                */
    stPath.Zpf      = 1u;      /* init Zpf (with slightly modified behaviour - Ok-tested) */

    /* SW adapter (not existing fault path) is allowed without any assigned DFCs -> (E=0, Z=1)   */

    ctTyp = 4;
    do
    {
        ctTyp--;                        /* scan all assigned checks                              */
        /* get the assigned check number for type */
        numCheck = DSM_DfpToDFC[(numPath * 4u) + ctTyp];
        if(numCheck > 0u)               /* only if really a check is assigned                    */
        {
            uint stDFC;
            uint stMem;


            DSM_LCK_START();
            /* (stDFC + stMem) consistency is necessary */
            stDFC = DFC_st[numCheck];
            stMem   = DFC_GetStMem(numCheck);
            DSM_LCK_END();

            /* AND of all contributing DFC tested flags (initalized with 1)                      */
            tested = (((stDFC & DSM_ST_CHECK_INT_TST_MSK) > 0u) ? 1u : 0u);
            if(!(tested > 0u))
            {
                stPath.Zyf = 0u;  /* sensible to listed, but not supported fault types       */
                                      /* legacy interface always ok since single Zyf in interface*/
            }
            /* AND of all contributing DFC tested since clear flags (initalized with 1)
             * semantic changes slightly with multicore TSC and stRdy */
            if((stDFC & DSM_ST_CHECK_INT_TSC_MSK) == 0u)
            {
                stPath.Zpf = 0u;
            }
            /* OR of all contributing DFC mem flags (initalized with 0) */
            if(stMem > 0u)
            {
                stPath.Mem = 1u;
            }

            /* Are there more Flags to support? If functions need more they shall update to
               new interface? getErf, getZyf with simpler implementation                         */

            /* now handle fault status */

            /* OR of all contributing DFC debounced error flags (initalized with 0)              */
            /* due to for loop priority for max fault type  (max, min, sig, npl)                 */
            if((stDFC & DSM_ST_CHECK_INT_LDF_MSK) > 0u)
            {
                /* set the assigned fault type and the global path error flag                    */
                /* type priority by execution sequence                                           */
                stPath.Typ = 0x01u << ctTyp;
                stPath.Erf = 0x01u;
                err_tested |= tested;       /* any proven error from this driving cycle?         */
            }
        }
    }
    while ( (uint)ctTyp > 0u);

    /* set Z-Flag if any DFC has detected a fault during this driving cycle                      */
    if (err_tested > 0u)
    {
        stPath.Zyf = 1u;
    }

    return(stPath);
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
