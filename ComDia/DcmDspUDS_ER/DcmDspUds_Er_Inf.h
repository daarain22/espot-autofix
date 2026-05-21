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
* $Name______:DcmDspUds_Er_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_ER_INF_H
#define _DCMDSPUDS_ER_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"


/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */
#if(DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#if(DCM_CFG_DSP_ECURESET_ENABLED != DCM_CFG_OFF)

#if((DCM_CFG_RTESUPPORT_ENABLED != DCM_CFG_OFF) && (DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_2_1)&&(DCM_CFG_RTE_VERSION_USED != DCM_PRV_AR_3_1_4))
#include "SchM_Dcm.h"
#endif

#include "DcmDspUds_Er_Prot.h"
#endif
#include "DcmCore_DslDsd_Prot.h"

#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif
#include "DcmAppl.h"
#endif

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */


/* _DCMDSPUDS_ER_INF_H                                                                          */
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
* AR40.6.0.0; 2     20.05.2013 MER3KOR
*   CSCRM00527637
* 
* AR40.6.0.0; 1     17.04.2013 CRA4KOR
*   CSCRM00504854
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 2     20.12.2012 OPI2KOR
*   Update for CSCRM00458526 - First checkin
* 
* AR40.5.0.0; 1     01.10.2012 GET1COB
*   CSCRM00370532
* 
* AR40.5.0.0; 0     27.09.2012 GET1COB
*   CSCRM00384047,CSCRM00436831
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 1     25.11.2011 AMN2KOR
*   DGS Pre Release AR40.1.1.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
