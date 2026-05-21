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
* $Name______:DcmDspUds_Cdi_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_CDI_PRIV_H
#define _DCMDSPUDS_CDI_PRIV_H

/**
 ***************************************************************************************************
            Clear diagnostics information (CDI) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_CLEARDIAGNOSTICINFORMATION_ENABLED != DCM_CFG_OFF)
#define DCM_CDI_REQ_LEN              0x03u     /* Request length for CDI */
#define DCM_POS_DTC_HIGHBYTE         0x00u     /* High byte number in request */
#define DCM_POS_DTC_MIDDLEBYTE       0x01u     /* Middle byte number in request */
#define DCM_POS_DTC_LOWBYTE          0x02u     /* Low byte number in request */

/* Definitions of States of CDI service */
typedef enum
{
    DCM_DSP_CDI_INIT = 1,                         /* Default state */
    DCM_DSP_CDI_DTCCHECK,                         /* State to do DTC check */
#if (DCM_CFG_DSP_CDI_CONDITIONCHECK_ENABLED!=DCM_CFG_OFF)
    DCM_DSP_CDI_CONDITIONCHECK,                   /* State to do condition check */
#endif
    DCM_DSP_CDI_CLEAR,                            /* State to clear DTC */
    DCM_DSP_CDI_SEND_RESPONSE                     /* State to send response */
}Dcm_DspCDIType_ten;
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_DspCDIType_ten, DCM_VAR) Dcm_DspCDIState_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif
#endif   /* _DCMDSPUDS_CDI_PRIV_H */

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
* AR40.10.0.0; 0     17.06.2015 GET1COB
*   CSCRM00818781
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
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.1.0.0; 2     29.09.2011 OPI2KOR
*   Camel Case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
