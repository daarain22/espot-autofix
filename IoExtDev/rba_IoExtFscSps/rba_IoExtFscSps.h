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

#ifndef RBA_IOEXTFSCSPS_H
#define RBA_IOEXTFSCSPS_H

/* Module IDs */
/* TODO: Correct IDs */
#define RBA_IOEXTFSCSPS_VENDOR_ID   (6)
#define RBA_IOEXTFSCSPS_MODULE_ID   (254)
#define RBA_IOEXTFSCSPS_INSTANCE_ID (196)

/* Autosar versions */
#define RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTFSCSPS_AR_RELEASE_REVISION_VERSION (2)

/* Software versions  - MAJOR-Version will be fix to 2 forever (anyway SDOM variant is 1)*/
/*                      MINOR-Version represent the current SDOM-version                 */
/*                      PACTH-Version represent the current SDOM-bugfix                  */
#define RBA_IOEXTFSCSPS_SW_MAJOR_VERSION (2)
#define RBA_IOEXTFSCSPS_SW_MINOR_VERSION (5)
#define RBA_IOEXTFSCSPS_SW_PATCH_VERSION (0)

/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
 */

// include the generic auto generated header file
#include "rba_IoExtFscSps_Cfg.h"


#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version of Std_Types undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version of Std_Types undefined or mismatched"
#endif

#include "rba_IoExtFscSrv.h"
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version of rba_IoExtFscSrv undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version of rba_IoExtFscSrv undefined or mismatched"
#endif

#if( RBA_IOEXTFSCSPS_NUMIDX_DIO > 0)
    #include "rba_IoMcuDio.h"
    #if (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version of rba_IoMcuDio undefined or mismatched"
    #endif
    #if (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR minor version of rba_IoMcuDio undefined or mismatched"
    #endif
#endif

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version of rba_IoSigDio undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version of rba_IoSigDio undefined or mismatched"
#endif

#if ( RBA_IOEXTFSCSPS_NUMIDX_PWM > 0)
    #include "rba_IoMcuPwm.h"
    #if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
        #error "AUTOSAR major version of rba_IoMcuPwm undefined or mismatched"
    #endif
    #if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
        #error "AUTOSAR minor version of rba_IoMcuPwm undefined or mismatched"
    #endif
#endif

#include "rba_IoSigPwm.h"
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version of rba_IoSigPwm undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version of rba_IoSigPwm undefined or mismatched"
#endif


