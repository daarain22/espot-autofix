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
</RBHead>*/

#ifndef ICU_PRV_H
#define ICU_PRV_H

#include "Icu_Prv_Gtm.h"
//#include "Icu_Prv_Tauj.h"
//#include "Icu_Prv_Taub.h"

#define ICU_Rb_MAXUINT32     0xFFFFFFFFuL

//! @name API IDs for reporting to DET
//@{
//! \brief Service ID's
//! \brief API Service ID for Icu_Init()
#define ICU_PRV_APIID_INIT                              ((uint8)0x00)
//! \brief API Service ID for Icu_DeInit()
#define ICU_PRV_APIID_DEINIT                            ((uint8)0x01)
//! \brief API Service ID for Icu_SetMode()
#define ICU_PRV_APIID_SETMODE                           ((uint8)0x02)
//! \brief API Service ID for Icu_DisableWakeup()
#define ICU_PRV_APIID_DISABLEWAKEUP                     ((uint8)0x03)
//! \brief API Service ID for Icu_EnableWakeup()
#define ICU_PRV_APIID_ENABLEWAKEUP                      ((uint8)0x04)
//! \brief API Service ID for Icu_SetActivationCondition()
#define ICU_PRV_APIID_SETACTIVATIONCONDITION            ((uint8)0x05)
//! \brief API Service ID for Icu_DisableNotification()
#define ICU_PRV_APIID_DISABLENOTIFICATION               ((uint8)0x06)
//! \brief API Service ID for Icu_EnableNotification()
#define ICU_PRV_APIID_ENABLENOTIFICATION                ((uint8)0x07)
//! \brief API Service ID for Icu_GetInputState()
#define ICU_PRV_APIID_GETINPUTSTATE                     ((uint8)0x08)
//! \brief API Service ID for Icu_StartTimestamp()
#define ICU_PRV_APIID_STARTTIMESTAMP                    ((uint8)0x09)
//! \brief API Service ID for Icu_StopTimestamp()
#define ICU_PRV_APIID_STOPTIMESTAMP                     ((uint8)0x0A)
//! \brief API Service ID for Icu_GetTimestampIndex()
#define ICU_PRV_APIID_GETTIMESTAMPINDEX                 ((uint8)0x0B)
//! \brief API Service ID for Icu_ResetEdgeCount()
#define ICU_PRV_APIID_RESETEDGECOUNT                    ((uint8)0x0C)
//! \brief API Service ID for Icu_EnableEdgeCount()
#define ICU_PRV_APIID_ENABLEEDGECOUNT                   ((uint8)0x0D)
//! \brief API Service ID for Icu_DisableEdgeCount()
#define ICU_PRV_APIID_DISABLEEDGECOUNT                  ((uint8)0x0E)
//! \brief API Service ID for Icu_GetEdgeNumbers()
#define ICU_PRV_APIID_GETEDGENUMBERS                    ((uint8)0x0F)
//! \brief API Service ID for Icu_GetTimeElapsed()
#define ICU_PRV_APIID_GETTIMEELAPSED                    ((uint8)0x10)
//! \brief API Service ID for Icu_GetDutyCycleValues()
#define ICU_PRV_APIID_GETDUTYCYCLEVALUES                ((uint8)0x11)
//! \brief API Service ID for Icu_GetVersionInfo
#define ICU_PRV_APIID_GETVERSIONINFO                    ((uint8)0x12)
//! \brief API Service ID for Icu_StartSignalMeasurement
#define ICU_PRV_APIID_STARTSIGNALMEASUREMENT            ((uint8)0x13)
//! \brief API Service ID for Icu_StopSignalMeasurement
#define ICU_PRV_APIID_STOPSIGNALMEASUREMENT             ((uint8)0x14)
//! \brief API Service ID for Icu_CheckWakeup
#define ICU_PRV_APIID_CHECKWAKEUP              ((uint8) 0x15)  //!< ARREF: AR4.0 ICU358
//! \brief API Service ID for Icu_EnableEdgeDetection
#define ICU_PRV_APIID_ENABLEEDGEDETECTION      ((uint8) 0x16)  //!< ARREF: AR4.0 ICU364
//! \brief API Service ID for Icu_DisableEdgeDetection
#define ICU_PRV_APIID_DISABLEEDGEDETECTION     ((uint8) 0x17)  //!< ARREF: AR4.0 ICU377
//! \brief API Service ID for Icu_RbGetFullSignalTimings
#define ICU_PRV_APIID_GETFULLSIGNALTIMINGS         ((uint8)0x20)
//! \brief API Service ID for Icu_RbTicksToUs
#define ICU_PRV_APIID_TICKSTOUS                    ((uint8)0x21)
//! \brief API Service ID for Icu_RbUsToTicks
#define ICU_PRV_APIID_USTOTICKS                    ((uint8)0x22)
//! \brief API Service ID for Icu_RbGetChannelLevel
#define ICU_PRV_APIID_GETCHANNELLEVEL              ((uint8)0x23)
//! \brief API Service ID for Icu_RbGetChannelClockRes
#define ICU_PRV_APIID_GETCHANNELCLOCKRES           ((uint8)0x24)

