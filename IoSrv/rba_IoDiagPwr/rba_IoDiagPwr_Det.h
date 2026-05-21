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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/
#ifndef RBA_IODIAGPWR_DET_H
#define RBA_IODIAGPWR_DET_H


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if (RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
/* Service IDs */
# define RBA_IODIAGPWR_SERVICE_ID_GET_VERSION_INFO 0x01 /* Service ID rba_IoDiagPwr_GetVersionInfo API */
# define RBA_IODIAGPWR_SERVICE_ID_INIT             0x02 /* Service ID rba_IoDiagPwr_Init API */
# define RBA_IODIAGPWR_SERVICE_ID_GDI_DF_MRLY      0x03 /* Service ID rba_IoDiagPwr_GetDiagInfo_DummyFuncMrly API */
# define RBA_IODIAGPWR_SERVICE_ID_TI_DF_MRLY       0x04 /* Service ID rba_IoDiagPwr_TstImp_DummyFuncMrly API */
# define RBA_IODIAGPWR_SERVICE_ID_GDI_DF_VLTSPLY   0x05 /* Service ID rba_IoDiagPwr_GetDiagInfo_DummyFuncVltSply API */
# define RBA_IODIAGPWR_SERVICE_ID_TI_DF_VLTSPLY    0x06 /* Service ID rba_IoDiagPwr_TstImp_DummyFuncVltSply API */
# define RBA_IODIAGPWR_SERVICE_ID_EXEELECDIAG      0x07 /* Service ID rba_IoDiagPwr_ExeElecDiag API */
# define RBA_IODIAGPWR_SERVICE_ID_EXETSTPLS        0x08 /* Service ID rba_IoDiagPwr_ExeTstPls API */
# define RBA_IODIAGPWR_SERVICE_ID_DIAGMRLYPROC     0x09 /* Service ID rba_IoDiagPwr_DiagMrlyProc API */
# define RBA_IODIAGPWR_SERVICE_ID_DIAGVLTSPLYPROC  0x0A /* Service ID rba_IoDiagPwr_DiagVltSplyProc API */

/* Error codes for Development Error Tracer */
# define RBA_IODIAGPWR_E_PARAM_CONFIG              0x01 /* Parameter error: invalid pointer to configuration data */
# define RBA_IODIAGPWR_E_PARAM_INVLD_SIGIDX        0x02 /* Parameter error: invalid signal index */
# define RBA_IODIAGPWR_E_PARAM_NO_DIAG_SIGNAL      0x03 /* Parameter error: no diagnosis requested for this signal */
# define RBA_IODIAGPWR_E_PARAM_INVLD_SIGTYPE       0x04 /* Parameter error: invalid signal type */
# define RBA_IODIAGPWR_E_PARAM_NULL_PTR            0x05 /* Parameter error: null pointer */
# define RBA_IODIAGPWR_E_PARAM_OUT_OF_RANGE        0x06 /* Parameter error: out of range */
# define RBA_IODIAGPWR_E_SEQ_REINIT                0x21 /* Sequence error: init API invoked more than once */
# define RBA_IODIAGPWR_E_TSTPLS_TIMEOUT            0x31 /* Test pulse error: Tst pls not finished after 10 rasters */


#if ( RBA_IODIAGPWR_DEV_ERROR_DETECT == STD_ON )
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || \
    (DET_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || \
    (DET_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


/* macro used in the module to report to the development error tracer */
# define RBA_IODIAGPWR_DET_REPORTERROR(rba_IoDiagPwr_ApiId, rba_IoDiagPwr_ErrorId) \
            (void)Det_ReportError( (uint16) (RBA_IODIAGPWR_MODULE_ID), (uint8) (RBA_IODIAGPWR_INSTANCE_ID), \
                                   (uint8) (rba_IoDiagPwr_ApiId), (uint8) (rba_IoDiagPwr_ErrorId) );
#else
# define RBA_IODIAGPWR_DET_REPORTERROR(rba_IoDiagPwr_ApiId, rba_IoDiagPwr_ErrorId )
#endif

#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */

#endif /* END RBA_IODIAGPWR_DET_H */
/*
*! @}
*/
