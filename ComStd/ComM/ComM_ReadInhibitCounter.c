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
* $Name______:ComM_ReadInhibitCounter$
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
 * Function name    : ComM_ReadInhibitCounter
 * Syntax           : Std_ReturnType ComM_GetState( uint16 * CounterValue )
 * Description      : API to get the inhibition counter value
 * Parameters       : CounterValue-> pointer to update inhibition counter value.
 * Return value     : E_OK: Successfully returned Inhibition Counter
 *                    E_NOT_OK: Return of Inhibition Counter failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_ReadInhibitCounter
										(
										  P2VAR(uint16, AUTOMATIC, COMM_APPL_DATA) CounterValue
										)
{
	/************************************DET CHECK STARTS HERE*********************************/
	#if (COMM_DEV_ERROR_DETECT == STD_ON)

	/* Check for ComM Initialized */
	if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_READ_INHIBIT_COUNTER_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

	/* Check if the pointer passed is null pointer */
    if (CounterValue == NULL_PTR)
    {
        Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_READ_INHIBIT_COUNTER_APIID,COMM_E_WRONG_PARAMETERS);
        return E_NOT_OK;
    }
    #endif
    /************************************DET CHECK ENDS HERE**********************************/


	/* Update the inhibition counter value */
    *CounterValue = ComM_GlobalStruct.ComM_InhibitCounter_u16;

    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return E_OK;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif  /* #if (COMM_INHIBITION_ENABLED) */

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
