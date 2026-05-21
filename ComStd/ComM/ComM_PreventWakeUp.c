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
* $Name______:ComM_PreventWakeUp$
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
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif
/* FC_VariationPoint_END */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (COMM_PREVENT_WAKEUP_ENABLED != STD_OFF)

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*******************************************************************************
 * Function name    : ComM_PreventWakeUp
 * Syntax           : Std_ReturnType ComM_PreventWakeUp( NetworkHandleType Channel, boolean Status )
 * Description      : API to request or release buswake up inhibition for a channel
 * Parameters       : Channel-> The Network Channel for the requested state of ComM state machine.
 *                    Status-> Desired state of wakeup inhibition.
 * Return value     : E_OK: Successfully changed wake up status for the channel
 *                    E_NOT_OK: Changed of wake up status for the channel failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_PreventWakeUp
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										VAR(boolean, COMM_VAR) Status
										)
{
    /* Local variable declaration */

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;

    channelRamPtr_ps = &ComM_ChannelStruct[Channel];

	/************************************DET CHECK STARTS HERE*********************************/
	#if (COMM_DEV_ERROR_DETECT == STD_ON)

	/* Check for ComM Initialized */
	if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_PREVENT_WAKEUP_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

	/* Check if the channel passed is valid */
	if (Channel >= COMM_NO_OF_CHANNELS)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_PREVENT_WAKEUP_APIID,COMM_E_WRONG_PARAMETERS);
		return E_NOT_OK;
	}

    #endif
    /************************************DET CHECK ENDS HERE**********************************/


	/* Update the channel's inhibition status, this update is done irrespective of ECUGroupClassification,
	 * But, while processing this in Main function ECUGroupClassification is considered */

	if((COMM_GET_PREVENT_WAKEUP((channelRamPtr_ps->InhibitionReqStatus_u8))) != Status)
	{
	    SchM_Enter_ComM_LimitationNoNest();

	    if(Status)
	    {
	        COMM_SET_PREVENT_WAKEUP((channelRamPtr_ps->InhibitionReqStatus_u8));
	    }
	    else
	    {
	        COMM_CLR_PREVENT_WAKEUP((channelRamPtr_ps->InhibitionReqStatus_u8));
	    }

	    /* For all users and PNC's of the channel, evaluate the Wakeup inhibition counter */
	    ComM_LTranslateInhibitionStatus(Channel,COMM_PREVENTWAKEUP,Status);

	    SchM_Exit_ComM_LimitationNoNest();
	}

    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return E_OK;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.16.0.4; 1     16.07.2015 BSH4KOR
*   CSCRM00944488
* 
* AR40.16.0.4; 0     16.07.2015 BSH4KOR
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
