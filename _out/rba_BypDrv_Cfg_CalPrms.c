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
</RBHead>*/

/*!
 * \rba_comp rba_Byp
 *  @{
 */

#include "rba_Byp.h"

#include "rba_Byp_rba_BypDrv.h"
#include "rba_BypDrv_Prv.h"

#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


#if (RBA_BYP_ENABLE != 0)


/*************************/
/* Measurements for A2L  */
/*************************/
#define RBA_BYP_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"



#define RBA_BYP_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_Byp_MemMap.h"

/****************/
/* NoSerap-DATA */
/****************/

#define  RBA_BYP_START_SEC_CALIB_UNSPECIFIED
#include "rba_Byp_MemMap.h"



#define  RBA_BYP_STOP_SEC_CALIB_UNSPECIFIED
#include "rba_Byp_MemMap.h"

#define  RBA_BYP_START_SEC_CALIB_8
#include "rba_Byp_MemMap.h"



#define  RBA_BYP_STOP_SEC_CALIB_8
#include "rba_Byp_MemMap.h"

/***************/
/* DSERAP-DATA */
/****************/



/* RBA_BYP_ETK_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
