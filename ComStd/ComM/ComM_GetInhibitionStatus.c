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
* $Name______:ComM_GetInhibitionStatus$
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

#if (COMM_INHIBITION_ENABLED)

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*******************************************************************************
 * Function name    : ComM_GetInhibitionStatus
 * Syntax           : Std_ReturnType ComM_GetInhibitionStatus( NetworkHandleType Channel, ComM_InhibitionStatusType* Status )
 * Description      : Read the current state of ComM Channel.
 * Parameters       : Channel-> The Network Channel for the requested state of ComM state machine.
 *                    Status-> pointer to update inhibition status of channel
 * Return value     : E_OK: Successfully returned Inhibition Status
 *                    E_NOT_OK: Return of Inhibition Status failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_GetInhibitionStatus
										(
										VAR(NetworkHandleType, COMM_VAR) Channel,
										P2VAR(ComM_InhibitionStatusType, AUTOMATIC, COMM_VAR) Status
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
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_INHIBITION_STATUS_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

	/* Check if the channel passed is valid */
	if (Channel >= COMM_NO_OF_CHANNELS)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_INHIBITION_STATUS_APIID,COMM_E_WRONG_PARAMETERS);
		return E_NOT_OK;
	}

    /* Check if the pointer passed is null pointer */
    if (Status == NULL_PTR)
    {
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_GET_INHIBITION_STATUS_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }

    #endif
    /************************************DET CHECK ENDS HERE**********************************/


	/* Update the channel's inhibition status */
    *Status = channelRamPtr_ps->InhibitionReqStatus_u8;

    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return E_OK;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif /* #if (COMM_INHIBITION_ENABLED) */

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
