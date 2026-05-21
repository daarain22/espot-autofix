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
* $Name______:DcmDspUds_TransferData_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_TRANSFERDATA_PRIV_H
#define _DCMDSPUDS_TRANSFERDATA_PRIV_H


/**
 ***************************************************************************************************
            TransferData (0x36) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_TRANSFERDATA_ENABLED != DCM_CFG_OFF)
typedef enum
{
    DCM_DSP_TRANSFERDATA_IDLE = 0,     /* Idle state */
    DCM_DSP_TRANSFERDATA_CHECKACCESS,  /* State to check session and Security */
    DCM_DSP_TRANSFERDATA_READWRITE,  /* State to check session and Security */
    DCM_DSP_TRANSFERDATA_ERROR  /* State to Write the Data Record */
}Dcm_DspTransferDataStates_ten;

#define DCM_TRANSFERDATA_MIN_LEN              0x01u     /* length of request message if the previous request was RequestUpload service */
#endif


#endif   /* _DCMDSPUDS_TRANSFERDATA_PRIV_H */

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
