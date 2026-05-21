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

#ifndef _COENG_H
#define _COENG_H

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

#include "common.h"
 
 
#ifndef _COENG_GLBDEF_DAT_H
#include "coeng_glbdef_dat.h"                   /* for CoEng states */
#endif

#ifndef _COENG_STADPR_PUB_H
#include "coeng_stadpr_pub.h"
#endif
 
#ifndef _COENG_STENG_PUB_H
#include "coeng_steng_pub.h"
#endif


#ifdef STSP_SY 
#if (STSP_SY > 0) 
	#ifndef _COENG_STRTENBL_PUB_H
	#include "coeng_strtenbl_pub.h"
	#endif
#endif
#endif

#ifdef HEVTYP_SY 
#if (HEVTYP_SY > 0) 
	#ifndef _COENG_WPDMDHYB_PUB_H
	#include "coeng_wpdmdhyb_pub.h"
	#endif
#endif
#endif

#ifdef CMBTYP_SY 
#if (CMBTYP_SY==0)
	#ifndef _COEOM_H
	#include "coeom.h"                          /* CoEom States */
	#endif
#endif
#endif
	
#ifdef CMBTYP_SY 
#if (CMBTYP_SY==0)
	#ifndef _ENGDA_STNTE_PUB_H
	#include "engda_stnte_pub.h"
	#endif
#endif
#endif


#ifdef COENG_SWTVEHTYP_SC
#if (COENG_SWTVEHTYP_SC == 5)
	#ifndef _COENG_TRANSMODE_PUB_H
	#include "coeng_transmode_pub.h"
	#endif
#endif
#endif

#endif /* #ifndef _COENG_H */
/*{top_menu...}*/
