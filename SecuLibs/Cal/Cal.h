/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Cal$
 * $Class_____:H$
 * $Name______:Cal$
 * $Variant___:AR40.4.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/


#ifndef CAL_H
#define CAL_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "Std_Types.h"

#include "Cal_Types.h"

#include "Cal_Cfg.h"

/* Service classes */
#include "Cal_Hash.h"
#include "Cal_SymBlock.h"
#include "Cal_Sym.h"
#include "Cal_Mac.h"
#include "Cal_Signature.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

/*
 *********************************
 * Module Version Information
 *********************************
 */
#define CAL_MODULE_ID                   438
#define CAL_VENDOR_ID                   6
#define CAL_SW_MAJOR_VERSION            1
#define CAL_SW_MINOR_VERSION            0
#define CAL_SW_PATCH_VERSION            0
#define CAL_AR_RELEASE_MAJOR_VERSION    4
#define CAL_AR_RELEASE_MINOR_VERSION    0
#define CAL_AR_RELEASE_REVISION_VERSION 2

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Prototypes
 **********************************************************************************************************************
*/

/*
 *********************************
 * GetVersionInfo
 *********************************
 */
#if (CAL_VERSIONINFOAPI == STD_ON)
    #define CAL_START_SEC_CODE
    #include "Cal_MemMap.h"
    extern void Cal_GetVersionInfo(Std_VersionInfoType* versionInfo);
    #define CAL_STOP_SEC_CODE
    #include "Cal_MemMap.h"
#endif


#define CAL_START_SEC_CODE
#include "Cal_MemMap.h"
extern void Cal_InitServiceActivity(Cal_AlignType* contextBuffer);
extern void Cal_InitContext(Cal_AlignType* contextBuffer, Cal_ConfigIdType cfgId, const uint8* dataPtr, uint8 dataLength);
extern boolean Cal_ServiceCallAgain(const Cal_AlignType* contextBuffer);
#define CAL_STOP_SEC_CODE
#include "Cal_MemMap.h"


/* CAL_H */
#endif

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.4.1.0; 0     26.02.2014 ASS2FR
 *   CSCRM00602132: Development of Cal Interfaces for signature verification and
 *    generation
 * 
 * AR40.4.0.0; 0     06.12.2013 BRH4ABT
 *   CSCRM00482668: Development of Cal Interfaces for MAC inclusive Testing
 * 
 * AR40.3.1.0; 1     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.2.0.0; 0     06.11.2012 SW84FE
 *   Prototype for new helper function:
 *   Cal_InitServiceActivity
 *   is added
 * 
 * AR40.1.0.0; 1     05.07.2012 SW84FE
 *   Module header for 
 *   Cryptographic abstraction library
 *   include of Cal_Sym.h is added
 * 
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic abstraction library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
 **********************************************************************************************************************
 * End of header file: $Name______:Cal$
 **********************************************************************************************************************
</BASDKey>*/
