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
 *          Interface header file for DSMAUX
 * \scope   API
 *********************************************************************
 */

#ifndef _DSMAUX_INF_H
#define _DSMAUX_INF_H


/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "eep.h"            /* non volatile RAM support                                           */
#include "dsm.h"
#include "syc.h"
#include "os.h"             /* ActivateTask, OS_DSM_4hDCY_PostDrv_Task, OS_DSM_4hDCY_Ini_Task     */

/*
 ***************************************************************************************************
 * Protected Includes
 ***************************************************************************************************
 */
#include "dsm_confprot.h"
#include "dsmaux_prot.h"
#include "dsmaux_priv.h"
#include "dfc_prot.h"
#include "dfes_prot.h"
#include "dinh_prot.h"
#include "dfes_prot.h"
#include "dsmdur_prot.h"
#include "dsmrdy_prot.h"
#include "diumpr_prot.h"
#include "ddrc_prot.h"
#include "dem.h"
#include "dsched_prot.h"

#ifndef _LIBRARYABILITY_H
#include "dsmaux_dat.h"     /* data specification       */
#include "dsmaux_msg.h"     /* include  of MCOP-header  */
#include "dsmaux_auto_confprot.h"  /* DSMAUX response on event call back function definitions     */
#include "dsmaux_auto_confpriv.h"  /* DSMAUX number of triggers nedded for initialization         */
#include "ddrc_auto_prot.h"
#include "dsmconf_auto_confprot.h"  /* include the configuration header */
#include "dfes_auto_pub.h"          /* publish freeze frame size for TCSORT (copy freeze frame to single cyl. entry) */
#endif


#endif
