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
* $Name______:DcmDspUds_Rc_Inf$
* $Variant___:AR40.10.0.0$
* $Revision__:1$
**********************************************************************************************************************
</BASDKey>*/

#ifndef _DCMDSPUDS_RC_INF_H
#define _DCMDSPUDS_RC_INF_H

#include "Dcm.h"


#include "DcmCore_DslDsd_Prot.h"
#include "Dcm_Cfg_SchM.h"
#if ( DCM_CFG_DSPUDSSUPPORT_ENABLED != DCM_CFG_OFF)
#include "DcmDspUds_Rc_Prot.h"
#endif /* DCM_CFG_DSPUDSSUPPORT_ENABLED */
#include "DcmAppl.h"
#endif /* _DCMDSPUDS_RC_INF_H */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.10.0.0; 1     01.07.2015 GET1COB
*   CSCRM00909614
* 
* AR40.10.0.0; 0     19.04.2015 GET1COB
*   CSCRM00778907
* 
* AR40.8.0.0; 0     17.05.2014 CRA4KOR
*   CSCRM00653003
* 
* AR40.6.0.0; 0     05.03.2013 CRA4KOR
*   CSCRM00468188
* 
* AR40.4.0.0; 0     04.07.2012 OPI2KOR
*   AR40.4.0.0 Release
* 
* AR40.3.0.0; 1     12.12.2011 OPI2KOR
*   AR40.3.0.0 Code Freeze
* 
* AR40.3.0.0; 0     04.12.2011 SSI2KOR
*   Creation of AR40.3.0.0 Branch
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
