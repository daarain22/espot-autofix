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
* $Name______:DcmDspUds_Roe_Pub$
* $Variant___:AR40.7.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_ROE_PUB_H
#define _DCMDSPUDS_ROE_PUB_H


/**
 ***************************************************************************************************
            Response On Event (ROE) service
 ***************************************************************************************************
 */
#if(DCM_CFG_DSP_RESPONSEONEVENT_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * ROE structure global configuration.\n
 * Member elements/n
 * uint8  EventType_u8;
 * uint8  EventRecordLen_u8;
 * uint8  ServiceRecordLen_u8;
*/
typedef struct
{
    uint8  EventType_u8;
    uint8  EventRecordLen_u8;
    uint8  ServiceRecordLen_u8;
} DcmDspRoeConf_t;
#define DCM_START_SEC_CONST_UNSPECIFIED/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
extern CONST(DcmDspRoeConf_t, DCM_CONST) DcmDspRoeEvents[DCM_ROE_MAX_EVENTS];
#define DCM_STOP_SEC_CONST_UNSPECIFIED/*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif  /* End of DCM_CFG_DSP_RESPONSEONEVENT_ENABLED */

#endif /* _DCMDSPUDS_ROE_PUB_H  */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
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
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 1     30.11.2012 MER3KOR
*   CSCRM00440345
* 
* AR40.5.0.0; 0     29.11.2012 MER3KOR
*   AR40.5.0.0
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
