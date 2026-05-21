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
* $Name______:ComM_RequestComMode$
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
        #error COMM.H is not compatible with COMM_REQUESTCOMMODE.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_REQUESTCOMMODE.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_REQUESTCOMMODE.C
#endif
/* FC_VariationPoint_END */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */





LOCAL_INLINE FUNC(Std_ReturnType,COMM_CODE) ComM_LUpdateUserRequest
                        (
                        P2VAR(uint8, AUTOMATIC,COMM_APPL_DATA) RequestCounter_u8,
                        VAR(ComM_ModeType, AUTOMATIC) CurrentComMode_t
                        );


#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/***************************************************************************************************
 * Function name    : ComM_RequestComMode
 * Syntax           : void ComM_RequestComMode(ComM_UserHandleType User, ComM_ModeType ComMode)
 * Description      : Requesting of a Communication Mode by a user.
 * Parameter        : User -> Handle of the user who requests a mode
                      ComMode -> COMM_FULL_COMMUNICATION / COMM_NO_COMMUNICATION
 * Return value     : E_OK: Successfully changed to the new mode
 *                    E_NOT_OK: Changing to the new mode failed
 *                    COMM_E_MODE_LIMITATION: Mode can not be granted because of mode inhibition.
 *                    COMM_E_UNINIT: ComM not initialized
 ***************************************************************************************************/
