/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, 2023 Robert Bosch GmbH. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
*/

#ifndef _RBF_SFTYHW_WDGM_HOOK_
#define _RBF_SFTYHW_WDGM_HOOK_


#include "WdgM.h"
#include "Rte_Cfg.h" /* Include VFB RTE_VFB_TRACE */

/* Include for CW, global Variables*/
#include "SchM_rbf_SftyHw_WdgM.h"

#if (RTE_VFB_TRACE == 1)

/* VFB Trace has to be enabled.*/


#define RBF_SFTYHW_WDGM_STOP_SEC_CODE
#include "rbf_SftyHw_WdgM_MemMap.h"
#else
#error "VFB trace is not enabled. VFB-Trace has to be enabled in configuration and MAK."
#endif

#endif /* _RBF_SFTYHW_WDGM_HOOK_ */

