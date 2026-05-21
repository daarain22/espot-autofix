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
* $Name______:DcmDspUds_Dddi_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_DDDI_INF_H
#define _DCMDSPUDS_DDDI_INF_H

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

#include "DcmDspUds_Uds_Prot.h"
#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdbi_Prot.h"
#endif
#include "DcmDspUds_Dddi_Prot.h"


#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif
#include "Dcm_Cfg_SchM.h"
#include "DcmAppl.h"
#endif


/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */


/* _DCMDSPUDS_DDDI_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00909614
* 
* AR40.10.0.0; 0     17.04.2015 YPR5KOR
*   CSCRM00788967
* 
* AR40.8.0.0; 0     20.02.2014 CRA4KOR
*   CSCRM00580877
* 
* AR40.7.0.0; 0     23.10.2013 GIN9COB
*   CSCRM00581692
* 
* AR40.6.0.0; 2     20.05.2013 MER3KOR
*   CSCRM00527637
* 
* AR40.6.0.0; 1     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.6.0.0; 0     18.02.2013 PJR4KOR
*   AR40.6_CSCRM00433825_00495089;Merger on to main branch from CSCRM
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
