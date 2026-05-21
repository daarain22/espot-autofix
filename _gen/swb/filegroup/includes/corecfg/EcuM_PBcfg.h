
/*
********************************************************************************************************************** 
*
* COPYRIGHT RESERVED, 2016 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
********************************************************************************************************************** 
*/


#ifndef ECUM_PBCFG_H
#define ECUM_PBCFG_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/
#include "Os.h" /* this is specified by Coding guideline as <ExtModule>.h. required for AppModeType */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
	#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
	#error “AUTOSAR minor version undefined or mismatched“
#endif

#include "EcuM_Cfg.h"
#include "EcuM_Types.h" /*Required for EcuM exported data types*/


 #include "Mcu.h"

 #include "rba_Gtm.h"

 #include "Wdg.h"

 #include "rba_Dma.h"

 #include "rba_Msc.h"

 #include "Spi.h"

 #include "Adc.h"

 #include "rba_IoExtLib.h"

 #include "Port.h"

 #include "rba_AdcDs.h"

 #include "Dio.h"

 #include "rba_IoSigPwr.h"

 #include "WdgM.h"

 #include "Fls.h"

 #include "Pwm.h"

 #include "Icu.h"

 #include "rba_IoSigDio.h"

 #include "rba_IoSigStm.h"

 #include "rba_IoSigPwm.h"

 #include "rba_IoSigIcu.h"

 #include "rba_IoExtCy327.h"

 #include "rba_IoDiagPs.h"

 #include "rba_IoDiagPwr.h"

 #include "rba_IoDiagHbr.h"

 #include "rba_IoDiagSmrtDev.h"

 #include "rba_IoMcuAdc.h"

 #include "rba_IoSigAdc.h"

 #include "rba_IoSigObs.h"

 #include "rba_IoSigFsc.h"

 #include "rba_IoExtSmp480.h"

 #include "rba_IoSigRtc.h"

 #include "rba_IoExtFscInjS.h"

 #include "rba_IoExtFscSrv.h"

 #include "rba_IoExtFscDcdc.h"

 #include "rba_IoExtFscQcv.h"

 #include "rba_IoExtCj950.h"

 #include "rba_IoSigHbr.h"

 #include "rba_IoExtL9959.h"

 #include "rba_IoExtCj135.h"

 #include "EpmHwe.h"

 #include "rba_MRly.h"

 #include "Can.h"

 #include "CanIf.h"

 #include "CanSM.h"

 #include "CanNm.h"

 #include "PduR.h"

 #include "Com.h"

 #include "Xcp.h"

/***************************************************************************************************
* Generated type declarations
***************************************************************************************************/

