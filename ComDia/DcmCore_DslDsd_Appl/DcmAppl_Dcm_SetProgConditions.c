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
* $Name______:DcmAppl_Dcm_SetProgConditions$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/
#include "DcmCore_DslDsd_Inf.h"
#include "DcmCore_DslDsd_ApplProt.h"

/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if(DCM_CFG_STORING_ENABLED != DCM_CFG_OFF)

#define COMSTATE_VERSION_01 0x0313   /*for BSW 03_13 or old versions*/
#define COMSTATE_VERSION_02 0x0913   /*for BSW 09_13*/
#define COMSTATE_VERSION_03 0x1013   /*for BSW 09_13 Version b */

#define DCMAPPL_COMSTATE_VERSION   COMSTATE_VERSION_03

DcmAppl_ComState_t DcmAppl_comState;


/**
 * @ingroup DCM_TPL
 * Dcm_SetProgConditions : Setting the  Programming Information in the application.\n
 * This API should take a copy of the Programming conditions given by Dcm to the Non volaitile memory.\n
 * This information will be restored again during Jump from Boot.\n
 * The information available to this API which needs to be stored are\n
 *     1. ProtocolID - protocol which needs to be started as default\n
 *     2. Tester Source address - Connection will be derived from this input\n
 *     3. SID - service identifier (In case of Warm request/Warm response)\n
 *     4. SubFncId - Sub function ID\n
 *     5. StoreType - Storage Type used for restoring, Warm Request/Warm Response/Warm Init\n
 *     6. SessionLevel - Session level which needs to be started\n
 *     7. SecurityLevel - Security level which needs to be started\n
 *     8. ReqResLen - Total request/response length including SID and Sub func\n
 *     9. Request/Response bytes which follows the SID and Sub func\n
 *     10.Number of Response pending 0x78 triggered before the jump\n
 *     11.Elapsed time in Drive or Boot\n
 *
 * @param[in]       ProgConditions  Pointer to the location where the programming conditions  are stored.
 *
 * @retval          E_OK 		    Storing is sucessful\n
 * 					DCM_E_PENDING   Need more time for Storing\n
 * 					E_NOT_OK        Storing is unsucessful\n
 *
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(Std_ReturnType,DCM_APPL_CODE) Dcm_SetProgConditions
                                   (P2VAR(Dcm_ProgConditionsType,AUTOMATIC,DCM_INTERN_DATA) ProgConditions)
{

    /* User / Application should add the necessary code to copy the contents to Non volatile RAM */
    /* The information available to thsi API which needs to be stored are
       1.  comStateVersion  - Com State version
       2.  ReprogramingRequest;  Reprograming of ecu requested or not
       3.  ApplUpdated;          Application has to be updated or not
       4.  ResponseRequired;     Response has to be sent by flashloader or application
       5.  ProtocolID - protocol on which Jumping is initiated
       6.  Tester Source address on which the request is sent
       7.  SID - service identifier (In case of Warm request/Warm response)
       8.  SubFncId - Subfunction ID
       9.  StoreType - Storage Type used for restoring, Warm Request/Warm Response/Warm Init
       10. SessionLevel - active Session level which needs to be stored
       11. SecurityLevel - active Security level which needs to be stored
       12. ReqResLen - Total request/response length including SID and Subfunc
       13. Request/Response bytes which follows the SID and Subfunc
       14. Number of Response pending 0x78 triggered before jumping */

        DcmAppl_comState.comStateVersion = DCMAPPL_COMSTATE_VERSION;
        DcmAppl_comState.progCondition = *ProgConditions;
        return(E_OK);

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif

