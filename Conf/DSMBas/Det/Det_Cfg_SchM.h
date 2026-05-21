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
* $Namespace_:\Development\Dev_MVC_B$
* $Class_____:H$
* $Name______:Det_Cfg_SchM$
* $Variant___:14.09.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef DET_CFG_SCHM_H
#define DET_CFG_SCHM_H

#include "rba_BswSrv.h"


/* This lock is always required, as the component using the DET are usually runing in different tasks as DET and 
 * therefore may interrupt the processing of DET at any time.
 */
#define SchM_Enter_Det_WriteToBuffer_NoNest()		RBA_BSWSRV_GET_LOCK_COMMON()
#define SchM_Exit_Det_WriteToBuffer_NoNest()		RBA_BSWSRV_RELEASE_LOCK_COMMON()



#endif /* include protection */

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* 14.09.00_COMMON; 0     22.08.2014 NNR6KOR
*   GIT to BASD Transfer:
*   Tag: BASD_TRANSFER_14.09.00_#1
*   SHA1 Id: 5149885dabb89dcf8fd64b2a2b44194e48864615
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