#include "rba_IoDiagPs.h"
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION) || (RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version of rba_IoDiagPs undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION) || (RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCSPS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version of rba_IoDiagPs undefined or mismatched"
#endif


#include "rba_IoExtFscSps_Types.h"

// include the auto generated header file
#include "rba_IoExtFscSps_PBcfg.h"

/*
 ***********************************************************************************************************************
 * Macros
 ***********************************************************************************************************************
 */

/* Service IDs */
#define RBA_IOEXTFSCSPS_SERVICE_ID_INIT                         0x00u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PROCINIEND                   0x01u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PROC                         0x02u
#define RBA_IOEXTFSCSPS_SERVICE_ID_MOINITCHECK                  0x03u

#define RBA_IOEXTFSCSPS_SERVICE_ID_GETVERSIONINFO               0x10u
#define RBA_IOEXTFSCSPS_SERVICE_ID_GETVAR                       0x11u

#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOGET                       0x20u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOSET                       0x21u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOSWITCHOFF                 0x22u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOSETDIR                    0x23u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOGETDIAGINFO               0x24u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOTSTIMP                    0x25u
#define RBA_IOEXTFSCSPS_SERVICE_ID_DIOCFGDIAGCRNT               0x26u

#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMGET                       0x30u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETPERIODANDDUTY          0x31u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETPERIODANDDUTYIMMEDIATE 0x32u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETDUTY                   0x33u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMSETDUTYIMMEDIATE          0x34u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMSWITCHOFF                 0x35u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMDISABLENOTIFICATION       0x36u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMENABLENOTIFICATION        0x37u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMGETDIAGINFO               0x38u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMTSTIMP                    0x39u
#define RBA_IOEXTFSCSPS_SERVICE_ID_PWMCFGDIAGCRNT               0x3Au

/*********************************************************************************************************************
 *
 *
 *            GETVAR curr
 *            |
 *            |   PWM-diag current
 *            |   | PWM- diag testpulse
 *            |   | | PWM-diag get
 *            |   | | | PWM-disable notification
 *            |   | | | | PWM-enable notification
 *            |   | | | | | PWM-switch off
 *            |   | | | | | | PWM-set duty immediate
 *            |   | | | | | | | PWM-set duty
 *            |   | | | | | | | | PWM-set period and duty immediate
 *            |   | | | | | | | | | PWM-set period and duty
 *            |   | | | | | | | | | | PWM-get
 *            |   | | | | | | | | | | |
 *            |   | | | | | | | | | | |   DIO diag current
 *            |   | | | | | | | | | | |   | DIO diag testpulse
 *            |   | | | | | | | | | | |   | | DIO diag get
 *            |   | | | | | | | | | | |   | | | DIO-setdir
 *            |   | | | | | | | | | | |   | | | | DIO-switch-off
 *            |   | | | | | | | | | | |   | | | | | DIO-set
 *            |   | | | | | | | | | | |   | | | | | | DIO-get
 *            |   | | | | | | | | | | |   | | | | | | | MoInitCheck
 *            |   | | | | | | | | | | |   | | | | | | | | RD-Stat-Reg(eval)
 *            |   | | | | | | | | | | |   | | | | | | | | | RD-Stat-Reg(during proc)
 *            |   | | | | | | | | | | |   | | | | | | | | | | WR-Ctrl-Reg (rval)
 *            |   | | | | | | | | | | |   | | | | | | | | | | | WR-Ctrl-Reg(during proc)
 *            |   | | | | | | | | | | |   | | | | | | | | | | | | Proc
 *            |   | | | | | | | | | | |   | | | | | | | | | | | | | IniEnd
 *            |   | | | | | | | | | | |   | | | | | | | | | | | | | | Init
 *            |   | | | | | | | | | | |   | | | | | | | | | | | | | | |
 *            V   V V V V V V V V V V V   V V V V V V V V V V V V V V V
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |0|0|0| |x| | | | | | | | | | | |x| | | | | | | | | | | | | | | |
 *     +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *     |       |       |       |       |       |       |       |       |
 *     3130292827262524..          ..1615...        ..8 7 6 5 4 3 2 1 0
 *
 *********************************************************************************************************************
 */
#define      RBA_IOEXTFSCSPS_ERROR_INIT_POS            0
#define      RBA_IOEXTFSCSPS_ERROR_INIEND_POS          1
#define      RBA_IOEXTFSCSPS_ERROR_PROC_POS            2
#define      RBA_IOEXTFSCSPS_ERROR_WRITECTRL_POS       3
#define      RBA_IOEXTFSCSPS_ERROR_EVALCTRL_POS        4
#define      RBA_IOEXTFSCSPS_ERROR_READSTAT_POS        5
#define      RBA_IOEXTFSCSPS_ERROR_EVALSTAT_POS        6
#define      RBA_IOEXTFSCSPS_ERROR_MOINITCHECK_POS     7

#define      RBA_IOEXTFSCSPS_ERROR_DIOGET_POS          8
#define      RBA_IOEXTFSCSPS_ERROR_DIOSET_POS          9
#define      RBA_IOEXTFSCSPS_ERROR_DIOSWITCHOFF_POS    10
#define      RBA_IOEXTFSCSPS_ERROR_DIOSETDIR_POS       11
#define      RBA_IOEXTFSCSPS_ERROR_DIODIAGGET_POS      12
#define      RBA_IOEXTFSCSPS_ERROR_DIODIAGTST_POS      13
#define      RBA_IOEXTFSCSPS_ERROR_DIODIAGCUR_POS      14

#define      RBA_IOEXTFSCSPS_ERROR_PWMGET_POS          16
#define      RBA_IOEXTFSCSPS_ERROR_PWMSETPD_POS        17
#define      RBA_IOEXTFSCSPS_ERROR_PWMSETPDI_POS       18
#define      RBA_IOEXTFSCSPS_ERROR_PWMSETD_POS         19
#define      RBA_IOEXTFSCSPS_ERROR_PWMSETDI_POS        20
#define      RBA_IOEXTFSCSPS_ERROR_PWMSWITCHOFF_POS    21
#define      RBA_IOEXTFSCSPS_ERROR_PWMENA_POS          22
#define      RBA_IOEXTFSCSPS_ERROR_PWMDIS_POS          23
#define      RBA_IOEXTFSCSPS_ERROR_PWMDIAGGET_POS      24
#define      RBA_IOEXTFSCSPS_ERROR_PWMDIAGTST_POS      25
#define      RBA_IOEXTFSCSPS_ERROR_PWMDIAGCUR_POS      26

#define      RBA_IOEXTFSCSPS_ERROR_GETVAR_POS          28

/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
 */



/*
 ***********************************************************************************************************************
 * Extern declarations - public functions
 ***********************************************************************************************************************
 */

#define RBA_IOEXTFSCSPS_START_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"
/* scheduled processes */
extern void  rba_IoExtFscSps_Proc(void);
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE_FAST
#include "rba_IoExtFscSps_MemMap.h"


#define RBA_IOEXTFSCSPS_START_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/* init functions */
extern void           rba_IoExtFscSps_Init           ( const rba_IoExtFscSps_ConfigType * const idxPbConfig_cpcu32);
/* Init check for monitoring */
extern Std_ReturnType rba_IoExtFscSps_MoInitCheck    ( const rba_IoExtFscSps_ConfigType * idxPB_cpcu8 );

extern void           rba_IoExtFscSps_ProcIniEnd     ( void );

/* Interface to the version information of this module */
extern void           rba_IoExtFscSps_GetVersionInfo ( Std_VersionInfoType * versionInfo_pst);

/* Interface to get current value in milliampere */
extern Std_ReturnType rba_IoExtFscSps_GetVarPar      ( uint16    idGetVar_u16 ,
                                                       sint32  * xCurr_ps32
                                                     );
extern Std_ReturnType rba_IoExtFscSps_GetVarCurr     ( uint16    idGetVar_u16 ,
                                                       sint32  * xCurr_ps32
                                                     );
#define RBA_IOEXTFSCSPS_STOP_SEC_CODE
#include "rba_IoExtFscSps_MemMap.h"

/*
 ***********************************************************************************************************************
 * Global variables
 ***********************************************************************************************************************
 */
#define  RBA_IOEXTFSCSPS_START_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"


/*
 ***********************************************************************************************************************
 * rba_IoSigDio_DeviceInterface_tst -> DIO Control Interfaces
 ***********************************************************************************************************************
 */
//         typedef struct
//         {
//             // Pointer to the device-specific function for getting the state of a digital input signal
//             Std_ReturnType (*Get_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten *stSignal_pen);
//
//             // Pointer to the device-specific function for setting the state of a digital output signal
//             Std_ReturnType (*Set_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten stSignal_en);
//
//             // Pointer to the device-specific function for switching a digital output signal off
//             Std_ReturnType (*SwitchOff_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16);
//
//             // Pointer to the device-specific function for setting the direction of a digital signal
//             Std_ReturnType (*SetDir_pfct)(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stDirection_ten stDirection_en);
//
//         } rba_IoSigDio_DeviceInterface_tst;
extern const rba_IoSigDio_DeviceInterface_tst rba_IoExtFscSps_DioInterface_cst;

/*
 ***********************************************************************************************************************
 * rba_IoSigDio_DeviceInterface_tst -> DIO diagnosis Interfaces
 ***********************************************************************************************************************
 */
//         typedef struct
//         {
//             /* function ptr to GetDiagInfo */
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, GetDiagInfo_pfct) (uint16 idSignal_u16, uint32 *stDiagInfo_pu32);
//             /* function ptr to TestImpulse start */
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, TstImp_pfct) (uint16 idSignal_u16);
//             /* function ptr to activate/deactivate diagnosis current*/
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, CfgDiagCrnt_pfct) (uint16 idSignal_u16, uint8 stDiagCrnt_u8);
//
//         } rba_IoDiagPs_DeviceInterface_tst;
//         typedef rba_IoDiagPs_DeviceInterface_tst rba_IoDiagPs_DeviceInterfaceDio_tst;
extern const rba_IoDiagPs_DeviceInterfaceDio_tst rba_IoExtFscSps_DioDiagInterface_cst;

