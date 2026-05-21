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
 * $FDEF______:$
 *
 *************************************************************************
 * List of changes
 * $History$
 ***************************************************************************************************
</RBHead>*/

#ifndef _DELIB_GLBSRVSNSRSELN_H                                    /* protect multiple includes              */
#define _DELIB_GLBSRVSNSRSELN_H                                    /* obsolete when consolidation is ready   */

/***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "delib_stdactr_auto.h"
#include "delib_elecactr_auto.h"
#include "delib_stdsens_auto.h"

#include "delib_msg.h"

#include "delib_glbsrvsnsrseln_auto_dat.h"
#include "delib_glbsrvsnsrseln_dat.h"

typedef struct
{
    sint16 phyval;
	#if(COL_FLOAT_FEAT==1)
	real32 phyval_f;
	#endif
    uint8  stvld;
}DELib_Snsr_Info;

void DELib_Snsr_Read(uint16 idxSnsr, DELib_Snsr_Info *temp);		//interface function prototype


#endif                                                  // _DELIB_GLBSRVSNSRSELN_H              
