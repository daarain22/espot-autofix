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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTCJ950_PRV_H
#define RBA_IOEXTCJ950_PRV_H

#include "rba_IoExtCj950.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCj950_Cfg_SchM.h"

#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Bfx.h"
#if ((!defined(BFX_AR_RELEASE_MAJOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if ((!defined(BFX_AR_RELEASE_MINOR_VERSION)) ||                                                                      \
              (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

#include "rba_Reset.h"


#if (RBA_IOEXTCJ950_CFG_DEV_ERROR_DETECT == STD_ON)

// Service IDs
#define RBA_IOEXTCJ950_SERVICE_ID_GET_VERSION_INFO          0x01u // Service ID of the rba_IoExtCJ950_GetVersionInfo API
#define RBA_IOEXTCJ950_SERVICE_ID_INIT                      0x02u // Service ID of the rba_IoExtCJ950_Init API
#define RBA_IOEXTCJ950_SERVICE_ID_DEVICE_INI                0x03u // Service ID of the rba_IoExtCJ950_Ini
/* Service ID for Dio interfaces */
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_GET                   0x10u // Service ID of rba_IoExtCJ950_DioGet
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_SET                   0x11u // Service ID of rba_IoExtCJ950_DioSet
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_SWITCH_OFF            0x12u // Service ID of rba_IoExtCJ950_DioSwitchOff
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_GET_DIAG              0x13u // Service ID of rba_IoExtCJ950_DioGetDiag
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_TST_IMP               0x14u // Service ID of rba_IoExtCJ950_DioTstImp
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_OUT1516_TP_CALLBACK   0x15u // Service ID of DIO OUT1516 tstpls callback function
#define RBA_IOEXTCJ950_SERVICE_ID_TSTIMPACT                 0x16u // Service ID of DIO//PWM test impulse active
#define RBA_IOEXTCJ950_SERVICE_ID_TSTIMPIDLE                0x17u // Service ID of DIO/PWM test impulse idle

#define RBA_IOEXTCJ950_SERVICE_ID_TSTIMPRSTR                0x18u // Service ID of DIO/PWM test impulse restore
/* Service ID for Pwm interfaces */
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY       0x41u // Service ID of rba_IoExtCJ950_SetPeriodAndDuty
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_PERIOD_DUTY_IMD   0x42u /* Service ID of rba_IoExtCJ950_SetPeriodAnd
                                                                                                  DutyImmediate */
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_SWITCH_OFF            0x43u // Service ID of rba_IoExtCJ950_PwmSwitchOff
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY              0x44u // Service ID of rba_IoExtCJ950_SetDutyCycle
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_SET_DUTY_IMD          0x45u // Service ID of rba_IoExtCJ950_SetDutyCycleImmediate
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_TST_IMP               0x46u // Service ID of rba_IoExtCJ950_PwmTstImp
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_GET_DIAG              0x47u // Service ID of rba_IoExtCJ950_PwmGetDiag

#define RBA_IOEXTCJ950_SERVICE_ID_PWM_ENA_NOTIFY            0x48u  // Service ID of rba_IoExtCJ950_EnableNotification
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_DI_NOTIFY             0x49u  // Service ID of rba_IoExtCJ950_DisableNotification

// Service Id for Cdrv interfaces
#define RBA_IOEXTCJ950_SERVICE_ID_CDRV_GET_DIAG             0x50u // Service ID of rba_IoExtCJ950_CdrvGetDiagInfo
#define RBA_IOEXTCJ950_SERVICE_ID_GET_DIAG                  0x51u // service ID of rba_IoExtCj950_Prv_GetDiag


//Service Id for Keep Alive interfaces
#define RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_INI          0x60u // Service ID of rba_IoExtCJ950_KeepAliveErrorIni
#define RBA_IOEXTCJ950_SERVICE_ID_KEEP_ALV_ERR_DRV          0x61u // Service ID of rba_IoExtCJ950_KeepAliveErrorDrv

//Service Id for PVMT interfaces
#define RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_STS              0x70u // Service ID of rba_IoExtCj950_GetPvmtStatus
#define RBA_IOEXTCJ950_SERVICE_ID_GET_PVMT_OPER_MODE        0x71u // Service ID of rba_IoExtCj950_GetPvmtOperMode
#define RBA_IOEXTCJ950_SERVICE_ID_SET_PVMT_OPER_MODE        0x72u // Service ID of rba_IoExtCj950_SetPvmtOperMode
#define RBA_IOEXTCJ950_SERVICE_ID_STRT_MON_MODE             0x73u // Service ID of rba_IoExtCj950_StartMonMode
#define RBA_IOEXTCJ950_SERVICE_ID_STOP_MON_MODE             0x74u // Service ID of rba_IoExtCj950_StopMonMode
#define RBA_IOEXTCJ950_SERVICE_ID_REQ_UPD                   0x75u // Service ID of rba_IoExtCj950_ReqUpdate
#define RBA_IOEXTCJ950_SERVICE_ID_GET_ABE_STS               0x76u // Service ID of rba_IoExtCj950_GetAbeStatus
#define RBA_IOEXTCJ950_SERVICE_ID_SET_ABE_IMPCT             0x77u // Service ID of rba_IoExtCj950_SetAbeImpact
// Service Id for OL diag current interfaces
#define RBA_IOEXTCJ950_SERVICE_ID_DIO_CONFIG_DIAG_CRNT      0x81u
#define RBA_IOEXTCJ950_SERVICE_ID_PWM_CONFIG_DIAG_CRNT      0x82u
#define RBA_IOEXTCJ950_SERVICE_ID_CDRV_CONFIG_DIAG_CRNT     0x83u
#define RBA_IOEXTCJ950_SERVICE_ID_CONFIG_DIAG_CRNT          0x84u
// Service Id for SCB mode interfaces
#define RBA_IOEXTCJ950_DIO_SERVICE_ID_SCB_MODE              0x90u
#define RBA_IOEXTCJ950_PWM_SERVICE_ID_SCB_MODE              0x91u
#define RBA_IOEXTCJ950_CDRV_SERVICE_ID_SCB_MODE             0x92u
#define RBA_IOEXTCJ950_SERVICE_ID_SET_SCB_MODE              0x93u

// Error codes
#define RBA_IOEXTCJ950_E_PARAM_CONFIG                       0x01u /* Parameter error:
                                                                                 invalid pointer to configuration data*/
#define RBA_IOEXTCJ950_E_PARAM_NULL                         0x02u // Parameter error: null pointer
#define RBA_IOEXTCJ950_E_PARAM_RANGE                        0x03u // Parameter error: out of range
#define RBA_IOEXTCJ950_E_PARAM_SIGNAL                       0x04u // Parameter error: invalid signal ID (out of range)
#define RBA_IOEXTCJ950_E_PARAM_SIGNAL_PB                    0x05u // Parameter error: invalid signal ID(in PB config)
#define RBA_IOEXTCJ950_E_NO_INIT                            0x06u // Sequence error: module not initialized yet
#define RBA_IOEXTCJ950_E_SEQ_REINIT                         0x07u // Sequence error: init API invoked more than once
#define RBA_IOEXTCJ950_E_SIG_OUT_OF_RANGE                   0x08u // Parameter error: DIO/PWM signal out or range
#define RBA_IOEXTCJ950_E_INVALID_DATASET                    0x09u // Parameter error: Invalid data set
#define RBA_IOEXTCJ950_E_SIGNALS_NOT_CONFIGURED_IN_CURRENT_POSTBUILD    0x0Au
#define RBA_IOEXTCJ950_E_ILLEGAL_NOTIFICATION               0x10u
#define RBA_IOEXTCJ950_E_INIT_FAIL                          0x11u // Sequence error: module not initialized yet


#define RBA_IOEXTCJ950_E_PWM_SET_PRD_DTY                    0x20u // Error : rba_IoExtCJ950_SetPeriodAndDuty failed
#define RBA_IOEXTCJ950_E_MCU_PWM_SWITCH_OFF                 0x21u // Error : rba_IoExtCJ950_SwitchOff failed
#define RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY                   0x22u // Error : rba_IoExtCJ950_SetDuty failed
#define RBA_IOEXTCJ950_E_MCU_PWM_SET_DUTY_IMD               0x23u // Error : rba_IoExtCJ950_SetDutyImmediate failed
#define RBA_IOEXTCJ950_E_MCU_PWM_ENABLE_NOTIFY              0x24u // Error : rba_IoMcuPwm_EnableNotification failed
#define RBA_IOEXTCJ950_E_MCU_PWM_DISABLE_NOTIFY             0x25u // Error : rba_IoMcuPwm_DisableNotification failed

// Msc Errors
#define RBA_IOEXTCJ950_E_MSC_SET_SIG                        0x40u // Error : rba_Msc_SetSigVal failed
#define RBA_IOEXTCJ950_E_MSC_GET_SIG                        0x41u // Error : rba_Msc_GetSigVal failed
#define RBA_IOEXTCJ950_E_MSC_DATA_INVALID                   0x42u // Error : msc data invalid
#define RBA_IOEXTCJ950_E_MSC_TX_FAILED                      0x43u // Error : Transmission of MSC command failed
#define RBA_IOEXTCJ950_E_MSC_SETCMDVAL                      0x44u // Error : rba_Msc_SetCmdVal call failed
#define RBA_IOEXTCJ950_E_MSC_GETUSBUFFER                    0x45u // Error : rba_Msc_GetUsBuf call failed
#define RBA_IOEXTCJ950_E_MSC_GETCMDRESULT                   0x46u // Error : rba_Msc_GetCmdResult failed
#define RBA_IOEXTCJ950_E_MSC_WRONGRESULT                    0x47u // Error : Wrong MSC results
#define RBA_IOEXTCJ950_E_MSC_GETCMDVAL                      0x48u // Error : rba_Msc_GetCmdVal call failed
#define RBA_IOEXTCJ950_E_MSC_GET_CMDRES_USBUF               0x49u /* Error : rba_Msc_GetCmdResult or rba_Msc_GetUsBuf*/
#define RBA_IOEXTCJ950_E_MSC_GETSETCMDVAL                   0x50u /*Error : rba_Msc_GetCmdResult or rba_Msc_SetCmdVal*/

// Test impulse errors
#define RBA_IOEXTCJ950_E_TSTIMPACT                          0x60u // Error DIO/PWM test impulse active state failure
#define RBA_IOEXTCJ950_E_TSTIMPIDLE                         0x61u // Error DIO/PWM test impulse idle state failure
#define RBA_IOEXTCJ950_E_TSTIMPRSTR                         0x62u // Error DIO/PWM test impulse restore failure
#define RBA_IOEXTCJ950_E_PRV_TSTIMP_SET_NOK                 0x63u
#define RBA_IOEXTCJ950_E_TPULS_RUNNING                      0x64u
#define RBA_IOEXTCJ950_E_IOEXTLIB_TMRSTRT                   0x65u // Error In IoExtLib timer Start funtion

// run time config change
#define RBA_IOEXTCJ950_E_WRONG_MODE                         0x70u
#define RBA_IOEXTCJ950_E_SCB_MODE_SET                       0x71u
#define RBA_IOEXTCJ950_E_OL_DIAG_SET                        0x72u
#define RBA_IOEXTCJ950_E_DIO_GETDIAG                        0x73u
#define RBA_IOEXTCJ950_E_PWM_GETDIAG                        0x74u
#define RBA_IOEXTCJ950_E_CDRV_GETDIAG                       0x75u
#define RBA_IOEXTCJ950_E_POWERSTAGE_NOT_SUPPORTED_CFGDIAGCRNT 0x76u
#define RBA_IOEXTCJ950_E_MSC_SETSIG                         0x77u
#define RBA_IOEXTCJ950_E_MSC_SETMUX                         0x78u
#define RBA_IOEXTCJ950_E_CONFIG_DIAG_CURRENT_INVALID_PARALLEL_CONNECTION 0x79u
#endif

/* #defines for duty cycle */
#define RBA_IOEXTCJ950_PWM_ZEROPERC_DUTY                    0x0u
#define RBA_IOEXTCJ950_PWM_HUNDREDPERC_DUTY                 0x8000u

#define RBA_IOEXTCJ950_PWM_LOW                              0x01u
#define RBA_IOEXTCJ950_PWM_HIGH                             0x02u
#define RBA_IOEXTCJ950_NO_PWM                               0x00u


#define RBA_IOEXTCJ950_TESTEDFLAG_STB                       0x01u    /* Tested Flag for SCB error*/
#define RBA_IOEXTCJ950_TESTEDFLAG_STG                       0x02u    /* Tested Flag for SCG error*/
#define RBA_IOEXTCJ950_TESTEDFLAG_OVT                       0x04u    /* Tested Flag for the OVT error*/
#define RBA_IOEXTCJ950_TESTEDFLAG_OPL                       0x08u    /* Tested Flag for the OL error*/
#define RBA_IOEXTCJ950_TESTEDFLAG_PWM                       0x80u    /* Tested Flag to represent PWM signal*/
#define RBA_IOEXTCJ950_TESTEDFLAG_MASK                      (RBA_IOEXTCJ950_TESTEDFLAG_STG|   \
                                                            RBA_IOEXTCJ950_TESTEDFLAG_STB|   \
                                                            RBA_IOEXTCJ950_TESTEDFLAG_OVT|   \
                                                            RBA_IOEXTCJ950_TESTEDFLAG_OPL  )
