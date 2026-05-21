/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\BswM$
 * $Class_____:H$
 * $Name______:BswM_Types$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef BSWM_TYPES_H
#define BSWM_TYPES_H

/******************************************************************************/

/* INCLUDE FILES */
#include "BswM.h"

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != BSWM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != BSWM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/******************************************************************************/

/* DEFINITION OF GLOBAL MACROS */


/******************************************************************************/

/* DEFINITION OF GLOBAL TYPES */

/* Structure containing all post-build configurable parameters of the BswM    */
/* (Currently the BswM does not have any post-build configurable parameters.) */
typedef struct
{
   uint8 dummy;
} BswM_ConfigType;




/******************************************************************************/

/* DECLARATION OF GLOBAL VARIABLES */

/******************************************************************************/

/* DECLARATION OF GLOBAL CONSTANTS */

/******************************************************************************/

/* DECLARATION OF GLOBAL FUNCTIONS */

/******************************************************************************/


#endif /* BSWM_TYPES_H */

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.8.0.0; 0     28.04.2015 CRD5KOR
 *   CSCRM00781248--Todo points for AR40.8.0.0_PRE
 * 
 * AR40.6.0.0; 1     21.04.2015 SIH6KOR
 *   CSCRM00823156 : BswM_UserType and BswM_ModeType for BswMSwcGenericRequest
 * 
 * AR40.6.0.0; 0     28.03.2014 GJR1KOR
 *   renamed version to AR40.6.0.0
 * 
 * GITTRANS; 5     01.10.2012 AJR1KOR
 *   Reviewed and review comments implemented.
 * 
 * GITTRANS; 4     13.09.2012 AJR1KOR
 *   CSCRM00439390
 * 
 * GITTRANS; 3     24.07.2012 CMS2SI
 *   BASD_TRANSFER_2012_07
 * 
 * GITTRANS; 2     28.06.2012 AJR1KOR
 *   BASD_TRANSFER_2012_06
 * 
 * GITTRANS; 1     19.06.2012 AJR1KOR
 *   Updated form git : 20120619
 *   SHA1 ID:12bf9995072a3667a6f07d99bcad9fa4b73003f7
 * 
 * GITTRANS; 0     16.05.2012 CMS2SI
 *   BASD_TRANSFER_2012_05
 * 
 * AR40.0.2.0; 0     04.04.2012 CMS2SI
 *   Renamed P_AR40.0.1.0 to AR40.0.2.0.
 * 
 * $
 **********************************************************************************************************************

 **********************************************************************************************************************
 * End of header file: $Name______:BswM_Types$
 **********************************************************************************************************************
</BASDKey>
*/
