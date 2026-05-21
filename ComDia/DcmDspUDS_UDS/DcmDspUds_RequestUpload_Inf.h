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
* $Name______:DcmDspUds_RequestUpload_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_REQUESTUPLOAD_INF_H
#define _DCMDSPUDS_REQUESTUPLOAD_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"

#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "DcmCore_DslDsd_Prot.h"
#include "DcmDspUds_Uds_Prot.h"
#if(DCM_CFG_DSP_REQUESTUPLOAD_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_RequestUpload_Prot.h"
#include "DcmDspUds_Memaddress_Calc_Prot.h"
#include "DcmAppl.h"
#endif


/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */


#endif
/* _DCMDSPUDS_REQUESTUPLOAD_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 0     14.05.2015 CRA4KOR
*   CSCRM00775361
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
