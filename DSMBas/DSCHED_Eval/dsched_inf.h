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
 * $Filename$ 
 * 
 * $Author$ 
 * 
 * $Function__:$ 
 * 
 ************************************************************************* 
 * $Domain____:$ 
 * $User$ 
 * $Date______:$ 
 * $Class_____:$ 
 * $Name$ 
 * $Variant___:$ 
 * $Revision$ 
 * $Typ$ 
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
 *          Interface header file for DSCHED
 * \scope   API
 *********************************************************************
 */

#ifndef _DSCHED_INF_H
#define _DSCHED_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "common.h"  /* for some projects the system constant COENG_EOMALTI_SC is needed in coeng.h */
#include "coeng.h"   /* for constants COEOM_OPMODE_MSK and COEOM_STAGE_MSK                          */
#include "srvb.h"    /* include service lib, because the dsm headers use its macros                 */
#include "memlay.h"
#include "dsm.h"     /* Interface Type definitions, equates and prototypes                          */



/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */

#include "dsm_confprot.h"
#include "dfc_prot.h"      /* Status array prototype                                              */
#include "dinh_prot.h"     /* prototype to clear mode 7 visibility in FIds                        */
#include "dsmaux_prot.h"   /* access to cache-d started condition (prior DSM_GetStStrtEnd())      */


#ifndef _LIBRARYABILITY_H
#include "dsched_eval_dat.h"
#include "dsched_prot.h"   
#include "dsched_auto_confpriv.h"
#include "dsched_inl.h"

#if (HESRV_HETYP_SY == HESRV_MASTERSLAVE)
#include "dsched_msg.h"
#endif /* 2SG case  */

#endif

#endif

