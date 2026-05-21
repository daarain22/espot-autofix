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
* $Name______:DcmAppl_P3TimeoutIndication$
* $Variant___:AR40.7.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmCore_DslDsd_Inf.h"


/**
 *  @ingroup DCM_TPL
 *  DcmAppl_P3TimeoutIndication :-\n
 *  This function indicates P3 timeout in DSL.
 *  @param           None
 *
 *  @retval          None
 *
 */
#if((DCM_CFG_KWP_ENABLED != DCM_CFG_OFF))
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
FUNC(void,DCM_APPL_CODE) DcmAppl_P3TimeoutIndication(void)
{
	/* FC_VariationPoint_START */
    /*VAR(Std_ReturnType,AUTOMATIC) ret_val; */

    /* USDT Response Parameter */
    /*VAR(PduInfoType,AUTOMATIC) Data_usdt; */

    /*GMLAN Buffer for ReturnToNormalMode Transmission */
    /*VAR(uint8,DCM_VAR) Dcm_gmlan_buffer_au8[8]; */

    /* Initializing to E_OK */
    /*ret_val = E_OK; */
    /* ProtocolID to find the active protocol */
    /*Dcm_ProtocolType protocol_id_u8;*/

    /* Fill Response of 0x60 for ReturnToNormalMode */
    /*Dcm_gmlan_buffer_au8[0]= 0x60; */
    /*Dcm_gmlan_buffer_au8[1]= 0x00;*/


    /* USDT Data for Return To Normal Mode */
    /*Data_usdt.SduDataPtr = Dcm_gmlan_buffer_au8;*/
    /*Data_usdt.SduLength = 0x02;*/

    /* Get Active Protocol */
    /*Dcm_GetActiveProtocol(&protocol_id_u8);*/
    /* Check if the activep protocol is GMLAN_ON_CAN */
    /*if(protocol_id_u8 == DCM_GMLAN_ON_CAN) */
        /*{ */
             /* S3 server time out.*/
             /* Call TransmitUSDT message response for ReturnToNormalMode */
             /*ret_val = Dcm_TransmitUSDTResp_u8(&Data_usdt); */
        /*}  */
    /* The ret_val indicates if the transmission succeeded E_OK or E_NOT_OK */
    /* Depending on the ret_val the user can decide to retry or ignore */
	/* FC_VariationPoint_END */
}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

