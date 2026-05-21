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
 *************************************************************************
</RBHead>*/

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_DET_H
#define RBA_IODIAGPS_DET_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if (RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
# define RBA_IODIAGPS_SERVICE_ID_GET_VERSION_INFO 0x01u /* Service ID of rba_IoDiagPs_GetVersionInfo API */
# define RBA_IODIAGPS_SERVICE_ID_INIT             0x02u /* Service ID of rba_IoDiagPs_Init API */
# define RBA_IODIAGPS_SERVICE_ID_GDI_DF_CDRV      0x03u /* Service ID of rba_IoDiagPs_GetDiagInfo_DummyFuncCdrv API */
# define RBA_IODIAGPS_SERVICE_ID_TI_DF_CDRV       0x04u /* Service ID of rba_IoDiagPs_TstImp_DummyFuncCdrv API */
# define RBA_IODIAGPS_SERVICE_ID_GDI_DF_DIO       0x05u /* Service ID of rba_IoDiagPs_GetDiagInfo_DummyFuncDio API */
# define RBA_IODIAGPS_SERVICE_ID_TI_DF_DIO        0x06u /* Service ID of rba_IoDiagPs_TstImp_DummyFuncDio API */
# define RBA_IODIAGPS_SERVICE_ID_CDC_DF_DIO       0x07u /* Service ID of rba_IoDiagPs_DioCfgDiagCrnt_DummyFuncDio API */
# define RBA_IODIAGPS_SERVICE_ID_GDI_DF_PWM       0x08u /* Service ID of rba_IoDiagPs_GetDiagInfo_DummyFuncPwm API */
# define RBA_IODIAGPS_SERVICE_ID_TI_DF_PWM        0x09u /* Service ID of rba_IoDiagPs_TstImp_DummyFuncPwm API */
# define RBA_IODIAGPS_SERVICE_ID_CDC_DF_PWM       0x0Au /* Service ID of rba_IoDiagPs_PwmCfgDiagCrnt_DummyFuncPwm API */
# define RBA_IODIAGPS_SERVICE_ID_CFGERRDEMREP     0x0Bu /* Service ID of rba_IoDiagPs_CfgErrDiagDemRep API */
# define RBA_IODIAGPS_SERVICE_ID_CFGSIGDIAG       0x0Cu /* Service ID of rba_IoDiagPs_CfgSigDiag API */
# define RBA_IODIAGPS_SERVICE_ID_CFGSIGDEMREP     0x0Du /* Service ID of rba_IoDiagPs_CfgSigDemRep API */
# define RBA_IODIAGPS_SERVICE_ID_CFGSIGTSTPLS     0x0Eu /* Service ID of rba_IoDiagPs_CfgSigTstPls API */
# define RBA_IODIAGPS_SERVICE_ID_EXEELECDIAG      0x0Fu /* Service ID of rba_IoDiagPs_ExeElecDiag API */
# define RBA_IODIAGPS_SERVICE_ID_EVLSHOFFREQ      0x10u /* Service ID of rba_IoDiagPs_EvlShOffReq API */
# define RBA_IODIAGPS_SERVICE_ID_EXETSTPLS        0x11u /* Service ID of rba_IoDiagPs_ExeTstPls API */
# define RBA_IODIAGPS_SERVICE_ID_GETDIAGINFO      0x12u /* Service ID of rba_IoDiagPs_GetDiagInfo API */
# define RBA_IODIAGPS_SERVICE_ID_CFGDGNSCRNT      0x13u /* Service ID of rba_IoDiagPs_CfgDgnsCrnt API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGPS_E_PARAM_CONFIG              0x01 /* Parameter error: invalid pointer to configuration data */
# define RBA_IODIAGPS_E_PARAM_INVLD_SIGIDX        0x02 /* Parameter error: invalid signal index */
# define RBA_IODIAGPS_E_PARAM_NO_DIAG_SIGNAL      0x03 /* Parameter error: no diagnosis requested for this signal */
# define RBA_IODIAGPS_E_PARAM_INVLD_SIGTYPE       0x04 /* Parameter error: invalid signal type */
# define RBA_IODIAGPS_E_PARAM_INVLD_PARAM         0x05 /* Parameter error: invalid parameter */
# define RBA_IODIAGPS_E_PARAM_SRV_UNSUPPORTD      0x06 /* Parameter error: service not supported for signal type */
# define RBA_IODIAGPS_E_PARAM_OUT_OF_RANGE        0x07 /* Parameter error: out of range */
# define RBA_IODIAGPS_E_SEQ_REINIT                0x21 /* Sequence error: init API invoked more than once */
# define RBA_IODIAGPS_E_SEQ_SIG_DEM_DISBLD        0x22 /* Sequence error: Dem report for the signal is disabled */


#if ( RBA_IODIAGPS_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


/* macro used in the module to report to the development error tracer */
# define RBA_IODIAGPS_DET_REPORTERROR(rba_IoDiagPs_ApiId, rba_IoDiagPs_ErrorId) \
             (void)Det_ReportError( (uint16) (RBA_IODIAGPS_MODULE_ID), (uint8) (RBA_IODIAGPS_INSTANCE_ID), \
                                    (uint8) (rba_IoDiagPs_ApiId), (uint8) (rba_IoDiagPs_ErrorId) );
#else
# define RBA_IODIAGPS_DET_REPORTERROR(rba_IoDiagPs_ApiId, rba_IoDiagPs_ErrorId )
#endif


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


#endif /* END RBA_IODIAGPS_DET_H */
/*
*! @}
*/
