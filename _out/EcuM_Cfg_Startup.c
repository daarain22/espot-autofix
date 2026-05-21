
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


/*
 **************************************************************************************************
 * Includes
 **************************************************************************************************
 */

#include "EcuM_Callout.h"
#include "EcuM_RunTime.h" /*For run time measurement*/

#if(ECUM_CFG_MULTICORE_ENABLED == STD_ON)
#include "Os.h" /* required for Core Id Check */
#if (!defined(OS_AR_RELEASE_MAJOR_VERSION) || (OS_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(OS_AR_RELEASE_MINOR_VERSION) || (OS_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif
#endif/*ECUM_CFG_MULTICORE_ENABLED */


    
 #if (ECUM_INCLUDE_DET == STD_ON)
    #include "Det.h"
 #endif

 #include "rba_SyC.h"

 #include "Mcu.h"

 #include "rba_Gtm.h"

 #include "rba_WdgIfx.h"

 #include "Wdg.h"

 #include "rba_Dma.h"

 #include "rba_Msc.h"

 #include "Spi.h"

 #include "Adc.h"

 #include "rba_IoExtLib.h"

 #include "Port.h"

 #include "rba_Emm.h"

 #include "rba_AdcDs.h"

 #include "Dio.h"

 #include "rba_IoSigPwr.h"

 #include "WdgM.h"

 #include "Fls.h"

 #include "Pwm.h"

 #include "Icu.h"

 #include "Fee.h"

 #include "NvM.h"

 #include "Eep.h"

 #include "rba_Dme.h"

 #include "rba_Etks.h"

 #include "rba_IoSigDio.h"

 #include "rba_IoSigStm.h"

 #include "rba_IoSigPwm.h"

 #include "rba_IoSigIcu.h"

 #include "rba_IoSigIfAdapt.h"

 #include "rba_IoExtCy327.h"

 #include "rba_IoDiagPs.h"

 #include "rba_IoDiagPwr.h"

 #include "rba_IoDiagHbr.h"

 #include "rba_IoDiagSmrtDev.h"

 #include "swadp.h"

 #include "rba_IoMcuAdc.h"

 #include "rba_IoSigAdc.h"

 #include "rba_IoSigObs.h"

 #include "rba_IoSigFsc.h"

 #include "rba_IoExtSmp480.h"

 #include "rba_EepAdaptDGS.h"

 #include "rba_IoSigRtc.h"

 #include "rba_Distab.h"

 #include "rba_Reset.h"

 #include "rba_Byp.h"

 #include "rba_Svbb.h"

 #include "rba_IoExtFscInjS.h"

 #include "rba_IoExtFscSrv.h"

 #include "rba_IoExtFscDcdc.h"

 #include "rba_IoExtFscQcv.h"

 #include "rba_IoExtCj950.h"

 #include "rba_IoSigHbr.h"

 #include "rba_IoExtL9959.h"

 #include "rba_IoExtCj135.h"

 #include "EpmHwe.h"

 #include "EpmSeq.h"

 #include "IVGdiPs.h"

 #include "mfdd.h"

 #include "rba_T15.h"

 #include "rba_MRly.h"

 #include "CanTrcv.h"

 #include "Can.h"

 #include "CanIf.h"

 #include "CanSM.h"

 #include "CanTp.h"

 #include "CanNm.h"

 #include "Nm.h"

 #include "ComM.h"

 #include "PduR.h"

 #include "Com.h"

 #include "Dcm.h"

 #include "Xcp.h"

 #include "Dem.h"

 #include "rba_CalWup.h"


#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/

#define ECUM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

/*To store the start and End time EcuM_AL_DriverInitZero, EcuM_AL_DriverInitOne and EcuM_DeterminePbConfiguration
 * respectively*/

EcuM_TimeTicks_tu64   EcuM_DriverInitZero_begin_ticks_u64;
EcuM_TimeTicks_tu64   EcuM_DriverInitZero_end_ticks_u64;
EcuM_TimeTicks_tu64   EcuM_DriverInitOne_begin_ticks_u64;
EcuM_TimeTicks_tu64   EcuM_DriverInitOne_end_ticks_u64;
EcuM_TimeTicks_tu64   EcuM_DeterminePbConfiguration_begin_ticks_u64;
EcuM_TimeTicks_tu64   EcuM_DeterminePbConfiguration_end_ticks_u64;

