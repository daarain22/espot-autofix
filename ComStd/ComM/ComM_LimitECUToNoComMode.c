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
* $Name______:ComM_LimitECUToNoComMode$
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

#if (COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*******************************************************************************
 * Function name    : ComM_LimitECUToNoComMode
 * Syntax           : Std_ReturnType ComM_LimitChannelToNoComMode( NetworkHandleType Channel, ComM_StateType* State )
 * Description      : API to enable or disable limit to no com for the ECU.
 * Parameters       : Channel-> The Network Channel for the requested state of ComM state machine.
 *                    Status-> Status of limit to no com
 * Return value     : E_OK: Successfully changed inhibition status for the channel
 *                    E_NOT_OK: Changed of inhibition status for the channel failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_LimitECUToNoComMode
										(
										VAR(boolean, COMM_VAR) Status
										)
{
    /* Local variable declaration */
    uint8 channelId_u8;
    uint8 userId_u8;

    #if (COMM_PNC_ENABLED != STD_OFF)
    uint8 pncId_u8;
    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;
    #endif

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;

    P2VAR(ComM_GlobalVarType, AUTOMATIC, COMM_APPL_DATA) globalRamPtr_ps;

	/************************************DET CHECK STARTS HERE*********************************/
	#if (COMM_DEV_ERROR_DETECT == STD_ON)

	/* Check for ComM Initialized */
	if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_LIMIT_CHNLTO_NOCOMMODE_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

    #endif

    /************************************DET CHECK ENDS HERE**********************************/

	/* Proceed only if the request has changed from previous request */

	globalRamPtr_ps = &ComM_GlobalStruct;

	if((globalRamPtr_ps->ComM_LimitECUToNoCom_b) != Status)
	{
	    /* Update the global limit ecu to no com status */
	    globalRamPtr_ps->ComM_LimitECUToNoCom_b = Status;

	    SchM_Enter_ComM_LimitationNoNest();

	    /* If limit ECU to no com is requested */
	    if(Status)
	    {
	        /* Set limit to no com for all channels */
	        for(channelId_u8 = C_ZERO, channelRamPtr_ps = &ComM_ChannelStruct[C_ZERO]; channelId_u8 < COMM_NO_OF_CHANNELS; ++channelId_u8,++channelRamPtr_ps)
	        {
	            COMM_SET_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8));
	        }

	        /* Reevaluate limit to no com counter for all PNC's and Users */
	        for(userId_u8 = C_ZERO, userRamPtr_ps = &ComM_UserStruct[C_ZERO]; userId_u8 < COMM_NO_OF_USERS; ++userId_u8,++userRamPtr_ps)
	        {
	            /* counter value is set as '1' here, as this is the master feature and limit to no com is ignored
	             * as long as this is enabled.The value of the counter is not valid here. It is sufficient if it is a non zero value*/
                userRamPtr_ps->LimitToNoComCtr_u16 = C_ONE;
	        }

            #if(COMM_PNC_ENABLED != STD_OFF)
	        /* If PNC is enabled, reevaluate limit to no com counter for all PNC's as the number of channels of PNC*/
	        for(pncId_u8 = C_ZERO, pncRamPtr_ps = &ComM_PncRamStruct[C_ZERO] ; pncId_u8 < COMM_NO_OF_PNCS; ++pncId_u8,++pncRamPtr_ps)
	        {
	            /* counter value is set as '1' here, as this is the master feature and limit to no com is ignored
	             * as long as this is enabled.The value of the counter is not valid here. It is sufficient if it is a non zero value*/
	            pncRamPtr_ps->LimitToNoComCtr_u16 = C_ONE;
	        }
            #endif
	    }
	    /* If limit ECU to no com is released */
	    else
	    {
	        /* Clear limit to no com for all channels */
	        for(channelId_u8 = C_ZERO, channelRamPtr_ps = &ComM_ChannelStruct[channelId_u8]; channelId_u8 < COMM_NO_OF_CHANNELS; channelId_u8++,channelRamPtr_ps++)
	        {
	            COMM_CLR_LIMIT_TO_NO_COM((channelRamPtr_ps->InhibitionReqStatus_u8));
	        }

	        /* Reset limit to no com counter for all Users */

	        for(userId_u8 = C_ZERO, userRamPtr_ps = &ComM_UserStruct[C_ZERO]; userId_u8 < COMM_NO_OF_USERS; ++userId_u8, ++userRamPtr_ps )
	        {
	            userRamPtr_ps->LimitToNoComCtr_u16 = C_ZERO;
	        }

            #if(COMM_PNC_ENABLED != STD_OFF)
	        /* If PNC is enabled, reset limit to no com counter for all PNC's */
	        for(pncId_u8 = C_ZERO, pncRamPtr_ps = &ComM_PncRamStruct[C_ZERO]; pncId_u8 < COMM_NO_OF_PNCS; ++pncId_u8, ++pncRamPtr_ps)
	        {
	            pncRamPtr_ps->LimitToNoComCtr_u16 = C_ZERO;
	        }
            #endif
	    }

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
