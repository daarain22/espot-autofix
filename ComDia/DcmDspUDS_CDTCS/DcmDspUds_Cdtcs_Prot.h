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
* $Name______:DcmDspUds_Cdtcs_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_CDTCS_PROT_H
#define _DCMDSPUDS_CDTCS_PROT_H

#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF) )
#include "Dem.h"
#define DCM_START_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR( boolean, DCM_VAR )  Dcm_DspCDTCStatus_b;
#define DCM_STOP_SEC_VAR_CLEARED_BOOLEAN /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/*Function for mode rule check for re-enabling CDTC*/
extern FUNC(boolean,DCM_CODE) Dcm_ControlDtcSettingModecheck_b (P2VAR(Dcm_NegativeResponseCodeType,AUTOMATIC,DCM_INTERN_DATA) NegRespCode_u8);
extern FUNC(void,DCM_CODE) Dcm_CDTCModeStatusCheck(void);

#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"

#endif
#endif   /* _DCMDSPUDS_CDTCS_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
$History___:

AR40.10.0.0; 1     01.07.2015 GET1COB
  CSCRM00788438

AR40.10.0.0; 0     17.04.2015 YPR5KOR
  CSCRM00788967

AR40.9.0.0; 0     17.09.2014 MER3KOR
  CSCRM00706630

AR40.8.0.0; 2     14.07.2014 CRA4KOR
  CSCRM00669932

AR40.8.0.0; 1     19.05.2014 GET1COB
  CSCRM00653655

AR40.8.0.0; 0     15.04.2014 GET1COB
  CSCRM00656134

AR40.7.0.0; 3     21.11.2013 GIN9COB
  CSCRM00598921

AR40.7.0.0; 2     13.11.2013 GIN9COB
  CSCRM00588368

AR40.7.0.0; 1     20.10.2013 HNH2ABT
  CSCRM00583641

AR40.7.0.0; 0     23.08.2013 MER3KOR
  CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
  introduction of memmap acc. to coding guidelines

$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
