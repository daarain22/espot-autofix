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

#ifndef RBA_IODIAGHLFBR_DET_H
#define RBA_IODIAGHLFBR_DET_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagHlfBr.h"


#if (RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
# define RBA_IODIAGHLFBR_SERVICE_ID_GET_VERSION_INFO     0x01 /* Service ID of rba_IoDiagHlfBr_GetVersionInfo API */
# define RBA_IODIAGHLFBR_SERVICE_ID_INIT                 0x02 /* Service ID of rba_IoDiagHlfBr_Init API */

# define RBA_IODIAGHLFBR_SERVICE_ID_GDI_DF               0x03 /* Service ID of
                                                                    rba_IoDiagHlfBr_GetDiagInfo_DummyFunc API */
# define RBA_IODIAGHLFBR_SERVICE_ID_REQTP_DF             0x04 /* Service ID of the
                                                                    rba_IoDiagHlfBr_ReqTstPls_DummyFunc API */
# define RBA_IODIAGHLFBR_SERVICE_ID_REQSWOFF_DF          0x05 /* Service ID of
                                                                    rba_IoDiagHlfBr_ReqSwtOffMode_Diag_DummyFunc API */
# define RBA_IODIAGHLFBR_SERVICE_ID_STSWOFFMODE_DF       0x06 /* Service ID of
                                                                    rba_IoDiagHlfBr_SwtOffModeDiag_DummyFunc API */

# define RBA_IODIAGHLFBR_SERVICE_ID_GETDIAGINFO          0x07 /* Service ID of rba_IoDiagHlfBr_GetDiagInfo API */
# define RBA_IODIAGHLFBR_SERVICE_ID_REQTSTPLS            0x08 /* Service ID of rba_IoDiagHlfBr_ReqTstPls API */
# define RBA_IODIAGHLFBR_SERVICE_ID_REQSWTOFFMODEDIAG    0x09 /* Service ID of
                                                                   rba_IoDiagHlfBr_ReqSwtOffModeDiag API */
# define RBA_IODIAGHLFBR_SERVICE_ID_SWTOFFMODEDIAGREQD   0x0A /* Service ID of
                                                                    rba_IoDiagHlfBr_SwtOffModeDiagReqd API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGHLFBR_E_PARAM_CONFIG                  0x01 /* Parameter error: invalid pointer to ID of dataset */
# define RBA_IODIAGHLFBR_E_PARAM_INVLDSIGIDX             0x02 /* Parameter error: invalid signal index */
# define RBA_IODIAGHLFBR_E_PARAM_NO_DIAG                 0x03 /* Parameter error: no diagnosis requested */
# define RBA_IODIAGHLFBR_E_PARAM_NOINIT                  0x04 /* Parameter error: invalid postbuild dataset selected */
# define RBA_IODIAGHLFBR_E_PARAM_INVLDDIAGMODE           0x05 /* Parameter error: invalid diagnosis mode */
# define RBA_IODIAGHLFBR_E_PARAM_NULLPOINTER             0x06 /* Parameter error: pointer is NULL */
# define RBA_IODIAGHLFBR_E_PARAM_OUTOFRANGE              0x07 /* Parameter error: out of range */
# define RBA_IODIAGHLFBR_E_SEQ_REINIT                    0x21 /* Sequence error: init API invoked more than once */

#if ( RBA_IODIAGHLFBR_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

/* macro used in the module to report to the development error tracer */
# define RBA_IODIAGHLFBR_DET_REPORTERROR(rba_IoDiagHlfBr_ApiId, rba_IoDiagHlfBr_ErrorId)         \
                (void) Det_ReportError( (uint16) (RBA_IODIAGHLFBR_MODULE_ID), (uint8) (RBA_IODIAGHLFBR_INSTANCE_ID),\
                                (uint8) (rba_IoDiagHlfBr_ApiId), (uint8) (rba_IoDiagHlfBr_ErrorId) );
#else
# define     RBA_IODIAGHLFBR_DET_REPORTERROR(rba_IoDiagHlfBr_ApiId, rba_IoDiagHlfBr_ErrorId)
#endif


#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */


#endif /* END RBA_IODIAGHLFBR_DET_H */