#define RBA_IOEXTCJ950_TESTEDFLAG_SHIFT                     0x08u

/*Defines for Stage Tested Flags */
#define RBA_IOEXTCJ950_STAGETESTED_ILLEGAL                  0x80u
#define RBA_IOEXTCJ950_STAGEFLAG_ABORT                      0x40u
#define RBA_IOEXTCJ950_STAGEFLAG_DIAREQ                     0x10u
#define RBA_IOEXTCJ950_STAGEFLAG_DIARUN                     0x20u
#define RBA_IOEXTCJ950_STAGEFLAG_FIN                        0x04u
#define RBA_IOEXTCJ950_STAGEFLAG_RUN                        0x02u
#define RBA_IOEXTCJ950_STAGEFLAG_REQ                        0x01u
#define RBA_IOEXTCJ950_STAGEFLAG_MASK                       (RBA_IOEXTCJ950_STAGEFLAG_REQ | \
                                                             RBA_IOEXTCJ950_STAGEFLAG_RUN | \
                                                             RBA_IOEXTCJ950_STAGEFLAG_FIN)
#define RBA_IOEXTCJ950_STAGEFLAG_DIAGMASK                   (RBA_IOEXTCJ950_STAGEFLAG_DIAREQ | \
                                                             RBA_IOEXTCJ950_STAGEFLAG_DIARUN)
