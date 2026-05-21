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

#ifndef _MFPS_CONCY_H
#define _MFPS_CONCY_H

#include <cdrv_memlay.h>

#if (ECU_GENR_SY < 6)   /* MX17 or VMx17 or EDC17 */
#include "fsc.h"
#include "mfdd_conf.h"
/* Pretime, quantization 1us only needed for Mx17,  */
/* in MDG1 it is renamed to MFH_TI_PRERUN           */
#define MFPS_TI_PRERUN MFDDCONF_PRETIM
#endif  /* (ECU_GENR_SY < 6) */


/* Prototypes */
CODE_SLOW( void mfps_concy_Proc_100ms(void) );

CODE_NORM(void MfVPs_sendSyncParameter(uint8 channel));
CODE_NORM(void MfVPs_sendNormParameter(uint8 channel));

#endif
/*_MFPS_CONCY_H*/
