/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Det$
* $Class_____:H$
* $Name______:Det$
* $Variant___:AR40.5.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


#ifndef _DET_H
#define _DET_H

#include "Std_Types.h"
#include "Det_cfg.h"
#include "rba_BswSrv.h"

/**
 * \defgroup DET
 *	 Interfaces for DET Development Error Tracer. All detected development errors in the Basic Software shall be reported to this module 
 */

/* Vendor ID */
#define DET_VENDOR_ID                          6

/* Module ID */
#define DET_MODULE_ID                          15

/* VERSION INFORMATION */
#define DET_SW_MAJOR_VERSION                   1
#define DET_SW_MINOR_VERSION                   0
#define DET_SW_PATCH_VERSION                   0

#define DET_AR_RELEASE_MAJOR_VERSION           4
#define DET_AR_RELEASE_MINOR_VERSION           0
#define DET_AR_RELEASE_REVISION_VERSION        2

/* API ID */
#define DET_GET_VERSION_INFO                   0

/* INSTANCE ID */
#define DET_INSTANCE_ID                        0




/* Error IDs */
#define DET_E_PARAM_POINTER                    1

extern VAR(boolean, DET_VAR) DetAppl_Initialized_b;

typedef struct
{
	uint16                     ModuleId;
    uint8                      InstanceId;
    uint8                      ApiId;
    uint8                      ErrorId;
}Det_ErrorEntryBufferType ;

extern VAR(uint16, DET_VAR ) Det_ErrorEntryBufferIndex;
extern Det_ErrorEntryBufferType Det_ErrorEntryBuffer[Det_ErrorEntryBufferSize];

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

/**
 * @ingroup DET
 *
 *  Service to initialize the Development Error Tracer. Each call of the Det_Init function is used to set the
 * Development Error Tracer to a defined initial status (e.g. by removing optional error recovery information).
 *  ( Hook function)
 *
 * @param[in]   	None
 * @param[out]	 	None
 * @return       	None
 *
 */


FUNC(void, DET_CODE) Det_Init(void);

/**
 * @ingroup DET
 *
 *   Service to start the Development Error Tracer.
 *
 * @param[in]   	None
 * @param[out]	 	None
 * @return       	None
 *
 */

FUNC(void, DET_CODE) Det_Start(void);

#if (DET_VERSION_INFO_API == DET_CFG_ON)

/**
 * @ingroup DET
 *
 *  Returns the version information of this module.
 *
 * @param[in]		ModuleId		Module ID of calling module.
 * @param[in]		InstanceId 		The identifier of the index based instance of a module, starting from 0, If the module is a single instance module it shall pass 0 as the InstanceId.
 * @param[in]		ApiId			ID of API service in which error is detected (defined in SWS of calling module)
 * @param[in]		ErrorId 		ID of detected development error (defined in SWS of calling module).
 * @param[out]	 	None
 * @return       	None
 *
 */
FUNC(void, DET_CODE) Det_GetVersionInfo(P2VAR(Std_VersionInfoType, AUTOMATIC, DET_APPL_DATA) versioninfo);
#endif

#endif /* _DET_H */

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.5.0.0; 2     28.06.2013 SKK2ABT
*   CSCRM00547679
* 
* AR40.5.0.0; 1     25.01.2013 SKK2ABT
*   Remove Misra Warning
* 
* AR40.5.0.0; 0     22.11.2012 SKK2ABT
*   SchM template
*   
* 
* AR40.4.0.0; 3     14.11.2012 SKK2ABT
*   doxygen comments
*   
* 
* AR40.4.0.0; 2     23.08.2012 SKK2ABT
*   Change include of string.h
* 
* AR40.4.0.0; 1     17.08.2012 SKK2ABT
*   correction of error entry buffer index behavior
* 
* AR40.4.0.0; 0     20.06.2012 SKK2ABT
*   Correction of review finding,
*   Check in new file revision name für ar40.4.0.0 release
* 
* 2; 3     08.06.2012 SKK2ABT
*   Det_ErrorEnteryBuffer implementation
* 
* 2; 2     05.06.2012 SKK2ABT
*   add history comment
*   
* 
* 2; 1     05.06.2012 SKK2ABT
*   add history comment for eASEE
* 
* $
**********************************************************************************************************************
</BASDKey>*/
