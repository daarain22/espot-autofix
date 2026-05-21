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
* $Name______:DcmDspObd_Mode37A_Inf$
* $Variant___:AR40.6.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPOBD_MODE37A_INF_H
#define _DCMDSPOBD_MODE37A_INF_H

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "Dcm.h"

#if (DCM_CFG_DSPOBDSUPPORT_ENABLED != DCM_CFG_OFF)


#if (DCM_CFG_DET_SUPPORT_ENABLED != DCM_CFG_OFF)
#include "Det.h"
#endif

#if(DCM_CFG_DSP_OBDMODE37A_ENABLED != DCM_CFG_OFF)
#include "Dem.h"
#endif
/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "DcmCore_DslDsd_Prot.h"

/*
 ***************************************************************************************************
 * Other Inline Functions
 ***************************************************************************************************
 */

#endif
/* _DCMDSPOBD_MODE37A_INF_H                                                                          */
#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.5.0.0; 0     05.09.2012 OPI2KOR
*   Conditional inclusion of Dem.h in OBD headers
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
* AR40.1.0.0; 0     16.08.2011 OPI2KOR
*   Migration of AR31.9.1.0 to AR40.1.0.0
* 
* $
**********************************************************************************************************************
</BASDKey>*/

/* FC_VariationPoint_END */
