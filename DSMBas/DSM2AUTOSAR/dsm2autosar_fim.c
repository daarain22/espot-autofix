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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/


/* std_type.h has to be included here but this is not the case here because there are supports
   for uint64 datatype which is enabled in common.h hence std_types.h leads to build failure.
   hence the include stratergy has to be changed in case of autosar tools environment */

#include "common.h"	            /* include the standard data types supported by compiler */
#include "dsm2autosar_fim_inf.h"   /* include own interface header	*/



 /*
 ***************************************************************************************************
 * local support functions
 ***************************************************************************************************
 */
/**
 ***************************************************************************************************
 * internal Function to convert the Autosar function identifier type to DGS-DSM FId type
 *
 * \param   Autosar function identifier
 * \return
 * \retval  Corresponding DGS-DSM FId type
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
DSM_FIdType fimFid2DsmFid(FiM_FunctionIdType fid)
{
    DSM_FIdType dsmFid;

    dsmFid.id = fid;

    return dsmFid;
}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"

/*
 ***************************************************************************************************
 *** AUTOSAR API
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Init of Fim module after Dem_Init, to be called by ECU State manager
 *
 * The function does no action since the initialization of the FId states is done by the init
 * process of the DGS-inhibit handler
 *
 * \param   Pointer to FiM post build configuration structure
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
void FiM_Init(const FiM_ConfigType* FiMConfigPtr)
{
    /* init takes place at DGS DINH init */
    PARAM_UNUSED(FiMConfigPtr);
}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"


/**
 ***************************************************************************************************
 * Cyclic processing task - To be called by the Autosar BSW scheduler
 *
 * There is no implementation because DGS system and OS environment is in place!
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
void FiM_MainFunction(void)
{

}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"


/**
 ***************************************************************************************************
 * ReInit of Fim module to synchronize after many event changes in Dem
 *
 *
 * \param   void
 * \return  void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
void FiM_DemInit(void)
{
    /* Nothing to do since the DGS-DSM initializes the inhibit handler via OS process directly. In
       case of system events like reinit or FCM clear, delta reports will update the FId states */
}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"


/**
 ***************************************************************************************************
 * Returns AUTOSAR version Info of the current implementation. The interface is available only if
 * configured.
 *
 * \param   Pointer to the version info output buffer
 * \return  void
 * \retval  *Std_VersionInfoType filled with vendor, module, major, minor, patch version
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#if(DSM2AUTOSAR_FIMVERSIONINFOAPI > 0)
#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
void FiM_GetVersionInfo (Std_VersionInfoType *versioninfo)
{
    versioninfo->vendorID = FIM_VENDOR_ID;
    versioninfo->moduleID = FIM_MODULE_ID;
    versioninfo->sw_major_version = FIM_SW_MAJOR_VERSION;
    versioninfo->sw_minor_version = FIM_SW_MINOR_VERSION;
    versioninfo->sw_patch_version = FIM_SW_PATCH_VERSION;
}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"
#endif


/**
 ***************************************************************************************************
 * Fid permission status
 *
 * The function will give the permission status of the Function identifier.
 *
 * \param            Function Identifier
 * \param            Pointer to buffer where Permission status should be written
 * \return           The permission state of the FId is written to the passed buffer
 *                   (True if FId ihas permission to run, else FALSE)
 * \retval           Success state of the API call
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */
#define FIM_START_SEC_CODE
#include "FiM_MemMap.h"
Std_ReturnType FiM_GetFunctionPermission
                   (
                       FiM_FunctionIdType   FID,
                       boolean*   Permission
                   )
{
    DSM_FIdType numFId;
    Std_ReturnType retVal;

    /* fimFid2DsmFid() not used for runtime efficiency reasons */
    numFId.id = FID;
    retVal = E_NOT_OK;

    if((numFId.id > 0u) && (numFId.id < DSM_ctCfgFIdMax))
    {
        *Permission = (boolean)(DSM_GetDscPermission(numFId) > 0);
        retVal = E_OK;
    }
    return (retVal);
}
#define FIM_STOP_SEC_CODE
#include "FiM_MemMap.h"


