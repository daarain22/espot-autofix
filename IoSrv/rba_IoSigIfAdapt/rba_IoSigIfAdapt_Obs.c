/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"

#include "obs.h"

#if (RBA_IOSIGIFADAPT_CFG_OBS_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

boolean Obs_Get (uint16 idSignal_u16, sint32* value_ps32)
{
    Std_ReturnType retVal;

    retVal = rba_IoSigObs_Get((rba_IoSigObs_idSignal_tu8)idSignal_u16, (rba_IoSigObs_xPhysResult_ts32*)value_ps32);

    return((retVal == E_OK) ? TRUE : FALSE);
}

boolean Obs_GetRaw(uint16 idSignal_u16, uint32* value_pu32)
{
    Std_ReturnType retVal;

    retVal = rba_IoSigObs_GetRaw((rba_IoSigObs_idSignal_tu8)idSignal_u16, (rba_IoSigObs_xRawResult_tu32*)value_pu32);

    return((retVal == E_OK) ? TRUE : FALSE);
}

uint32 Obs_GetErrorInfo(uint16 idSignal_u16)
{
    rba_IoSigObs_stErrResult_tu32 result_pu32;

    if (E_OK != rba_IoSigObs_GetErrorInfo((rba_IoSigObs_idSignal_tu8)idSignal_u16, &result_pu32))
    {
        // Report that the sensor is not present. This was the closest Mx17 error reaction which can be reused here.
        result_pu32 = OBS_ERR_MASK__UPDATED | OBS_ERR_MASK__SENSOR_NOT_PRESENT;
    }

    return(result_pu32);
}

boolean Obs_Reset(uint16 idSignal_u16)
{
    Std_ReturnType retVal;

    retVal = rba_IoSigObs_Reset((rba_IoSigObs_idSignal_tu8)idSignal_u16);

    return((retVal == E_OK) ? TRUE : FALSE);
}

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif
