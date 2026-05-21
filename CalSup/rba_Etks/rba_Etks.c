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

#include "rba_Etks.h"
#include "Mcu.h"
#include "rba_Reg.h"
#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#include RBA_REG_SCU_H
#include RBA_REG_OVC_H
#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
/* Todo: include for JDP Hardware */
#endif
#include "Det.h"
#include "rba_Etks_Prv.h"

/*** \rba_comp rba_Etks * @{*/

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

/*
 *********************************************************************
 * used functions
 *********************************************************************
 */

#define RBA_ETKS_START_SEC_CODE
#include "rba_Etks_MemMap.h"
/*!
 ***************************************************************************************************
 * \brief Process must be called every 100ms
 *
 * \param[in,out] none
 * \return                      void
 ***************************************************************************************************/
void rba_Etks_100ms_Proc(void)
{
    #ifdef RBA_ETKS_ENABLE
    if (rba_Etks_Prv_stActive_u8 != 0)
    {
        uint32 TempParams_u32;

        // Copy Codecheck pattern to ED-RAM
        rba_Etks_CopyCodeCheckPattern();

        // Process ETK-Mailbox --> Comdata-register will be erased, if ETK-S has written information about ESxx connection
        TempParams_u32 = rba_Etks_GetNewMailboxParams();
        RBA_BSWSRV_PARAM_UNUSED(TempParams_u32);
    }
    #endif

    return;
}



#ifdef RBA_ETKS_ENABLE
#if (RBA_ETKS_VERSION_INFO_API == STD_ON)
/*!
 ***************************************************************************************************
 * \brief Returns the version information of the rba_Etks module
 *
 * \param[in,out] VersionInfo   Pointer where to store the version information of this module

 * \return                      void
 *
 * \rba_example
 * \code
 * #include "rba_Etks.h"
 * void main(void)
 * {
 *      Std_VersionInfoType *VersionInfo;
 *      rba_Etks_GetVersionInfo(VersionInfo);
 * }
 * \endcode
 *
 * \note Will only be available if the configuration parameter rba_Etks_VersionInfoApi is set to true
 ***************************************************************************************************
 */
void rba_Etks_GetVersionInfo(Std_VersionInfoType *Info_pst)
{
    #if (RBA_ETKS_DEV_ERROR_DETECT == STD_ON)
    if(Info_pst == NULL_PTR)
    {
        (void)Det_ReportError( RBA_ETKS_MODULE_ID,                 // VAR(uint16,AUTOMATIC) ModuleId,
                               RBA_ETKS_INSTANCE_ID,               // VAR(uint8, AUTOMATIC) InstanceId,
                               RBA_ETKS_APIID_GET_VERSION_INFO,    // VAR(uint8, AUTOMATIC) ApiId,
                               RBA_ETKS_E_PARAM_IS_NULL            // VAR(uint8, AUTOMATIC) ErrorId
                             );
    }
    /* (RBA_ETKS_DEV_ERROR_DETECT == STD_ON) */
    else
    #endif
    {
        Info_pst->vendorID          = RBA_ETKS_VENDOR_ID;
        Info_pst->moduleID          = RBA_ETKS_MODULE_ID;
        Info_pst->sw_major_version  = RBA_ETKS_SW_MAJOR_VERSION;
        Info_pst->sw_minor_version  = RBA_ETKS_SW_MINOR_VERSION;
        Info_pst->sw_patch_version  = RBA_ETKS_SW_PATCH_VERSION;
    }
    return;
}
/* (RBA_ETKS_VERSION_INFO_API == STD_ON) */
#endif
/* RBA_ETKS_ENABLE */
#endif

#define RBA_ETKS_STOP_SEC_CODE
#include "rba_Etks_MemMap.h"

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
