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

#ifndef _EPM_PUB_H                                      /* protect multiple includes              */
#define _EPM_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 * public header-file of STC EPM
 *
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * defines
 ***************************************************************************************************
 */
//this define has to be removed as soon as GS CDrv stop using it. Also remove CRS_TOOTHAVRG_SY
//from epm_ini_pavast.xml
 #define EPMHCRS_SWTTIINCPERAVRG (CRS_TOOTHAVRG_SY)


/**
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
// epmhwe specific configuration definitions
#include "epm_pragma.h"
#include "epm_ini_dat.h"
#include "memlay.h"


// public interfaces

#include "epm_ini_pub.h"
#include "epm_opmode_pub.h"
#include "epm_spd_pub.h"
#include "epm_spdgrd_pub.h"
#include "epmhwe_pub.h"                             // hwe
#include "epmcas_pub.h"                             // camshaft
#include "epmcrs_pub.h"                             // crankshaft
#include "epmrrs_pub.h"                             // Reverse Rotation detection
#include "epmseq_pub.h"                             // sequence-manager
#include "epmsrv_lib_inl.h"                         // service-lib inline
#include "epmsrv_pub.h"                             // service-lib
#include "epmsyn_pub.h"                             // synchronisizer
#include "epmbcr_pub.h"                             // backup crankshaft
#include "epm_he_pub.h"
#include "epmtdc_pub.h"
#include "engspd_pub.h"
#include "epmerr_trace_pub.h"
#include "epmhwe_pbvar_auto_pub.h"
#include "epmcust_pub.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Messages
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
#endif