//@}

# define ICU_PINSTATE_POS                 0u
# define ICU_NONEWPERIOD_POS              1u
# define ICU_TIMEROVERFLOW_POS            2u
# define ICU_MAX_PERIOD_VIOLATION_POS     3u
# define ICU_ECNT_RISINGEDGE_MASK         ((uint32)0x0001)


#define  ICU_START_SEC_DEFAULT_PBS_CLEARED_32
#include ICU_MEMMAP_H
//! \brief Pointer to ICU configuration structure
extern const Icu_ConfigType* Icu_UsedConfig_pcst;
#define  ICU_STOP_SEC_DEFAULT_PBS_CLEARED_32
#include ICU_MEMMAP_H

#define  ICU_START_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H
//! \brief Current mode (ICU_MODE_NORMAL or ICU_MODE_SLEEP)
extern       Icu_ModeType    Icu_CurrentMode_en;  // no static for ITF perl access
#define  ICU_STOP_SEC_VAR_CLEARED_32
#include ICU_MEMMAP_H


/* 64 bit integer data types */
typedef unsigned long long Icu_uint64;
typedef signed long long   Icu_sint64;

typedef struct
{
# if ((defined (CPU_BYTE_ORDER)) && (CPU_BYTE_ORDER == HIGH_BYTE_FIRST))
    uint32 h;
    uint32 l;
# else
    uint32 l;
    uint32 h;
# endif
} Icu_uint64s;

typedef union
{
    Icu_uint64  u64;
    Icu_uint64s u64s;
} Icu_uint64u;


LOCAL_INLINE uint32 Icu_Prv_Div_u64u32_u32_Inl(Icu_uint64 x_value, uint32 y_value)
{
    /* MISRA RULE 18.4 VIOLATION: Union is needed here to access to sub elements.
     This code will be reworked at a later moment. */
    Icu_uint64u tmp_u64s;
    Icu_uint64 res_u64 = 0;
    uint32 tmp_u32;
    uint8_least i = 0;

    /* create union */
    tmp_u64s.u64 = x_value;

    if (y_value > 0x7FFFFFFFuL)
    {
        /* calculate the interim result */
        tmp_u32 = tmp_u64s.u64s.h;
        res_u64 = ((Icu_uint64) tmp_u32);

        /* calculate the rest */
        tmp_u64s.u64 -= ((Icu_uint64) tmp_u32) * ((Icu_uint64) y_value);
        /* as long as the high Bytes are filled */
        while (tmp_u64s.u64s.h > 0u)
        {
            /* calculate the interim result */
            tmp_u32 = tmp_u64s.u64s.h;
            res_u64 += ((Icu_uint64) tmp_u32);

            /* calculate the rest */
            tmp_u64s.u64 -= ((Icu_uint64) tmp_u32) * ((Icu_uint64) y_value);
        }
        tmp_u32 = tmp_u64s.u64s.l / y_value;
        res_u64 += ((Icu_uint64) tmp_u32);

        /* limitation */
        res_u64 = ((res_u64 > ((Icu_uint64) ICU_Rb_MAXUINT32)) ? ((Icu_uint64) ICU_Rb_MAXUINT32) : res_u64);
    }
    else
    {
        /* divide the high bytes */
        tmp_u32 = tmp_u64s.u64s.h / y_value;

        /* calculate the interim result */
        res_u64 = res_u64 + tmp_u32;

        /* calculate the rest */
        tmp_u64s.u64s.h -= tmp_u32 * y_value;
        if (res_u64 < ((Icu_uint64) ICU_Rb_MAXUINT32))
        {
            while (i < 32u)
            {
                /* go just one bit to the right */
                res_u64 <<= 1u;
                tmp_u64s.u64 <<= 1u;

                /* modulo */
                tmp_u32 = tmp_u64s.u64s.h / y_value;

                /* oddment */
                tmp_u64s.u64s.h -= tmp_u32 * y_value;

                /* new interim result */
                res_u64 = res_u64 + ((Icu_uint64) tmp_u32);

                /* limit further efforts in case of maximum value */
                if (res_u64 >= ((Icu_uint64) ICU_Rb_MAXUINT32))
                {
                    i = 32;
                }
                i++;
            }
        }

        /* limitation */
        res_u64 = ((res_u64 > ((Icu_uint64) ICU_Rb_MAXUINT32)) ? ((Icu_uint64) ICU_Rb_MAXUINT32) : res_u64);
    }

    return ((uint32) res_u64);
}

#endif /* ICU_PRV_H */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