#define ECUM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"


#define ECUM_START_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"
/*To store the Duration of EcuM_AL_DriverInitZero, EcuM_AL_DriverInitOne and EcuM_DeterminePbConfiguration
 * respectively*/

uint32              EcuM_DriverInitZero_delta_us_u32;
uint32              EcuM_DriverInitOne_delta_us_u32;
uint32              EcuM_DeterminePbConfiguration_delta_us_u32;

uint32              EcuM_DriverInitZero_LastReset_begin_us_u32;
uint32              EcuM_DriverInitOne_LastReset_begin_us_u32;
uint32              EcuM_DeterminePbConfiguration_LastReset_begin_us_u32;

#define ECUM_STOP_SEC_VAR_CLEARED_32
#include "EcuM_Cfg_MemMap.h"

#endif /*ECUM_STARTUP_DURATION*/

/*************************************************************************************************
							CALLOUTS
*************************************************************************************************/
#define ECUM_START_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"
/************************************************************************************************
  Function name		:  	EcuM_AL_DriverInitZero
  Description		: 	This callout shall provide driver initialization and other hardware-related
  						startup activities for loading the post-build configuration data. Beware:
  						Here only pre-compile and link-time configurable modules may be used.
  Parameter	(in)	:	None
  Parameter	(inout)	:	None
  Parameter	(out)	:	None
  Return value		:   None
  Remarks			:
************************************************************************************************/

FUNC(void , ECUM_CODE) EcuM_AL_DriverInitZero(void)
{
#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DriverInitZero_begin_ticks_u64    =   EcuM_GetTicks();
#endif /*ECUM_STARTUP_DURATION*/

    
    
            #if (ECUM_INCLUDE_DET == STD_ON)
                Det_Init();
            #endif
        

#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DriverInitZero_end_ticks_u64    =   EcuM_GetTicks();
#endif /*ECUM_STARTUP_DURATION*/
}

/**********************************************************************************
  Function name		:	EcuM_AL_DriverInitOne
  Description		:	This callout shall provide driver initialization and other
  						hardware-related startup activities in case of a power on reset.
  Parameter	(in)	:	ConfigPtr
  Parameter	(inout)	:	None
 ***********************************************************************************/

