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
 *             DSM - Inhibit Handler: function which handles the event that state of check or
 *                                     quality changes
 *
 * \scope      INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h" /* Project definitions                                                      */
#include "dinh_inf.h"


/* The trip limits without tested flag which need special handling of the trip permission flags during
 * interrupted afterrun, in order to ensure that the inhibit remains active across trips, even without any
 * change in the DFC state */
#define INHLIM_TRIP_WO_TST   (((uint32)(1uL << InhLimit_Def50_Deb100_Trip)) | ((uint32)(1uL << InhLimit_Def100_Deb100_Trip)))

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Check whether inhibit condition has changed and update the inhibit status and counter array.
 *
 *  This function is called by the native interface if either the fault level, the debouncing
 *  level or the tested state has changed. For each (potentially) inhibited FId the fault check
 *  state must be checked separate because they may have different limit levels.
 *
 *  All different inhibit condition are mapped to bits, which are tested via inhibit limit mask.
 *
 * \param            idxCheck = Reference of current Check
 * \param            stCheckOld = Status word with old status
 * \param            stCheckNew = Statusword with new Result.
 * \param            ScannedByMon =True if the DFC is already scanned by the inhibit monitoring in
 *                                 its current run/cycle
 * \param            IsNxtTrip = True if the DFC state is already reset because of reinit/FCM clear and
 *                                  the current report belongs to the new KeyOnCycle/Trip
 * \return           void
 * \retval
 * \retval
 * \seealso
 * \usedresources   fid status and counter array, conflicts are solved by interrupt disable
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_UdtDFCInh
    (
        uint16  idxCheck       /* Reference for Check or signal quality                            */
      , uint32  stCheckOld     /* old status word of check                                         */
      , uint32  stCheckNew     /* new status word of check                                         */
      , bool    ScndByMon      /* Has the DFC already been scanned by DINH Monitoring              */
      , bool    IsNxtTrip      /* Has the DFC done its trip transition                             */
    )
{
    uint32  inhLimitOld;    /* set of all old inhibit conditions of current DFC (1:n encoded)     */
    uint32  inhLimitNew;    /* set of all new inhibit conditions of current DFC (1:n encoded)     */
    uint32  inhLimitChng;   /* set of all changed inhibit conditions of current DFC (1:n encoded) */
    uint32  inhMaskLimit;   /* current inhibit limit                                              */
    uint16  idx;            /* loop index                                                         */
    uint16  numFId;         /* buffer for assigned Fid number                                     */
    uint16  stFId;          /* Temporary variable to hold FID status                              */
    uint16  mask;           /* Mask to be used for updating the trip flags with minimal lock time */
    bool    stTripWOTst;    /* Flag to check if an update of the Next trip flag is required for the
                               special handling of the Defxx_Deb100_Trip limits */

    /* get all current inhibit conditions, new conditions and compute changes */
    inhLimitOld = DINH_EncodeInhibDFCState(stCheckOld);
    inhLimitNew = DINH_EncodeInhibDFCState(stCheckNew);
    inhLimitChng = inhLimitOld ^ inhLimitNew;

    stTripWOTst = (bool)(   /* DFC in new trip */
                            (IsNxtTrip != FALSE)
                            /* any of the Defxx_Deb100_Trip condition met */
                         && ((inhLimitNew & INHLIM_TRIP_WO_TST) > 0u)
                             /* Tested flag is 0 --> this condition is just to save some runtime, not functionally necessary */
                         && ((stCheckNew & DSM_ST_CHECK_INT_TST_MSK) == 0u)
                        );


    /* for all FID & inhibit limit: check for changes; if no changes possible -> skip
       Exception --> An update of the next trip flag is necessary even though there is no inhibit
       relevant change in the DFC state, to ensure that the trip condition is not wrongly released
       when the Defxx_Deb100_Trip limits are used */
    if ((inhLimitChng != 0uL) || (stTripWOTst != FALSE))
    {
        /* Get from the inhibit pointer array the start and end value of the loop based on the
          check name. The check number can be used direct for addressing
          because the inhibit pointers contain a fill element at the beginning and at the end */
        for
        (
            /* from start of current check up to start of next check */
            idx = DINH_numOffset[idxCheck];
            idx < (DINH_numOffset[idxCheck + 1u]);
            idx++
        )
        {
            /* get current inhibit mask */
            inhMaskLimit = ((uint32)(1uL << DINH_GetInhLimits(idx)));

            if ((inhLimitChng & inhMaskLimit) > 0uL)
            {
                /* get the number of the assigned FId */
                numFId = DINH_adFId[idx];

                /* if a Fid is assigned (!= unassigned) */
                if(numFId > 0u)
                {

                    mask = 0xFFFF; /* Initialize to avoid side effects */

                    /* Mark the dirty flag only if the DFC was already scanned by the monitoring
                       so that the "old" state is not used by monitoring for correcting the
                       FID status */
                    if(ScndByMon != FALSE)
                    {
                        /* indicate the change for the background monitoring by marking as dirty */
                        mask &= (uint16)(~DINH_MON_UNCHG_MSK);
                    }

                    /* since only 1 inhibit limit tested and changed: either new or canceled */
                    if ((inhLimitNew & inhMaskLimit) > 0uL)
                    {
                        /* Clear the trip bit(to indicate inhibit) if any of the TripLim is used */
                        if((inhMaskLimit & DINH_INHTRIPMASK) > 0uL)
                        {
                            mask &= (uint16)(~DINH_TRIPPRM_MSK);

                            /* Also clear the NextTrip bit if the DFC is already in the new trip */
                            if(IsNxtTrip != FALSE)
                            {
                                mask &= (uint16)(~DINH_NXTTRIPPRM_MSK);
                            }
                        }

                        /* begin atomic */
                        DSM_LCK_START();

                        stFId = DINH_stFId[numFId];     /* Take a copy of the FId status */

                        /* increment number of checks/qual. inhibiting this FId if not saturated */
                        if((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC)
                        {
                            DINH_IncInhCt(stFId);
                        }
                        else
                        {
                            /* Overflow of the inhibit counter, could be due to monitoring correction
                               or because more number of active inhibits than supported. But can't
                               distinguish the actual reason and hence, no action possible */
                        }

                        /* Update the trip bits based on the pre-computed state */
                        stFId &= mask;

                        DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                        /* end atomic */
                        DSM_LCK_END();
                    }
                    else
                    {
                        /* inhibit source vanished */
                        /* begin atomic!!!! make access to fid status array and counter
                           array atomic */
                        DSM_LCK_START();

                        stFId = DINH_stFId[numFId];     /* Take a copy of the FId status */

                        /* decrement number of checks/qual. inhibiting this FId if not saturated */
                        if(     ((stFId & DINH_CTINHSRC_MSK) != DINH_MIN_INHSRC) /* No Min saturation */
                             && ((stFId & DINH_CTINHSRC_MSK) != DINH_MAX_INHSRC) /* No Max saturation */
                          )
                        {
                            DINH_DecInhCt(stFId);
                        }

                        /*
                        if((stFId & DINH_CTINHSRC_MSK) > DINH_CTINHSRC_OFFSET)
                        {
                            Negative inhibit count, possibly violation of transition concept
                            which resulted in over taking of a faulty report by an Ok report
                            --> Trigger a monitoring event??
                        }
                        */

                        /* Update the dirty flag based on precomputed mask value */
                        stFId &= mask;

                        DINH_stFId[numFId] = stFId; /* Update the status with locally computed value */

                        /* end atomic */
                        DSM_LCK_END();
                    }
                }
            }

            /* If conditions for special handling of NextTrip bit are met */
            if(stTripWOTst != FALSE)
            {
                /* If the chosen inhibit limit activation condition is met  */
                if(((inhMaskLimit & inhLimitNew) & INHLIM_TRIP_WO_TST) > 0u)
                {
                    /* get the number of the assigned FId */
                    numFId = DINH_adFId[idx];

                    /* If an FId is assigned */
                    if(numFId > 0u)
                    {
                        /* Begin lock */
                        DSM_LCK_START();

                        /* Take a local copy of the FId status to ensure that intermediate values are not
                          published to the reader (The readers like DSM_GetDscPermission() access the status directly
                          without any lock) */
                        stFId = DINH_stFId[numFId];

                        /* Update the next trip bit so that the trip condition is carried also to the next cycle */
                        stFId &= (uint16)(~DINH_NXTTRIPPRM_MSK);

                        DINH_stFId[numFId] = stFId;

                        /* End lock */
                        DSM_LCK_END();

                    }
                }
            }
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END



/**
 ***************************************************************************************************
 *  Transforms the DFC state to an other encoding (1:n encoding of all inhibit limits)
 *
 *  This function is called as preparation for computing an inhibit limit.
 *  All different inhibit condition are mapped to bits, which can be tested via inhibit limit mask.
 *
 * \param            DFC_state
 * \param            MDF_state
 * \return           uint32 1:n encodes set of all current active inhibit conditions
 * \retval
 * \retval
 * \seealso
 * \usedresources   fid status and counter array, conflicts are solved by interrupt disable
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint32 DINH_EncodeInhibDFCState(uint32 dfc_state)
{
    uint32  encode_mask;    /* return value                                                       */

    encode_mask = DINH_INITMASK;
    if (( dfc_state & DSM_ST_CHECK_INT_MAXFLT_MSK) == 0uL)
    {
        encode_mask &= DINH_NOMFLMASK;
    }
    if (( dfc_state & DSM_ST_CHECK_INT_LDF_MSK) == 0uL)
    {
        encode_mask &= DINH_NOLDFMASK;
    }
    if (( dfc_state & DSM_ST_CHECK_INT_TST_MSK) == 0uL)
    {
        encode_mask &= DINH_NOTSTMASK;
        encode_mask |= DINH_NOTST_ORMASK;
    }

    /* if LSB of fault level FL0 is set (upper bit replaced by DA || LDF )   */
    if (( dfc_state & ((uint32)(1uL << (DSM_ST_CHECK_INT_FAULT_POS)))) > 0uL)
    {
        encode_mask |= DINH_FL0_ORMASK;
    }
    if (( dfc_state & DSM_ST_CHECK_INT_DA_MSK) > 0uL)
    {
        encode_mask |= DINH_DA_ORMASK;
    }
    return encode_mask;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
