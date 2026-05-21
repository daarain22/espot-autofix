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
* $Name______:DcmDspUds_PlantModeActivation_Prot$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_PLANTMODEACTIVATION_PROT_H
#define _DCMDSPUDS_PLANTMODEACTIVATION_PROT_H

#if (DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED != DCM_CFG_OFF)
/* Definition of plant mode activation service state machine values */
typedef enum
{
	DCM_PLANTMODE_INACTIVE=1,     /* Plant mode activation is inactive */
	DCM_PLANTMODE_INIT1,          /* First request for plant mode activation received successfully*/
	DCM_PLANTMODE_INIT2,       	  /* Second request for plant mode activation received successfully, waiting for plant mode activation */
	DCM_PLANTMODE_ACTIVE          /* Plant mode activation is done successfully */
}Dcm_PlantModeActivationType_ten;

/* State machine control variable for plant mode activation service */
#define DCM_START_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern VAR(Dcm_PlantModeActivationType_ten,  DCM_VAR) Dcm_PlantModeActivation_en;
#define DCM_STOP_SEC_VAR_CLEARED_UNSPECIFIED /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif /* DCM_CFG_DSP_PLANTMODEACTIVATION_ENABLED*/
#endif /* _DCMDSPUDS_PLANTMODEACTIVATION_PROT_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     01.07.2015 GET1COB
*   CSCRM00788438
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
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
