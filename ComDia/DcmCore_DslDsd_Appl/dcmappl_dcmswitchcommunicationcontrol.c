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
* $Name______:DcmAppl_DcmSwitchCommunicationControl$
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
 * DcmAppl_DcmSwitchCommunicationControl :This api will be called after sending the confirmation
 * for  the UDS service Communication control(0x28).Dcm will pass the network ID of the channel and the
 * new requested Communication mode to this api.Application can perform required actions if any.
 * @param[in]  NetworkID         Channel Id for which the communication mode is requested.
 * @param[in]  RequestedMode     Requested CommunicationMode
 * @retval     None
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern Dcm_CommunicationModeType DcmAppl_ActiveComMode_au8[];
Dcm_CommunicationModeType DcmAppl_ActiveComMode_au8[COMM_NO_OF_CHANNELS];

FUNC (void, DCM_APPL_CODE) DcmAppl_DcmSwitchCommunicationControl( VAR(uint8,DCM_VAR) NetworkID ,Dcm_CommunicationModeType RequestedMode)
{

    
	DcmAppl_ActiveComMode_au8[NetworkID] = RequestedMode;
    /*TESTCODE-START
    DcmTest_DcmAppl_DcmSwitchCommunicationControl(NetworkID,RequestedMode);
    TESTCODE-END*/
}

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF) */
