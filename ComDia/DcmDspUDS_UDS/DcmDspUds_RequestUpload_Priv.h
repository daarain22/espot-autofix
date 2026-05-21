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
* $Class_____:H$
* $Name______:DcmDspUds_RequestUpload_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_REQUESTUPLOAD_PRIV_H
#define _DCMDSPUDS_REQUESTUPLOAD_PRIV_H

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)&&(DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)

/**
 ***************************************************************************************************
            RequestUpload Service (0x35)
 ***************************************************************************************************
 */


#define DCM_DSP_REQUESTUPLOAD_MINREQLEN 0x04u

typedef enum
{
    DCM_DSP_REQUESTUPLOAD_IDLE = 0,     /* Idle state */
    DCM_DSP_REQUESTUPLOAD_GETBLOCKNUM ,
    DCM_DSP_REQUESTUPLOAD_ERROR

}Dcm_DspRequestUploadStates_ten;


#endif
#endif   /* _DCMDSPUDS_REQUESTUPLOAD_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
