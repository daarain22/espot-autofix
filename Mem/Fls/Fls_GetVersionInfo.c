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
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_GetVersionInfo$
 * $Variant___:AR40.2.1.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_VERSION_INFO_API != FALSE)
/**
 *********************************************************************
 * Fls_GetVersionInfo(): Return version information
 *
 * This function returns general and SW version information
 *
 * \param   VersioninfoPtr: Pointer to where to store the version
 *                          information of this module.
 * \return  None
 * \retval
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_GetVersionInfo(Std_VersionInfoType* VersioninfoPtr)
{
   #if(FLS_DEV_ERROR_DETECT != FALSE)
   if(VersioninfoPtr == NULL_PTR)
   {
       /* Report error to DET */
       Det_ReportError(FLS_MODULE_ID, FLS_INSTANCE_ID, FLS_SID_GETVERSIONINFO, FLS_E_PARAM_POINTER);
   }
   /* FLS_DEV_ERROR_DETECT == STD_ON */
   #endif

    VersioninfoPtr->vendorID            = FLS_VENDOR_ID;
    VersioninfoPtr->moduleID            = FLS_MODULE_ID;
    VersioninfoPtr->sw_major_version    = FLS_SW_MAJOR_VERSION;
    VersioninfoPtr->sw_minor_version    = FLS_SW_MINOR_VERSION;
    VersioninfoPtr->sw_patch_version    = FLS_SW_PATCH_VERSION;
}
/* FLS_VERSION_INFO_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
