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
* $Namespace_:\Comp\rba_EcuM$
* $Class_____:H$
* $Name______:rba_EcuM_FixedCompatibility_Version$
* $Variant___:A40.7.0.0$
* $Revision__:0$
* $History___:
* 
* A40.7.0.0; 0     25.06.2015 KEL1COB
*   Misra 2012 analysis & Rework
* 
* AR40.6.1.0; 0     16.04.2015 KEL1COB
*   Version updated for pre-release
* 
* AR40.6.0.0; 0     12.01.2015 KEL1COB
*   Version updated
* 
* AR40.5.1.0; 0     25.09.2014 KEL1COB
*   C : rba_EcuM_FixedCompatibility_Misc / AR40.5.1.0; 0
* 
* AR40.5.0.0; 0     23.06.2014 KEL1COB
*   Versions updated
* 
* AR40.4.0.0; 0     20.08.2013 JNA5COB
*   CSCRM00523739:Review points updated
* 
* AR40.1.0.0; 1     21.06.2013 JNA5COB
*   CSCRM00528276: Review points updated - EI100332FOR0140
* 
* AR40.1.0.0; 0     18.06.2013 JNA5COB
*   Initial version
* 
* $
**********************************************************************************************************************
    CONTAINS VERSION DETAILS FOR THE ECUM IMPLEMENTATION
 ***************************************************************************************************
 </BASDKey>*/



#ifndef RBA_ECUM_VERSION_H
#define RBA_ECUM_VERSION_H

/**************************************************************************************************/
/* Preprocessor includes                                                                          */
/**************************************************************************************************/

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

#define RBA_ECUM_VENDOR_ID (6)

#define RBA_ECUM_MODULE_ID (10)

#define RBA_ECUM_INSTANCE_ID  (0)

#define RBA_ECUM_AR_RELEASE_MAJOR_VERSION	(4)

#define RBA_ECUM_AR_RELEASE_MINOR_VERSION	(0)

#define RBA_ECUM_AR_RELEASE_REVISION_VERSION	(3)

#define RBA_ECUM_SW_MAJOR_VERSION	(5)

#define RBA_ECUM_SW_MINOR_VERSION	(0)

#define RBA_ECUM_SW_PATCH_VERSION	(0)


#endif /*RBA_ECUM_VERSION_H*/