FUNC(void , ECUM_CODE) EcuM_AL_DriverInitOne( const EcuM_ConfigType* ConfigPtr )
{
    
    
if (GetCoreID() == OS_CORE_ID_MASTER)/*Driver Init for OsCoreId OS_CORE_ID_MASTER*/
    {
#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DriverInitOne_begin_ticks_u64    =   EcuM_GetTicks();
#endif /*ECUM_STARTUP_DURATION*/

        
                    rba_SyC_Init0();
                    Mcu_Init(ConfigPtr->ModuleInitPtrPB.McuInitConfigPtr_cpst);
                    rba_Gtm_Init(ConfigPtr->ModuleInitPtrPB.rba_GtmInitConfigPtr_cpst);
                    rba_WdgIfx_Init();
                    Wdg_Init(ConfigPtr->ModuleInitPtrPB.WdgInitConfigPtr_cpst);
                    rba_Dma_Init(ConfigPtr->ModuleInitPtrPB.rba_DmaInitConfigPtr_cpst);
                    rba_Msc_Init(ConfigPtr->ModuleInitPtrPB.rba_MscInitConfigPtr_cpst);
                    Spi_Init(ConfigPtr->ModuleInitPtrPB.SpiInitConfigPtr_cpst);
                    Adc_Init(ConfigPtr->ModuleInitPtrPB.AdcInitConfigPtr_cpst);
                    rba_IoExtLib_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtLibInitConfigPtr_cpst);
                    rba_IoExtLib_ProcIniEnd();
                    Port_Init(ConfigPtr->ModuleInitPtrPB.PortInitConfigPtr_cpst);
                    rba_Emm_Init();
                    rba_AdcDs_Init(ConfigPtr->ModuleInitPtrPB.rba_AdcDsInitConfigPtr_cpst);
                    rba_Msc_PostPort_Init();
                    Dio_Init(ConfigPtr->ModuleInitPtrPB.DioInitConfigPtr_cpst);
                    rba_IoSigPwr_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigPwrInitConfigPtr_cpst);
                    WdgM_Init(ConfigPtr->ModuleInitPtrPB.WdgMInitConfigPtr_cpst);
                    Fls_Init(ConfigPtr->ModuleInitPtrPB.FlsInitConfigPtr_cpst);
                    Pwm_Init(ConfigPtr->ModuleInitPtrPB.PwmInitConfigPtr_cpst);
                    Icu_Init(ConfigPtr->ModuleInitPtrPB.IcuInitConfigPtr_cpst);
                    Fee_Init();
                    NvM_Init();
                    Eep_Proc_Ini();
                    rba_Dme_Core0_Init();
                    rba_Etks_Init();
                    rba_IoSigDio_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigDioInitConfigPtr_cpst);
                    rba_IoSigStm_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigStmInitConfigPtr_cpst);
                    rba_IoSigPwm_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigPwmInitConfigPtr_cpst);
                    rba_IoSigIcu_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigIcuInitConfigPtr_cpst);
                    rba_IoSigIfAdapt_PwmIn_Ini();
                    rba_IoExtCy327_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtCy327InitConfigPtr_cpst);
                    rba_IoExtCy327_Ini();
                    rba_Gtm_SyncPwm_ProcIni();
                    rba_IoDiagPs_Init(ConfigPtr->ModuleInitPtrPB.rba_IoDiagPsInitConfigPtr_cpst);
                    rba_IoDiagPwr_Init(ConfigPtr->ModuleInitPtrPB.rba_IoDiagPwrInitConfigPtr_cpst);
                    rba_IoDiagHbr_Init(ConfigPtr->ModuleInitPtrPB.rba_IoDiagHbrInitConfigPtr_cpst);
                    rba_IoDiagSmrtDev_Init(ConfigPtr->ModuleInitPtrPB.rba_IoDiagSmrtDevInitConfigPtr_cpst);
                    swadp_Init();
                    rba_IoMcuAdc_Init(ConfigPtr->ModuleInitPtrPB.rba_IoMcuAdcInitConfigPtr_cpst);
                    rba_IoSigAdc_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigAdcInitConfigPtr_cpst);
                    rba_IoSigObs_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigObsInitConfigPtr_cpst);
                    rba_IoSigFsc_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigFscInitConfigPtr_cpst);
                    rba_IoExtSmp480_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtSmp480InitConfigPtr_cpst);
                    rba_IoExtSmp480_Ini();
                    rba_EepAdaptDGS_SupplyMem_Init();
                    rba_IoSigRtc_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigRtcInitConfigPtr_cpst);
                    rba_IoSigRtc_Ini();
                    rba_Distab_Init();
                    rba_Reset_Monitor_Ini();
                    rba_SyC_Init1();
                    rba_Byp_Init();
                    rba_Svbb_Init();
                    rba_IoExtFscInjS_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtFscInjSInitConfigPtr_cpst);
                    rba_IoExtFscSrv_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtFscSrvInitConfigPtr_cpst);
                    rba_IoExtFscSrv_ProcIni1();
                    rba_IoExtFscSrv_ProcIni2();
                    rba_IoExtFscDcdc_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtFscDcdcInitConfigPtr_cpst);
                    rba_IoExtFscQcv_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtFscQcvInitConfigPtr_cpst);
                    rba_IoExtCj950_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtCj950InitConfigPtr_cpst);
                    rba_IoSigHbr_Init(ConfigPtr->ModuleInitPtrPB.rba_IoSigHbrInitConfigPtr_cpst);
                    rba_IoExtL9959_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtL9959InitConfigPtr_cpst);
                    rba_IoExtCj135_Init(ConfigPtr->ModuleInitPtrPB.rba_IoExtCj135InitConfigPtr_cpst);
                    EpmHwe_PBVarInit(ConfigPtr->ModuleInitPtrPB.EpmHweInitConfigPtr_cpst);
                    EpmSeq_EveHndlr_Proc_Ini();
                    EpmHwe_Proc_Ini();
                    IVGdiPs_Ini();
                    rba_IoExtCj135_Proc_Ini();
                    rba_IoExtL9959_Ini();
                    rba_IoExtCj950_Ini();
                    rba_IoExtFscSrv_ProcIniEnd1();
                    rba_IoExtFscDcdc_ProcIniEnd();
                    mfdd_BSW_ini();
                    rba_IoExtFscQcv_ProcIniEnd();
                    rba_IoExtFscInjS_ProcIniEnd();
                    rba_IoExtFscSrv_ProcIniEnd2();
                    rba_T15_Init();
                    rba_SyC_Init2();
                    rba_MRly_Init(ConfigPtr->ModuleInitPtrPB.rba_MRlyInitConfigPtr_cpst);
                    rba_SyC_PowerOn_Init2();
                    CanTrcv_Init();
                    Can_Init(ConfigPtr->ModuleInitPtrPB.CanInitConfigPtr_cpst);
                    CanIf_Init(ConfigPtr->ModuleInitPtrPB.CanIfInitConfigPtr_cpst);
                    CanSM_Init(ConfigPtr->ModuleInitPtrPB.CanSMInitConfigPtr_cpst);
                    CanTp_Init();
                    CanNm_Init(ConfigPtr->ModuleInitPtrPB.CanNmInitConfigPtr_cpst);
                    Nm_Init();
                    ComM_Init();
                    PduR_Init(ConfigPtr->ModuleInitPtrPB.PduRInitConfigPtr_cpst);
                    Com_Init(ConfigPtr->ModuleInitPtrPB.ComInitConfigPtr_cpst);
                    Dcm_Init();
                    Xcp_Init(ConfigPtr->ModuleInitPtrPB.XcpInitConfigPtr_cpst);
                    Dem_Init();
                    rba_SyC_Init3();
                    rba_CalWup_Init();
            
