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
* $Name______:Rte_Det_Type$
* $Variant___:14.09.00_COMMON$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

#ifndef RTE_DET_TYPE_H
#define RTE_DET_TYPE_H

#include "Rte_Type.h"
#define DET_START_SEC_ROM_CODE
#include "Det_Cfg_MemMap.h"
/**
 * @ingroup DET
 *
 *  Interface function provided to Service to report development errors.The call of Det_ReportError will cause calls to all configured callback functions
 *  ( Hook function)
 *
 * @param[in]		ModuleId		Module ID of calling module.
 * @param[in]		InstanceId 		The identifier of the index based instance of a module, starting from 0, If the module is a single instance module it shall pass 0 as the InstanceId.
 * @param[in]		ApiId			ID of API service in which error is detected (defined in SWS of calling module)
 * @param[in]		ErrorId 		ID of detected development error (defined in SWS of calling module).
 * @param[out]	 	None
 * @return       	Std_ReturnType	returns always E_OK (is required for services)
 *
 */
FUNC(Std_ReturnType, DET_CODE) Det_ReportError(uint16 ModuleId, uint8 InstanceId, uint8 ApiId, uint8 ErrorId);
#define DET_STOP_SEC_ROM_CODE
#include "Det_Cfg_MemMap.h"
#endif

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