#define RBA_IOEXTCJ950_STAGEFLAG_DIAGSHIFT                  22u  //(26-4)
#define RBA_IOEXTCJ950_STAGEFLAG_SHIFT                      28u  //(28-0)

/* defines for the StageError_u8 */
#define RBA_IOEXTCJ950_STAGEERROR_STB                       0x01u   /* short to U battery                  */
#define RBA_IOEXTCJ950_STAGEERROR_STG                       0x02u   /* short to ground                     */
#define RBA_IOEXTCJ950_STAGEERROR_OVT                       0x04u   /* overtemperatureg                    */
#define RBA_IOEXTCJ950_STAGEERROR_OPL                       0x08u   /* open load                           */
#define RBA_IOEXTCJ950_STAGEERROR_NEW                       0x80u   /* new value indication                */

#define RBA_IOEXTCJ950_STAGEERROR_SHIFT                     0x0u
#define RBA_IOEXTCJ950_STAGEERROR_MASK                     (RBA_IOEXTCJ950_STAGEERROR_STB |  \
                                                            RBA_IOEXTCJ950_STAGEERROR_STG |  \
                                                            RBA_IOEXTCJ950_STAGEERROR_OVT |  \
                                                            RBA_IOEXTCJ950_STAGEERROR_OPL )

#define RBA_IOEXTCJ950_STAGEERROR_NEW_SHIFT                 24u //(31-7)

#define RBA_IOEXTCJ950_CLR_ERR_TESTABILITY                  0x0FFFu
#define RBA_IOEXTCJ950_SET_FINFLG_COMERR_NEWDATA            0xC0010000u
#define RBA_IOEXTCJ950_INVALID_SERVED_SIG_ID                0xFFu

/* defines for RD DIA_REGx received data */
#define RBA_IOEXTCJ950_DIAx_STG                             0x0000u /* Short to ground                     */
#define RBA_IOEXTCJ950_DIAx_OPL                             0x0001u /* open load                           */
#define RBA_IOEXTCJ950_DIAx_STB                             0x0002u /* Short to battery / overtemperature  */
#define RBA_IOEXTCJ950_DIAx_OK                              0x0003u /* ok (no error)                      */
#define RBA_IOEXTCJ950_PS_ERR_MSK                           0x03u
#define RBA_IOEXTCJ950_DIAREG_SEL_SHIFT                     0x02u
#define RBA_IOEXTCJ950_OUTDIAG_SEL_SHIFT                    0x01u
#define RBA_IOEXTCJ950_OUTDIAG_SEL_MSK                      0x03u

#define RBA_IOEXTCJ950_IDX_DIAG_REG1                        0x00u
#define RBA_IOEXTCJ950_IDX_DIAG_REG2                        0x01u
#define RBA_IOEXTCJ950_IDX_DIAG_REG3                        0x02u
#define RBA_IOEXTCJ950_IDX_DIAG_REG4                        0x03u
#define RBA_IOEXTCJ950_IDX_DIAG_REG5                        0x04u

#define RBA_IOEXTCJ950_IDX_DIAG_REG6                        0x00u
#define RBA_IOEXTCJ950_IDX_DIAG_REG7                        0x01u

#define RBA_IOEXTCJ950_IDX_CONREG1                          0x00u
#define RBA_IOEXTCJ950_IDX_CONREG2                          0x01u
#define RBA_IOEXTCJ950_IDX_CONREG3                          0x02u
#define RBA_IOEXTCJ950_IDX_CONREG4                          0x03u
#define RBA_IOEXTCJ950_RDCONREG1234_LEN                     0x04u

