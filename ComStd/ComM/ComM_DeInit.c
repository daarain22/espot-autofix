/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\ComM$
* $Class_____:C$
* $Name______:ComM_DeInit$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "ComM_Priv.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/* FC_VariationPoint_START */
#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM_DEINIT.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_DEINIT.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_DEINIT.C
#endif
/* FC_VariationPoint_END */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*******************************************************************************
 * Function name    : ComM_DeInit
 * Syntax           : void ComM_DeInit(void)
 * Description      : De-initializes the AUTOSAR Communication Manager. 
 * Parameters       : void
 * Return value     : void
 ******************************************************************************/
FUNC(void,COMM_CODE) ComM_DeInit(void)
{
    /* Local Variables Declaration */
    VAR(uint8 ,AUTOMATIC)ChannelIndexCtr;
    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;

    globalRamPtr_ps = &ComM_GlobalStruct;
    /* DET check for communication manger initialization */
    #if (COMM_DEV_ERROR_DETECT == STD_ON)
    /* check if communication manager in initialized. Else report DET */
    if (/* check if communication manager in initialized.
        Else report DET */
	globalRamPtr_ps->ComM_InitStatus != COMM_INIT)
    {
        /* Report DET with ComM not initialised status*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_DEINIT_APIID,COMM_E_NOT_INITED);
        return;
    }
    else
    {
        /* do nothing */
    }
    #endif

    /* Set the init status as Uninit */
    /* De-initializes (terminates) the AUTOSAR Communication Manager*/
    globalRamPtr_ps->ComM_InitStatus = COMM_UNINIT;
    for (ChannelIndexCtr = C_ZERO ; ChannelIndexCtr < COMM_NO_OF_CHANNELS ; ChannelIndexCtr++)
    {
        /* loop thro all the ComM channel,and if any of the channel is found to
        be not in NO_COMMUNICATION state then deinit call is ignored */
        /* Check if the current channel mode of all the channel is No communication .
        If yes change the INIT status as Uninit */
        if (ComM_ChannelStruct[ChannelIndexCtr].ChannelState_e != COMM_NO_COM_NO_PENDING_REQUEST)
        {

            /*  Initialize the status if any one of the channel is not in No communication mode and break it */
        	globalRamPtr_ps->ComM_InitStatus = COMM_INIT;
            break;

        }

    }

    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.14.0.0; 0     01.07.2014 KHS4KOR
*   CSCRM00668774	[ComM AR40]Update OAW scripts to generate correct 
*   configuration within BSWMD file for calibration and measurement data in A2L
*   CSCRM00670185	[ComM AR40] Api ComM_LimitChannelToNoComMode never returns 
*   E_OK
*   CSCRM00682238	[ComStd][ComM] EIRA call back to be made optional
*   CSCRM00687761	[ComM 40]: Static BSWMD file should be provided in tools 
*   folder instead of as template
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00641079	[ComStd 4.0]: Compatibility check for Multiple configurations 
*   in ESB1 project
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
* 
* AR40.10.0.0; 1     25.11.2013 KHS4KOR
*   CSCRM00591986	[ComM 4.0] ComM requested mode should be ignored if the ComM 
*   is already in the desired state and it should not overwrite the new Nm 
*   request
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00599905	[ComM40]Introduce module specific memmap header file
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582061	[ComM AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00578309	[ComM] Support ethernet bus type for partial networking
*   CSCRM00573866	[ComM]:ComM_SWCD.arxml- Rte generates "Internal error 
*   warnings" for the C/S interface ComM_UserRequest when SwCalibrationAccess 
*   Enabled.
*   CSCRM00580080	[ComM AR40]ComMNmLightTimeout according AR4.0.3
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00514078 Fix the defect CSCRM00514007
*   CSCRM00511505 [COMM40] Support multiple EIRA signals for PNC and 
*   Implementation of ComM959
*   CSCRM00502731 [COMM40] Support multiple EIRA signals for PNC and 
*   Implementation of ComM959
*   CSCRM00492395 [ComStd AR40]Update OAW scripts due to discontinuation of 
*   CUBEC compatiblity support
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00404502	[COMM4.0] P1 Changes in Header file inclusions
*   CSCRM00404528	[COMM4.0] P4 Enhancements in DET/DEM
*   CSCRM00410454	[ComM4.0] ComM shall support Ethernet
*   
*   CSCRM00417080	[ComStd]EcuC-ParamDef change of path
*   CSCRM00404517	[BSW4.0] Comstack-Monitorings must report "Good-Condition" 
*   towards DEM
* 
* $
*********************************************************************************************************
</BASDKey>*/
