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
* $Name______:DcmDspUds_Rmba_Pub$
* $Variant___:AR40.6.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RMBA_PUB_H
#define _DCMDSPUDS_RMBA_PUB_H

#if(DCM_CFG_DSP_READMEMORYBYADDRESS_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Dcm_RmbaSupportRet_t:\n
 * DCM_RMBA_SUPPORT_OK,\n
 * DCM_RMBA_SUPPORT_SESSION_VIOLATED,\n
 * DCM_RMBA_SUPPORT_SECURITY_VIOLATED,\n
 * DCM_RMBA_SUPPORT_CONDITION_VIOLATED
 */
typedef enum
{
    DCM_RMBA_SUPPORT_OK,
    DCM_RMBA_SUPPORT_SESSION_VIOLATED,
    DCM_RMBA_SUPPORT_SECURITY_VIOLATED,
    DCM_RMBA_SUPPORT_CONDITION_VIOLATED
} Dcm_RmbaSupportRet_t;




#endif

#endif /* _DCMDSPUDS_RMBA_PUB_H  */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 1     18.03.2013 PJR4KOR
*   CSCRM00433780
*   Merger on to main branch, after review1
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 2     30.11.2012 MER3KOR
*   CSCRM00440345
* 
* AR40.5.0.0; 1     16.10.2012 PJR4KOR
*   CSCRM00433821
* 
* AR40.5.0.0; 0     15.10.2012 PJR4KOR
*   CSCRM00433821--[Dcm] Provide ReadMemoryByAddress / WriteMemoryByAddress
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
