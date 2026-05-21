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

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoMcuDio.h"

#include "Dio.h"
#if (!defined(DIO_AR_RELEASE_MAJOR_VERSION) || (DIO_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DIO_AR_RELEASE_MINOR_VERSION) || (DIO_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

Std_ReturnType rba_IoMcuDio_SwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    (void)idSignal_u16; // Parameter unused

    // SwitchOff is just a dummy interface function for compatibility reasons.
    // For uC pins the switch off behaviour can not be safely defined therefore this function will not set a Dio value.
#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
    (void)Det_ReportError(RBA_IOMCUDIO_MODULE_ID,
                    RBA_IOMCUDIO_INSTANCE_ID,
                    RBA_IOMCUDIO_SERVICE_ID_SWITCH_OFF,
                    RBA_IOMCUDIO_E_FUNC_SWITCH_OFF_CALL);
#endif
    // Just return an error indication but do nothing else.
    return E_NOT_OK;
}

#define  RBA_IOMCUDIO_STOP_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
