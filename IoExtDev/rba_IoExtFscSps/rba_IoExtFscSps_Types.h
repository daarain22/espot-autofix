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

#ifndef RBA_IOEXTFSCSPS_TYPES_H
#define RBA_IOEXTFSCSPS_TYPES_H


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
 */
/*------------------------------------------------------------------------------------------------*/
/* STAGE specific types                                                                           */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16    adrrBaseDram_cu16;                         // Base address of the DRAM for one stage
    const uint16    dram_cau16[RBA_IOEXTFSCSPS_DRAM_SIZE];     // Init values for the DRAM
} rba_IoExtFscSps_StgFix_tst;

typedef struct
{
    uint16                             cntTstReq_u16;          // debug feature
    uint16                             cntTstFin_u16;          // debug feature
    uint16                             DiagVal_u16;
} rba_IoExtFscSps_StgVar_tst;

/*------------------------------------------------------------------------------------------------*/
/* ADC specific types                                                                             */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                        milliOhm_u16;          //
    const uint16                        milliGain_u16;         //
    const uint16                        adrrAdcDram_cu16;      // ctrl reg adress
} rba_IoExtFscSps_AdcFix_tst;

typedef struct
{
    uint16                              Adc_u16;
} rba_IoExtFscSps_AdcVar_tst;

/*------------------------------------------------------------------------------------------------*/
/* DEVICE specific types                                                                          */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    const rba_IoExtFscSps_StgFix_tst  * const Stg_cpcast;
          rba_IoExtFscSps_StgVar_tst  * const Stg_cpast;            // ptr to stages of this device
    const uint8                               numStages_u8;
    /*------------------------------------------------------------------------------------------------------*/
    const rba_IoExtFscSps_AdcFix_tst  * const Adc_cpcast;
          rba_IoExtFscSps_AdcVar_tst  * const Adc_cpast;            // ptr to adc of this device
    const uint8                               numAdcs_u8;
    /*------------------------------------------------------------------------------------------------------*/
    const uint16                              adrrStatReg_cu16;     // status rg adress
    const rba_IoExtFscSrv_MethodId_ten        idxMethRDStatReg_cen; // method id
    /*------------------------------------------------------------------------------------------------------*/
    const uint16                              adrrCtrlReg_cu16;     // ctrl reg adress
    const rba_IoExtFscSrv_MethodId_ten        idxMethWRCtrlReg_cen; // method id
    const uint16                              initbuffCtrlReg_u16;  // init value for the cotrl egister
    /*------------------------------------------------------------------------------------------------------*/
} rba_IoExtFscSps_DevFix_tst;

typedef struct
{
    uint16                                    DiagVal_u16;          // device errors (e.g. SPI,COM)
    uint16                                    buffStatReg_u16;      // method data buffer
    uint16                                    buffCtrlReg_u16;      // method data buffer
} rba_IoExtFscSps_DevVar_tst;

/*------------------------------------------------------------------------------------------------*/
/* GETVAR-signal specific types (for getVar interface which only report the current              */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    Std_ReturnType             (* const getVar_cfp)  ( uint16    idGetVar_u16,
                                                       sint32  * xCurr_ps32
                                                     );      // getvar func pointer
    const uint8                         idxDev_cu8;          // device index
    const uint8                         idxSense_cu8;        // sense index ( sense ptr is on device )
} rba_IoExtFscSps_GetVarFix_tst;
#define RBA_IOEXTFSCSPS_GETVAR_CONST_NULL        NULL_PTR,0,0