/* Defines for upstream index */
#define RBA_IOEXTCJ950_IDX_UPSTREAM1                        0x00u // Upstream data byte1
#define RBA_IOEXTCJ950_IDX_UPSTREAM2                        0x01u // Upstream data byte2
#define RBA_IOEXTCJ950_IDX_UPSTREAM3                        0x02u // Upstream data byte3
#define RBA_IOEXTCJ950_IDX_UPSTREAM4                        0x03u // Upstream data byte4

#define RBA_IOEXTCJ950_NUMPWRSTG                            18u
#define RBA_IOEXTCJ950_DIAC_MIN_PWRSTGNUM                   11u
#define RBA_IOEXTCJ950_DIAC_MAX_PWRSTGNUM                   RBA_IOEXTCJ950_NUMPWRSTG
#define RBA_IOEXTCJ950_OUT15_MASK                           0xFF9Fu /* Access-Mask for powerstage 15        */
#define RBA_IOEXTCJ950_OUT16_MASK                           0xF9FFu /* Access-Mask for powerstage 16        */
#define RBA_IOEXTCJ950_OUT15_SW_OFF                         0x0020u /* SwitchOff-Value for powerstage 15    */
#define RBA_IOEXTCJ950_OUT16_SW_OFF                         0x0200u /* SwitchOff-Value for powerstage 16    */
#define RBA_IOEXTCJ950_OUT1516_MASK                         0xF99Fu /* Access-Mask for powerstage 16        */
#define RBA_IOEXTCJ950_PWSTG15                              0x0Fu
#define RBA_IOEXTCJ950_PWSTG15_KEEP_STATE                   0x03u
#define RBA_IOEXTCJ950_PWSTG16_KEEP_STATE                   0x30u
#define RBA_IOEXTCJ950_PWSTG15_KEEP_STATE_MASK              RBA_IOEXTCJ950_PWSTG15_KEEP_STATE
#define RBA_IOEXTCJ950_PWSTG16_KEEP_STATE_MASK              RBA_IOEXTCJ950_PWSTG16_KEEP_STATE
#define RBA_IOEXTCJ950_PWSTG16                              0x10u

#define RBA_IOEXTCJ950_MSC_CMD_OFFSET                       0x0005u /* offset of data in msc command frame */
#define RBA_IOEXTCJ950_SHIFT_BY_FOUR                        0x04u
/* defines for OUT1516 handling */
#define RBA_IOEXTCJ950_OUT1516_STAT_MSK                     0x0003u /* OUT15, 16 delay and control bits    */
#define RBA_IOEXTCJ950_OUT1516_STAT_KEEP                    0x0003u /* keep state, restart timeout counter */
#define RBA_IOEXTCJ950_OUT1516_STAT_TIM                     0x0002u /* switch on,  restart timeout counter */
#define RBA_IOEXTCJ950_OUT1516_STAT_OFF                     0x0001u /* switch off                          */
#define RBA_IOEXTCJ950_OUT1516_STAT_ON                      0x0000u /* switch on, no delay                 */

/* defines for Chip error info */
#define RBA_IOEXTCJ950_CHIPERROR_COM                        0x01u
#define RBA_IOEXTCJ950_CHIPERROR_COT                        0x10u
#define RBA_IOEXTCJ950_CHIPERROR_CEF                        0x20u    /* BIT 5 INFO central ERR flag            */
#define RBA_IOEXTCJ950_CHIPERROR_NEW                        0x80u

#define RBA_IOEXTCJ950_CHIPERROR_COM_MASK                   RBA_IOEXTCJ950_CHIPERROR_COM
#define RBA_IOEXTCJ950_CHIPERROR_OT_MASK                    RBA_IOEXTCJ950_CHIPERROR_COT
#define RBA_IOEXTCJ950_CHIPERROR_CEF_MASK                   RBA_IOEXTCJ950_CHIPERROR_CEF /*BIT 5 INFO central ERR flag*/
#define RBA_IOEXTCJ950_CHIPERROR_NEW_MASK                   RBA_IOEXTCJ950_CHIPERROR_NEW

#define RBA_IOEXTCJ950_CHIPERROR_COM_SHIFT                  16u //(16-0)
#define RBA_IOEXTCJ950_CHIPERROR_COT_SHIFT                  16u //(20-4)
#define RBA_IOEXTCJ950_CHIPERROR_CEF_SHIFT                  16u //(21-5)
#define RBA_IOEXTCJ950_CHIPERROR_NEW_SHIFT                  24u //(31-7)

/* defines for Queue/Com error flags used in Chip Info Variable */
#define RBA_IOEXTCJ950_SEND_RDCONREG4_STS_MASK              0x01u /* mask for setting flag when Conreg4 read failed  */
#define RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK              0x02u /* mask for setting flag when Send Diag failed     */
#define RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK              0x04u /* mask for pending status of Diag Sequence        */
#define RBA_IOEXTCJ950_SEND_DIAG_SEQ_ERR_MASK               (RBA_IOEXTCJ950_SEND_DIAG_SEQ_FAIL_MASK |   \
                                                             RBA_IOEXTCJ950_SEND_DIAG_SEQ_PEND_MASK)

/* defines for DIAREG5  received data */
#define RBA_IOEXTCJ950_DIAREG5_RVD                          0x10u /* Reverse current status              */

/* defines for DIAREG6  received data */
#define RBA_IOEXTCJ950_DIAREG6_ABE                          0x08u /* ABE pin voltage level               */
#define RBA_IOEXTCJ950_DIAREG6_CEF                          0x10u /* Central error flag                  */
#define RBA_IOEXTCJ950_DIAREG6_COT                          0x20u /* Central overtemperature flag        */

#define RBA_IOEXTCJ950_DATA_OFFSET                          0x05u /* necessary shift value for access to the data part*/
/*
 ***************************************************************************************************
 * Write-Command-Frame
 ***************************************************************************************************
 */
#define RBA_IOEXTCJ950_WR_CONREG1                           0x0001u
#define RBA_IOEXTCJ950_WR_CONREG2                           0x0002u
#define RBA_IOEXTCJ950_WR_CONREG3                           0x0004u
#define RBA_IOEXTCJ950_WR_CONREG4                           0x000Du
#define RBA_IOEXTCJ950_WR_OUT1516                           0x0007u

