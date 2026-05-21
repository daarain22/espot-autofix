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
* $Name______:DcmDspUds_Rdbi_Inf$
* $Variant___:AR40.8.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RDBI_INF_H
#define _DCMDSPUDS_RDBI_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"
#include "rba_BswSrv.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "DcmCore_DslDsd_Prot.h"

#include "DcmDspUds_Rdbi_Prot.h"

#include "DcmDspUds_Uds_Prot.h"

#if(DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Dddi_Prot.h"
#endif

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "Dcm_Lcfg_DspUds.h"
#endif




/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */

#endif
/* _DCMDSPUDS_RDBI_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 0     20.02.2014 CRA4KOR
*   CSCRM00580877
* 
* AR40.7.0.0; 1     20.10.2013 HNH2ABT
*   CSCRM00583641
* 
* AR40.7.0.0; 0     23.08.2013 MER3KOR
*   CSCRM00565913:[Dcm] Coding Rule ECUC_P013
* 
* AR40.6.0.0; 2     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 1     19.02.2013 MER3KOR
*   CSCRM00433782
* 
* AR40.6.0.0; 0     18.02.2013 PJR4KOR
*   AR40.6_CSCRM00433825_00495089;Merger on to main branch from CSCRM
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 3     12.12.2011 OPI2KOR
*   AR40.3.0.0 Code Freeze
* 
* AR40.3.0.0; 2     25.11.2011 AMN2KOR
*   DGS Predelivery AR40.1.1.0
* 
* AR40.3.0.0; 1     25.11.2011 AMN2KOR
*   DGS Pre Release AR40.1.1.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
