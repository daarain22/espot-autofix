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
 * $Namespace_:\Comp\Ifl$
 * $Class_____:C$
 * $Name______:Ifl_GetVersionInfo$
 * $Variant___:AR40.9.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
 </BASDKey>*/


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */
 
 #define __SRVLIBS__
 
#include "Ifl.h"

/**
 **********************************************************************************************************************
 * Ifl_GetVersionInfo
 *
 * Macro to get version information including Vendor Id, Module Id and Version Info
 *
 * \param    versionInfo - pointer to structure Std_VersionInfoType
 * \retval   void
 **********************************************************************************************************************
*/
#if (IFL_VERSIONINFOAPI == STD_ON)

    #define IFL_START_SEC_CODE
    #include "Ifl_MemMap.h"
    void Ifl_GetVersionInfo(Std_VersionInfoType* versionInfo)
    {
        versionInfo->vendorID = IFL_VENDOR_ID;
        versionInfo->moduleID = IFL_MODULE_ID;
        versionInfo->sw_major_version = IFL_SW_MAJOR_VERSION;
        versionInfo->sw_minor_version = IFL_SW_MINOR_VERSION;
        versionInfo->sw_patch_version = IFL_SW_PATCH_VERSION;
    }
    #define IFL_STOP_SEC_CODE
    #include "Ifl_MemMap.h"

#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker added
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Floating Point Interpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Floating Point Interpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
