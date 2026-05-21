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

#ifndef RBA_IOSIGIFADAPT_ICUMOK_H
#define RBA_IOSIGIFADAPT_ICUMOK_H


/*****************************************************************************************************************/
/* Includes                                                                                                      */
/*****************************************************************************************************************/

#include "rba_IoSigIfAdapt_Cfg_IcuMok.h"

/*****************************************************************************************************************/
/* Defines/Macros                                                                                                */
/*****************************************************************************************************************/

/* MOK status flags                                                                                              */
#define PWMIN_OUTOFSYNC_POS                                 RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS
#define PWMIN_OUTOFSYNC_LEN                                 RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_LEN
#define PWMIN_NEWDATA_POS                                   RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_POS
#define PWMIN_NEWDATA_LEN                                   RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_LEN
#define PWMIN_BADSIGNAL_POS                                 RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_POS
#define PWMIN_BADSIGNAL_LEN                                 RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_LEN
#define PWMIN_TIMEOUT_POS                                   RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS
#define PWMIN_TIMEOUT_LEN                                   RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_LEN
#define PWMIN_STPE_POS                                      RBA_IOSIGIFADAPT_ICUMOK_STPE_POS
#define PWMIN_STPE_LEN                                      RBA_IOSIGIFADAPT_ICUMOK_STPE_LEN
#define PWMIN_SCWE_POS                                      RBA_IOSIGIFADAPT_ICUMOK_SCWE_POS
#define PWMIN_SCWE_LEN                                      RBA_IOSIGIFADAPT_ICUMOK_SCWE_LEN
#define PWMIN_WAITING_POS                                   RBA_IOSIGIFADAPT_ICUMOK_WAITING_POS
#define PWMIN_WAITING_LEN                                   RBA_IOSIGIFADAPT_ICUMOK_WAITING_LEN

/* Standard PWM Flags                                                                                            */
#define RBA_IOSIGIFADAPT_ICUMOK_PINSTATE_POS                (0)
#define RBA_IOSIGIFADAPT_ICUMOK_PINSTATE_LEN                (1)
#define RBA_IOSIGIFADAPT_ICUMOK_NONEWPERIOD_POS             (1)
#define RBA_IOSIGIFADAPT_ICUMOK_NONEWPERIOD_LEN             (1)
#define RBA_IOSIGIFADAPT_ICUMOK_TIMEROVERFLOW_POS           (2)
#define RBA_IOSIGIFADAPT_ICUMOK_TIMEROVERFLOW_LEN           (1)
#define RBA_IOSIGIFADAPT_ICUMOK_MAX_PERIOD_VIOLATION_POS    (3)
#define RBA_IOSIGIFADAPT_ICUMOK_MAX_PERIDO_VIOLATION_LEN    (1)

/* MOK status flags                                                                                              */
#define RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_POS               (1)
#define RBA_IOSIGIFADAPT_ICUMOK_OUTOFSYNC_LEN               (1)
#define RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_POS                 (2)
#define RBA_IOSIGIFADAPT_ICUMOK_NEWDATA_LEN                 (1)
#define RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_POS               (3)
#define RBA_IOSIGIFADAPT_ICUMOK_BADSIGNAL_LEN               (1)
#define RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_POS                 (4)
#define RBA_IOSIGIFADAPT_ICUMOK_TIMEOUT_LEN                 (1)
#define RBA_IOSIGIFADAPT_ICUMOK_STPE_POS                    (5)
#define RBA_IOSIGIFADAPT_ICUMOK_STPE_LEN                    (1)
#define RBA_IOSIGIFADAPT_ICUMOK_SCWE_POS                    (6)
#define RBA_IOSIGIFADAPT_ICUMOK_SCWE_LEN                    (1)
#define RBA_IOSIGIFADAPT_ICUMOK_WAITING_POS                 (7)
#define RBA_IOSIGIFADAPT_ICUMOK_WAITING_LEN                 (1)

/* OPS+T sensor spec explains start frame length of 1024us +-10%,                                                */
// SW limits should cover this range, +-20% chosen
#ifndef RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMIN_US_F
#define RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMIN_US_F            (0.8f)
#endif
#ifndef RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMAX_US_F
#define RBA_IOSIGIFADAPT_ICUMOK_OPST_PERMAX_US_F            (1.2f)
#endif

/*****************************************************************************************************************/
/* Type definitions                                                                                              */
/*****************************************************************************************************************/

/**
 * MOK result structure
 */
typedef struct
{
    uint32  tiPeriod_u32[3];                   /**< periods of MOK signal                                        */
    uint32  tiHigh_u32[3];                     /**< high times of MOK signal                                     */
    uint8   ctSequence_u8;                     /**< counter for number of valid sequences                        */
    uint8   stSignal_u8;                       /**< status of signal                                             */
}Pwmin_MokResult_t;

/*
 * MOK calibration data structure
 */
typedef struct
{
    uint32  tiTimeoutPer_C;                    /**< maximum period duration                                      */
    uint32  tiTimeoutSig_C;                    /**< maximum MOK frame duration                                   */
}Pwmin_MokCalibration_t;

/*
 * MOK signal type
 * Each enumerator represents one MOK signal type
 */
typedef enum
{
    PWMIN_MOK_ZERO_E,                          /**< no MOK selected                                              */
    PWMIN_MOK_OPST_E,                          /**< OPS+T three pulse without pause                              */
    PWMIN_MOK_OENS_E,                          /**< classic three pulse + pause MOK                              */
    PWMIN_MOK_OENSDGNS_E,                      /**< classic three pulse + pause MOK plus Hella diagnosis info    */
    PWMIN_MOK_NOSYNC_E,                        /**< straight signal detection, returns recent three pulse/periods*/
    PWMIN_MOK_QLT_E,                           /**< three pulse + pause with inverted logic (QLT)                */
    PWMIN_MOK_TYPE_MAX_E
}Pwm_Mok_Type_e;

/**
 * MOK result structure
 */
typedef Pwmin_MokResult_t rba_IoSigIfAdapt_IcuMok_Result_tst;       /**< Typedef definition for result           */

/**
 *  MOK calibration data structure
 */
typedef Pwmin_MokCalibration_t rba_IoSigIfAdapt_IcuMok_Calib_tst;   /**< Typedef definition for calibration      */

#if (RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE == STD_ON)
/*****************************************************************************************************************/
/* Extern declarations                                                                                           */
/*****************************************************************************************************************/

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

extern FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Enable(uint16 idxSig_u16, rba_IoSigIfAdapt_IcuMok_Type_ten swtMokType_en);

extern FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Disable(uint16 idxSig_u16);

extern FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Cfg(uint16 idxSig_u16, rba_IoSigIfAdapt_IcuMok_Type_ten swtMokType_en);

extern FUNC(Std_ReturnType, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_GetMok(
        uint16 idxSig_u16,
        CONSTP2CONST(rba_IoSigIfAdapt_IcuMok_Calib_tst, AUTOMATIC, RBA_IOSIGIFADAPT_APPL_CONST) dCalib_cpcst,
        CONSTP2VAR(rba_IoSigIfAdapt_IcuMok_Result_tst, AUTOMATIC, RBA_IOSIGIFADAPT_APPL_DATA) xResult_cpst
    );

extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Cbk(uint16 idxSig_u16);

extern FUNC(void, RBA_IOSIGIFADAPT_CODE) rba_IoSigIfAdapt_IcuMok_Ini(void);

#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

#endif /* RBA_IOSIGIFADAPT_ICUMOK_CFG_ACTIVE */

#endif /* RBA_IOSIGIFADAPT_ICUMOK_H */
