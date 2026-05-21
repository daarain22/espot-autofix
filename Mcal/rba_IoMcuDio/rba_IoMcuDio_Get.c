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

Std_ReturnType rba_IoMcuDio_Get(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten *stSignal_pen)
{
    Std_ReturnType stRet_uo = E_NOT_OK;

    if ( NULL_PTR == stSignal_pen )
    {
#if ( RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT == STD_ON )
        (void)Det_ReportError( RBA_IOMCUDIO_MODULE_ID,
                         RBA_IOMCUDIO_INSTANCE_ID,
                         RBA_IOMCUDIO_SERVICE_ID_GET,
                         RBA_IOMCUDIO_E_PARAM_NULL );
#endif
        stRet_uo = E_NOT_OK;
    }
    else
    {
        // The received signal index is the reused DioChannelId configuration parameter from the Dio configuration.
        // Therefore we can savely hand over the signal ID value as channel ID.
        // The Dio module will do all the checks.
        if (STD_LOW == Dio_ReadChannel(idSignal_u16))
        {
            *stSignal_pen = rba_IoSigDio_stIdle_e;
        }
        else
        {
            *stSignal_pen = rba_IoSigDio_stActive_e;
        }

        stRet_uo = E_OK;
    }

    return stRet_uo;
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
