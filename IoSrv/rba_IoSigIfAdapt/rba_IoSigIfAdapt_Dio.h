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

#ifndef RBA_IOSIGIFADAPT_DIO_H
#define RBA_IOSIGIFADAPT_DIO_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_Dio.h"

#if (RBA_IOSIGIFADAPT_CFG_DIO_ACTIVE == STD_ON)

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) ||                                                               \
             (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) ||                                                               \
             (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

LOCAL_INLINE boolean Dio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16);
LOCAL_INLINE void Dio_Set(rba_IoSigDio_idSignal_tu16 idSignal_u16, boolean stSignal_b);
LOCAL_INLINE boolean Dio_GetBiDir(rba_IoSigDio_idSignal_tu16 idSignal_u16);
LOCAL_INLINE void Dio_SetBiDir(rba_IoSigDio_idSignal_tu16 idSignal_u16, boolean stSignal_b);
LOCAL_INLINE void Dio_SwitchOffFunc(rba_IoSigDio_idSignal_tu16 idSignal_u16);

// This function reads a digital signal referenced by the signal ID.
LOCAL_INLINE boolean Dio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    rba_IoSigDio_stSignal_tu8 stSignal_u8 = RBA_IOSIGDIO_STIDLE;
    (void) rba_IoSigDio_Get(idSignal_u16, &stSignal_u8);
    return ((stSignal_u8 != RBA_IOSIGDIO_STIDLE) ? TRUE : FALSE);
}

// This function sets a digital signal referenced by the signal ID.
LOCAL_INLINE void Dio_Set(rba_IoSigDio_idSignal_tu16 idSignal_u16, boolean stSignal_b)
{
    (void) rba_IoSigDio_Set(idSignal_u16, ((stSignal_b != FALSE) ? RBA_IOSIGDIO_STACTIVE : RBA_IOSIGDIO_STIDLE));
}

// This function reads a bidirectional digital signal referenced by the signal ID.
LOCAL_INLINE boolean Dio_GetBiDir(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    rba_IoSigDio_stSignal_tu8 stSignal_u8 = RBA_IOSIGDIO_STIDLE;
    (void) rba_IoSigDio_SetDir(idSignal_u16, RBA_IOSIGDIO_STDIRECTIONIN);
    (void) rba_IoSigDio_Get(idSignal_u16, &stSignal_u8);
    return ((stSignal_u8 != RBA_IOSIGDIO_STIDLE) ? TRUE : FALSE);
}

// This function sets a bidirectional digital signal referenced by the signal ID.
LOCAL_INLINE void Dio_SetBiDir(rba_IoSigDio_idSignal_tu16 idSignal_u16, boolean stSignal_b)
{
    (void) rba_IoSigDio_SetDir(idSignal_u16, RBA_IOSIGDIO_STDIRECTIONOUT);
    (void) rba_IoSigDio_Set(idSignal_u16,
                           ((stSignal_b != FALSE) ? RBA_IOSIGDIO_STACTIVE : RBA_IOSIGDIO_STIDLE));
}

// This function switches a digital signal (referenced by the signal ID) off.
LOCAL_INLINE void Dio_SwitchOffFunc(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    (void) rba_IoSigDio_SwitchOff(idSignal_u16);
}

#endif

#endif
