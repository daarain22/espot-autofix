/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 *************************************************************************
 </RBHead>*/

//---------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtSmp480
//! @{
//---------------------------------------------------------------------------------------------------------------------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtSmp480_Prv.h"

#if (RBA_IOEXTSMP480_CFG_MODULE_ACTIVE == STD_ON)
#if (RBA_IOEXTSMP480_CFG_NUM_DEVICES > 0)
//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTSMP480_START_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H
//---------------------------------------------------------------------------------------------------------------------
//! \brief check given device id is inside posible range and present in active config set
//
//! \rba_service_id
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idxDev_u8     index of the device for which status should be reported
//
//! \retval E_OK      check of device id detected no errors
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
static Std_ReturnType checkDeviceId( rba_IoExtSmp480_idxDevice_tu8 idxDev_u8 );
static Std_ReturnType checkDeviceId( rba_IoExtSmp480_idxDevice_tu8 idxDev_u8 )
{
    uint8           nrDevs_u8;  // Number of devices in this post-build configuration
    uint8           idxDevPb_u8;// post build dependant device index
    Std_ReturnType  retVal = E_NOT_OK;

    if (RBA_IOEXTSMP480_CFG_NUM_DEVICES > idxDev_u8)
    {
        // device is inside possible range
        // check if device is present in active postbuild configuration
        nrDevs_u8 = rba_IoExtSmp480_Prv_PbConfig_pcst->nrDevices_cu8;
        for (idxDevPb_u8 = 0; idxDevPb_u8 < nrDevs_u8; idxDevPb_u8++)
        {
            // Get this device's pre-compile device index based on its post-build device index
            if( rba_IoExtSmp480_Prv_PbConfig_pcst->Devices_acst[idxDevPb_u8].idxDevicePreComp_u8 == idxDev_u8 )
            {
                retVal = E_OK;
                break; // device is present, we can stop searching
            }
        }
    }

    return( retVal );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief check given parameters and the current environment for keep alive functionality
//
//! \rba_service_id
//! \rba_notreentrant
//! \rba_sync
//
//! \param [in]  idxDev_u8     index of the device for which status should be reported
//! \param [in]  isAliveErr_pb  keep alive status of the Ini
//
//! \retval E_OK      check of parameters detected no errors
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
static Std_ReturnType rba_IoExtSmp480_KeepAliveCheckValues( uint8 apiId_u8,
                                                            rba_IoExtSmp480_idxDevice_tu8 idxDev_u8,
                                                            const boolean* isAliveErr_pb );
static Std_ReturnType rba_IoExtSmp480_KeepAliveCheckValues( uint8 apiId_u8,
                                                            rba_IoExtSmp480_idxDevice_tu8 idxDev_u8,
                                                            const boolean* isAliveErr_pb )
{
    Std_ReturnType retVal;

# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_OFF)
    /* "apiId_u8" is only used in case DET is activated. */
    /* Following line uses the parameter and avoids a compiler warning: */
    (void)apiId_u8;
# endif

    if (NULL_PTR == rba_IoExtSmp480_Prv_PbConfig_pcst)
    {/* no valid postbuild pointer */
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               apiId_u8,
                               RBA_IOEXTSMP480_E_SEQ_NO_INIT);
# endif
        retVal = E_NOT_OK;
    }
    else if ( E_OK != checkDeviceId( idxDev_u8 ) )
    {/* given device id not present in active postbuild set */
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               apiId_u8,
                               RBA_IOEXTSMP480_E_PARAM_SIGNAL);
# endif
        retVal = E_NOT_OK;
    }
    else if (NULL_PTR == isAliveErr_pb)
    {/* Wrong 2nd parameter */
# if (RBA_IOEXTSMP480_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTSMP480_MODULE_ID,
                               RBA_IOEXTSMP480_INSTANCE_ID,
                               apiId_u8,
                               RBA_IOEXTSMP480_E_PARAM_NULL);
# endif
        retVal = E_NOT_OK;
    }
    else
    {
        retVal = E_OK;
    }

    return( retVal );
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief reports the keep alive status of the ini
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_INI
//! \rba_reentrant
//! \rba_async
//
//! \param [in]  idxDev_u32     index of the device for which status should be reported
//! \param [out] isAliveErr_pb  keep alive status of the Ini
//
//! \retval E_OK      Requesting keep alive status successfully finished
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    rba_IoExtSmp480_idxDevice_tu8  idxDev_u8 = (rba_IoExtSmp480_idxDevice_tu8)idxDev_u32;// pb dependent device index
    Std_ReturnType                 retVal;
    boolean                        isAliveErr_b = FALSE;

    retVal = rba_IoExtSmp480_KeepAliveCheckValues( RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_INI,
                                                   idxDev_u8, (const boolean*)isAliveErr_pb );
    if (E_OK == retVal)
    {
        if ( rba_IoExtSmp480_stIni_e == rba_IoExtSmp480_Device_ast[idxDev_u8].stOperation_en )
        {
             // Initialization of device's RAM buffers for SPI communication failed
             isAliveErr_b = TRUE;
        }

        if ( TRUE == rba_IoExtSmp480_Device_ast[idxDev_u8].spiTimeoutIni_b )
        {
            // spi communication timeout during ini
            isAliveErr_b = TRUE;
        }

        if ( FALSE == rba_IoExtSmp480_CheckChipId( rba_IoExtSmp480_Device_ast[idxDev_u8].chipId_u8 ) )
        {
            // wrong Chip-Id
            isAliveErr_b = TRUE;
        }

        *isAliveErr_pb = isAliveErr_b;
    }

    return (retVal);
}

//---------------------------------------------------------------------------------------------------------------------
//! \brief reports the keep alive status of the running system
//
//! \rba_service_id RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_RUN
//! \rba_reentrant
//! \rba_async
//
//! \param [in]  idxDev_u32     index of the device for which status should be reported
//! \param [out] isAliveErr_pb  keep alive status of Run
//
//! \retval E_OK      Requesting keep alive status successfully finished
//! \retval E_NOT_OK  Invalid parameters
//---------------------------------------------------------------------------------------------------------------------
Std_ReturnType rba_IoExtSmp480_KeepAliveErrorRun(uint32 idxDev_u32, boolean* isAliveErr_pb)
{
    rba_IoExtSmp480_idxDevice_tu8  idxDev_u8 = (rba_IoExtSmp480_idxDevice_tu8)idxDev_u32;
    Std_ReturnType                 retVal;

    retVal = rba_IoExtSmp480_KeepAliveCheckValues( RBA_IOEXTSMP480_SERVICE_ID_KEEPALIVE_RUN,
                                                   idxDev_u8, (const boolean*)isAliveErr_pb );
    if (E_OK == retVal)
    {
        // it's not possible to detect any errors during run-time
        *isAliveErr_pb = FALSE;
    }

    return (retVal);
}

#define  RBA_IOEXTSMP480_STOP_SEC_CODE
#include RBA_IOEXTSMP480_CFG_MEMMAP_H

#endif
#endif
//! @}

