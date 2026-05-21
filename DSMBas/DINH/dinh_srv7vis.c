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

#include "common.h"           /* Project definitions                                            */
#include "dinh_inf.h"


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
 * Monitoring of fault event storage to update FId and DSQ status regarding Service 7 visibility
 * The update of the Service$07 visibility information shall be halted during the FCM clear/Reinit
 * tranistion phases are active to ensure that conflicting updates/writes are not performed.
 * No lock while writing to the FId/DSQ Service$07 visibility status is necessary as long as all
 * writers are serialized by central cooperative DSM actor.
 *
 * \param      none
 * \return     node
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_UpdtSrv7Vis(void)
{
    __PRAGMA_USE__dsm__1_5ms__RAM__x16__START
    static  uint16 ctScanLoop; /* static buffer to store next scan element                        */
    static  uint16 idxStatic;  /* static buffer loop index                                        */
    __PRAGMA_USE__dsm__1_5ms__RAM__x16__END
    __PRAGMA_USE__dsm__1_5ms__RAM__x1__START
    static  bool   stTra;      /* static buffer to record if new affected FId/DSQ come            */
    __PRAGMA_USE__dsm__1_5ms__RAM__x1__END
    uint16         idx;        /* local loop index                                                */
    uint16         numFId;     /* buffer for assigned Fid number                                  */
    uint16         numDSQ;     /* buffer for DSQ number                                           */
    uint16         numDSQPrvd; /* buffer for provided DSQ number                                  */
    uint16         idxCheck;   /* buffer for assigned Check number                                */
    uint8          inhLimit;   /* buffer for the used inhibit limit                               */

    /* Service$07 visibility to be computed only when the transition jobs (Eg: the FCM clear
      or Reinit) are not running to ensure data consistency with multiple writers */
    if(DSMAUX_stTranGlbJob == DSM_TRAN_IDLE)
    {
        if(ctScanLoop < (uint16)DFES_numEntries)
        {
            /* Get if the entry is visible to Service $07 (Only decentral visibilty concept
               supported in MDG1) -- Even filtered entries are selected in case of TCSORT */
            if(DFES_IsVisible(ctScanLoop, DFES_VIS_CLS_OBD, DFES_VIS_ST_SERVICE07, DFES_VIS_FLT_ALL) > 0u)
            {
                /* Get the DFC number corresponding to the service $07 visible entry */
                idxCheck = numChk(ctScanLoop); /* Direct access to DFES array due to lack of a suitable interface */

                /* check if scan already started for this check */
                if (idxStatic == 0u)
                {

                    /* from start offset of selected check */
                    idxStatic = DINH_numOffset[idxCheck];
                }

                /* repeat for all FIds which belong to this check */
                if (idxStatic  < DINH_numOffset[idxCheck + 1u])
                {
                    /* get the number of the assigned FId */
                    numFId = DINH_adFId[idxStatic];

                    /* get the inhibit limit */
                    inhLimit = DINH_GetInhLimits(idxStatic);

                    /* if a FId is assigned (!= unassigned)
                       and inhibit limit is neither tested nor NotTested nor NoInhibit */
                    if (   (numFId > 0u)
                        && (inhLimit != InhLimit_Tested)
                        && (inhLimit != InhLimit_NotTested)
                        && (inhLimit != InhLimit_DFC_No_Inhibit)
                        )
                    {
                        /* if not service 7 visibility already set */
                        if(DINH_GetFIdSrv7Visibility(numFId) == 0u)
                        {
                            /* set service 7 visibility flag in inhibit state */
                            DINH_SetFIdSrv7Visibility(numFId);
                            /* mode7 visibility calcualtion is still in progress (transient) */
                            stTra = TRUE;

                            /* set service 7 visibility in all provided DSQs for this FId */
                            for
                            (
                                /* from start of actual FId to start of next FId */
                                idx = DINH_idxOfsPrvdDSQ[numFId]
                              ; idx < DINH_idxOfsPrvdDSQ[numFId + 1u]
                              ; idx++
                            )
                            {
                                /* get the provided DSQ number */
                                numDSQ = DINH_numPrvdDSQ[idx];

                                /* set service 7 visibility flag in DSQ state */
                                DINH_SetDSQSrv7Visibility(numDSQ);
                            }

                        }
                    }

                    /* increment static counter to scan next FId in the next cycle */
                    idxStatic++;
                }
                else
                {
                    /* set static counter to zero to scan the first FId  */
                    idxStatic = 0;

                    /* increment counter to scan next entry next time */
                    ctScanLoop++;
                }
            }
            else
            {
                /* set static counter to zero (for safety) */
                idxStatic = 0;

                /* increment counter to scan next entry next time */
                ctScanLoop++;
            }

        }
        else if (((uint16)((ctScanLoop + DSM_ctCfgDFCMax) - DFES_numEntries)) < DSM_ctCfgDSQMax)
        {
            /* scan all DSQs to mark all dependent FIDs */
            numDSQ = (uint16)((ctScanLoop + DSM_ctCfgDFCMax) - DFES_numEntries);

            /* check DSQ for service 7 visibility */
            if(DINH_GetDSQSrv7Visibility(numDSQ) > 0u)
            {
                /* check if scan already started for this check */
                if (idxStatic == 0u)
                {
                    /* Get from the inhibit pointer array the start value of the loop */
                    idxStatic = DINH_numOffset[numDSQ];
                }

                /* compare with end value of the loop based on the signal quality name */
                if (idxStatic  < DINH_numOffset[numDSQ + 1u])
                {
                    /* get the number of the assigned FId */
                    numFId = DINH_adFId[idxStatic];

                    /* get the inhibit limit */
                    inhLimit = DINH_GetInhLimits(idxStatic);

                    /* if a FId is assigned (!= unassigned) and
                       inhibit limit is not equal to No_Inhibit */
                    if((numFId > 0u) && (inhLimit != InhLimit_DSQ_No_Inhibit))
                    {
                        if (DINH_GetFIdSrv7Visibility(numFId) == 0u)
                        {
                            /* set service 7 visibility flag in inhibit state */
                            DINH_SetFIdSrv7Visibility(numFId);
                            /* mode7 visibility calcualtion is still in progress (transient) */
                            stTra = TRUE;

                            /* set service 7 visibility in all provided DSQs for this FId */
                            for
                            (
                                idx = DINH_idxOfsPrvdDSQ[numFId]     /* from start of actual FId*/
                              ; idx < DINH_idxOfsPrvdDSQ[numFId + 1u]/* to start of next FId    */
                              ; idx++
                            )
                            {
                                /* get the provided DSQ number */
                                numDSQ = DINH_numPrvdDSQ[idx];

                                /* set service 7 visibility flag in DSQ state */
                                DINH_SetDSQSrv7Visibility(numDSQ);
                            }
                        }
                    }

                    /* increment static counter to scan next FId in the next cycle */
                    idxStatic++;
                }
                else
                {
                    /* set static counter to zero for next FES entry */
                    idxStatic = 0;

                    /* increment counter to scan next entry next time */
                    ctScanLoop++;
                }
            }
            else
            {
                /* set static counter to zero (for safety) */
                idxStatic = 0;

                /* increment counter to scan next entry next time */
                ctScanLoop++;
            }
        }
        else if (((uint16)((ctScanLoop
                         + DSM_ctCfgDFCMax + DSM_ctCfgDFCMax) - (DFES_numEntries + DSM_ctCfgDSQMax)))
                 < (uint16)DSM_ctCfgDSQMax)
        {
            /* scan all DSQs to mark all dependent DSQs */
            numDSQ = (uint16)((ctScanLoop
                            + DSM_ctCfgDFCMax + DSM_ctCfgDFCMax) - (DFES_numEntries + DSM_ctCfgDSQMax));

            /* check for service 7 visibility */
            if (DINH_GetDSQSrv7Visibility(numDSQ) > 0u)
            {

                /* get from the local inhibit pointer array the start and end value of the loop,
                   based on the signal quality name */
                for
                (   /* from start of actual signal quality */
                    idx = DSQ_idxOfsDSQLclInh[numDSQ - DSM_ctCfgDFCMax]
                    /* to start of next signal quality     */
                  ; idx < DSQ_idxOfsDSQLclInh[(numDSQ + 1u) - DSM_ctCfgDFCMax]
                  ; idx++
                )
                {
                    /* get the number of the local inhibited DSQ */
                    numDSQPrvd = DSQ_numDSQLclInh[idx];

                    /* only if not already set */
                    if (DINH_GetDSQSrv7Visibility(numDSQPrvd) == 0u)
                    {
                        /* set service 7 visibility flag */
                        DINH_SetDSQSrv7Visibility(numDSQPrvd);
                        /* mode7 visibility calcualtion is still in progress (transient) */
                        stTra = TRUE;
                    }
                }
            }

            /* increment counter to scan next entry next time */
            ctScanLoop++;
        }
        else
        {
            /* set static counter to zero (for safety) */
            idxStatic = 0;

            /* reset local index to start next cycle with first entry */
            ctScanLoop = 0;

            if (!stTra)
            {
                /* Set indication status of the first completed calculation of mode7 visibility */
                DINH_stMod7VisyCmpl = TRUE;
            }
            stTra = FALSE;
        }
    }
    else
    {
        /* set static counter to zero (for safety) */
        idxStatic = 0;

        /* reset local index to start next cycle with first entry */
        ctScanLoop = 0;
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END


/**
 ***************************************************************************************************
 * This function resets the Service $07 related information in all the DSQs and FIds, including the
 * information that is part of the DSM2SG interface. This function is called during the ReInit by the
 * DINH_ReInit handler or in case of FCM clear. Thus, this runs exclusive
 * to the other writer DINH_UpdtSrv7Vis() and hence, can update the FId/DSQ Service$07 info without
 * any locks.
 * \param      void
 * \return     void
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_ClrSrv7Info(void)
{
    uint16 idx;

    /* Reset indication status of the first completed calculation of mode7 visibility */
    DINH_stMod7VisyCmpl = FALSE;

    /* reset the service 7 visibility for all DSQs */
    for(idx = 0; idx < (uint16)(((DSQ_NUM_MAX - DSM_NUM_DFC_MAX) / 16u) + 1u); idx++ )
    {
        DINH_ClrDSQSrv7VisWord(idx);
    }

    /* reset the service 7 visibility for all FIds */
    for(idx = 0; idx < (uint16)((DSM_NUM_INH_MAX / 16u) + 1u); idx++ )
    {
        DINH_ClrFIdSrv7VisWord(idx);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