/*
 ***************************************************************************************************
 * Read-Data-Command
 ***************************************************************************************************
 */
#define RBA_IOEXTCJ950_RD_DIAGREG1                          0x1013u
#define RBA_IOEXTCJ950_RD_DIAGREG2                          0x0813u
#define RBA_IOEXTCJ950_RD_DIAGREG3                          0x0413u
#define RBA_IOEXTCJ950_RD_DIAGREG4                          0x0213u
#define RBA_IOEXTCJ950_RD_DIAGREG5                          0x0113u
#define RBA_IOEXTCJ950_RD_DIAGREG6                          0x0093u  /* this register contains the ABE-Pin-Status */
#define RBA_IOEXTCJ950_RD_DIAGREG7                          0x0053u  /* this register contains the Over-/Undervoltage errors */

#define RBA_IOEXTCJ950_RD_IDENTREG                          0x0033u

/*
 ***************************************************************************************************
 * Read-Config-Command
 ***************************************************************************************************
 */
#define RBA_IOEXTCJ950_RD_CONREG1                           0x1010u
#define RBA_IOEXTCJ950_RD_CONREG2                           0x0810u
#define RBA_IOEXTCJ950_RD_CONREG3                           0x0410u
#define RBA_IOEXTCJ950_RD_CONREG4                           0x0210u
#define RBA_IOEXTCJ950_RD_OUT1516                           0x0110u


#define RBA_IOEXTCJ950_NOT_VALID_POWERSTAGE                 0xFFu
#define RBA_IOEXTCJ950_DUMMYDEVICE                          0xFFu
#define RBA_IOEXTCJ950_VALUE_ZERO                           0u
#define RBA_IOEXTCJ950_VALUE_ONE                            1u
#define RBA_IOEXTCJ950_VALUE_THREE                          3u
#define  RBA_IOEXTCJ950_VALUE_SIX                           6u
#define  RBA_IOEXTCJ950_VALUE_SEVEN                         7u
#define  RBA_IOEXTCJ950_VALUE_EIGHT                         8u
#define  RBA_IOEXTCJ950_VALUE_NINE                          9u
#define  RBA_IOEXTCJ950_VALUE_TEN                           10u
#define  RBA_IOEXTCJ950_VALUE_ELEVEN                        11u
#define RBA_IOEXTCJ950_VALUE_FOURTEEN                       14u
#define RBA_IOEXTCJ950_VALUE_FIFTEEN                        15u
#define RBA_IOEXTCJ950_VALUE_SIXTEEN                        16u
#define RBA_IOEXTCJ950_VALUE_SEVENTEEN                      17u
#define RBA_IOEXTCJ950_OUT15_DELAY_SHIFT                     6u
#define RBA_IOEXTCJ950_OUT16_DELAY_SHIFT                    10u

//#define for switchoff diag current
#define RBA_IOEXTCJ950_STAGE11_MASK                         0x0020u
#define RBA_IOEXTCJ950_STAGE12_MASK                         0x0040u
#define RBA_IOEXTCJ950_STAGE13_MASK                         0x0080u
#define RBA_IOEXTCJ950_STAGE14_MASK                         0x0100u
#define RBA_IOEXTCJ950_STAGE17_MASK                         0x0200u
#define RBA_IOEXTCJ950_STAGE18_MASK                         0x0400u
#define RBA_IOEXTCJ950_STAGE15_MASK                         0x0080u
#define RBA_IOEXTCJ950_STAGE16_MASK                         0x0800u
#define RBA_IOEXTCJ950_MIN_PWSTG_SW_CURR_NUM                0x0Bu
#define RBA_IOEXTCJ950_MAX_PWSTG_SW_CURR_NUM                0x12u
#define RBA_IOEXTCJ950_STAGE15                              0x0Fu
#define RBA_IOEXTCJ950_STAGE16                              0x10u
/* no of stages that supports run time OL diagnonis current enable/disable */
#define RBA_IOEXTCJ950_NO_OF_SUPPORTED_SW_OFF_STAGES        0x08u
#define RBA_IOEXTCJ950_CJ950_DATA_OFFSET                     0x5u
#define RBA_IOEXTCJ950_RISING_EDGE                           0x1u
#define RBA_IOEXTCJ950_FALLING_EDGE                          0x2u
#define RBA_IOEXTCJ950_BOTH_EDGES                            0x3u
#define RBA_IOEXTCJ950_NO_NOTIFICATION                       0xFFu

#define RBA_IOEXTCJ950_SIG_NO_CFG 0u,0u,0u,0xFFFFu,0xFFFFu,0xFFu,0xFFu,0u,TRUE

/* defines for OUT1516TstPlsSt handling in callback  */
#define RBA_IOEXTCJ950_OUT1516TP_ACTIVE                      0x01u
#define RBA_IOEXTCJ950_OUT1516TP_IDLE                        0x02u

/* Peripheral Monitoring Defines */
#define RBA_IOEXTCJ950_COM_ERRCTR_STEP                       0x2u
#define RBA_IOEXTCJ950_COM_ERRCTR_LIMIT                      0x0Au
#define RBA_IOEXTCJ950_COM_PEND_CTR_LIMIT                    0x03u
#define RBA_IOEXTCJ950_POR_MON_STBY_MSK                      0x07u
#define RBA_IOEXTCJ950_POR_MON_STBY_PM                       0x02u
/* Ext Lib defines */
#define RBA_IOEXTCJ950_NO_TSTDFLG_SIGNAL                     0xFFFFu // Incorrect ExtLib device Id(Device dont have Dio/Pwm signals)

/* defines for Pvmt interfaces */
#define RBA_IOEXTCJ950_PVMT_OFFSET_SHIFT              0x5u
#define RBA_IOEXTCJ950_PVMT_STS_MSK                   0x03u
/* defines for DIAREG7  received data */
#define RBA_IOEXTCJ950_PVMT_UNDRVLTG                  0x01u /* Under voltage detected by VDD monitoring */
#define RBA_IOEXTCJ950_PVMT_OVRVLTG                   0x02u /* Overvoltage detected by VDD monitoring   */
#define RBA_IOEXTCJ950_PVMT_VLTG_OK                   0x03u /* No overvoltage/undervoltage detected by VDD monitoring */

