 /*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:H$
* $Name______:rba_EcuM_FixedCompatibility_Types$
* $Variant___:AR40.1.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


#ifndef RBA_ECUM_FIXEDCOMAPTIBILITY_TYPES_H
#define RBA_ECUM_FIXEDCOMAPTIBILITY_TYPES_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/


/*****************************************************************************************************
*                                   Includes
*****************************************************************************************************/

#include "Std_Types.h" /* specified by SWS */
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != 4))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != 0))
#error “AUTOSAR minor version undefined or mismatched“
#endif


/***************************************************************************************************
 * Fix Type declarations
 ***************************************************************************************************/

typedef uint8 rba_EcuM_UserType;
/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************/



/***************************************************************************************************
 * Function Prototypes
 ***************************************************************************************************/

#endif /*RBA_ECUM_FIXEDCOMPATIBILITY_TYPES_H*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name______:rba_EcuM_FixedCompatibility_Types$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.1.0.0; 2     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 1     18.06.2013 JNA5COB
*   CSCRM00528276: Review points updated
* 
* AR40.1.0.0; 0     05.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
</BASDKey>*/




