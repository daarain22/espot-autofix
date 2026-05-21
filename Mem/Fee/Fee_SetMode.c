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
* $Namespace_:\Comp\Fee$
* $Class_____:C$
* $Name______:Fee_SetMode$
* $Variant___:AR40.0.4.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/


/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FEE
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fee.h"
#include "Fee_Prv.h"
#include "Fls.h"
#if (!defined(FLS_AR_RELEASE_MAJOR_VERSION) || (FLS_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(FLS_AR_RELEASE_MINOR_VERSION) || (FLS_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if (FEE_DEV_ERROR_DETECT == TRUE)
#include "Det.h"
/* Version check deactivated due to incompatabality with CC-AS (AR3.1)
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != FEE_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != FEE_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
*/
#endif


#if (FEE_PRESENT == 1)
#if (FEE_SET_MODE_SUPPORTED == TRUE)
/**
 *********************************************************************
 * Fee_SetMode(): Change the Fls mode type
 *
 * This function sets the mode of the underlying Fls driver either
 * to fast or slow mode. The number of bytes that read / written
 * during one main function call will be changed.
 *
 * Note:
 * During normal operation of an ECU the FEE module and underlying
 * device driver shall use as few (runtime) resources as possible,
 * therefore the flash driver is switched to slow mode.
 * During startup and especially during shutdown it might be
 * desirable to read / write the NV memory blocks as fast as possible,
 * therefore the FEE and the underlying device driver could be
 * switched into fast mode.
 *
 * \param    Mode:          MEMIF_MODE_SLOW, MEMIF_MODE_FAST
 * \return   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
FUNC(void, FEE_CODE) Fee_SetMode(VAR(MemIf_ModeType, AUTOMATIC) Mode)
{
    #if (FEE_DEV_ERROR_DETECT == TRUE)
    /* Check the FEE module status */
    if(Fee_DetCheckModuleSt(FEE_SID_SETMODE) != E_OK)
    {
        /* Return to the caller */
        return;
    }
    #endif

    /* Place the order only if the module state is MEMIF_IDLE (independent from the DET setting) */
    if(Fee_GlobModuleState_st == MEMIF_IDLE)
    {
        /* Reset the mode type */
        Fls_SetMode(Mode);
    }
}

/* FEE_SET_MODE_SUPPORTED == TRUE */
#endif

/* FEE_PRESENT == 1 */
#endif


/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
