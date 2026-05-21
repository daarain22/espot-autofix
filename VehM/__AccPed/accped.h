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

#ifndef _ACCPED_H
#define _ACCPED_H

/*
 ***************************************************************************************************
 * moduledescription
 *
 ***************************************************************************************************
 */

#include "accped_docoordout_pub.h"


#if(EVTYP_SY == 0)
#include "accped_drvdemdes_pub.h"
#if(VMD_LEADPTHCALCENA_SY == 1)
#include "accped_drvdemlead_pub.h"
#endif /* (VMD_LEADPTHCALCENA_SY == 1) */
#endif /* (EVTYP_SY == 0) */

#if((DOGOVENA_SY == 1) && (COVMD_INHOUSE_SC==0))
#include "accped_dogov_pub.h"
#endif /* (DOGOVENA_SY == 1 && COVMD_INHOUSE_SC==0) */

#endif /* _ACCPED_H */
