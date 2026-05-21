/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IOSIGIFADAPT_H
#define RBA_IOSIGIFADAPT_H

// Module IDs
#define RBA_IOSIGIFADAPT_VENDOR_ID   (6)
#define RBA_IOSIGIFADAPT_MODULE_ID   (254)
#define RBA_IOSIGIFADAPT_INSTANCE_ID (1)

// Autosar versions
#define RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGIFADAPT_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGIFADAPT_SW_MAJOR_VERSION (6)
#define RBA_IOSIGIFADAPT_SW_MINOR_VERSION (14)
#define RBA_IOSIGIFADAPT_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigIfAdapt_Cfg.h"

//---------------------------------------------------------------------------------------------------------------------
// Macros
//---------------------------------------------------------------------------------------------------------------------

// Name of the file containing the memory mapping for this module
#define RBA_IOSIGIFADAPT_MEMMAP_H "rba_IoSigIfAdapt_MemMap.h"

/* Service IDs for the usage with the development error tracer (DET) (Service IDs must be unique) */
/* Service ID of the rba_IoSigIfAdapt_Stm_Get API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_GET           0x01
/* Service ID of the rba_IoSigIfAdapt_Stm_GetStart API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETSTART      0x02
/* Service ID of the rba_IoSigIfAdapt_Stm_GetStartLatch API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETSTARTLATCH 0x03
/* Service ID of the rba_IoSigIfAdapt_Stm_ClrStartLatch API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_CLRSTARTLATCH 0x04
/* Service ID of the rba_IoSigIfAdapt_Stm_PwrStg_On API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGON      0x05
/* Service ID of the rba_IoSigIfAdapt_Stm_PwrStg_Off API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_PWRSTGOFF     0x06
/* Service ID of the rba_IoSigIfAdapt_Stm_GetErrorInfo API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETERRORINFO  0x07
/* Service ID of the rba_IoSigIfAdapt_Stm_GetState API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_GETSTATE      0x08
/* Service ID of the rba_IoSigIfAdapt_Stm_Cy150_MemSet API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_SET  0x09
/* Service ID of the rba_IoSigIfAdapt_Stm_Cy150_MemGet API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_CY150MEM_GET  0x0A
/* Service ID of the rba_IoSigIfAdapt_Stm_SetStartLatch API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_SETSTARTLATCH 0x0B
/* Service ID of the rba_IoSigIfAdapt_Stm_SetHto API */
# define RBA_IOSIGIFADAPT_SERVICE_ID_STM_SETHTO        0x0C

/* Error codes for the usage with the development error tracer (DET) (Error codes must be unique) */
# define RBA_IOSIGIFADAPT_E_PARAM_INVLD_SIGIDX         0x01 /* Parameter error: invalid signal index */
# define RBA_IOSIGIFADAPT_E_CALLFAILED                 0x02 /* Call of an IoSigStm function failed */



#endif