#if ECUM_STARTUP_DURATION == TRUE /*will activate the Run time measurement*/
    EcuM_DriverInitOne_end_ticks_u64    =   EcuM_GetTicks();

    EcuM_DriverInitZero_delta_us_u32 = EcuM_GetDuration(EcuM_DriverInitZero_end_ticks_u64,EcuM_DriverInitZero_begin_ticks_u64);
    EcuM_DriverInitZero_LastReset_begin_us_u32 = EcuM_GetTicksSinceLastReset(EcuM_DriverInitZero_begin_ticks_u64);

    EcuM_DeterminePbConfiguration_delta_us_u32 = EcuM_GetDuration(EcuM_DeterminePbConfiguration_end_ticks_u64,EcuM_DeterminePbConfiguration_begin_ticks_u64);
    EcuM_DeterminePbConfiguration_LastReset_begin_us_u32 = EcuM_GetTicksSinceLastReset(EcuM_DeterminePbConfiguration_begin_ticks_u64);

    EcuM_DriverInitOne_delta_us_u32 = EcuM_GetDuration(EcuM_DriverInitOne_end_ticks_u64,EcuM_DriverInitOne_begin_ticks_u64);
    EcuM_DriverInitOne_LastReset_begin_us_u32 = EcuM_GetTicksSinceLastReset(EcuM_DriverInitOne_begin_ticks_u64);
#endif /*ECUM_STARTUP_DURATION*/
    }
}

#if ECUM_SLEEP_SUPPORT_ENABLE
/**********************************************************************************
  Function name		:	EcuM_AL_DriverRestart
  Description		:	This callout shall provide driver re initialization and other
  						hardware-related startup activities in Wakeup Case.
  Parameter	(in)	:	ConfigPtr
  Parameter	(inout)	:	None
 ***********************************************************************************/

FUNC(void , ECUM_CODE) EcuM_AL_DriverRestart( const EcuM_ConfigType* ConfigPtr )
{
}

#endif
#define ECUM_STOP_SEC_CALLOUT_CODE
#include "EcuM_Cfg_MemMap.h"

