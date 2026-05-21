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
* $Name______:DcmDspUds_Cdtcs_Pub$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_CDTCS_PUB_H
#define _DCMDSPUDS_CDTCS_PUB_H

/**
 ***************************************************************************************************
            Control DTC setting  service
 ***************************************************************************************************
 */

#if(DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF)
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Position of subfunction in the request
 */
#define DCM_PRV_CDTC_POSITION_SUBFUNC    0x00u
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Length of request
 */
#define DCM_PRV_CDTC_REQUEST_LENGTH      0x01u

/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Length of the control option record
 */
#define DCM_PRV_CDTC_RECORD_LENGTH      0x03u
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * DTC OFF
 */
#define DCM_PRV_CDTC_OFF                 0x02u
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * DTC ON
 */
#define DCM_PRV_CDTC_ON                  0x01u
#if (DCM_CFG_RTESUPPORT_ENABLED == DCM_CFG_OFF)
#define DCM_START_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
/**
 * @ingroup DCMDSP_UDS_EXTENDED
 * Function to get the status of control dtc setting\n
 * Returns true, if Dtc setting is enabled\n
 * and returns false if dtc setting is disabled\n
 * Can be used by other SWCs and BSW modules in case RTE is not supported\n
 * @param[in] None\n
 * @retval None
 */
extern FUNC(boolean,DCM_CODE) Dcm_GetControlDTCSetting_EnableStatus(void);
#define DCM_STOP_SEC_CODE /*Adding this for memory mapping*/
#include "Dcm_Cfg_MemMap.h"
#endif

#endif	/* (DCM_CFG_DSP_CONTROLDTCSETTING_ENABLED != DCM_CFG_OFF)*/

/* FC_VariationPoint_START */
                /*Obsolete*/
#ifndef     DCM_CDTC_POSITION_SUBFUNC
#define     DCM_CDTC_POSITION_SUBFUNC   DCM_PRV_CDTC_POSITION_SUBFUNC
#endif
#ifndef     DCM_CDTC_REQUEST_LENGTH
#define     DCM_CDTC_REQUEST_LENGTH     DCM_PRV_CDTC_REQUEST_LENGTH
#endif
#ifndef     DCM_CDTC_OFF
#define     DCM_CDTC_OFF                DCM_PRV_CDTC_OFF
#endif
#ifndef     DCM_CDTC_ON
#define     DCM_CDTC_ON                 DCM_PRV_CDTC_ON
#endif
/* FC_VariationPoint_END */

#endif  /* _DCMDSPUDS_CDTCS_PUB_H */
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 1     04.09.2013 MER3KOR
*   CSCRM00523520
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00560870:[Dcm] Provide a MemMap header for each diagnosis component, 
*   introduction of memmap acc. to coding guidelines
* 
* AR40.6.0.0; 1     16.05.2013 CRA4KOR
*   CSCRM00525978
*   Revert back the Comasso changes in Dcm
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 2     30.11.2012 MER3KOR
*   CSCRM00440345
* 
* AR40.5.0.0; 1     03.10.2012 AMN2KOR
*   Updated file name to CamelCase naming style
* 
* AR40.5.0.0; 0     03.10.2012 AMN2KOR
*   
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
