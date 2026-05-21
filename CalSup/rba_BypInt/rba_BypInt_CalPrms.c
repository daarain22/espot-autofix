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

#include "rba_Byp_rba_BypInt.h"
#include "rba_BypInt_Prv.h"

#if (RBA_BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif


#if (RBA_BYP_INT_ENABLE != 0)


/*************************/
/* Measurements for A2L  */
/*************************/


/****************/
/* NoSerap-DATA */
/****************/


/* 16-bit */
#define  RBA_BYP_START_SEC_CALIB_16
#include "rba_Byp_MemMap.h"

const volatile uint16 rba_BypInt_Hook_KWB[RBA_BYPINT_NUMFUNC];

#define  RBA_BYP_STOP_SEC_CALIB_16
#include "rba_Byp_MemMap.h"

/* 32-bit */
#define  RBA_BYP_START_SEC_CALIB_32
#include "rba_Byp_MemMap.h"

/* Function-Pointer on uint32-function */
void (*const rba_BypInt_adFunc_KWB[RBA_BYPINT_NUMFUNC]) (uint8 Value_u8);


#define  RBA_BYP_STOP_SEC_CALIB_32
#include "rba_Byp_MemMap.h"





/***************/
/* DSERAP-DATA */
/****************/






/* (RBA_BYP_INT_ENABLE != 0) */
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
