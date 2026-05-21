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
* $Name______:ComM_LimitChannelToNoComMode$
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

#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM_GETSTATUS.C
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#if (COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*******************************************************************************
 * Function name    : ComM_LimitChannelToNoComMode
 * Syntax           : Std_ReturnType ComM_LimitChannelToNoComMode( NetworkHandleType Channel, ComM_StateType* State )
 * Description      : API to request limit to no com for a channel.
 * Parameters       : Channel-> The Network Channel for the requested state of ComM state machine.
 *                    Status-> Status of limit to no com
 * Return value     : E_OK: Successfully changed inhibition status for the channel
 *                    E_NOT_OK: Changed of inhibition status for the channel failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_LimitChannelToNoComMode
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										VAR(boolean, COMM_VAR) Status
										)
{
    /* Local variable declaration */

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;



	/************************************DET CHECK STARTS HERE*********************************/
	#if (COMM_DEV_ERROR_DETECT == STD_ON)

	/* Check for ComM Initialized */
	if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_LIMIT_CHNLTO_NOCOMMODE_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

	/* Check if the channel passed is valid */
	if (Channel >= COMM_NO_OF_CHANNELS)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_LIMIT_CHNLTO_NOCOMMODE_APIID,COMM_E_WRONG_PARAMETERS);
		return E_NOT_OK;
	}

    #endif
    /************************************DET CHECK ENDS HERE**********************************/

    channelRamPtr_ps = &ComM_ChannelStruct[Channel];

    globalRamPtr_ps = &ComM_GlobalStruct;

	/* Proceed only if Limit ECU to No Com is not already active */

	if(globalRamPtr_ps->ComM_LimitECUToNoCom_b)
	{
	    /* As limit ECU, which is the master is already set, this request will not be processed.
	     * Hence return E_NOT_OK  */
	    return E_NOT_OK;
	}
	else
	{
	    /* Proceed only if the request has changed from the previous request */

        if((COMM_GET_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8))) != Status)
        {
            SchM_Enter_ComM_LimitationNoNest();
            /* If Status is 'true', set Limit to no com bit, else reset the bit */
            if(Status)
            {
                /* Accept Limit to No Com request, only if the channel is in network requested state */
                if(channelRamPtr_ps->ChannelState_e == COMM_FULL_COM_NETWORK_REQUESTED)
                {
                    /* Set limit to no com status for the channel */
                    COMM_SET_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8));
                    /* Update limit to no com counter for all users of channel */
                    ComM_LTranslateInhibitionStatus(Channel,COMM_LIMITTONOCOM,Status);
                }
                else
                {
                    return E_NOT_OK;
                }
            }
            else
            {
                /* Clear limit to no com status for the channel */
                COMM_CLR_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8));
                /* Update limit to no com counter for all users of channel */
                ComM_LTranslateInhibitionStatus(Channel,COMM_LIMITTONOCOM,Status);
            }

            SchM_Exit_ComM_LimitationNoNest();
        }

        /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
        return E_OK;
	}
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
* AR40.16.0.5; 0     27.07.2015 BSH4KOR
*   CSCRM00960749	[ComM 4.0] BugFix for ComM AR40.16.0.4 : Limitation lock Issue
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
