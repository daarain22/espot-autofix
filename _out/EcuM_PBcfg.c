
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


/*****************************************************************************************************
* 									Includes
*****************************************************************************************************/
#include "EcuM.h"
#include "EcuM_PBcfg.h"

/*****************************************************************************************************
* 									Post Build  Constant - Definition
*****************************************************************************************************/

/***************************************************************************************************
Container Name	  :	EcuM_ConfigType
Description		  :	Contains all post build parameters.
***************************************************************************************************/
#define ECUM_START_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"



CONST( EcuM_ConfigType, ECUM_CONST ) EcuMConfiguration_4Cyl =
{
    OS_POWERTRAIN_OPERATION,
	{
        ECUM_STATE_OFF    ,        0    
	}, /* DefaultShutdownTarget */
	{
            &McuModuleConfiguration_4Cyl    /*   Mcu    */,
            &rba_Gtm_Config_4Cyl    /*   rba_Gtm    */,
            &WdgSettingsConfig_4Cyl    /*   Wdg    */,
            &rba_Dma_Cfg_4Cyl    /*   rba_Dma    */,
            &rba_Msc_ConfigSet_4Cyl    /*   rba_Msc    */,
            &SpiDriver_4Cyl    /*   Spi    */,
            &AdcConfigSet_4Cyl    /*   Adc    */,
            &rba_IoExtLib_ConfigSet_4Cyl    /*   rba_IoExtLib    */,
            &PortConfigSet_4Cyl    /*   Port    */,
            &rba_AdcDsConfigSet_4Cyl    /*   rba_AdcDs    */,
            &DioConfig_4Cyl    /*   Dio    */,
            &rba_IoSigPwr_ConfigSet_4Cyl    /*   rba_IoSigPwr    */,
            &WdgMConfigSet_4Cyl    /*   WdgM    */,
            NULL_PTR    /*   Fls    */,
            &PwmChannelConfigSet_4Cyl    /*   Pwm    */,
            &IcuConfigSet_4Cyl    /*   Icu    */,
            &rba_IoSigDio_ConfigSet_4Cyl    /*   rba_IoSigDio    */,
            &rba_IoSigStm_ConfigSet_4Cyl    /*   rba_IoSigStm    */,
            &rba_IoSigPwm_ConfigSet_4Cyl    /*   rba_IoSigPwm    */,
            &rba_IoSigIcu_ConfigSet_4Cyl    /*   rba_IoSigIcu    */,
            &rba_IoExtCy327_ConfigSet_4Cyl    /*   rba_IoExtCy327    */,
            &rba_IoDiagPs_ConfigSet_4Cyl    /*   rba_IoDiagPs    */,
            &rba_IoDiagPwr_ConfigSet_4Cyl    /*   rba_IoDiagPwr    */,
            &rba_IoDiagHbr_ConfigSet_4Cyl    /*   rba_IoDiagHbr    */,
            &rba_IoDiagSmrtDev_ConfigSet_4Cyl    /*   rba_IoDiagSmrtDev    */,
            &rba_IoMcuAdc_ConfigSet_4Cyl    /*   rba_IoMcuAdc    */,
            &rba_IoSigAdc_ConfigSet_4Cyl    /*   rba_IoSigAdc    */,
            &rba_IoSigObs_ConfigSet_4Cyl    /*   rba_IoSigObs    */,
            &rba_IoSigFsc_ConfigSet_4Cyl    /*   rba_IoSigFsc    */,
            &rba_IoExtSmp480_ConfigSet_4Cyl    /*   rba_IoExtSmp480    */,
            &rba_IoSigRtc_ConfigSet_4Cyl    /*   rba_IoSigRtc    */,
            &rba_IoExtFscInjS_ConfigSet_4Cyl    /*   rba_IoExtFscInjS    */,
            &rba_IoExtFscSrv_ConfigSet_4Cyl    /*   rba_IoExtFscSrv    */,
            &rba_IoExtFscDcdc_ConfigSet_4Cyl    /*   rba_IoExtFscDcdc    */,
            &rba_IoExtFscQcv_ConfigSet_4Cyl    /*   rba_IoExtFscQcv    */,
            &rba_IoExtCj950_ConfigSet_4Cyl    /*   rba_IoExtCj950    */,
            &rba_IoSigHbr_ConfigSet_4Cyl    /*   rba_IoSigHbr    */,
            &rba_IoExtL9959_ConfigSet_4Cyl    /*   rba_IoExtL9959    */,
            &rba_IoExtCj135_ConfigSet_4Cyl    /*   rba_IoExtCj135    */,
            &Epm_Config_4Cyl    /*   EpmHwe    */,
            &rba_MRlyConfig_4Cyl    /*   rba_MRly    */,
            &Can_DriverConfiguration_acst    /*   Can    */,
            &CanIf_Config    /*   CanIf    */,
            &CanSM_Config    /*   CanSM    */,
            NULL_PTR    /*   CanNm    */,
            &PduR_Config    /*   PduR    */,
            NULL_PTR    /*   Com    */,
            NULL_PTR    /*   Xcp    */,
        
                1
    }
        ,
    {
        0xD4 , 0x1D , 0x8C , 0xD9 , 0x8F , 0x00 , 0xB2 , 0x04 , 0xE9 , 0x80 , 0x09 , 0x98 , 0xEC , 0xF8 , 0x42 , 0x7E
    }
};


/* The order in the array is generated according to the alphabetically sorted EcuM configuration. */
CONSTP2CONST(EcuM_ConfigType,AUTOMATIC,ECUM_CONST) EcuM_EcuMConfigurations_cpcast[ECUM_NO_OF_ECUMCONFIGSETS]=
{

     &EcuMConfiguration_4Cyl
};

#define ECUM_STOP_SEC_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include "EcuM_Cfg_MemMap.h"

