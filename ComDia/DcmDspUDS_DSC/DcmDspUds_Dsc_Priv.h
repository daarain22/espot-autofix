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
* $Name______:DcmDspUds_Dsc_Priv$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_DSC_PRIV_H
#define _DCMDSPUDS_DSC_PRIV_H


/**
 ***************************************************************************************************
            DSC service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF)

#define DCM_DSP_DSC_REQ_LEN              0x01u     /* length of DSC request message                  */

#if(DCM_CFG_DSP_DSC_SESRECINRESP != DCM_CFG_OFF)
#define DCM_DSP_DSC_RESP_LEN             0x05u     /* length of DCS positive response                */
#else
#define DCM_DSP_DSC_RESP_LEN             0x01u     /* length of DCS positive response                */
#endif

#define DCM_DSP_DSC_POSITION_SUBFUNC     0x00u     /* DSC position of parameter 'response required'  */

#endif


#endif   /* _DCMDSPUDS_DSC_PRIV_H */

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
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 1     25.11.2011 AMN2KOR
*   DGS Pre Release AR40.1.1.0
* 
* AR40.3.0.0; 0     16.11.2011 GET1COB
*   AR40.3.0.0
* 
* AR40.1.0.0; 2     29.09.2011 OPI2KOR
*   Camel Case for file names
* 
* AR40.1.0.0; 1     27.09.2011 OPI2KOR
*   Integration of AR40.1.0.0 changes from AR40.1.0.0_INT variant
* 
* AR40.1.0.0; 0     16.08.2011 OPI2KOR
*   Migration of AR31.9.1.0 to AR40.1.0.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
