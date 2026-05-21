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
* $Name______:ComM_Init$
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
/* Compatibility Check */
#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM_INIT.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_INIT.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_INIT.C
#endif

/* FC_VariationPoint_END */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/***************************************************************************************************
 Function name    : ComM_Init
 Syntax           : void ComM_Init(void)
 Description      : Initializes the AUTOSAR Communication Manager.
 Parameters       : void
 Return value     : void
 ***************************************************************************************************/
FUNC(void,COMM_CODE) ComM_Init
                            (
                            void
                            )
{
    /* Local Variables Declaration */
    VAR(uint8,AUTOMATIC) ChannelIndex;
    VAR(ComM_UserHandleType,AUTOMATIC) UserIndex;
    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;

    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;
    P2CONST(ComM_UsersType,AUTOMATIC,COMM_APPL_CONST) userConfigPtr_pcs;
    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;

    #if (COMM_PNC_ENABLED != STD_OFF)
    VAR(uint8,AUTOMATIC) PncIndex;
    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;
    #endif

    globalRamPtr_ps = &ComM_GlobalStruct;

    #if(COMM_INHIBITION_ENABLED)
    globalRamPtr_ps->ComM_EcuGroupClassification_u8 = ComM_EcuGroupClassification_Init;
    globalRamPtr_ps->ComM_InhibitCounter_u16 = C_ZERO;
    #endif

    #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
        /* ComM_LimitECUToNoCom_b is initialized to false */
    globalRamPtr_ps->ComM_LimitECUToNoCom_b = FALSE;
    #endif

	/* IMP : initialization of User and PNC ram structures needs to be done before channel structure,
	 * so as to ensure correct values for inhibition counters */


    /* Default value for all user related variables */
    for (UserIndex = C_ZERO ; UserIndex < COMM_NO_OF_USERS ; UserIndex++)
    {
        userRamPtr_ps = &ComM_UserStruct[UserIndex];
        userConfigPtr_pcs = &ComM_UserList[UserIndex];
        userRamPtr_ps->RequestedUserMode_t = COMM_NO_COMMUNICATION;
        userRamPtr_ps->numChannelsInFullCom_u8 = C_ZERO;
        userRamPtr_ps->numChannelsInSilentCom_u8 = C_ZERO;
        userRamPtr_ps->numChannelsInNoCom_u8 = userConfigPtr_pcs->NumAllChannels_u8;

        /* Initialise the indicated mode for all users as NO_COMMUNICATION */
        userRamPtr_ps->LimitToNoComCtr_u16 = C_ZERO;
        userRamPtr_ps->WakeUpInhibitionCtr_u16 = C_ZERO;

		userRamPtr_ps->IndicatedUserMode_t = COMM_NO_COMMUNICATION;
        #if (COMM_RTE_SUPPORT != STD_OFF)
        /* Indicate lowest mode as NO_COMMUNICATION for all users */
        ComM_Rte_Switch_UM_CurrentMode(UserIndex,COMM_NO_COMMUNICATION);
        #endif
    }

	#if (COMM_PNC_ENABLED != STD_OFF)
    /* Initialize all the PNC ram structures */
    for (PncIndex = C_ZERO; PncIndex < COMM_NO_OF_PNCS ;PncIndex++)
    {
    	pncRamPtr_ps = &ComM_PncRamStruct[PncIndex];
		#if (COMM_PNC_GW_ENABLED != STD_OFF)
    	pncRamPtr_ps->ActiveERACnt_u8 = C_ZERO;
    	pncRamPtr_ps->ERACnt_u8 = C_ZERO;
    	pncRamPtr_ps->ActiveERAStateOld_b = FALSE;
		#endif
    	pncRamPtr_ps->EIRACnt_u8 = C_ZERO;
    	pncRamPtr_ps->PncState_e = PNC_NO_COMMUNICATION;
    	pncRamPtr_ps->PrepareSleepTimer_u16 = C_ZERO;
    	pncRamPtr_ps->UserRequestCnt_u8 = C_ZERO;
		#if (COMM_SYNCHRONOUS_WAKE_UP == STD_ON)
    	pncRamPtr_ps->WakeUpStatus_b = FALSE;
		#endif
        #if(COMM_INHIBITION_ENABLED)
        /* Initialize inhibition counters to C_ZERO, this will be later intialized in the channel structure
         * depending on inhibition value */
        pncRamPtr_ps->LimitToNoComCtr_u16 = C_ZERO;
        pncRamPtr_ps->WakeUpInhibitionCtr_u16 = C_ZERO;
        #endif
    }
	#endif

    /* Default value for all channel related variables */
    for (ChannelIndex = C_ZERO ; ChannelIndex < COMM_NO_OF_CHANNELS ; ChannelIndex++)
    {
    	channelRamPtr_ps = &ComM_ChannelStruct[ChannelIndex];
    	channelConfigPtr_pcs = &ComM_ChanelList[ChannelIndex];
        /* Default values are set to ComM_ChannelStruct */
    	channelRamPtr_ps->CommunicationAllowed_b = FALSE;
    	channelRamPtr_ps->ChannelState_e = COMM_NO_COM_NO_PENDING_REQUEST;
    	channelRamPtr_ps->ChannelMode_u8 = COMM_NO_COMMUNICATION;
    	channelRamPtr_ps->BusSmMode_u8 = COMM_NO_COMMUNICATION;
    	channelRamPtr_ps->PassiveRequestState_u8 = C_ZERO;
    	channelRamPtr_ps->UserRequestCtr_u8 = C_ZERO;
    	channelRamPtr_ps->PncRequestCtr_u8 = C_ZERO;
        #if(COMM_INHIBITION_ENABLED)
    	channelRamPtr_ps->InhibitionReqStatus_u8 = channelConfigPtr_pcs->InhibitionInitValue_u8;
        #else
    	channelRamPtr_ps->InhibitionReqStatus_u8 = C_ZERO;
        #endif
        #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
    	if(COMM_GET_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8)))
    	{
    	    ComM_LTranslateInhibitionStatus(ChannelIndex,COMM_LIMITTONOCOM,TRUE);
    	}
        #endif
        #if(COMM_PREVENT_WAKEUP_ENABLED != STD_OFF)
    	if(COMM_GET_PREVENT_WAKEUP((channelRamPtr_ps->InhibitionReqStatus_u8)))
    	{
    	    ComM_LTranslateInhibitionStatus(ChannelIndex,COMM_PREVENTWAKEUP,TRUE);
    	}
        #endif
    	channelRamPtr_ps->NmBusSleepIndicationStatus_b = FALSE;
    	channelRamPtr_ps->NmPrepareBusSleepIndicationStatus_b = FALSE;
    	channelRamPtr_ps->DiagnosticRequestState_b = COMM_INACTIVE_DIAGNOSTICS;
    	channelRamPtr_ps->NmNetworkModeStatus_b = FALSE;
    	channelRamPtr_ps->NmNetworkRequestStatus_b = FALSE;
    	channelRamPtr_ps->MinFullComTimeoutCtr_u16 = C_ZERO;
    }
    /*  Assign the status of ComM as Initialized*/
    globalRamPtr_ps->ComM_InitStatus = COMM_INIT;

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
* AR40.18.0.0; 1     28.07.2015 BSH4KOR
*   CSCRM00782239	[ComStd][ComM]Coding Guideline cleanup
*   CSCRM00881938	[ComStd][ComM]BASDKey updates in ComStd Modules
*   CSCRM00882013	[CUBAS] [ComStd, AR4.0][ComM] Removal of PARAM_UNUSED macros
*   CSCRM00893937	[ComStd] Rename Warning message according name change in 
*   BCT-Version
*   CSCRM00894654	[ComM 4.0] ComM and Com compatibility
*   CSCRM00770429	[ComM 40] : a readable software version number to be provided 
*   in all import header files.
*   CSCRM00902183	[ComStd] Update latest available SysDescImporter scripts in 
*   AR40.18.0.0 major release
*   CSCRM00938201	[CUBAS] [ComStd, AR4.0] activities to make a full incremental 
*   build behaviour possible with BCT processing
*   CSCRM00958601	[ComM 40] Solve compiler warnings
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201;CSCRM00958601
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 1     16.06.2015 BSH4KOR
*   CSCRM00783223	[ComM 40] All RTE related features are to be implemented
*   CSCRM00878615	[ComStd][ComM]Provide Common development ComStack Modules 
*   Catering for COMASSO & CUBAS for bosch Internal Product Lines
*   CSCRM00874884	[ComStd]BSW_CodingGuideline_V1-8.pdf for:Rule OAW_MWE_001: 
*   Project global settings
*   CSCRM00880573	[ComStd AR40]Introduce most current Cucel & Srv Libs in 
*   development project
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00824220;CSCRM00788949;CSCRM00835835;CSCRM00797954;CSCRM00823949;CSCRM0
*   0774569;CSCRM00797886;CSCRM00813329;CSCRM00793370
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
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00707828	[ComM4.0] Code Generation problem due to error in 
*   ComM_BswMD_EcucValues.arxml
*   CSCRM00696368	[ComM40]: Communication limitation feature has to be disabled
* 
* $
*********************************************************************************************************
</BASDKey>*/