/* defines for CONREG4 received data */
#define RBA_IOEXTCJ950_PVMT_MON_LATCH_MASK            0x80u /* mask for clearing the MON_LATCH bit        */
#define RBA_IOEXTCJ950_PVMTLATCH_VAL                  0x80u /* Overvoltage failure will be latched. Normal operation
                                                              after reset, POR or by setting this bit to 0 */
#define RBA_IOEXTCJ950_PVMTNOLATCH_VAL                0x00u

#define RBA_IOEXTCJ950_PVMT_MON_THRES_MASK            0x40u /* mask for clearing the MON_THRES bit        */
#define RBA_IOEXTCJ950_PVMTLOLIM_VAL                  0x40u /* Test undervoltage threshold */
#define RBA_IOEXTCJ950_PVMTUPLIM_VAL                  0x00u /* Test overvoltage threshold  */

#define RBA_IOEXTCJ950_PVMT_MON_TEST_MASK             0x20u /* mask for clearing the MON_TEST bit        */
#define RBA_IOEXTCJ950_PVMT_TEST_ACT                  0x00u /* Test active */
#define RBA_IOEXTCJ950_PVMT_TEST_INACT                0x20u /* Test inactive */

#define RBA_IOEXTCJ950_PVMTLATCH                      (0x1400u | RBA_IOEXTCJ950_WR_CONREG4) /* OV error is latched,
                                                                                              Test Inactive */
#define RBA_IOEXTCJ950_PVMTNOLATCH                    (0x0400u | RBA_IOEXTCJ950_WR_CONREG4) /* OV error is Not latched,
                                                                                              Test Inactive */
#define RBA_IOEXTCJ950_PVMTLOLIM                      (0x0800u | RBA_IOEXTCJ950_WR_CONREG4) /* UV threshold, Test active,
                                                                                              OV error is Not latched */
#define RBA_IOEXTCJ950_PVMTUPLIM                      (0x0000u | RBA_IOEXTCJ950_WR_CONREG4) /* OV threshold, Test active,
                                                                                              OV error is Not latched */
#define RBA_IOEXTCJ950_PVMT_CONF_MASK                 0xE3EDu /* mask for clearing the Pvmt relevant bits        */

#define RBA_IOEXTCJ950_ABEIMPCT_IMMD                  (0x0200u | RBA_IOEXTCJ950_WR_CONREG4) /* ABE and VDD monitoring
                                                                              will disable the OUT1..OU18 immediately*/
#define RBA_IOEXTCJ950_ABEIMPCT_DLYD                  (0x0000u | RBA_IOEXTCJ950_WR_CONREG4) /* ABE and VDD monitoring
                                                       will disable the OUT1..OU18 with after the delay (tFIL OFF DEL)*/
#define RBA_IOEXTCJ950_ABEIMPACT_MASK                 0xFDEDu /* mask for clearing the ABE Impact bits        */

#define RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG_MASK       0x01u
#define RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG            RBA_IOEXTCJ950_PVMT_MIRRSTS_DIAREG_MASK
#define RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG_MASK       0x02u
#define RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG            RBA_IOEXTCJ950_PVMT_MIRRSTS_CONREG_MASK
#define RBA_IOEXTCJ950_SCBMODE_SWITCHOFF              0xFFu
#define RBA_IOEXTCJ950_SCBMODE_CURRENTLIMIT           0xAAu
// typedef for Pwm period and duty
typedef uint32 rba_IoExtCj950_tiPeriod_tu32;
typedef uint16  rba_IoExtCj950_ratDuty_tu16;
// typedef for signal index
typedef uint16 rba_IoExtCj950_idxSignal_tu16;
//Enumeration for the power stage array index
typedef enum
{
    rba_IoExtCj950_Power_Stage1_e = 0u,
    rba_IoExtCj950_Power_Stage2_e,
    rba_IoExtCj950_Power_Stage3_e,
    rba_IoExtCj950_Power_Stage4_e,
    rba_IoExtCj950_Power_Stage5_e,
    rba_IoExtCj950_Power_Stage6_e,
    rba_IoExtCj950_Power_Stage7_e,
    rba_IoExtCj950_Power_Stage8_e,
    rba_IoExtCj950_Power_Stage9_e,
    rba_IoExtCj950_Power_Stage10_e,
    rba_IoExtCj950_Power_Stage11_e,
    rba_IoExtCj950_Power_Stage12_e,
    rba_IoExtCj950_Power_Stage13_e,
    rba_IoExtCj950_Power_Stage14_e,
    rba_IoExtCj950_Power_Stage15_e,
    rba_IoExtCj950_Power_Stage16_e,
    rba_IoExtCj950_Power_Stage17_e,
    rba_IoExtCj950_Power_Stage18_e
}rba_IoExtCj950_PowerStageIdx_ten;
//Enumeration for Monitoring Status
typedef enum
{
    rba_IoExtCj950_PvmtMonStop_e, // Flag to indicate Monitoring is Stopped
    rba_IoExtCj950_PvmtMonStart_e // Flag to indicate Monitoring is Started
}rba_IoExtCj950_PvmtMonStatus_ten;
// Type definition of the structure to hold the init value of the conf registers
typedef struct
{
    rba_Msc_xCmdVal_tuo xMscInitConReg1_uo;   // Init value of config reg1
    rba_Msc_xCmdVal_tuo xMscInitConReg2_uo;   // Init value of config reg2
    rba_Msc_xCmdVal_tuo xMscInitConReg3_uo;   // Init value of config reg3
    rba_Msc_xCmdVal_tuo xMscInitConReg4_uo;   // Init value of config reg4
    rba_Msc_xCmdVal_tuo xMscInitConReg1516_uo;// Init value of config reg1516
    rba_Msc_xCmdVal_tuo xMscKeepStateConReg1516_uo;// Keep state value of config reg1516
}rba_IoExtCj950_ConfigReg_tst;

