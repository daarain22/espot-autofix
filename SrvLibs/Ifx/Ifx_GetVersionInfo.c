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
 * $Namespace_:\Comp\Ifx$
 * $Class_____:C$
 * $Name______:Ifx_GetVersionInfo$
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
 
#include "Ifx.h"

/**
 **********************************************************************************************************************
 * Ifx_GetVersionInfo
 *
 * Macro to get version information including Vendor Id, Module Id and Version Info
 *
 * \param    versionInfo - pointer to structure Std_VersionInfoType
 * \retval   void
 **********************************************************************************************************************
*/
#if (IFX_VERSIONINFOAPI == STD_ON)

    #define IFX_START_SEC_CODE
    #include "Ifx_MemMap.h"
    void Ifx_GetVersionInfo(Std_VersionInfoType* versionInfo)
    {
        versionInfo->vendorID = IFX_VENDOR_ID;
        versionInfo->moduleID = IFX_MODULE_ID;
        versionInfo->sw_major_version = IFX_SW_MAJOR_VERSION;
        versionInfo->sw_minor_version = IFX_SW_MINOR_VERSION;
        versionInfo->sw_patch_version = IFX_SW_PATCH_VERSION;
    }
    #define IFX_STOP_SEC_CODE
    #include "Ifx_MemMap.h"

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
 *   checkin
 * 
 * AR40.4.0.0; 0     29.06.2012 AFL8FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * AR40.1.0.0; 0     29.07.2011 VKA2FE
 *   Fixed Point In-terpolation Routines Library
 * 
 * $
 **********************************************************************************************************************
</BASDKey>*/