typedef struct
{                const Mcu_ConfigType *McuInitConfigPtr_cpst;
            const rba_Gtm_ConfigType *rba_GtmInitConfigPtr_cpst;
            const Wdg_ConfigType *WdgInitConfigPtr_cpst;
            const rba_Dma_ConfigType *rba_DmaInitConfigPtr_cpst;
            const rba_Msc_ConfigType *rba_MscInitConfigPtr_cpst;
            const Spi_ConfigType *SpiInitConfigPtr_cpst;
            const Adc_ConfigType *AdcInitConfigPtr_cpst;
            const rba_IoExtLib_ConfigType *rba_IoExtLibInitConfigPtr_cpst;
            const Port_ConfigType *PortInitConfigPtr_cpst;
            const rba_AdcDs_ConfigType *rba_AdcDsInitConfigPtr_cpst;
            const Dio_ConfigType *DioInitConfigPtr_cpst;
            const rba_IoSigPwr_ConfigType *rba_IoSigPwrInitConfigPtr_cpst;
            const WdgM_ConfigType *WdgMInitConfigPtr_cpst;
            const Fls_ConfigType *FlsInitConfigPtr_cpst;
            const Pwm_ConfigType *PwmInitConfigPtr_cpst;
            const Icu_ConfigType *IcuInitConfigPtr_cpst;
            const rba_IoSigDio_ConfigType *rba_IoSigDioInitConfigPtr_cpst;
            const rba_IoSigStm_ConfigType *rba_IoSigStmInitConfigPtr_cpst;
            const rba_IoSigPwm_ConfigType *rba_IoSigPwmInitConfigPtr_cpst;
            const rba_IoSigIcu_ConfigType *rba_IoSigIcuInitConfigPtr_cpst;
            const rba_IoExtCy327_ConfigType *rba_IoExtCy327InitConfigPtr_cpst;
            const rba_IoDiagPs_ConfigType *rba_IoDiagPsInitConfigPtr_cpst;
            const rba_IoDiagPwr_ConfigType *rba_IoDiagPwrInitConfigPtr_cpst;
            const rba_IoDiagHbr_ConfigType *rba_IoDiagHbrInitConfigPtr_cpst;
            const rba_IoDiagSmrtDev_ConfigType *rba_IoDiagSmrtDevInitConfigPtr_cpst;
            const rba_IoMcuAdc_ConfigType *rba_IoMcuAdcInitConfigPtr_cpst;
            const rba_IoSigAdc_ConfigType *rba_IoSigAdcInitConfigPtr_cpst;
            const rba_IoSigObs_ConfigType *rba_IoSigObsInitConfigPtr_cpst;
            const rba_IoSigFsc_ConfigType *rba_IoSigFscInitConfigPtr_cpst;
            const rba_IoExtSmp480_ConfigType *rba_IoExtSmp480InitConfigPtr_cpst;
            const rba_IoSigRtc_ConfigType *rba_IoSigRtcInitConfigPtr_cpst;
            const rba_IoExtFscInjS_ConfigType *rba_IoExtFscInjSInitConfigPtr_cpst;
            const rba_IoExtFscSrv_ConfigType *rba_IoExtFscSrvInitConfigPtr_cpst;
            const rba_IoExtFscDcdc_ConfigType *rba_IoExtFscDcdcInitConfigPtr_cpst;
            const rba_IoExtFscQcv_ConfigType *rba_IoExtFscQcvInitConfigPtr_cpst;
            const rba_IoExtCj950_ConfigType *rba_IoExtCj950InitConfigPtr_cpst;
            const rba_IoSigHbr_ConfigType *rba_IoSigHbrInitConfigPtr_cpst;
            const rba_IoExtL9959_ConfigType *rba_IoExtL9959InitConfigPtr_cpst;
            const rba_IoExtCj135_ConfigType *rba_IoExtCj135InitConfigPtr_cpst;
            const EpmHwe_ConfigType *EpmHweInitConfigPtr_cpst;
            const rba_MRly_ConfigType *rba_MRlyInitConfigPtr_cpst;
            const Can_ConfigType *CanInitConfigPtr_cpst;
            const CanIf_ConfigType *CanIfInitConfigPtr_cpst;
            const CanSM_ConfigType *CanSMInitConfigPtr_cpst;
            const CanNm_ConfigType *CanNmInitConfigPtr_cpst;
            const PduR_ConfigType *PduRInitConfigPtr_cpst;
            const Com_ConfigType *ComInitConfigPtr_cpst;
            const Xcp_ConfigType *XcpInitConfigPtr_cpst;
 
            uint8 dummy; /*To avoid compilation error when there are no members for this struct*/
} EcuM_Cfg_adrModuleInitRef_t;

/* Structure holds the pointers passed to the Module Init Function */
typedef struct
{
    AppModeType DefaultAppMode;
    EcuM_ShutdownTargetType DefaultShutdownTarget; /*Structure to hold the Default Shutdown Target*/
    EcuM_Cfg_adrModuleInitRef_t ModuleInitPtrPB; /*Structure to hold the post build configuration pointer of the modules*/
    uint8 PostBuildHash[ECUM_CFG_LENGTH_OF_HASH];
} EcuM_ConfigType;

#define ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"
/*The Structure that holds all the Post Build constants of EcuM*/

    extern CONST( EcuM_ConfigType, ECUM_CONST ) EcuMConfiguration_4Cyl;


#define ECUM_NO_OF_ECUMCONFIGSETS 1

extern CONSTP2CONST(EcuM_ConfigType,AUTOMATIC,ECUM_CONST) EcuM_EcuMConfigurations_cpcast[ECUM_NO_OF_ECUMCONFIGSETS];

#define ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

#endif /*ECUM_PBCFG_H*/

