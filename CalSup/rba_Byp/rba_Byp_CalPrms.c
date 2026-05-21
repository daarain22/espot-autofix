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

#include "rba_Byp_rba_Byp.h"
#include "rba_Byp_Prv.h"



#if (RBA_BYP_ENABLE != 0)


/*************************/
/* Measurements for A2L  */
/*************************/
#define  RBA_BYP_START_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"

#if ( (RBA_BYP_INT_ENABLE!=0) || (RBA_BYP_XCP_ENABLE!=0) || ((RBA_BYP_ETK_ENABLE!=0)&&(RBA_BYPETK_DISTAB_VERSION!=17)) )
/* Must be defined additional to BSWMD */
uint8 rba_Byp_stEcuGlobal;
#endif

#define  RBA_BYP_STOP_SEC_VAR_CLEARED_8
#include "rba_Byp_MemMap.h"


/****************/
/* NoSerap-DATA */
/****************/


/***************/
/* DSERAP-DATA */
/****************/



/* RBA_BYP_ENABLE */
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
