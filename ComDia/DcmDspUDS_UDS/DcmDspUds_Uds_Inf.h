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
* $Name______:DcmDspUds_Uds_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:3$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_UDS_INF_H
#define _DCMDSPUDS_UDS_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "Dcm.h"
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "Rte_Dcm.h"
#endif


#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#if((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED!=DCM_PRV_AR_3_1_4))
#if((DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF) || (DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF))
#include "SchM_Dcm.h"
#endif
#endif

#include "DcmCore_DslDsd_Prot.h"
#include "DcmDspUds_Uds_Prot.h"

#if (DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Er_Prot.h"
#endif
#if (DCM_CFG_DSP_DIAGNOSTICSESSIONCONTROL_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Dsc_Prot.h"
#endif
#if (DCM_CFG_DSP_COMMUNICATIONCONTROL_ENABLED != DCM_CFG_OFF)
#include "BswM_Dcm.h"
#include "DcmDspUds_CC_Prot.h"
#endif

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdbi_Prot.h"
#endif

#if (DCM_CFG_DSP_REQUESTUPLOAD_ENABLED!=DCM_CFG_OFF)
#include "DcmDspUds_Memaddress_Calc_Prot.h"
#endif
#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif
#include "Dcm_Cfg_SchM.h"
#include "DcmAppl.h"

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */

#endif
/* _DCMDSPUDS_UDS_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 3     14.07.2015 WUG3ABT
*   Checkout by wug3abt
* 
* AR40.10.0.0; 2     01.07.2015 GET1COB
*   CSCRM00909614
* 
* AR40.10.0.0; 1     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.9.0.0; 0     16.10.2014 MER3KOR
*   CSCRM00719317
* 
* AR40.7.0.0; 0     23.10.2013 GIN9COB
*   CSCRM00581692
* 
* AR40.6.0.0; 3     20.05.2013 MER3KOR
*   CSCRM00527637
* 
* AR40.6.0.0; 2     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 1     17.04.2013 CRA4KOR
*   CSCRM00510364
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
