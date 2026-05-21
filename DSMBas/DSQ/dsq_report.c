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
 *  DSM - Diagnostic Signal QUality API
 *
 *  This function reports new quality levels and triggers an according update of inhibit handler
 *  if required
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* no configuration headers are allowed here, because the lib cant be adopted to them             */
#include "common.h"       /* Project definitions                                                */
#include "dsq_inf.h"


/**
 ***************************************************************************************************
 * Interface function for report of signal Quality/Status to the DSM.
 *
 * Report of the signal quality of the assigned message to enable
 * Inhibit reactions based on signal quality.
 *
 * The quality level must be assigned after the following rule:
 * 0 = signal with full quality
 * 4 = reduced signal quality
 * 8 = replacement value from model instead original signal
 * 12 = fixed replacement value
 * 15 = undefined signal value
 *
 * \param            Name of status = name from defineSignalQualiy
 * \param            Quality value
 * \return           void
 * \retval           -
 * \seealso          Software API description
 * \usedresources    nothing
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_RepSignalQuality
    (
        DSM_DSQType SQName          /* Reference for signal quality                               */
      , uint        stQuality       /* Quality of signal                                          */
    )
{
    uint16  numIdx;                 /* index number                                               */
    uint8   stQualityOld;           /* temporary buffer for stored status                         */
    uint8   locCntIdx;              /* index to current "active inhibit update" counter           */
    bool    ScannedByMon;           /* Flag to indicate if the DSQ is already scanned by the inhibit
                                       monitoring in the scan phase of the current run/cycle      */

    /* move index to temporary variable */
    numIdx = SQName.id;

    /* Is a range check [0,15] for stQuality necessary? If yes, do we limit it to max value or
       just mask out the bits in the higher nibbles? For now, keep the runtime low and rely on the
       user providing correct inputs since no real "harmful" impact  */

    /* check if index is in allowed range */
    if((numIdx >= DSM_ctCfgDFCMax) && (numIdx < DSM_ctCfgDSQMax ))
    {
        /* calculate the offset in the status array: DSQ number - Max. DFC number                 */
        numIdx = numIdx - DSM_ctCfgDFCMax;

        /* get the old Quality from array */
        stQualityOld = DSQ_st[numIdx];

        /* check if relevant change has occurred */
        if((uint8)stQuality != stQualityOld)   /* if something has changed                        */
        {
            /* Obtain the DSM lock */
            DSM_MEAS_LCK_START( DSQ_REPORT_1);

            /* remember, that [potential] inhibit change in progress - increment current counter  */
            locCntIdx = DINH_InctFidUpds();

            /* store changed value into the status array
             * [even in case of no real change - check not locked - no harm is done
             *  any change "missed" due to "racing" is no real miss - can not be avoided! ]       */
            DSQ_st[numIdx] = (uint8) stQuality;

            /* Compute ScannedByMon here under lock */
            ScannedByMon = (bool)(SQName.id <= DINH_numInhSrcScnd);

            /* Release the DSM lock for DSQ_st update */
            DSM_MEAS_LCK_END( DSQ_REPORT_1);

            /* call inhibit handler update */
            DINH_UdtDSQInh(SQName.id, (uint8)stQuality, stQualityOld, ScannedByMon);

            /* inhibit update finished - decrement referenced counter */
            DINH_DecFidUpds(locCntIdx);
        }
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
