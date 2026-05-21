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
* $Namespace_:\Misc\DiagAdapt$
* $Class_____:H$
* $Name______:diagadapt_inf$
* $Variant___:AR40.9.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/


#ifndef _DIAGADAPT_INF_H
#define _DIAGADAPT_INF_H


/**
 ***************************************************************************************************
 * \moduledescription
 *                      Interface header file for diagadapt
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */


#include "Dcm.h"                    /* include of DCM */
#include "DcmCore_DslDsd_Prot.h"    /* Include of DCM. In AR2.1, Dcm_ForceRespPend() was declared as extern */
                                    /* in _puh.h of DCM. In AR3.1, Dcm_ForceRespPend() moved to _prot.h file. */
									/* In order to have the visibility of Dcm_ForceRespPend() in diagadapt, */
									/* dcm prot header file has been included here */
#include "diagcom.h"                /* include of DiagCom */
#include "diagadapt.h"              /* include of ADAPTER */


#endif

/* _DIAGADAPT_INF_H */
