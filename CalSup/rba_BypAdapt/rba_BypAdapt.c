/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/
/*!
 * \rba_comp rba_BypAdapt
 *  @{
 */


#include "byp.h"

#if (RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE == 1)
#include "Std_Types.h"
#endif

#ifdef BYP_ENABLE_ADAPTER


#if (BYP_DEV_ERROR_DETECT == STD_ON)
    #include "Det.h"
#endif

#if (RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE == 1)
#if (RBA_BYPADAPT_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the Byp module
 *
 * \param[in,out] VersionInfo   Pointer where to store the version information of this module

 * \return                      void
 *
 * \rba_example
 * \code
 * #include "byp.h"
 * void main(void)
 * {
 *      Std_VersionInfoType *VersionInfo;
 *      Byp_GetVersionInfo(VersionInfo);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter BypVersionInfoApi is set to true
 ***************************************************************************************************
 */
void rba_BypAdapt_GetVersionInfo(Std_VersionInfoType *Info_pst)
{

    #if (RBA_BYPADAPT_DEV_ERROR_DETECT == STD_ON)
    if(Info_pst == NULL_PTR)
    {
        Det_ReportError( BYP_MODULE_ID,                 // VAR(uint16,AUTOMATIC) ModuleId,
                         BYP_INSTANCE_ID,               // VAR(uint8, AUTOMATIC) InstanceId,
                         BYP_APIID_GET_VERSION_INFO,    // VAR(uint8, AUTOMATIC) ApiId,
                         BYP_E_PARAM_IS_NULL            // VAR(uint8, AUTOMATIC) ErrorId
                       );
    }
    else
    #endif
    {
        Info_pst->vendorID          = BYP_VENDOR_ID;
        Info_pst->moduleID          = BYP_MODULE_ID;
        Info_pst->sw_major_version  = BYP_SW_MAJOR_VERSION;
        Info_pst->sw_minor_version  = BYP_SW_MINOR_VERSION;
        Info_pst->sw_patch_version  = BYP_SW_PATCH_VERSION;
    }
    return;
}
/* (RBA_BYPADAPT_VERSION_INFO_API == STD_ON) */
#endif

/* (RBA_BYPADAPT_GET_VERSION_INFO_AVAILABLE == 1) */
#endif

/* RBA_BYPADAPT_ENABLE_ADAPTER */
#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
