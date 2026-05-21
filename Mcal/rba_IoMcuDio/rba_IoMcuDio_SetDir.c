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

#include "Port.h"
#if (!defined(PORT_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
             (PORT_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(PORT_AR_RELEASE_MINOR_VERSION) ||                                                                       \
             (PORT_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOMCUDIO_START_SEC_NORMAL_CODE
#include "rba_IoMcuDio_Cfg_MemMap.h"

Std_ReturnType rba_IoMcuDio_SetDir(rba_IoSigDio_idSignal_tu16   idSignal_u16,
                                   rba_IoSigDio_stDirection_ten stDirection_en)
{
    Port_PinType   portPinId;
    Std_ReturnType retVal;

    if (idSignal_u16 >= RBA_IOMCUDIO_NR_OF_DIO_CHANNELS)
    {
#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void)Det_ReportError(RBA_IOMCUDIO_MODULE_ID,
                        RBA_IOMCUDIO_INSTANCE_ID,
                        RBA_IOMCUDIO_SERVICE_ID_SET_DIR,
                        RBA_IOMCUDIO_E_PARAM_SIGNAL);
#endif
        retVal = E_NOT_OK;
    }
    else
    {
        // Get the PortPinId value for this DIO signal
        portPinId = rba_IoMcuDio_PortPinId_ca[idSignal_u16];
        // For signals that where added manually to the Dio configuration rba_IoMcuDio does not know the PortPinId.
        // In that case the code generator placed the unknown Port pin identifier value into the array of Port pin IDs.
        // Check if this has happened here and report an error if true.
        if (portPinId == (uint16)RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN)
        {
#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
            (void)Det_ReportError(RBA_IOMCUDIO_MODULE_ID,
                            RBA_IOMCUDIO_INSTANCE_ID,
                            RBA_IOMCUDIO_SERVICE_ID_SET_DIR,
                            RBA_IOMCUDIO_E_PORT_PIN_ID_UNKNOWN);
#endif
            retVal = E_NOT_OK;
        }
        else
        {
            // Convert the direction parameter values to the values defined by the Port module.
            // Also check for invalid values (default case).
            switch (stDirection_en)
            {
                case rba_IoSigDio_stDirectionIn_e:
                {
                    Port_SetPinDirection(portPinId, PORT_PIN_IN);
                    retVal = E_OK;
                }
                break;
                case rba_IoSigDio_stDirectionOut_e:
                {
                    Port_SetPinDirection(portPinId, PORT_PIN_OUT);
                    Port_SetPinMode(portPinId, PORT_PIN_MODE_OUTPUT_DIO);
                    retVal = E_OK;
                }
                break;
                default:
                {
#if (RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void)Det_ReportError(RBA_IOMCUDIO_MODULE_ID,
                                    RBA_IOMCUDIO_INSTANCE_ID,
                                    RBA_IOMCUDIO_SERVICE_ID_SET_DIR,
                                    RBA_IOMCUDIO_E_PARAM_DIRECTION);
#endif
                    retVal = E_NOT_OK;
                }
                break;
            }
        }
    }

    return retVal;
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
