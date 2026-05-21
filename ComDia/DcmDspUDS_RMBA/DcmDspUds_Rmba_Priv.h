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
* $Name______:DcmDspUds_Rmba_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RMBA_PRIV_H
#define _DCMDSPUDS_RMBA_PRIV_H



/**
 ***************************************************************************************************
            Write Data by Identifier service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)


typedef enum
{
    DCM_DSP_RMBA_IDLE = 0,     /* Idle state */
    DCM_DSP_RMBA_VALDATALEN,   /* Validate request length state */
    DCM_DSP_RMBA_CHECKACCESS,  /* State to check session and Security */
    DCM_DSP_RMBA_READDATAREC  /* State to Read the DataRecord From the physical address*/
}Dcm_DspRmbaStates_ten;


#define DCM_DSP_RMBA_MINREQLEN 		0x03u /* Minimum Request length for RMBA service  */
#endif


#endif   /* _DCMDSPUDS_RMBA_PRIV_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 0     16.10.2012 PJR4KOR
*   CSCRM00433821--[Dcm] Provide ReadMemoryByAddress / WriteMemoryByAddress
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
