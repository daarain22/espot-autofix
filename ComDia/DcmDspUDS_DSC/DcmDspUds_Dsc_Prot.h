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
* $Name______:DcmDspUds_Dsc_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_DSC_PROT_H
#define _DCMDSPUDS_DSC_PROT_H

#include "Dcm.h"

#if(DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF)
/* Definitions of states of DSC service */
typedef enum
{
    DCM_DSP_DSC_INIT = 1,                         /* DSC Initialization state                       */
    DCM_DSP_DSC_WAIT,                             /* DSC Service waiting for call back              */
    DCM_DSP_DSC_CHECK_PERMISSION,                 /* Get Session change permissions                 */
    DCM_DSP_DSC_SEND_RESP,                        /* Send Positive response state                   */
    DCM_DSP_DSC_ERROR                             /* Send negative response state                   */
}Dcm_DscStateType_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DscStateType_ten,  DCM_VAR) Dcm_stDsc_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(uint8,             DCM_VAR) Dcm_ctDiaSess_u8;
extern VAR(uint8,             DCM_VAR) Dcm_ReqSess_u8;
#define DCM_STOP_SEC_VAR_CLEARED_8 /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif


#endif /* #ifndef _DCMDSPUDS_DSC_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 2     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00788438
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.7.0.0; 5     12.12.2013 GET1COB
*   CSCRM00602696
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     14.11.2013 GIN9COB
*   CSCRM00586062
* 
* AR40.7.0.0; 2     13.11.2013 GIN9COB
*   CSCRM00588368
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 3     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
