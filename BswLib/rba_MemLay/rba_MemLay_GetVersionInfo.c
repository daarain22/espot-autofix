/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#include "rba_MemLay.h"


#define RBA_MEMLAY_START_SEC_CODE
#include "rba_MemLay_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the rba_MemLay module
 *
 * \param[in,out] VersionInfo   Pointer where to store the version information of this module

 * \return                      void
 *
 * \rba_example
 * \code
 * #include "rba_MemLay.h"
 * void main(void)
 * {
 *      Std_VersionInfoType *VersionInfo;
 *      rba_MemLay_GetVersionInfo(VersionInfo);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter DioVersionInfoApi is set to true
 ***************************************************************************************************
 */
void rba_MemLay_GetVersionInfo(Std_VersionInfoType *VersionInfo)
{
    if (VersionInfo != NULL_PTR)
    {
        VersionInfo->vendorID           = RBA_MEMLAY_VENDOR_ID;
        VersionInfo->moduleID           = RBA_MEMLAY_MODULE_ID;
        VersionInfo->sw_major_version   = RBA_MEMLAY_SW_MAJOR_VERSION;
        VersionInfo->sw_minor_version   = RBA_MEMLAY_SW_MINOR_VERSION;
        VersionInfo->sw_patch_version   = RBA_MEMLAY_SW_PATCH_VERSION;
    }
}

#define RBA_MEMLAY_STOP_SEC_CODE
#include "rba_MemLay_MemMap.h"


/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
