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
* $Name______:ComM_SetECUGroupClassification$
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
 * Function name    : ComM_SetECUGroupClassification
 * Syntax           : Std_ReturnType ComM_SetECUGroupClassification( VAR(ComM_InhibitionStatusType,COMM_VAR) Status )
 * Description      : API to change the ECUGroupClassification value
 * Parameters       : Status-> Value of ECU group classification.
 * Return value     : E_OK: Successfully change the ECU Group Classification Status
 *                    E_NOT_OK: Change of the ECU Group Classification Status failed
 *                    COMM_E_UNINIT: ComM not initialized
 ******************************************************************************/

FUNC(Std_ReturnType, COMM_CODE) ComM_SetECUGroupClassification
										(
										VAR(ComM_InhibitionStatusType,COMM_VAR) Status
										)
{
    /** Variable declaration **/
    Std_ReturnType retVal_e;
    
    retVal_e = E_NOT_OK;

	/************************************DET CHECK STARTS HERE*********************************/
	#if (COMM_DEV_ERROR_DETECT == STD_ON)

	/* Check for ComM Initialized */
	if (ComM_GlobalStruct.ComM_InitStatus != COMM_INIT)
	{
		Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_SET_ECUGROUPCLASS_APIID,COMM_E_NOT_INITED);
		return E_NOT_INITIALIZED;
	}

    #endif
    /************************************DET CHECK ENDS HERE**********************************/

    /* Update requested ECU group classification status if the status is in the range 0 to 3*/
  if((Status >= 0x00) && (Status <= 0x03))
  {    	
    ComM_GlobalStruct.ComM_EcuGroupClassification_u8 = Status;    
    retVal_e = E_OK;
  }
    /* MISRA RULE 82 VIOLATION: As per the requirement for reporting DET error.  */
    return retVal_e;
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
