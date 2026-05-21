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
 *              DSM - generates internal 200 ms time slot for time based HLC/FLC counting
 *              controls DFES based inhibits
 *
 * \scope       INT
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"         /* Project definitions                                              */
#include "dfes_inf.h"

__PRAGMA_USE__dsm__1_5ms__RAM__x8__START
bool   DFES_fcmTimeTrg;       /* Time trigger to scan fcm entries for FLC, HLC handling.
                                 used to create a 200ms invocation reduction of time trigger */
__PRAGMA_USE__dsm__1_5ms__RAM__x8__END

/**
 ***************************************************************************************************
 * This function is called in the 100 ms task and calls itself every 200 ms the counter update for
 * all DFES entries.
 * DFES based inhibits are evaluated.
 * The evaluation of EEP block storing requests is called (polling the request).
 * The value of DFES_xAsgnEnvAllDataSize (size of common DID section in env data)
 * is computed/refreshed.
 *
 * \param            void
 * \return           void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFES_100ms( void )
{
    uint idx;                            /* loop variable                                         */

    if(DFES_fcmTimeTrg == FALSE)         /* Fcm time trigger active                               */
    {

        /* update all entries */
        for(idx = 0; idx < (uint)DFES_numEntries  ; idx++)
        {
            /* check inhibit relevant change of DFES entry state
             * for efficiency the call might be reduced to the triggered cases */
            DFES_HandleInhOnChng((uint8) idx);
        }
    }
    else
    {
        /* initiate 200ms time trigger event in scan orders over all entries */
        DFES_SetTimeAllEntriesReq();
    }


    /* Update the EEP structure every 100ms. This function takes care of updating the
       clear request into the EEP block. This function will also update permanent
       DTCs if the feature is enabled  */
    DFES_PdtcWrite();

    /* evaluate whether this is the second call (only every 200 ms the processing happens) */
    DFES_fcmTimeTrg = !(DFES_fcmTimeTrg);

    /* update offset/start of DFC specific environment data --> calibration support */
#if (DFES_NUM_COMMON_ENV_DID > 0)
    DFES_xAsgnEnvAllDataSize = (uint8)DFES_GetSvcEnvDatLenDid(&DFES_xAsgnEnvAllSetsDid_CA[0],
                                                        DFES_NUM_COMMON_ENV_DID - 1,
                                                        DFES_numSizeEnvRAM);
#elif (DFES_NUM_COMMON_ENV_SIGNALS > 0)
    DFES_xAsgnEnvAllDataSize = (uint8)DFES_GetSvcEnvDatLen( &DFES_xAsgnEnvAllSetsSig_CA[0],
                                                     DFES_NUM_COMMON_ENV_SIGNALS - 1,
                                                     DFES_numSizeEnvRAM);
#else
    DFES_xAsgnEnvAllDataSize = 0;
#endif

}
__PRAGMA_USE__CODE__dsm__LowSpeed__END