/* User Requesting Communication mode*/
FUNC(Std_ReturnType,COMM_CODE) ComM_RequestComMode
                                                (
                                                VAR(ComM_UserHandleType, AUTOMATIC) User,
                                                VAR(ComM_ModeType, AUTOMATIC) ComMode
                                                )
{
	/* Local variable declaration */

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;
    P2CONST(ComM_UsersType,AUTOMATIC,COMM_APPL_CONST) userConfigPtr_pcs;
    VAR(ComM_ModeType, AUTOMATIC) previousUserRequest_t;
    VAR(ComM_ModeType, AUTOMATIC) currentUserRequest_t;
    VAR(Std_ReturnType, AUTOMATIC) returnValue_t;


	#if (COMM_PNC_ENABLED != STD_OFF)
    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;
	#endif

    #if(COMM_INHIBITION_ENABLED)
    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;
    #endif
    /*******************************************DET STARTS HERE**********************************************/

    #if (COMM_DEV_ERROR_DETECT == STD_ON)

    /* Check for ComM Initialized */
    if (ComM_GlobalStruct.ComM_InitStatus!=COMM_INIT)
    {
        /* Report DET with ComM not initialized status*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_REQ_COMMODE_APIID,COMM_E_NOT_INITED);
        return E_NOT_INITIALIZED;
    }
    /* Check for requested Mode */
    if ((ComMode != COMM_NO_COMMUNICATION) && (ComMode != COMM_FULL_COMMUNICATION))
    {
        /* Report DET with ComM silent communication mode entered in request communication mode*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_REQ_COMMODE_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }

    /* Check for Configured User or not and if configured get the handle */
    if (User >= COMM_NO_OF_USERS)
    {
        /* Report DET with Invalid Mode parameter*/
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_REQ_COMMODE_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }

    #endif

    /********************************************DET ENDS HERE*************************************************/

    /*	Update the previous user request to check if the request has changed */
    /*  Update the requested mode for the user in it's RAM structure */

    userConfigPtr_pcs = &ComM_UserList[User];
    userRamPtr_ps = &ComM_UserStruct[User];
    previousUserRequest_t = userRamPtr_ps->RequestedUserMode_t;
    userRamPtr_ps->RequestedUserMode_t = ComMode;
    currentUserRequest_t = ComMode ;

    if (previousUserRequest_t != currentUserRequest_t)
    {
    	uint8 loopCounter_u8;
    	uint8 channelId_u8;
    	uint8 numChannels_u8;

		#if (COMM_PNC_ENABLED != STD_OFF)
    	uint8 pncId_u8;
    	uint8 numPncs_u8;

    	numPncs_u8 = userConfigPtr_pcs->NumPnc_u8;
		#endif

    	numChannels_u8 = userConfigPtr_pcs->NumDirectChannels_u8;

    	SchM_Enter_ComM_UserNoNest();

    	for(loopCounter_u8 = C_ZERO;loopCounter_u8 < numChannels_u8;loopCounter_u8++)
    	{
			channelId_u8 = (userConfigPtr_pcs->DirectChannels_p[loopCounter_u8]);
			channelRamPtr_ps = &ComM_ChannelStruct[channelId_u8];

			/* Update the channel UserRequestCnt_u8 as per the user request */
			returnValue_t = ComM_LUpdateUserRequest(&(channelRamPtr_ps->UserRequestCtr_u8), currentUserRequest_t);

			if(E_NOT_OK == returnValue_t)
			{
			    return E_NOT_OK;
			}
    	}

		#if (COMM_PNC_ENABLED != STD_OFF)
    	for(loopCounter_u8 = C_ZERO; loopCounter_u8 < numPncs_u8; loopCounter_u8++)
    	{
    		pncId_u8 = (userConfigPtr_pcs->Pncs_p[loopCounter_u8]);
    		pncRamPtr_ps = &ComM_PncRamStruct[pncId_u8];

    		/* Update the PNC UserRequestCnt_u8 as per the user request */
    		returnValue_t = ComM_LUpdateUserRequest(&(pncRamPtr_ps ->UserRequestCnt_u8), currentUserRequest_t);

            if(E_NOT_OK == returnValue_t)
            {
                return E_NOT_OK;
            }
    	}
		#endif

    	SchM_Exit_ComM_UserNoNest();
    }

    #if(COMM_INHIBITION_ENABLED)
    globalRamPtr_ps = &ComM_GlobalStruct;
    if((userRamPtr_ps->LimitToNoComCtr_u16) ||
       ((userRamPtr_ps->WakeUpInhibitionCtr_u16) && (userRamPtr_ps->numChannelsInFullCom_u8 != userConfigPtr_pcs->NumAllChannels_u8)))
    {
        if((currentUserRequest_t == COMM_FULL_COMMUNICATION) && (globalRamPtr_ps->ComM_InhibitCounter_u16 != COMM_MAX_U16))
        {
            ++(globalRamPtr_ps->ComM_InhibitCounter_u16);
        }
        return COMM_E_MODE_LIMITATION;
    }
    else
    #endif
    {
    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return E_OK;
    }
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/***************************************************************************************************
 * Function name    : ComM_LUpdateUserRequest
 * Syntax           : void ComM_LUpdateUserRequest
 *                          (P2VAR(uint8, AUTOMATIC,COMM_APPL_DATA) RequestCounter_u8, VAR(ComM_ModeType, AUTOMATIC) CurrentComMode_t)
 * Description      : Updating the user request to the counter.
 * Parameter        : RequestCounter_u8 -> counter to be updated (Channel/PNC)
                      CurrentComMode_t -> COMM_FULL_COMMUNICATION / COMM_NO_COMMUNICATION
 * Return value     : E_OK: Successfully changed to the new mode
 *                    E_NOT_OK: Changing to the new mode failed
 ***************************************************************************************************/

LOCAL_INLINE FUNC(Std_ReturnType,COMM_CODE) ComM_LUpdateUserRequest
                        (
                        P2VAR(uint8, AUTOMATIC,COMM_APPL_DATA) RequestCounter_u8,
                        VAR(ComM_ModeType, AUTOMATIC) CurrentComMode_t
                        )
{
    if(CurrentComMode_t == COMM_FULL_COMMUNICATION)
    {
        ++ (*RequestCounter_u8);
    }
    else if (CurrentComMode_t == COMM_NO_COMMUNICATION)
    {
        if((*RequestCounter_u8) != C_ZERO)
        {
            -- (*RequestCounter_u8);
        }
        else
        {
            /* Control shouldn't come here.If at all happens, report to DET */
            #if (COMM_DEV_ERROR_DETECT == STD_ON)
            Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_REQ_COMMODE_APIID,COMM_E_CNTR_UNDERFLW);
            return E_NOT_OK;
            #endif
        }
    }
    else
    {
        /* Requested mode is neither FULL_COM nor NO_COM.
         * control shouldn't come here*/
    }

    return E_OK;
}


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
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765626	[ComM 40] : ComM redesign review points
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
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
* AR40.10.0.0; 3     26.12.2013 KHS4KOR
*   CSCRM00610318	[ComStd] Remove classification rules from CLF files
*   CSCRM00610949	[ComStd] Double registration of <comp>_Cfg_BSWMD.arxml files
*   CSCRM00594518	[ComM]Update and extend content of _fs.XML documentation of 
*   ComStd components
*   CSCRM00591984	[ComM 4.0] ComM should set the value 1 for the bit 
*   representing PNC which is been requested but not for all PNCs of the channel
*   CSCRM00600642	[ComM] Multi-Core Support
* 
* AR40.10.0.0; 2     25.11.2013 KHS4KOR
*   CSCRM00591986	[ComM 4.0] ComM requested mode should be ignored if the ComM 
*   is already in the desired state and it should not overwrite the new Nm 
*   request
*   CSCRM00588833	[CUBAS] Change of AR-Package path in references within ARXML 
*   files
*   CSCRM00599905	[ComM40]Introduce module specific memmap header file
* 
* $
*********************************************************************************************************
</BASDKey>*/
