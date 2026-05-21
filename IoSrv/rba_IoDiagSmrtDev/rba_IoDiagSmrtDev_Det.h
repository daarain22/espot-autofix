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

#ifndef RBA_IODIAGSMRTDEV_DET_H
#define RBA_IODIAGSMRTDEV_DET_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagSmrtDev.h"

#if (RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE == STD_ON )

#if ( RBA_IODIAGSMRTDEV_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
# define RBA_IODIAGSMRTDEV_SERVICE_ID_GET_VERSION_INFO 0x01 /**< Service ID of rba_IoDiagSmrtDev_GetVersionInfo API */
# define RBA_IODIAGSMRTDEV_SERVICE_ID_INIT             0x02 /**< Service ID of the rba_IoDiagSmrtDev_Init API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGSMRTDEV_E_PARAM_CONFIG              0x01 /**< Parameter error: invalid pointer to config. data */
# define RBA_IODIAGSMRTDEV_E_PARAM_OUT_OF_RANGE        0x02 /**< Parameter error: out of range */
# define RBA_IODIAGSMRTDEV_E_PARAM_INVLD_PARAM         0x03 /**< Parameter error: invalid parameter */
# define RBA_IODIAGSMRTDEV_E_SEQ_REINIT                0x21 /**< Sequence error: init API invoked more than once */


/* macro used in the module to report to the development error tracer */
# define RBA_IODIAGSMRTDEV_DET_REPORTERROR(rba_IoDiagSmrtDev_ApiId, rba_IoDiagSmrtDev_ErrorId) \
    (void)Det_ReportError( (uint16) (RBA_IODIAGSMRTDEV_MODULE_ID), (uint8) (RBA_IODIAGSMRTDEV_INSTANCE_ID), \
                           (uint8) (rba_IoDiagSmrtDev_ApiId), (uint8) (rba_IoDiagSmrtDev_ErrorId) );
#else
# define RBA_IODIAGSMRTDEV_DET_REPORTERROR(rba_IoDiagSmrtDev_ApiId, rba_IoDiagSmrtDev_ErrorId)
#endif

#endif /* RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE */

#endif /* END RBA_IODIAGSMRTDEV_DET_H */
