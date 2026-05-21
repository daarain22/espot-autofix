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

#ifndef _HESRV_MSID_INF_H
#define _HESRV_MSID_INF_H


/**
 ***************************************************************************************************
 * \moduledescription
 * This module provides the Master/Slave identification used to find out the kind of ECU.
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Public Includes
 ***************************************************************************************************
 */
#include "hesrv.h"

#if ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )

#include "srvb.h"
#include "memlay.h"
#include "cpu.h"
#include "port.h"
#include "adc.h"
#include "dsm.h"

#if ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))
#include "eep.h"
#endif /*end of ((HESRV_MSTSLAVEINFOEEPUPD_SC == 1) && (HESRV_MSTSLAVECAL_SC == 1))*/

/*
 ***************************************************************************************************
 * Protected Includes (package wide includes)
 ***************************************************************************************************
 */

#include "hesrv_msid_dat.h"
#include "hesrv_msg.h"

/***************************************************************************************************************/
/********************************************** HESrv_swtMSidConf_C ********************************************/
/***********************************Bit positions for HESrv_MSid bit settings **********************************/
/***************************************************************************************************************/
#define HESRV_MSID_PLAUS_BRKR        0    /* 0  BRKR plausibility check enable*/
#define HESRV_MSID_PLAUS_APP1  1    /* 1  APP1 plausibility check enable*/
#define HESRV_MSID_PLAUS_APP2  2    /* 2  APP2 plausibility check enable*/
#define HESRV_MSID_PIN_RECONFIG_OFF  3    /* 3  The re-configuration of MS pin is turned off is set to one.*/

#define HESRV_MSID_PLAUS_BRK         4    /* 0  BRK plausibility check enable*/

/***************************************************************************************************************/

#if ( (HESRV_MSIDADP_SC == 1) && (HESRV_MSIDPLAUSCHECK_SC == 1) )
/* definitions for WFS access */
#define MSGSGID_M  0x11
#define MSGSGID_S1 0x22
#define MSGSGID_S2 0x33
#define MSGSGID_S3 0x44
#endif /*end ( (HESRV_MSIDADP_SC == 1) && (HESRV_MSIDPLAUSCHECK_SC == 1) )*/

/* Legacy Interface from EcuM configuration Code for Master/Slave Recognition */
 #if (HESRV_DEFNGETECUTYPE_SC == 1)
	#include "EcuM_Callout.h"
 #endif /* end of (HESRV_DEFNGETECUTYPE_SC ==1) */
#endif /*end of ( (HESRV_HETYP_SY != HESRV_VCU) && (HESRV_HETYP_SY != HESRV_HCU) )*/

/* _HESRV_MSID_INF_H                                                                              */
#endif