// Typedef structure to hold the chip error info
typedef struct
{
    uint8   chipErrorInfo_u8;                 // To hold the chip error information
    uint8   xComErrCntr_u8;                   // To hold the com error count information
    uint8   xQueueErrorFlags_u8;              // To hold the flags for communication or queue errors for Msc commands
    uint8   xPendingCntr_u8;                  // Counter for tracking number of rasters a command has been pending
    boolean xComErrHeal_b;                    // Flag to indicate com error in healing phase or not
    boolean xKeepAlvErrIni_b;                 // Flag to indicate Error Chip Initialisation
    boolean xKeepAlvErrDrv_b;                 // Flag to indicate Error in Drive
    boolean xActScbSeq_b;                     // Flag to send the Scb Mode change cmd in proc for the chip
    boolean xActivateSwOffDiagCmd_b;          // Flag to send the switch off diag current in proc for the chip
    rba_IoExtCj950_PvmtMonStatus_ten stMonMode_en; // Flag to Indicate the status of Monitoring Mode
    rba_Msc_xCmdVal_tuo xWrOut1516State_uo;   // Keep state value of config reg1516
}rba_IoExtCj950_VarChipInfo_tst;
// Typedef structure to hold the read data of Conreg4 and Diagre6&7
typedef struct
{
    uint8 diaReg6_u8;
    uint8 diaReg7_u8;
    uint8 conReg4_u8;
    uint8 xPvmtMirrorStatus_u8;
} rba_IoExtCj950_MscMirror_tst;
// Typedef structure to hold the signal info of DIO and Pwm signals
typedef struct
{
    uint32 xParallelStageInfo_u32;               // Parallel power stage info
    uint32 tiActvTstTime_u32;                    /* Test pulse active time */
    uint32 tiIdleTstTime_u32;                    /* Test pulse idle time */
    rba_IoExtCj950_idxSignal_tu16 idSignal_u16; // MSC or MCU pwm signal index of the signal
    uint16 idxExtLibSignal_u16;                   /* ioExtLib based sig id        */
    uint8 chipNum_u8;                             // Chip number of the signal
    uint8 pwrStgNum_u8;                           // Power stage number of the signal
    uint8 xPolarity_u8;                           /* Pwm polarity */
    boolean isOlDiagnosisDisabled_b;                /*open load diagnosis enable/disable */
}rba_IoExtCj950_SignalConfig_tst;
// Typedef structure to hold the pwm signal characterstics
typedef struct
{
    rba_IoExtCj950_tiPeriod_tu32 tiPeriod_tu32;   // period of the Pwm signal
    rba_IoExtCj950_ratDuty_tu16  ratDuty_tu16;    // duty cycle of the signal
    boolean isDutyPeriodChanged_b;                // To check if duty/Period is modified during test impulse
}rba_IoExtCj950_PwmPpty_tst;

// Typedef structure to hold the CDRV signal details
typedef struct
{
    void (*const  cdrvCallBack_cfp)(void);     // CDRV call back notification function
}rba_IoExtCj950_CdrvPpty_tst;
// Typedef structure to hold the diagnosis info
typedef struct
{
    uint16 idxExtLibSig_u16;                // Ext lib signal Id
    uint8 xStageTested_u8;                  // Power stage stage tested Info
    uint8 xStageError_u8;                   // Power stage error
    uint8 xStageFlags_u8;                   // Test impulse info
    boolean isOlDiagnosisDisabled_b;          // Flag to store the OL diagnosis enable/disable status
}rba_IoExtCj950_DiagStage_tst;

#define RBA_IOEXTCJ950_DIAGSTAGE_INI_VAL {0xffffu, 0u, 0u, 0u, FALSE}

// Typedef structure to store the dio signal charecterstic
typedef struct
{
    rba_IoSigDio_stSignal_ten stSignal_en;  // state of DIO signal
}rba_IoExtCj950_DioPpty_tst;

// Typedef structure for test pulse handling
typedef struct
{
    uint8 xTstPulseReqCnt_u8;              // Counter for test pulse requested
    uint8 xServedSignalId_u8;              // Current served signal Id
    uint8 xMaxValueLoop_u8;                // Maxvalue loop
    uint8 xStartValueLoop_u8;              // Min value loop
    boolean xTstPulseAbort_b;              // Set in case of Test pulse failed
}rba_IoExtCj950_GlobalTstPulse_tst;
// Typedef structure for Pvmt signals
typedef struct
{
    uint8 chipNum_u8;
}rba_IoExtCj950_PvmtSignal_tst;
// Typedef structure to hold the ExtLib Device Ids
typedef struct
{
    uint16 idxExtLibDevice_u16;            // Ext Lib device Id genearated in Extlib
}rba_IoExtCj950_ExtLibDevId_tst;

// Typedef structure to hold the post build info
typedef struct
{
    const rba_IoExtCj950_ConfigReg_tst* ConfigReg_pcst;           // Array of initialization values
    const rba_IoExtCj950_SignalConfig_tst* SignalConfig_pcast;    // Signal configuration
    rba_IoExtCj950_DioPpty_tst* Dio_past;                         // Pointer to Dio sig properties
    rba_IoExtCj950_PwmPpty_tst* Pwm_past;                         // Pointer to Pwm signal properties
    const rba_IoExtCj950_CdrvPpty_tst* Cdrv_past;                 // Pointer to Cdrv signal properties
    const rba_IoExtCj950_PvmtSignal_tst* PvmtConfig_pcast;        // Signal configuration
    const rba_IoExtCj950_ExtLibDevId_tst* ExtLibDeviceIds_pcast;  // ExtLib device Index
    const uint16 extLibTimerId;                                   // Ext lib timer id
    const uint8 numChips_u8;                                     // Total number of chips in the configuration set
}rba_IoExtCj950_PbConfig_tst;
// Typedef structure to hold the Msc command index of Cj950 commands
typedef struct
{
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg1_uo;                      // WR_CONREG1
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg2_uo;                      // WR_CONREG2
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg3_uo;                      // WR_CONREG3
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg4_uo;                      // WR_CONREG4
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg4_AbeImpact_uo;            // Write ABE state in WR_CONREG4
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg1516_uo;                   // WR_CONREG1516
    rba_Msc_idxCmd_tuo xMscCmd_WrConReg1516TstPls_uo;             // WR_CONREG1516 for Test pulse sequence
    rba_Msc_idxCmd_tuo xMscCmd_WrRst_uo;                          // Soft reset command
    rba_Msc_idxCmd_tuo xMscCmd_WrStart_uo;                        // Start command
    rba_Msc_idxCmd_tuo xMscCmd_RdConfig_uo;                       // Read config reg command
    rba_Msc_idxCmd_tuo xMscCmd_RdDiag_uo;                         // Read diagnosis command
    rba_Msc_idxCmd_tuo xMscCmd_RdConfig4_uo;                      // Read config4 command
    rba_Msc_idxCmd_tuo xMscCmd_ReadPvmtConfig_uo;                 // Read config4 command
    rba_Msc_idxCmd_tuo xMscCmd_ReadPvmtInfo_uo;                   // Abe status and Pvmt status read command
    rba_Msc_idxCmd_tuo xMscCmd_ReadDiagReg67_uo;                  // Abe status,Pvmt status and Msc_Mon read command
}rba_IoExtCj950_MscCmdCnt_tst;