/*
 ***********************************************************************************************************************
 * rba_IoSigPwm_DeviceInterface_tst -> PWM Control Interfaces
 ***********************************************************************************************************************
 */
//         typedef struct
//         {
//             // Pointer to the device-specific function for getting the output state of a pwm output signal
//             Std_ReturnType (*GetOutputState_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                   rba_IoSigPwm_stSignal_tu8 *stSignal_pu8);
//
//             // Pointer to the device-specific function for setting the period and duty cycle of a owm output signal
//             Std_ReturnType (*SetPeriodAndDuty_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                     rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
//                                                     rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
//
//             // Pointer to the device-specific function for setting the Immediate duty cycle and period of a owm output signal
//             Std_ReturnType (*SetPeriodAndDutyImmediate_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                              rba_IoSigPwm_tiPeriod_tu32 tiPeriod_u32,
//                                                              rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
//
//             // Pointer to the device-specific function for setting duty cycle of a owm output signal
//             Std_ReturnType (*SetDutyCycle_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                 rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
//
//             // Pointer to the device-specific function for setting the Immediate duty cycle of a owm output signal
//             Std_ReturnType (*SetDutyCycleImmediate_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                          rba_IoSigPwm_ratDuty_tu16 ratDuty_u16);
//
//             // Pointer to the device-specific function for setting a pwm output signal to idle condition
//             Std_ReturnType (*SwitchOff_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
//
//             // Pointer to the device-specific function for enabling notification to a pwm output signal
//             Std_ReturnType (*EnableNotification_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16,
//                                                       Pwm_EdgeNotificationType Notification_en);
//
//             // Pointer to the device-specific function for disabling notification to a pwm output signal
//             Std_ReturnType (*DisableNotification_pfct)(rba_IoSigPwm_idSignal_tu16 idSignal_u16);
//
//         } rba_IoSigPwm_DeviceInterface_tst;
extern const rba_IoSigPwm_DeviceInterface_tst    rba_IoExtFscSps_PwmInterface_cst;

/*
 ***********************************************************************************************************************
 * rba_IoDiagPs_DeviceInterface_tst -> PWM diagnosis Interfaces
 ***********************************************************************************************************************
 */
//         typedef struct
//         {
//             /* function ptr to GetDiagInfo */
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, GetDiagInfo_pfct) (uint16 idSignal_u16, uint32 *stDiagInfo_pu32);
//             /* function ptr to TestImpulse start */
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, TstImp_pfct) (uint16 idSignal_u16);
//             /* function ptr to activate/deactivate diagnosis current*/
//             P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, CfgDiagCrnt_pfct) (uint16 idSignal_u16, uint8 stDiagCrnt_u8);
//
//         } rba_IoDiagPs_DeviceInterface_tst;
//         typedef rba_IoDiagPs_DeviceInterface_tst rba_IoDiagPs_DeviceInterfacePwm_tst;
extern const rba_IoDiagPs_DeviceInterfacePwm_tst rba_IoExtFscSps_PwmDiagInterface_cst;


#define  RBA_IOEXTFSCSPS_STOP_SEC_CONST_UNSPECIFIED
#include "rba_IoExtFscSps_MemMap.h"

// Include protection
#endif
