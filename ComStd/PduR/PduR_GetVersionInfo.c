/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\PduR$
* $Class_____:C$
* $Name______:PduR_GetVersionInfo$
* $Variant___:AR40.17.1.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/* It is possible to configure out support for PduR_GetVersionInfo() entirely. */
#include "PduR_Cfg.h"
/* Check for version info support during pre-compile time*/
#if defined(PDUR_VERSION_INFO_API) && (PDUR_VERSION_INFO_API != 0)

#include "IPduR.h"

/* ------------------------------------------------------------------------ */
/* Begin section for code */

#define PDUR_START_SEC_CODE
#include "PduR_MemMap.h"


/**
 **************************************************************************************************
 * PduR_GetVersionInfo - PDU Router version information. Called for DET Enabled
 *    This service returns the version information of this module. The version information includes
 *    : - Module Id
 *      - Vendor Id
 *      - Vendor specific version numbers.
 *
 * \param           Std_VersionInfoType *versionInfo - Pointer to where to store the version
 *                  information of this module.
 *
 * \retval          None
 * \seealso
 * \usedresources   PDUR234
 **************************************************************************************************
 */
/* PDUR_CUBAS_begin  */
FUNC( void, PDUR_CODE ) PduR_GetVersionInfo( P2VAR( Std_VersionInfoType, AUTOMATIC, AUTOMATIC ) versionInfo )
{
    /* Log check points  for PDUR testing  */
    PDUR_LOG_CHECK_POINT(PDUR_SID_GETVERINFO)

    /* checking for NULL or void pointer */
    PDUR_CHECK_PTR_VOID(PDUR_SID_GETVERINFO, versionInfo)

    (versionInfo)->vendorID = PDUR_VENDOR_ID;
    (versionInfo)->moduleID = PDUR_MODULE_ID;
    (versionInfo)->sw_major_version = PDUR_SW_MAJOR_VERSION;
    (versionInfo)->sw_minor_version = PDUR_SW_MINOR_VERSION;
    (versionInfo)->sw_patch_version = PDUR_SW_PATCH_VERSION;
    /* MISRA RULE 82 VIOLATION: more than one return path */
}

/* ------------------------------------------------------------------------ */
/* End section for code */

#define PDUR_STOP_SEC_CODE
#include "PduR_MemMap.h"

#endif /* PDUR_VERSION_INFO_API */

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403;CSCRM00830296;CSCRM00856937
* 
* AR40.17.0.0; 0     08.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329;CSCRM00788969
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00586606	[PduR]Provide function-reference of BSW-diagnostics to support
*    DSM MULTICORE concept (call-context)
*   CSCRM00582070	[PduR AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
*   CSCRM00582026	[PduR] oAW TypeSystem BugFix
*   CSCRM00582246	[PduR] Make shortnames in PduRRoutingPath unique
* 
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00489806 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
*   CSCRM00503652 [PduR] I-PDU Gateway for CDD layers
*   CSCRM00437581 [PDUR4.0] P11 Mischellaneous_Code_Changes_02
* 
* AR40.4.0.0; 0     26.06.2012 KNA1COB
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
