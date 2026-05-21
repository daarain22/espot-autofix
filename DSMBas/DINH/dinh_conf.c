/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 *************************************************************************
 </RBHead>*/

/**
 ***************************************************************************************************
 * \moduledescription
 *             DSM - Inhibit Handler
 *                    compilation of generated data for inhbit handling (generated date contained
 *                    in dsminh_auto.h)
 *
 * \scope      INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"           /* Project definitions                                            */
#include "dinh_inf.h"


/*****************
 Variable definitions (not direct visible for users of dsm, only via the documented methods)
 ********************/

/* Fid Status array with one 16 bit value per FId */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DINH_stFId[DSM_NUM_INH_MAX];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

/* Array containing one bit per FId indicating if the current run of the monitoring
   found an active inhibit source for the FId */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DINH_InhMonScan[(DSM_NUM_INH_MAX / 16u) + 1u];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

/* Array indicating one bit per FId/DSQ if a service$07 relevant fault is associated with it */
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DINH_FIdSrv7Vis[(DSM_NUM_INH_MAX / 16u) + 1u];
uint16 DINH_DSQSrv7Vis[((DSQ_NUM_MAX - DSM_NUM_DFC_MAX) / 16u) + 1u];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

 /* Array with number of inhibit source  => will be replaced later by measurement points */
#if DSM_CONF_SUP_DINH_XWHY == 1
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
uint16 DINH_xWhy[DSM_NUM_INH_MAX];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END
#endif

/* indicating the (first) completed calculation of mode7 visibility */
__PRAGMA_USE__dsm__50ms_1s__RAM__x1__START
bool DINH_stMod7VisyCmpl;
__PRAGMA_USE__dsm__50ms_1s__RAM__x1__END

__PRAGMA_USE__dsm__1_5ms__RAM__x32__START
/**
 Pointer to inhibit matrix FId part
 */
const uint16 * DINH_adFId ;

/**
 Pointer to inhibit matrix limit part
 */
const uint8 * DINH_adLim ;
__PRAGMA_USE__dsm__1_5ms__RAM__x32__END

/**
 ***************************************************************************************************
 * This function call sets the pointers to the calibration parameters
 *
 * Because the library can not access directly the damos paramters, this function sets
 * pointers to the damos paramter value blocks. This pointers can be used within the library part
 * furthermore this function can be called from within the library
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DINH_SetCalPt(void)
{
    /* for DAMOS a structure is generated which must be casted into a uint16 pointer type this
       will generate a MISRA warning */
    /* MISRA RULE 11.3 VIOLATION: Calibration parameters can be only structure to have each
                                parameter with a separate name. For processing an array is
                                necessary. For this reason this cast is necessary */
    DINH_adFId = (const uint16 *) &DINH_FId;
    /* MISRA RULE 11.3 VIOLATION: Calibration parameters can be only structure to have each
                                parameter with a separate name. For processing an array is
                                necessary. For this reason this cast is necessary */
    DINH_adLim = (const uint8 *) &DINH_Lim;
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
