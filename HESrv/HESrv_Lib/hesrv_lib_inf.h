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

#ifndef _HESRV_LIB_INF_H
#define _HESRV_LIB_INF_H


/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides library functions needed for high-end projects.
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */

/*Function is only needed if control unit is not VCU or HCU*/
 #if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

#include "srvb.h"
#include "epm.h"

#if(ECU_GENR_SY == 6)
	extern void rba_Distab_Seg1_Proc(void);
#else
	extern void Distab_Seg1_Proc(void);
#endif

#include "hesrv.h"

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */
#include "hesrv_lib_dat.h"

#include "hesrv_msg.h"

#if((CMBTYP_SY==CMBTYP_DS)&&(GSSYS_TYPEEXHFLW_SY==HESRV_TWFLW))
  #include "asmod_adapt_dat.h"
  #include "pflt_adapt_dat.h"
#endif

 #endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/
/* _HESRV_LIB_INF_H                                                                               */
#endif
