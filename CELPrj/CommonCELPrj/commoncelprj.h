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
 * $Function__:$Domain____:SDOM$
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




#ifndef _COMMONCELPRJ_H
#define _COMMONCELPRJ_H

/**
 ***************************************************************************************************
 * \moduledescription
 *           Common header file for CELPrj package.
 *
 * \scope    INTERN
 ***************************************************************************************************
 */

/*--------------------------------------------------------------------------------------------------
 * Defines
 *--------------------------------------------------------------------------------------------------
 */

/*--------------------------------------------------------------------------------------------------
 * Includes
 *--------------------------------------------------------------------------------------------------
 */

/* Standard types */
#include "std_type.h"

//#include "esc.h"  /*removed for MDG1 S1 Demonstrator project */

/* Compiler specifics */
/* Compiler header include has been "removed" for MDG1 S1 Demonstrator project */

/* CPU type & specifics */
/* machine header include has been "removed" for MDG1 S1 Demonstrator project */

#ifndef _LIBRARYABILITY_H

#include "medc_models_ds_gs_celprj_dat.h"
#include "medc_models_ds_celprj_dat.h"
#include "medc_models_custom_celprj_dat.h"

#include "medc_fixconst_core_celprj_dat.h"
#include "medc_fixconst_ds_gs_celprj_dat.h"
#include "medc_fixconst_ds_celprj_dat.h"
#include "medc_fixconst_custom_celprj_dat.h"


#include "common_project.h"
#endif /* _LIBRARYABILITY_H */

//#include "cpu.h" /*removed for MDG1 S1 Demonstrator project */

#include "rbptcel_locking.h"

#endif /* _COMMONCELPRJ_H */
