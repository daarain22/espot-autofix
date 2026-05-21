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

/*!
 * \rba_comp rba_Distab
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_Distab.h"
#include "rba_Etks.h"
#include "rba_BswSrv.h"
#include "rba_Reg.h" /* required by rba_Distab_Prv.h */
#include "Mcu.h" /* required by rba_Distab_Prv.h */
#include "rba_Distab_Prv.h"

#if (RBA_DISTAB_DEV_ERROR_DETECT == STD_ON)
#include "Det.h"
#endif

#ifdef RBA_DISTAB_ENABLE
/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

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

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V13)
#define RBA_DISTAB_START_SEC_VAR_CLEARED_8
#include RBA_DISTAB_MEMMAP_H

uint8 rba_Distab_stValid_au8[RBA_DISTAB_NUM_RASTER];

#define RBA_DISTAB_STOP_SEC_VAR_CLEARED_8
#include RBA_DISTAB_MEMMAP_H
# endif

# if (RBA_DISTAB_TYPE == RBA_DISTAB_V17)

#define RBA_DISTAB_START_SEC_DATA_READ
#include RBA_DISTAB_MEMMAP_H

const uint32 rba_Distab_EvtList_cau32[RBA_DISTAB_NUM_RASTER + 1]; /* Element 0 contains logistic infos */
const uint32 rba_Distab_EvtCfgArea_cau32[RBA_DISTAB_EVENTCONFIGAREA_SIZE];

#define RBA_DISTAB_STOP_SEC_DATA_READ
#include RBA_DISTAB_MEMMAP_H

#define RBA_DISTAB_START_SEC_TBM_WRITE
#include RBA_DISTAB_MEMMAP_H

#  if (RBA_DISTAB_TBM_ENABLE == STD_ON)
uint32 rba_Distab_TBMTrigger_u32;
#  endif

#define RBA_DISTAB_STOP_SEC_TBM_WRITE
#include RBA_DISTAB_MEMMAP_H


#  if (RBA_DISTAB_WRITE_LOC == RBA_DISTAB_WRITE_LOCAL)
#define RBA_DISTAB_START_SEC_TBM_WRITE
#  else
/* RBA_DISTAB_WRITE_LOC == EDRAM */
#define RBA_DISTAB_START_SEC_DATA_WRITE
#  endif
#include RBA_DISTAB_MEMMAP_H

uint32 rba_Distab_EvtOutputArea_au32[RBA_DISTAB_EVENTOUTPUTAREA_SIZE];

#  if (RBA_DISTAB_WRITE_LOC == RBA_DISTAB_WRITE_LOCAL)
#define RBA_DISTAB_STOP_SEC_TBM_WRITE
#  else
/* RBA_DISTAB_WRITE_LOC == EDRAM */
#define RBA_DISTAB_STOP_SEC_DATA_WRITE
#  endif
#include RBA_DISTAB_MEMMAP_H

/* (RBA_DISTAB_TYPE == RBA_DISTAB_V17) */
# endif

/*
 **********************************************************************************************************************
 * Function definitions
 **********************************************************************************************************************
*/

#define  RBA_DISTAB_START_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

# if (RBA_DISTAB_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the rba_Distab module
 *
 * \param[in,out] VersionInfo   Pointer where to store the version information of this module

 * \return                      void
 *
 * \rba_example
 * \code
 * #include "rba_Distab.h"
 * void main(void)
 * {
 *      Std_VersionInfoType *VersionInfo;
 *      rba_Distab_GetVersionInfo(VersionInfo);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter rba_Distab_VersionInfoApi is set to true
 ***************************************************************************************************
 */
void rba_Distab_GetVersionInfo(Std_VersionInfoType *Info_pst)
{
#  if (RBA_DISTAB_DEV_ERROR_DETECT == STD_ON)
    if(Info_pst == NULL_PTR)
    {
        (void) Det_ReportError( RBA_DISTAB_MODULE_ID,                 // VAR(uint16,AUTOMATIC) ModuleId,
                                RBA_DISTAB_INSTANCE_ID,               // VAR(uint8, AUTOMATIC) InstanceId,
                                RBA_DISTAB_APIID_GET_VERSION_INFO,    // VAR(uint8, AUTOMATIC) ApiId,
                                RBA_DISTAB_E_PARAM_IS_NULL            // VAR(uint8, AUTOMATIC) ErrorId
                              );
    }
    else
/* (RBA_DISTAB_DEV_ERROR_DETECT == STD_ON) */
#  endif
    {
        Info_pst->vendorID          = RBA_DISTAB_VENDOR_ID;
        Info_pst->moduleID          = RBA_DISTAB_MODULE_ID;
        Info_pst->sw_major_version  = RBA_DISTAB_SW_MAJOR_VERSION;
        Info_pst->sw_minor_version  = RBA_DISTAB_SW_MINOR_VERSION;
        Info_pst->sw_patch_version  = RBA_DISTAB_SW_PATCH_VERSION;
    }
    return;
}
/* (RBA_DISTAB_VERSION_INFO_API == STD_ON) */
# endif

#define  RBA_DISTAB_STOP_SEC_CODE
#include RBA_DISTAB_MEMMAP_H

/* RBA_DISTAB_ENABLE */
#endif

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
