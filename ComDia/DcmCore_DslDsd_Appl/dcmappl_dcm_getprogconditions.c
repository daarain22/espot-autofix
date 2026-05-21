/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dcm$
* $Class_____:C_TPL$
* $Name______:DcmAppl_Dcm_GetProgConditions$
* $Variant___:AR40.7.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_RESTORING_ENABLED != DCM_CFG_OFF)
/*
#include "FrIf.h"
#include "FrSM.h"
#include "ComM.h"
*/


/**
 * @ingroup DCM_TPL
 * Dcm_GetProgConditions : Restoring the  Programming Information by the application.\n
 * This API should  restore the Programming conditions from the Non volatile memory which was stored during Jump To Boot.\n
 * In this API user has to restore the protocol information required to start Dcm\n
 * The following information needs to be filled by the user in ProgConditions\n
 *     1. ProtocolID - protocol which needs to be started as default\n
 *     2. Tester Source address - Connection will be derived from this input\n
 *     3. SID - service identifier (In case of Warm request/Warm response)\n
 *     4. SubFncId - Subfunction ID\n
 *     5. StoreType - Storage Type used for restoring, Warm Request/Warm Response/Warm Init\n
 *     6. SessionLevel - Session level which needs to be started\n
 *     7. SecurityLevel - Security level which needs to be started\n
 *     8. ReqResLen - Total request/response length including SID and Subfunc\n
 *     9. Request/Response bytes which follows the SID and Subfunc\n
 *     10.Number of Response pending 0x78 triggered before the jump\n
 *     11.Elapsed time in Drive or Boot\n
 *
 * @param[out]       ProgConditions Pointer to the location where the programming conditions  to be stored.
 *
 * @retval          Dcm_EcuStartModeType
 * 					DCM_WARM_START 	 The ECU starts from a bootloader jump\n
 * 					DCM_COLD_START   Start ECU Normally\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Dcm_EcuStartModeType,DCM_APPL_CODE) Dcm_GetProgConditions
                                   (P2VAR(Dcm_ProgConditionsType,AUTOMATIC,DCM_INTERN_DATA) ProgConditions)
{
	/* In this API user has to restore the protocol information required to start Dcm */
	/* The following information needs to be filled by the user in ProgConditions
	   1. ProtocolID - protocol which needs to be started as default
	   2. Tester Source address - Connection will be derived from this input
	   3. SID - service identifier (In case of Warm request/Warm response)
	   4. SubFncId - Subfunction ID
	   5. StoreType - Storage Type used for restoring, Warm Request/Warm Response/Warm Init
	   6. SessionLevel - Session level which needs to be started
	   7. SecurityLevel - Security level which needs to be started
	   8. ReqResLen - Total request/response length including SID and Subfunc
	   9. Request/Response bytes which follows the SID and Subfunc
	   10.Number of Response pending 0x78 triggered before the jump
	   11.Elapsed time in Drive or Boot */
    VAR(Dcm_EcuStartModeType,AUTOMATIC) retVal = DCM_COLD_START;

    PARAM_UNUSED(ProgConditions);


	/*TESTCODE-START
	retVal = DcmTest_Dcm_GetProgConditions(ProgConditions);
	TESTCODE-END*/

	/* Restoring the protocol information from NvRAM */
	return(retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
