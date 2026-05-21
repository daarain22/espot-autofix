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

#ifndef RBA_IOEXTFSCHLFBR_H
#define RBA_IOEXTFSCHLFBR_H

/* Module IDs                                                                                                         */
#define RBA_IOEXTFSCHLFBR_VENDOR_ID   (6)
#define RBA_IOEXTFSCHLFBR_MODULE_ID   (254)
#define RBA_IOEXTFSCHLFBR_INSTANCE_ID (190)

/* Autosar versions                                                                                                   */
#define RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTFSCHLFBR_AR_RELEASE_REVISION_VERSION (2)

/* Software version                                                                                                   */
#define RBA_IOEXTFSCHLFBR_SW_MAJOR_VERSION (1)
#define RBA_IOEXTFSCHLFBR_SW_MINOR_VERSION (0)
#define RBA_IOEXTFSCHLFBR_SW_PATCH_VERSION (0)


/* Service IDs                                                                                                        */
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_GETVERSIONINFO        (0x01)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_INIT                  (0x10)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_PROC                  (0x11)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_PROCCBK               (0x12)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_PROCINIEND            (0x13)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_SETDUTYCYCLE          (0x20)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_SETPERIODANDDUTYCYCLE (0x21)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_SWITCHOFF             (0x22)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_SETSLEWRATE           (0x23)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_PWMCBK                (0x24)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_ACTUATIONCBK          (0x25)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_GETSTATE              (0x30)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_GETDIAGINFO           (0x40)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_REQTSTPLS             (0x41)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLS                (0x42)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSACTIVE          (0x43)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSIDLE            (0x44)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_TSTPLSRESTORE         (0x45)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQ     (0x46)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG     (0x47)
#define RBA_IOEXTFSCHLFBR_SERVICE_ID_ABORTSWTOFFMODEDIAG   (0x48)

/* Error IDs for Det                                                                                                  */
#define RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_INIT   (0x01)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_STATE  (0x02)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_DRIVER_REINIT (0x03)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_REQ       (0x10)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_SPI_TX        (0x11)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR1      (0x20)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR2      (0x21)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR3      (0x22)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_PARA_NR4      (0x23)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_TIMER_FETCH   (0x30)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_TIMER_START   (0x31)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_NOT_SUPPORTED (0x40)
#define RBA_IOEXTFSCHLFBR_ERROR_ID_PWM_REQ       (0x50)

#define RBA_IOEXTFSCHLFBR_MEMMAP_H "rba_IoExtFscHlfBr_MemMap.h"

/*
 *********************************************************************************************************************
 * Includes
 *********************************************************************************************************************
*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigHlfBr.h"
#if (!defined(RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoMcuPwm.h"
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) || (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtFscSrv.h"
#if(!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if(!defined(RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCSRV_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif


/* Inclusion of type definitions provided also externally                                                             */
#include "rba_IoExtFscHlfBr_Types.h"

/* Inclusion of auto generated header files                                                                           */
#include "rba_IoExtFscHlfBr_Cfg.h"
#include "rba_IoExtFscHlfBr_PBcfg.h"

#ifdef RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE

/* Note: Inclusion of diagnois APIs is only done if diagnosis API usage is activated therefore header include         */
/*       concept has to be violated                                                                                   */
#if (RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)

#include "rba_IoDiagHlfBr.h"
#if(!defined(RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION) || (RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if(!defined(RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION) || (RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCHLFBR_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

/*
 *********************************************************************************************************************
 * Defines/Macros
 *********************************************************************************************************************
*/



/*
 *********************************************************************************************************************
 * Variables
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Structure containing interface functions for rba_IoSigHlfBr                                                        */
extern const rba_IoSigHlfBr_DeviceInterface_tst   rba_IoExtFscHlfBr_SigHlfBrInterface_cst;

/* Structure containing interface functions for rba_IoDiagHlfBr                                                       */
#if (RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)
extern const rba_IoDiagHlfBr_DeviceInterface_tst  rba_IoExtFscHlfBr_DiagHlfBrInterface_cst;
#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H


