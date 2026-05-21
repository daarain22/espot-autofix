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
* $Name______:DcmDspUds_Rdpi_Inf$
* $Variant___:AR40.7.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RDPI_INF_H
#define _DCMDSPUDS_RDPI_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"

#if ( (DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_DSP_READDATABYPERIODICIDENTIFIER_ENABLED != DCM_CFG_OFF) )
/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */
#include "DcmDspUds_Rdpi_Prot.h"

#include "DcmCore_DslDsd_Prot.h"

#include "DcmDspUds_Uds_Prot.h"

#if (DCM_CFG_DSP_READDATABYIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rdbi_Prot.h"
#endif
#if (DCM_CFG_DSP_DYNAMICALLYDEFINEIDENTIFIER_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Dddi_Prot.h"
#endif
#include "Dcm_Cfg_SchM.h"

#endif

/* _DCMDSPUDS_RDPI_INF_H */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
$History___:

AR40.7.0.0; 0     23.10.2013 GIN9COB
  CSCRM00581692

AR40.6.0.0; 1     05.03.2013 CRA4KOR
  CSCRM00468188

AR40.6.0.0; 0     18.02.2013 PJR4KOR
  AR40.6_CSCRM00433825_00495089;Merger on to main branch from CSCRM

AR40.5.0.0; 2     23.01.2013 GET1COB
  Update of History information

AR40.5.0.0; 1     31.12.2012 GET1COB
  CSCRM00386904

AR40.5.0.0; 0     29.11.2012 GET1COB
  CSCRM00287856,CSCRM00428446,CSCRM00386904

$
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */

