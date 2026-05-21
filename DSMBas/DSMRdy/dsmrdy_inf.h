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


/*
 *********************************************************************
 * \moduldescription
 *          Interface header file for DSMRDY
 * \scope   API
 *********************************************************************
 */

#ifndef _DSMRDY_INF_H
#define _DSMRDY_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "srvb.h"
#include "memlay.h"
#include "signals.h"

#include "dsm.h"              /* Interface Type definitions, equates and prototypes               */

#ifndef _LIBRARYABILITY_H
#include "eep.h"
#endif


/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

/* necessary to get _SY conditions for control/disable bit positions in dfc_confprot.h
libraryability is not longer supported for a library conform implementation
every access to configurable data must be via linkable objects  */
#ifndef _LIBRARYABILITY_H
#include "dfc_dat.h"
#include "dfc_confprot.h"  /* mask and access macros to configurable control,disable mask        */
#endif

#include "dfc_prot.h"         /* Status array prototype                                           */
#include "dfes_prot.h"        /* Mask and access macros for the status words from the lib         */
#include "dfes_dia_prot.h"
#include "dsmrdy_prot.h"
#include "dsmrdy_pub.h"
#include "dsm_confprot.h"
#include "dinh_prot.h"
#include "dsmaux_prot.h"      /* visibility of  end of start  flag  DSMAUX_stStrtEnd              */
#include "dfp_prot.h"         /* visibility of DFP -> DFC mapping DSM_DfpToDFC[]                  */


#ifndef _LIBRARYABILITY_H
#include "dsmrdy_dat.h"
#endif


#ifndef _LIBRARYABILITY_H
#if (DSM_DISBLGRPSIZE_SY > 0)
#include "dsmappl_disblgrp_prot.h"
#endif
#include "dfes_dat.h"
#include "dfes_inl.h"
#include "dfc_inl.h"
#endif

#endif