#define  RBA_IOEXTFSCHLFBR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Variable which mirrors the information written to the devices                                                      */
extern rba_IoExtFscHlfBr_xHlfBrBuf_tst rba_IoExtFscHlfBr_xHlfBrInfo_ast[RBA_IOEXTFSCHLFBR_MAX_HLFBR];

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/*
 *********************************************************************************************************************
 * Extern declarations
 *********************************************************************************************************************
*/

#define  RBA_IOEXTFSCHLFBR_START_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

/* Initialization processes                                                                                           */

/* Function to perform the initialization of the component including the selection of a postbuild configuration set   */
extern void rba_IoExtFscHlfBr_Init(const rba_IoExtFscHlfBr_ConfigType * const idxPb_cpcu32);

/* Function which has to be called after 'Init' to initialize ASIC values (see documentation for right order)         */
extern void rba_IoExtFscHlfBr_ProcIniEnd(void);

/* Function which is used to check that given pointer matches with currently active post build data set               */
extern Std_ReturnType rba_IoExtFscHlfBr_MoInitCheck(const rba_IoExtFscHlfBr_ConfigType * const idxPb_cpcu32);


/* Scheduled processes                                                                                                */

/* Function which has to be called cyclically to transfer information between the microcontroller and the ASIC        */
extern void rba_IoExtFscHlfBr_Proc(void);


/* Interface functions                                                                                                */

/* Interface functions for actuation                                                                                  */

/* Function to set the duty cycle and disable state of all half bridges related to a signal                           */
extern Std_ReturnType rba_IoExtFscHlfBr_SetDutyCycle(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, const uint16 * const ratDuty_cpcau16,
                                                     const uint16 * const ratDHDuty_cpcau16,
                                                     boolean isImmediate_b);

/* Function to set period, duty cycle  and disable state of all half bridges related to a signal                      */
extern Std_ReturnType rba_IoExtFscHlfBr_SetPeriodAndDuty(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, uint32  tiPeriod_u32,
                                                         const uint16 * const ratDuty_cpcau16,
                                                         const uint16 * const ratDHDuty_cpcau16,
                                                         boolean isImmediate_b);

/* Function to disable a half bridge bundle signal                                                                    */
extern Std_ReturnType rba_IoExtFscHlfBr_SwitchOff(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16);

/* Function to set slew rate of a half bridge bundle signal                                                           */
extern Std_ReturnType rba_IoExtFscHlfBr_SetSlewRate(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, rba_IoSigHlfBr_SlewRate_ten stSlewRate_en);

/* Function to get the state (combined) of all half bridges related to a signal                                       */
extern Std_ReturnType rba_IoExtFscHlfBr_GetState(rba_IoSigHlfBr_idSignal_tu16  idSignal_u16, uint8 * const stSignal_pu8);


/* Interface functions for diagnosis                                                                                  */

#if (RBA_IOEXTFSCHLFBR_CFG_DIAG_API == STD_ON)
/* Function to get diagnosis information                                                                              */
extern Std_ReturnType rba_IoExtFscHlfBr_GetDiagInfo(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
                                                    rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
                                                    uint32 * stDiagInfo_pu32);

extern Std_ReturnType rba_IoExtFscHlfBr_SwtOffModeDiagReq(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16, uint8 * stModeSwOffTest_pu8);


extern Std_ReturnType rba_IoExtFscHlfBr_ReqSwtOffModeDiag(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16);

/* Function to request the start of a test pulse                                                                      */
extern Std_ReturnType rba_IoExtFscHlfBr_ReqTstPls(rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16);
#endif /* RBA_IOEXTFSCHLFBR_CFG_DIAG_API */

/* Interface functions for identification                                                                             */

#if (RBA_IOEXTFSCHLFBR_CFG_VERSION_INFO_API == STD_ON)
/* Function to identify the component - this also includes version information                                        */
extern void rba_IoExtFscHlfBr_GetVersionInfo(Std_VersionInfoType * const versionInfo_cpst);
#endif /* RBA_IOEXTFSCHLFBR_CFG_VERSION_INFO_API */

#define  RBA_IOEXTFSCHLFBR_STOP_SEC_CODE
#include RBA_IOEXTFSCHLFBR_MEMMAP_H

#endif /* RBA_IOEXTFSCHLFBR_CFG_MODULE_ACTIVE */

#endif /* RBA_IOEXTFSCHLFBR_H */