#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)

#define  RBA_IOEXTCJ950_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

extern rba_IoExtCj950_GlobalTstPulse_tst rba_IoExtCj950_Prv_GlobalTstPulse_st;
extern rba_IoExtCj950_DiagStage_tst
                        rba_IoExtCj950_Prv_DiagStage_ast[RBA_IOEXTCJ950_MAX_DEVICES * RBA_IOEXTCJ950_NUMPWRSTG];

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

#define  RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

extern const rba_IoExtCj950_PbConfig_tst rba_IoExtCj950_ConfigSets_acst[RBA_IOEXTCJ950_NUM_DATASETS];


#define  RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H


#define  RBA_IOEXTCJ950_START_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

/* Diagnosis related */
extern void rba_IoExtCj950_Prv_EvalDiagSequence(uint8 numChips_u8);
extern void rba_IoExtCj950_Prv_EvalConreg4Sequence(uint8 numChips_u8);
extern void rba_IoExtCj950_Prv_PwrStgErr_Ana(uint8 xPwrStgErr_u8,
                                             uint8 xOverTemperature_u8,
                                             rba_IoExtCj950_DiagStage_tst* diagStage_pst);
extern Std_ReturnType rba_IoExtCj950_Prv_CmdErr_Analysis(rba_Msc_idxCmd_tuo mscRdCmd_uo,
                                                         rba_Msc_xCmdResult_ten *cmdResult_en);

extern void rba_IoExtCj950_Prv_SendDiagSequence(void);
extern void rba_IoExtCj950_Prv_TstdFlag_MeasurementStart(uint8 xChipNum_u8);
extern void rba_IoExtCj950_Prv_UpdKeepAlvErr(uint8 idxDev_u8);

extern uint8 rba_IoExtCj950_Prv_GetPowerStageIdx(uint8 xPwrStgNumber_u8);
extern Std_ReturnType rba_IoExtCj950_Prv_DioSetViaMscSig  (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                       rba_IoSigDio_stSignal_ten     stSignal_en);
extern Std_ReturnType rba_IoExtCj950_Prv_DioSetViaMscCmd  (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                       rba_IoSigDio_stSignal_ten     stSignal_en);
extern Std_ReturnType rba_IoExtCj950_Prv_DioGetViaMscCmd  (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                       rba_IoSigDio_stSignal_ten    *stSignal_pen);
extern Std_ReturnType rba_IoExtCj950_Prv_DioGetViaMscSig  (rba_IoSigDio_idSignal_tu16    idSignal_u16,
                                                       rba_IoSigDio_stSignal_ten    *stSignal_pen);
#if (RBA_IOEXTCJ950_CFG_DIAG_API == STD_ON)
extern void rba_IoExtCj950_TstPlsActiveState(void);
extern void rba_IoExtCj950_TstPlsIdleState(void);
extern void rba_IoExtCj950_TstPlsRestore(void);
extern void rba_IoExtCj950_Prv_Out1516_TpCallback(void);
extern Std_ReturnType rba_IoExtCj950_Prv_DioSetViaTpMscCmd ( rba_IoSigDio_idSignal_tu16  idSignal_u16,
                                                      rba_IoSigDio_stSignal_ten   stSignal_en   );
extern Std_ReturnType rba_IoExtCj950_Prv_TestPulse(void);
#endif

extern void rba_IoExtCj950_TstpulseDummy(void);

#if ((RBA_IOEXTCJ950_MAXDIO_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXPWM_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO) ||                                                   \
     (RBA_IOEXTCJ950_MAXCDRV_SIGNALS > RBA_IOEXTCJ950_VALUE_ZERO)                                                     \
     )
extern Std_ReturnType rba_IoExtCj950_Prv_CfgDiagCrnt(uint16 idSignal_u16, uint8 stDiagCrnt_u8);
#endif

#define  RBA_IOEXTCJ950_STOP_SEC_CODE
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

extern const rba_IoExtCj950_PbConfig_tst *rba_IoExtCj950_Prv_PbConfig_pcst;

#define  RBA_IOEXTCJ950_STOP_SEC_DEFAULT_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H


extern rba_IoExtCj950_VarChipInfo_tst rba_IoExtCj950_Prv_VarChipInfo_ast[RBA_IOEXTCJ950_MAX_DEVICES];

extern rba_IoExtCj950_MscMirror_tst rba_IoExtCj950_MscMirror_ast[RBA_IOEXTCJ950_MAX_DEVICES];

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

extern const rba_IoExtCj950_MscCmdCnt_tst rba_IoExtCj950_MscCmdCnt_cast[RBA_IOEXTCJ950_MAX_DEVICES];

#define  RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ950_MEMMAP_H

extern uint8 rba_IoExtCj950_Out1516TstPlsSt_u8;

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_CLEARED_8
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_VAR_INIT_BOOLEAN
#include RBA_IOEXTCJ950_MEMMAP_H

// Variable for distinction between polling mode and interrupt mode
extern boolean rba_IoExtCj950_Prv_UsePollingMode_b;

#define  RBA_IOEXTCJ950_STOP_SEC_VAR_INIT_BOOLEAN
#include RBA_IOEXTCJ950_MEMMAP_H

#endif // #if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)
#endif // #ifndef RBA_IOEXTCJ950_PRV_H

