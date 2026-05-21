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
 *          Interface header file for ATS
 *
 * \scope   API
 *********************************************************************
 */

#ifndef _ATS_INF_H
#define _ATS_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

#include "srvb.h"
#include "ats.h"




/* Brake,acceleration and engine speed not less than zero monitoring is enabled */
#if (ATS_BRK_APP_SC== 1)  
#include "brk.h"
#endif

#include "t15.h"
#include "atsextd_friends.h"

 

#ifndef  _LIBRARYABILITY_H
#include "ats_std_dat.h"      /*  includes of DAMOS-header        */
#include "ats_msg.h"          /*  include  of MCOP-header         */
#endif

#endif /* _ATS_INF_H */
