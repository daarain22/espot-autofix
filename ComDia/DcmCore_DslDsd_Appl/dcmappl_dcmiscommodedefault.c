/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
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
* $Name______:DcmAppl_DcmIsComModeDefault$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"
/*TESTCODE-START
#include "DcmTest.h"
TESTCODE-END*/
#if ((DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && ( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF) )

/**
 * @ingroup DCM_TPL
 * DcmAppl_DcmIsComModeDefault : This api is called to check whether the  ComM channel identified by the passed
 * Network ID is in default ComMode(DCM_ENABLE_RX_TX_NORM_NM).If it is ,return TRUE;else return FALSE.
 *
 * @param[in]   NetworkHandleType NetworkID
 * @retval      boolean\n
 *              TRUE  ComMode is default.\n
 *              FALSE  ComMode is not default.\n
 *
 */

#if((DCM_CFG_RTESUPPORT_ENABLED==DCM_CFG_OFF) || (DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_2_1)||(DCM_CFG_RTE_VERSION_USED==DCM_PRV_AR_3_1_4))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern Dcm_CommunicationModeType DcmAppl_ActiveComMode_au8[];
FUNC (boolean, DCM_APPL_CODE) DcmAppl_DcmIsComModeDefault( VAR(uint8,DCM_VAR) NetworkID )
{
    VAR(boolean,AUTOMATIC) retVal = TRUE;


    if(DcmAppl_ActiveComMode_au8[NetworkID] == DCM_ENABLE_RX_TX_NORM_NM)
    {
        retVal=TRUE;
    }
    else
    {
        retVal= FALSE;
    }

    /*TESTCODE-START
    retVal = DcmTest_DcmAppl_DcmIsComModeDefault(NetworkID);
    TESTCODE-END*/

    return (retVal);
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#endif /* (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF) */
