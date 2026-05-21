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
 
 
 
 
#ifndef _APP_PREFILL_INF_H
#define _APP_PREFILL_INF_H
/*
***************************************************************************************************
* Public Includes
***************************************************************************************************
*/


#include "dsm.h"               /* include of diagnostics */
#include "byp.h"               /* include of bypass */
#include "srvb.h"              /* include of libraries */
#include "srvx.h"
#include "srv_ascetservices.h"
#include "dsm_ascetservices.h"
#include "esc.h"

#if ((APP_SIGREADINGSRC_SC == 0) || (APP_SIGREADINGSRC_SC == 2))
   #include "adc.h"               /* include of ADC */
#endif

#if ((APP_SIGREADINGSRC_SC == 1) || (APP_SIGREADINGSRC_SC == 2))
    #include "PCSI.H"			/* include of SENT */
#endif

#include "app.h"               /* include own header */

/*
***************************************************************************************************
* Protected Includes (package wide includes)
***************************************************************************************************
*/

#include "app_prefill_dat.h"   /* include of DAMOS-header Virtual Device */
/* because of APP_rLinAPP_CUR */
#include "app_vd_dat.h"        /* include of DAMOS-header Virtual Device */

#include "app_msg.h"           /* include of mcop-header */
/*
***************************************************************************************************
* Inline Functions
***************************************************************************************************
*/


/*
***************************************************************************************************
* Library functions with inline/no-inline implementation
***************************************************************************************************
*/

#endif /*  _APP_PREFILL_INF_H  */
