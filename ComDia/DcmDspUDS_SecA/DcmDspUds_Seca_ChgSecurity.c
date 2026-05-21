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
* $Class_____:C$
* $Name______:DcmDspUds_Seca_ChgSecurity$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#include "DcmDspUds_Seca_Inf.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Seca_Priv.h"

#if(DCM_CFG_DSP_SECURITYACCESS_ENABLED != DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 **************************************************************************************************
 * Dcm_Dsp_SecaChgSecurity : This function performs the following
 *                           1. Check for SECA state machine status
 *                           2. Check for the response status
 *                           3. Activate New Security level.
 *
 * \param           status    Status of Tx confirmation function
 *
 * \retval          None
 * \seealso
 *
 **************************************************************************************************
 */
FUNC (void,DCM_CODE) Dcm_Dsp_SecaChgSecurity (VAR (Dcm_ConfirmationStatusType,AUTOMATIC) status)
{
    VAR(uint8,AUTOMATIC) dataSecLevel_u8; /* Local variable */

    /* The security level requested is activated for positive as well as negative confirmations of a positive response.
       This is to avoid a situation of instability if the Application has already prepared for a change in security,
       but the Tx confirmation of response to tester is negative*/
	   /*MR12 RULE VIOLATION: The is required for implementation*/
    if (((status == DCM_RES_POS_OK) || (status == DCM_RES_POS_NOT_OK)) && (Dcm_DspChgSecLevel_b != FALSE))
    {
        /* Calculate the security level */
        dataSecLevel_u8 = (uint8)((Dcm_DspSecAccType_u8 + 1u)>>1u);

        /* Unlock security level */
        Dcm_SetSecurityLevel (dataSecLevel_u8);
        /* Resetting Stored AccessType */
        Dcm_DspSecAccType_u8 = 0x0;
        /* Resetting Security Index */
        Dcm_DspSecTabIdx_u8  = 0x0;
    }
    /* Resetting Change Security */
	/*MR12 RULE VIOLATION: The is required for implementation*/
    Dcm_DspChgSecLevel_b   = FALSE;

}
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.8.0.0; 0     14.07.2014 CRA4KOR
*   CSCRM00669932
* 
* AR40.7.0.0; 2     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 1     21.03.2013 CRA4KOR
*   FreeCubas review rework
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 GET1COB
*   Camel case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
