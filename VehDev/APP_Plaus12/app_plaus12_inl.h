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


#ifndef _APP_PLAUS12_INL_H
#define _APP_PLAUS12_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__vehdev__20ms__RAM__x32__START
/* Static state for plausibility APP1/APP2 to freeze in case of error in signalpath */
 static uint stCheckOld;
__PRAGMA_USE__vehdev__20ms__RAM__x32__END

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE void APP_Plaus12(sint16 uRaw1, sint16 uRaw2)
    {
    /* Local state for check result of SRC */
    uint   stCheckResult;

    /* Local signal value APP1 in range of APP2 */
    sint16 uRaw1half;
    /* Local value for current difference in signalvoltage APP1/APP2 */
    sint16 uDiff;
    /* Local value for maximum difference in signalvoltage APP1/APP2 */
    sint16 uDiffMax;
    /* Local value for minimum of APP1/APP2 in range of APP2 */
    sint16 uMin12half;

    /* Calculating Sensor 1 Signal in resolution of Signal 2 */
    uRaw1half = SrvB_MulDiv16(uRaw1, FACT_RES_REV, (sint32) APP_dRawSigFac_C);

    /* Calculating difference of sensor signals */
    uDiff = SrvB_AbsDiff16( SrvB_Max_S16( uRaw1half, APP_uSyncMin_C),
                            SrvB_Max_S16 ( uRaw2, APP_uSyncMin_C)
                          );
    APP_uDiff_mp = uDiff;

    /* Calculating maximum allowed difference */
    uMin12half = SrvB_Min_S16 ( uRaw1half, uRaw2 );

    APP_uMin12half_mp = uMin12half;

    uDiffMax = SrvX_IpoCurveS16(uMin12half,
                                APP_uSync_CUR);
    APP_uDiffMax_mp = uDiffMax;

    /* Reporting violation of Plausibility to DSM if permitted*/

    if(DSM_GetDscPermission(FId_APPSyncChk) != FALSE)
        {
        if (uDiff > uDiffMax)
            {
            stCheckResult = APP_PLASIGDEF;
            }
        else
            {
            stCheckResult = APP_PLASIGOK;

            }
        /* if signal path is not temp. defect use check result */
        if ((DSM_GetDscPermission(FId_APPSyncSigProv) != FALSE) && (APP_stNTP==FALSE) )
            {
            stCheckOld    = stCheckResult;
            }
        /* else freeze check result*/
        else
            {
            stCheckResult = stCheckOld;

            }
        (void) DSM_DebRepCheck(DFC_SyncAPP,
                               stCheckResult,
                               0,
                               (uint32) DT);
        }
    /* stop debouncing of plaus errors if plaus check not permitted */
    else
        {
        if (DSM_GetDscPermission(FId_APPSyncDef) != FALSE)
            {
                /* not final defect and therefore it is allowed to clear DFC */
                DSM_ResetDebAndClearDFC(DFC_SyncAPP);
            }
        else
            {
                DSM_ResetDebounce(DFC_SyncAPP);
            }

        }

    }

#endif
