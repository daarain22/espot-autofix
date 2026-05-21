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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
 </RBHead>*/

#ifndef RBA_IODIAGHBR_DET_H
#define RBA_IODIAGHBR_DET_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagHbr.h"


#if (RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
# define RBA_IODIAGHBR_SERVICE_ID_GET_VERSION_INFO     0x01 /* Service ID of the rba_IoDiagHbr_GetVersionInfo API */
# define RBA_IODIAGHBR_SERVICE_ID_INIT                 0x02 /* Service ID of the rba_IoDiagHbr_Init API */

# define RBA_IODIAGHBR_SERVICE_ID_GDI_DF               0x03 /* Service ID of the
                                                                    rba_IoDiagHbr_GetDiagInfo_DummyFunc API */
# define RBA_IODIAGHBR_SERVICE_ID_REQTP_DF             0x04 /* Service ID of the
                                                                    rba_IoDiagHbr_ReqTstPls_DummyFunc API */
# define RBA_IODIAGHBR_SERVICE_ID_REQSWOFF_DF          0x05 /* Service ID of the
                                                                    rba_IoDiagHbr_ReqSwtOffMode_Diag_DummyFunc API */
# define RBA_IODIAGHBR_SERVICE_ID_STSWOFFMODE_DF       0x06 /* Service ID of the
                                                                    rba_IoDiagHbr_StSwtOffModeDiag_DummyFunc API */

# define RBA_IODIAGHBR_SERVICE_ID_GETDIAGINFO          0x07 /* Service ID of the rba_IoDiagHbr_GetDiagInfo API */
# define RBA_IODIAGHBR_SERVICE_ID_REQTSTPLS            0x08 /* Service ID of the rba_IoDiagHbr_ReqTstPls API */
# define RBA_IODIAGHBR_SERVICE_ID_REQSWTOFFMODEDIAG    0x09 /* Service ID of the rba_IoDiagHbr_ReqSwtOffModeDiag API */
# define RBA_IODIAGHBR_SERVICE_ID_SWTOFFMODEDIAGREQD   0x0A /* Service ID of the rba_IoDiagHbr_SwtOffModeDiagReqd API */

# define RBA_IODIAGHBR_SERVICE_ID_EXEELECDIAG          0x0B /* Service ID of the rba_IoDiagHbr_ExeElecDiag API */
# define RBA_IODIAGHBR_SERVICE_ID_SETSWTOFFDIAG        0x0C /* Service ID of the rba_IoDiagHbr_SetSwtOffDiag API */
# define RBA_IODIAGHBR_SERVICE_ID_SETDIAGDISBL         0x0D /* Service ID of the rba_IoDiagHbr_SetDiagDisbl API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGHBR_E_PARAM_CONFIG                  0x01 /* Parameter error: invalid pointer to configuration data */
# define RBA_IODIAGHBR_E_PARAM_INVLDSIGIDX             0x02 /* Parameter error: invalid signal index */
# define RBA_IODIAGHBR_E_PARAM_NO_DIAG_SIGNAL          0x03 /* Parameter error: no diagnosis requested for the signal */
# define RBA_IODIAGHBR_E_PARAM_NOINIT                  0x04 /* no valid post build configset selected */
# define RBA_IODIAGHBR_E_PARAM_INVLDDIAGMODE           0x05 /* Parameter error: invalid diagnosis mode */
# define RBA_IODIAGHBR_E_PARAM_NULLPOINTER             0x06 /* Parameter error: pointer is NULL */
# define RBA_IODIAGHBR_E_PARAM_INVLDCTRLMODE           0x07 /* Parameter error: invalid control mode */
# define RBA_IODIAGHBR_E_PARAM_OUTOFRANGE              0x08 /* Parameter error: out of range */
# define RBA_IODIAGHBR_E_SEQ_REINIT                    0x21 /* Sequence error: init API invoked more than once */
# define RBA_IODIAGHBR_E_ERR_DEVICEDRIVER              0x31 /* Errors from device driver */
# define RBA_IODIAGHBR_E_ERR_DIAGDISBLD                0x32 /* Logic error: SetSwtOffDiag API called when integrated
                                                                            diagnosis is disabled */

#if ( RBA_IODIAGHBR_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

/* macro used in the module to report to the development error tracer */
# define RBA_IODIAGHBR_DET_REPORTERROR(rba_IoDiagHbr_ApiId, rba_IoDiagHbr_ErrorId)         \
                (void) Det_ReportError( (uint16) (RBA_IODIAGHBR_MODULE_ID), (uint8) (RBA_IODIAGHBR_INSTANCE_ID),       \
                                (uint8) (rba_IoDiagHbr_ApiId), (uint8) (rba_IoDiagHbr_ErrorId) );
#else
# define     RBA_IODIAGHBR_DET_REPORTERROR(rba_IoDiagHbr_ApiId, rba_IoDiagHbr_ErrorId)
#endif


#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


#endif /* END RBA_IODIAGHBR_DET_H */


