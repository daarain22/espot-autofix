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
 * $Class_____:C$
 * $Name______:Cal_GetVersionInfo$
 * $Variant___:AR40.3.1.0$
 * $Revision__:1$
*********************************************************************************************************
</BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
#include "Cal.h"

/**
 **********************************************************************************************************************
 * Cal_GetVersionInfo
 *
 * Macro to get version information including Vendor Id, Module Id and Version Info
 *
 * \param    versionInfo - pointer to structure Std_VersionInfoType
 * \retval   void
 **********************************************************************************************************************
*/
#if (CAL_VERSIONINFOAPI == STD_ON)

    #define CAL_START_SEC_CODE
    #include "Cal_MemMap.h"
    void Cal_GetVersionInfo(Std_VersionInfoType* versionInfo)
    {
        versionInfo->vendorID = CAL_VENDOR_ID;
        versionInfo->moduleID = CAL_MODULE_ID;
        versionInfo->sw_major_version = CAL_SW_MAJOR_VERSION;
        versionInfo->sw_minor_version = CAL_SW_MINOR_VERSION;
        versionInfo->sw_patch_version = CAL_SW_PATCH_VERSION;
    }
    #define CAL_STOP_SEC_CODE
    #include "Cal_MemMap.h"

#endif

/*
<BASDKey>
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $History___:
 * 
 * AR40.3.1.0; 1     04.10.2013 WWA2ABT
 *   corrections for comments, syntax and warnings
 * 
 * AR40.3.1.0; 0     08.08.2013 BRH4ABT
 *   Added specific MemMaps.
 *   Changed Header-Structure like it is required.
 * 
 * AR40.1.0.0; 0     18.06.2012 SW84FE
 *   Cryptographic abstraction library
 *   
 *   Cryptographic abstraction library
 *   version AR40.1.0.0
 * 
 * $
 **********************************************************************************************************************
</BASDKey>
*/