/*------------------------------------------------------------------------------------------------*/
/* DIO-signal specific types                                                                      */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    /* dio set function ( viaBit or viaMcuDio ) */
    Std_ReturnType             (* const dioSet_cfp)  ( rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                       rba_IoSigDio_stSignal_ten  stSignal_en
                                                     );      // signal set func pointer
    const rba_IoSigDio_idSignal_tu16    idMcuDio_cu16;       // mcuDio sigId (only if pin controlled) e.g. rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtFscSps_Stg2
    const uint16                        mskCtrlBit_cu16;     // bit mask     (only if bit controlled)
    const rba_IoSigDio_stSignal_ten     stIniVal_en;         // init value of the signal
    const uint8                         idxDev_cu8;          // device index
    const uint8                         idxStg_cu8;          // stage index ( stage ptr is on device )
    const uint16                        adrrTstReq_cu16;     // DRAM addr of testpulse request bit
    const rba_IoExtFscSrv_MethodId_ten  idxMethWRTstReq_cen; // method id
} rba_IoExtFscSps_DioFix_tst;
#define RBA_IOEXTFSCSPS_DIO_CONST_NULL  NULL_PTR,0,0,rba_IoSigDio_stIdle_e,0,0,0,0

typedef struct
{
    uint16                              stTstReq_u16;        // test pulse request method buffer
    rba_IoSigDio_stSignal_ten           stSignal_en;         // current value of the signal
} rba_IoExtFscSps_DioVar_tst;
#define RBA_IOEXTFSCSPS_DIO_VAR_NULL    0,rba_IoSigDio_stIdle_e

/*------------------------------------------------------------------------------------------------*/
/* PWM-signal specific types                                                                      */
/*------------------------------------------------------------------------------------------------*/
typedef struct
{
    Std_ReturnType             (* const pwmSetPeriodAndDuty_cfp)          (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_tiPeriod_tu32    tiPeriod_u32,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
    Std_ReturnType             (* const pwmSetPeriodAndDutyImmediate_cfp) (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_tiPeriod_tu32    tiPeriod_u32,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
    Std_ReturnType             (* const pwmSetDuty_cfp)                   (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
    Std_ReturnType             (* const pwmSetDutyImmediate_cfp)          (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           rba_IoSigPwm_ratDuty_tu16     ratDuty_u16);
    Std_ReturnType             (* const pwmEnableNotification_cfp)        (rba_IoSigPwm_idSignal_tu16    idSignal_u16,
                                                                           Pwm_EdgeNotificationType      Notification_en);
    Std_ReturnType             (* const pwmDisableNotification_cfp)       (rba_IoSigPwm_idSignal_tu16    idSignal_u16);
    const rba_IoSigPwm_idSignal_tu16    idMcuPwm_cu16;       // mcuDio sigId (only if pin controlled) e.g. rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_rba_IoExtFscSps_Stg2
    const rba_IoSigPwm_ratDuty_tu16     ratDuty_tu16;        // init duty of the signal
    const rba_IoSigPwm_tiPeriod_tu32    tiPeriod_tu32;       // init period of the signal
    const uint8                         idxDev_cu8;          // device index
    const uint8                         idxStg_cu8;          // stage index ( stage ptr is on device )
    const uint16                        adrrTstReq_cu16;     // DRAM addr of testpulse request bit
    const rba_IoExtFscSrv_MethodId_ten  idxMethWRTstReq_cen; // method id
} rba_IoExtFscSps_PwmFix_tst;
#define RBA_IOEXTFSCSPS_PWM_CONST_NULL  NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, NULL_PTR, 0,0,0,0,0,0,RBA_IOEXTFSCSRV_METHODID_INVALID

typedef struct
{
    uint16                              stTstReq_u16;        // test pulse request method buffer
    rba_IoSigPwm_tiPeriod_tu32          tiPeriod_tu32;       // init period of the signal
    rba_IoSigPwm_ratDuty_tu16           ratDuty_tu16;        // init duty of the signal
} rba_IoExtFscSps_PwmVar_tst;
#define RBA_IOEXTFSCSPS_PWM_VAR_NULL    0,0,0

// Typedef for the configuration set ID
typedef uint32 rba_IoExtFscSps_ConfigType;

// Include protection
#endif
