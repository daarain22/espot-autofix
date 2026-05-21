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
* $Name______:DcmDspUds_CC_Prot$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_CC_PROT_H
#define _DCMDSPUDS_CC_PROT_H

/**
 ***************************************************************************************************
            Communication Control service Protected Header
 ***************************************************************************************************
 */
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#if ( ( DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF ) && ( DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF ) )
extern FUNC(void,DCM_CODE) Dcm_DspCommunicationControlSwitchMode(void);
extern FUNC(void,DCM_CODE) Dcm_ResetCommunicationMode(void);
extern FUNC(void,DCM_CODE) Dcm_CCMmodeStatusCheck(void);

#endif
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif   /* _DCMDSPUDS_CC_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 0     15.04.2014 GET1COB
*   CSCRM00656134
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
* AR40.6.0.0; 3     21.03.2013 MER3KOR
*   CSCRM00496570
*   CSCRM00495103
* 
* AR40.6.0.0; 2     18.03.2013 MER3KOR
*   CSCRM00495103
* 
* AR40.6.0.0; 1     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 0     04.03.2013 MER3KOR
*   AR40.6.0.0
* 
* AR40.5.0.0; 1     05.10.2012 AMN2KOR
*   Updated for CSCRM00436192: [Dcm] Re-enabling CommunicationControl according 
*   ModeManagement of AR4.0.3
* 
* AR40.5.0.0; 0     04.10.2012 AMN2KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
