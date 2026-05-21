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
 * $Namespace_:\Comp\Mfx$
 * $Class_____:C$
 * $Name______:Mfx_GetVersionInfo$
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
 
#include "Mfx.h"

/**
 **********************************************************************************************************************
 * Mfx_GetVersionInfo
 *
 * Macro to get version information including Vendor Id, Module Id and Version Info
 *
 * \param    versionInfo - pointer to structure Std_VersionInfoType
 * \retval   void
 **********************************************************************************************************************
*/
#if (MFX_VERSIONINFOAPI == STD_ON)

    #define MFX_START_SEC_CODE
    #include "Mfx_MemMap.h"
    void Mfx_GetVersionInfo(Std_VersionInfoType* versionInfo)
    {
        versionInfo->vendorID = MFX_VENDOR_ID;
        versionInfo->moduleID = MFX_MODULE_ID;
        versionInfo->sw_major_version = MFX_SW_MAJOR_VERSION;
        versionInfo->sw_minor_version = MFX_SW_MINOR_VERSION;
        versionInfo->sw_patch_version = MFX_SW_PATCH_VERSION;
    }
    #define MFX_STOP_SEC_CODE
    #include "Mfx_MemMap.h"

#endif

/*********************************************************************************************************************/

/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 * 
 * AR40.9.1.0; 0     02.04.2015 MRE1COB
 *   Patch for CChecker run
 * 
 * AR40.6.0.0; 0     16.07.2013 MRE1COB
 *   Checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point Math Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
