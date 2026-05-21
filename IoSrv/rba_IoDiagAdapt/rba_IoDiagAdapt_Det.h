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

/*
**********************************************************************************************************************
*! \rba_comp rba_IoDiagAdapt
*! @{
**********************************************************************************************************************
*/
#ifndef RBA_IODIAGADAPT_DET_H
#define RBA_IODIAGADAPT_DET_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Cfg.h"

#if (RBA_IODIAGADAPT_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGADAPT_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
#define RBA_IODIAGADAPT_SERVICE_ID_DIO_GEI    0x01 /* Service ID of the Dio_GetErrorInfo API */
#define RBA_IODIAGADAPT_SERVICE_ID_DIO_GEIF   0x03 /* Service ID of the Dio_GetErrorInfoFunc API */
/********** Below 4 defines are currently not used in code *********/
#define RBA_IODIAGADAPT_SERVICE_ID_HBR_GDI    0x04 /* Service ID of the Hbr_GetDiagInfo API */
#define RBA_IODIAGADAPT_SERVICE_ID_HBR_RTP    0x05 /* Service ID of the Hbr_ReqTstPulse API */
#define RBA_IODIAGADAPT_SERVICE_ID_HBR_RSOM   0x06 /* Service ID of the Hbr_ReqSwtOffMode_Diag API */
#define RBA_IODIAGADAPT_SERVICE_ID_HBR_SSOMD  0x07 /* Service ID of the Hbr_StSwtOffModeDiag API */
/********** Above 4 defines are currently not used in code *********/
#define RBA_IODIAGADAPT_SERVICE_ID_PMD_GE     0x0A /* Service ID of the Pmd_GetErr API */
#define RBA_IODIAGADAPT_SERVICE_ID_PMD_TI     0x0B /* Service ID of the Pmd_TstImp API */
#define RBA_IODIAGADAPT_SERVICE_ID_PWM_GEI    0x0C /* Service ID of the PwmOut_GetErrorInfo API */
#define RBA_IODIAGADAPT_SERVICE_ID_PWM_TI     0x0D /* Service ID of the PwmOut_TstImp API */
#define RBA_IODIAGADAPT_SERVICE_ID_DIO_CE     0x0E /* Service ID of the Dio_ClearErr API */
#define RBA_IODIAGADAPT_SERVICE_ID_DIO_TI_TIF 0x0F /* Service ID of the Dio_TstImp and Dio_TstImpFunc API */
#define RBA_IODIAGADAPT_SERVICE_ID_PMD_CE     0x10 /* Service ID of the Pmd_ClearErr API */
#define RBA_IODIAGADAPT_SERVICE_ID_PMD_CET    0x11 /* Service ID of the Pmd_ClrErrTrace API */
#define RBA_IODIAGADAPT_SERVICE_ID_PWM_CE     0x12 /* Service ID of the PwmOut_ClearErr API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGADAPT_E_PARAM_INVLDSIGIDX  0x02 /* Parameter error: invalid signal index */
# define RBA_IODIAGADAPT_E_PARAM_STUB         0x31 /* Parameter error: function is only a stub */
# define RBA_IODIAGADAPT_E_PARAM_INTERNAL     0x32 /* Internal error: error in some other function before */
# define RBA_IODIAGADAPT_E_PARAM_NOINIT       0x40 /* no valid post build configset selected */


# define RBA_IODIAGADAPT_DET_REPORTERROR(rba_IoDiagAdapt_ApiId, rba_IoDiagAdapt_ErrorId) \
        (void)Det_ReportError( (uint16) (RBA_IODIAGADAPT_MODULE_ID), (uint8) (RBA_IODIAGADAPT_INSTANCE_ID), \
                               (uint8) (rba_IoDiagAdapt_ApiId), (uint8) (rba_IoDiagAdapt_ErrorId) );
#else
# define     RBA_IODIAGADAPT_DET_REPORTERROR(rba_IoDiagAdapt_ApiId, rba_IoDiagAdapt_ErrorId)
#endif


#endif /* END RBA_IODIAGADAPT_DET_H */
/*
*! @}
*/
