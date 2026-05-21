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
 *
 *
 *
 *************************************************************************
 </RBHead>*/

#ifndef _DELIB_H                                    /* protect multiple includes              */
#define _DELIB_H                                    /* obsolete when consolidation is ready   */


//#include "delib_glbdefac_dat.h"

/**************************************************************************************************/
/**************************************  Actr_stExtDem  *************************************/
/**********  Bit position for the status of External demand ***************/
/**************************************************************************************************/
/* <TABLE> */
#define ACTR_STEXTDEM_ZERO_BP              0   /* 0 e_:External demand to switch to new Governor thresholds:_e d_::_d */
#define ACTR_STEXTDEM_CLNVRFY_BP            1   /* 1 e_:External demand to trigger Clean and Verify:_e d_:Externe Anforderung zum Triggern von Clean and Verify:_d */
#define ACTR_STEXTDEM__EMPTY_2             2   /* 2 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_3             3   /* 3 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_4             4   /* 4 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_5             5   /* 5 e_::_e d_::_d                                    */
#define ACTR_STEXTDEM__EMPTY_6             6   /* 6 e_::_e d_::_d */
#define ACTR_STEXTDEM__EMPTY_7             7   /* 7 e_::_e d_::_d */

/* </TABLE> */
/**************************************************************************************************/

/***************************************************************************************************************/
/******************************************** ACTR_stOBD ******************************************************/
/***********************Implemented for OBD Processes *********************************************************/
/***************************************************************************************************************/
#define DELIB_RHUACTV_BP              0   /* 0 d_:DELIB-Ventil-RHU aktiv:_d e_:DELIB RHU Active:_e   */
#define OBD_EMPTY_1                    1   /* 1 d_::_d e_::_e   */
#define OBD_EMPTY_2                    2   /* 2 d_::_d e_::_e   */
#define OBD_EMPTY_3                    3   /* 3 d_::_d e_::_e   */
#define OBD_EMPTY_4                    4   /* 4 d_::_d e_::_e   */
#define OBD_EMPTY_5                    5   /* 5 d_::_d e_::_e   */
#define OBD_EMPTY_6                    6   /* 6 d_::_d e_::_e   */
#define OBD_EMPTY_7                    7   /* 7 d_::_d e_::_e   */


/***************************************************************************************************************/



//#if (DELIB_ELECACTRAVL_SY == 1)
//#include "delib_elecactr_auto.h"
//#include "delib_glbdefac_pub.h"
//#endif

#endif                                              /* _DELIB_H                           */
