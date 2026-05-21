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

#ifndef RBA_IOSIGIFADAPT_PWMIN_H
#define RBA_IOSIGIFADAPT_PWMIN_H

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoSigIfAdapt.h"
#include "rba_IoSigIfAdapt_Cfg_PwmIn.h"
#include "rba_IoSigIfAdapt_IcuMok.h"

#if (RBA_IOSIGIFADAPT_CFG_PWMIN_ACTIVE == STD_ON)
#include "rba_IoSigIcu.h"

#if (!defined(RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION) ||                                                               \
        (RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION) ||                                                               \
        (RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#define  RBA_IOSIGIFADAPTPWMIN_MAXDUTYCYCLE 0x8000U   // As per Auosar Specification Max resolution of
                                                      // duty cycle is fixed as 0x8000
#define  RBA_IOSIGIFADAPTPWMIN_MAXRESOLUTION 10000U   // In MX17 Max Duty cycle resolution for PwmIn is fixed as 10000
#define  RBA_IOSIGIFADAPTPWMIN_RESOLUTIONFACTOR  2U   // MX17 requires resolution of 50ns/bit
//---------------------------------------------------------------------------------------------------------------------
// Typedefs
//---------------------------------------------------------------------------------------------------------------------

typedef struct
{
    uint32       Pwmin_rDutycycle;               /* current dutycycle                        */
    uint32       Pwmin_tiHighdur;                /* last high_time duration                  */
    uint32       Pwmin_tiPeriod;                 /* period duration                          */
    uint8        Pwmin_stSignal;                 /* current state of the signal              */
}   Pwmin_Result_t;

typedef struct
{
    uint32       Pwmin_rDutycycle;               /* current dutycycle                        */
    uint32       Pwmin_tiHighdur;                /* last high_time duration                  */
    uint32       Pwmin_tiPeriod;                 /* period duration                          */
    uint32       Pwmin_tiTrandur;                /* time since last level change             */
    uint32       Pwmin_ctPeriod;                 /* signal period counter                    */
    uint8        Pwmin_stSignal;                 /* current state of the signal              */
}   Pwmin_ResultXt_t;

typedef struct
{
    uint32       Pwmin_tiPeriod;                 /* period duration                          */
    uint8        Pwmin_stSignal;                 /* signal status information                */
}   Pwmin_ResultPer_t;

//---------------------------------------------------------------------------------------------------------------------
// Macros / Defines
//---------------------------------------------------------------------------------------------------------------------

/* macros only for return values of legacy interfaces Pwm_In(), Pwm_InPer(), Pwm_InXt() */
/** conversion of a given number of [50ns]ticks to a time [ms] */
#define Pwmin_TicksToMs(ticks) ( (uint32)(ticks) / 20000 )

/** conversion of a given number of [50ns]ticks to a time [us] */
#define Pwmin_TicksToUs(ticks) ( (uint32)(ticks) / 20 )

/** conversion of a given number of [50ns]ticks to a time [ns] */
#define Pwmin_TicksToNs(ticks) ( (uint32)(ticks) * 50 )

# define PWMIN_PINSTATE_POS                (0)
# define PWMIN_PINSTATE_LEN                (1)
# define PWMIN_NONEWPERIOD_POS             (1)
# define PWMIN_NONEWPERIOD_LEN             (1)
# define PWMIN_TIMEROVERFLOW_POS           (2)
# define PWMIN_TIMEROVERFLOW_LEN           (1)
# define PWMIN_MAX_PERIOD_VIOLATION_POS    (3)
# define PWMIN_MAX_PERIOD_VIOLATION_LEN    (1)

//---------------------------------------------------------------------------------------------------------------------
// MOK API
//---------------------------------------------------------------------------------------------------------------------

#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE == STD_ON)

# define rba_IoSigIfAdapt_PwmIn_Ini()         rba_IoSigIfAdapt_IcuMok_Ini()

# define Pwm_GetMok(idxSig_e, dCalib_pcs, xResult_ps)  rba_IoSigIfAdapt_IcuMok_GetMok((idxSig_e),                     \
                                                             (const rba_IoSigIfAdapt_IcuMok_Calib_tst*) (dCalib_pcs), \
                                                             (rba_IoSigIfAdapt_IcuMok_Result_tst*) (xResult_ps))

# define PwmIn_Mok_Cfg(idxSig_e, swtMokType_e)         rba_IoSigIfAdapt_IcuMok_Cfg((idxSig_e),                        \
                                                                (rba_IoSigIfAdapt_IcuMok_Type_ten)(swtMokType_e))

# define PwmIn_Mok_Disbl(idxSig_e)                     rba_IoSigIfAdapt_IcuMok_Disable((idxSig_e))

# define PwmIn_Mok_Enbl(idxSig_e, swtMokType_e)        rba_IoSigIfAdapt_IcuMok_Enable((idxSig_e),                     \
                                                                   (rba_IoSigIfAdapt_IcuMok_Type_ten)(swtMokType_e))
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern FUNC(void, RBA_IOSIGIFADAPT_CODE) Pwm_In (uint16 ChannelNumber_u16, Pwmin_Result_t* xResult_pst);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) Pwm_InPer (uint16 ChannelNumber_u16, Pwmin_ResultPer_t* xResult_pst);
extern FUNC(void, RBA_IOSIGIFADAPT_CODE) Pwm_InXt (uint16 ChannelNumber_u16, Pwmin_ResultXt_t* xResult_pst);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif

#endif
