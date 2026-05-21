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
***************************************************************************************************
</RBHead>*/

//--------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"
#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
# endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) ||                                        \
             (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)
#include "rba_IoExtCy327_Prv.h"


#if (RBA_IOEXTCY327_DIO_CFG_API == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Function prototypes
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

static Std_ReturnType rba_IoExtCy327_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten *stSignal_pen);

static Std_ReturnType rba_IoExtCy327_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten stSignal_en);

static Std_ReturnType rba_IoExtCy327_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16);

static Std_ReturnType rba_IoExtCy327_DioSetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                               rba_IoSigDio_stDirection_ten stDirection_en);
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak1_Event (boolean *isActive_b);
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak2_Event (boolean *isActive_b);
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak3_Event (boolean *isActive_b);

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

//---------------------------------------------------------------------------------------------------------------------
// Constants
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

const rba_IoSigDio_DeviceInterface_tst rba_IoExtCy327_DioInterface_cst =
{
    &rba_IoExtCy327_DioGet,
    &rba_IoExtCy327_DioSet,
    &rba_IoExtCy327_DioSwitchOff,
    &rba_IoExtCy327_DioSetDir
};

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

//--------------------------------------------------------------------------------------------------------------------
// Globals
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
boolean rba_IoExtCy327_stDioApiOn_b; /* flag to denote DIO API has been configured and called.   */
#endif

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_BOOLEAN
#include RBA_IOEXTCY327_MEMMAP_H

//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

/**
 *********************************************************************************************************************
 * \brief   rba_IoExtCy327_DioSwitchOff - Dummy Function, will return a E_NOT_OK if called
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,   e.g.: Signal IDx as defined in rba_IoExtCy327_Cfg.h
 *
 * \return  Std_ReturnType
 *********************************************************************************************************************
 */

static Std_ReturnType rba_IoExtCy327_DioSwitchOff(rba_IoSigDio_idSignal_tu16 idSignal_u16)

{
    RBA_IOEXTCY327_PARAM_UNUSED(idSignal_u16); /* Parameter unused*/
    return (E_NOT_OK);
}


/**
 *********************************************************************************************************************
 * \brief   rba_IoExtCy327_DioSetDir - Dummy Function, will return a E_NOT_OK if called
 *
 * \param   rba_IoSigDio_idSignal_tu16   idSignal_u16,   e.g.: Signal IDx as defined in rba_IoExtCy327_Cfg.h
 *          rba_IoSigDio_stDirection_ten stDirection_en  Signal direction to be set.
 *
 * \return  Std_ReturnType
 *********************************************************************************************************************
 */

static Std_ReturnType rba_IoExtCy327_DioSetDir(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                        rba_IoSigDio_stDirection_ten stDirection_en)
{
    RBA_IOEXTCY327_PARAM_UNUSED(idSignal_u16); /* Parameter unused*/
    RBA_IOEXTCY327_PARAM_UNUSED(stDirection_en); /* Parameter unused*/
    return (E_NOT_OK);
}


/**
 ******************************************************************************************************************
 *    rba_IoExtCy327_DioGet
 *    Returns the status of the configured emulated DIO signal on the WAKi pins of CY327.
 *
 *    Parameters :
 *    idSignal_u16 : Signal Idx as defined in rba_IoExtCy327_Cfg.h
 *    *stSignal_en  : Buffer to hold the input pin data
 *
 *    Return Value : Std_ReturnType
 *                    E_OK : SUCCESS
 *                  E_NOT_OK : FAILED
 *
 *******************************************************************************************************************
 */

static Std_ReturnType rba_IoExtCy327_DioGet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                                                        rba_IoSigDio_stSignal_ten *stSignal_pen)
{

    Std_ReturnType  retval_u8 = E_NOT_OK;
    Std_ReturnType  retGetReg_u8 = E_NOT_OK;
    uint8           idPinNum_u8;
    boolean         xGetRegVal_b = FALSE;

    // Check if the signal id provided to Cy327 corresponds to configured DIO abstraction signals.
    // For STMHAL, the signals configured are START and STARTLATCH, which correspond to one of the WAKi pins on HW.

    // Check for postbuild configuration valid
    if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
    {
        // Parameter check for null-parameter
        if (NULL_PTR != stSignal_pen)
        {
            switch(idSignal_u16)
            {
                case RBA_IOEXTCY327_DIO_SIGNAL_START:
                {
                    idPinNum_u8 = rba_IoExtCy327_Prv_PbConfig_pcst->
                            DioSignalConfig_cast[RBA_IOEXTCY327_DIO_SIGNAL_START].idWakPin_u8;

                    switch(idPinNum_u8)
                    {
                        case RBA_IOEXTCY327_DIOWAK_PIN1:
                        {
                            // Get CY327 WAK1 status from WAK_REG register via Bit-access API
                            retGetReg_u8 = rba_IoExtCy327_GetReg_Wak_Pin1(&xGetRegVal_b);
                        }
                        break;

                        case RBA_IOEXTCY327_DIOWAK_PIN2:
                        {
                            // Get CY327 WAK2 status from WAK_REG register via Bit-access API
                            retGetReg_u8 = rba_IoExtCy327_GetReg_Wak_Pin2(&xGetRegVal_b);
                        }
                        break;
                        case RBA_IOEXTCY327_DIOWAK_PIN3:
                        {
                            // Get CY327 WAK3 status from WAK_REG register via Bit-access API
                            retGetReg_u8 = rba_IoExtCy327_GetReg_Wak_Pin3(&xGetRegVal_b);
                        }
                        break;
                        default:
                        {
                            // This case should not be reached since based on information pushed from DIO,
                            // appropriate pin-number is generated. 0xFF is invalid condition.
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                             RBA_IOEXTCY327_INSTANCE_ID,
                                             RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                                             RBA_IOEXTCY327_E_DIOWAK_PINCFG_INVALID );
#endif
                        }
                        break;
                    }
                }
                break;
                case RBA_IOEXTCY327_DIO_SIGNAL_START_LATCH:
                {
                    idPinNum_u8 = rba_IoExtCy327_Prv_PbConfig_pcst->DioSignalConfig_cast
                         [RBA_IOEXTCY327_DIO_SIGNAL_START_LATCH - RBA_IOEXTCY327_DIO_STARTLATCH_OFFSET].idWakPin_u8;

                    switch(idPinNum_u8)
                    {
                        case RBA_IOEXTCY327_DIOWAK_PIN1:
                        {
                            // Return the latched information from REG_OV_DIAG that is stored in a
                            // Module internal variable.
                            retGetReg_u8 = rba_IoExtCy327_GetRegDio_R_Wak1_Event(&xGetRegVal_b);
                        }
                        break;

                        case RBA_IOEXTCY327_DIOWAK_PIN2:
                        {
                            // Return the latched information from REG_OV_DIAG that is stored in a
                            // Module internal variable.
                            retGetReg_u8 = rba_IoExtCy327_GetRegDio_R_Wak2_Event(&xGetRegVal_b);
                        }
                        break;
                        case RBA_IOEXTCY327_DIOWAK_PIN3:
                        {
                            // Return the latched information from REG_OV_DIAG that is stored in a
                            // Module internal variable.
                            retGetReg_u8 = rba_IoExtCy327_GetRegDio_R_Wak3_Event(&xGetRegVal_b);
                        }
                        break;
                        default:
                        {
                            // This case should not be reached since based on information pushed from DIO,
                            // appropriate pin-number is generated. 0xFF is invalid condition.
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                             RBA_IOEXTCY327_INSTANCE_ID,
                                             RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                                             RBA_IOEXTCY327_E_DIOWAK_PINCFG_INVALID );
#endif
                        }
                        break;
                    }
                break;
                }

                default:
                {
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                    // invalid signal id.
                    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                     RBA_IOEXTCY327_INSTANCE_ID,
                                     RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                                     RBA_IOEXTCY327_E_DIOWAK_SIGNAL_RANGE );
#endif
                }
                break;
            }
        }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            // Null parameter passed.
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                         RBA_IOEXTCY327_E_PARAM_NULL );
        }
#endif
    }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        // Chip not initialized.
    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                     RBA_IOEXTCY327_INSTANCE_ID,
                     RBA_IOEXTCY327_SERVICE_ID_DIOWAK_GETAPI,
                     RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

    if ( (xGetRegVal_b == FALSE) && (retGetReg_u8 == E_OK ) )
    {
        // Depending on the return status, if successful, and if bit is clear, return IDLE
        *stSignal_pen = rba_IoSigDio_stIdle_e;
        retval_u8 = E_OK;
    }
    else
    {
        if ( (xGetRegVal_b == TRUE) && (retGetReg_u8 == E_OK ) )
        {
            // Depending on the return status, if successful, and if bit is set, return ACTIVE
            *stSignal_pen = rba_IoSigDio_stActive_e;
            retval_u8 = E_OK;
        }
    }
    return (retval_u8);
}


/**
 ******************************************************************************************************************
 *    rba_IoExtCy327_DioSet
 *
 *    Interfaces to Clear the latched status of Cy327 WAKi pin.
 *
 *    Parameters :
 *    idSignal_u16 : Signal Idx as defined in rba_IoExtCy327_Cfg.h
 *    stSignal_en  : State of the CY327 WAKi latched information
 *                   0 : WAKi latched information returns OFF.
 *                   1 : WAKi latched information returns ON.
 *
 *    Return Value : Std_ReturnType
 *                    E_OK : SUCCESS
 *                  E_NOT_OK : FAILED
 *
 *******************************************************************************************************************
 */

static Std_ReturnType rba_IoExtCy327_DioSet(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                            rba_IoSigDio_stSignal_ten stSignal_en)
{

    uint8 idPinNum_u8;
    Std_ReturnType  retval_u8 = E_NOT_OK;

     // Check for postbuild configuration valid
    if ( NULL_PTR != rba_IoExtCy327_Prv_PbConfig_pcst )
    {
        if(idSignal_u16 == RBA_IOEXTCY327_DIO_SIGNAL_START_LATCH)
        {
            if(stSignal_en == rba_IoSigDio_stIdle_e)
                // The START_LATCH signal is obtained from a module internal global variable.
                // This is set when the REG_OV_DIAG corresponding to WAKi is read.
                // The module internal variable is only allowed to be cleared through this DIO set API.
            {
                idPinNum_u8 = rba_IoExtCy327_Prv_PbConfig_pcst->DioSignalConfig_cast
                     [RBA_IOEXTCY327_DIO_SIGNAL_START_LATCH - RBA_IOEXTCY327_DIO_STARTLATCH_OFFSET].idWakPin_u8;

                SchM_Enter_rba_IoExtCy327_GlobalVariables();

                if (idPinNum_u8 == RBA_IOEXTCY327_DIOWAK_PIN1)
                {
                    rba_IoExtCy327_wak1_u8 = RBA_IOEXTCY327_DIOWAK_CLR;
                    retval_u8 = E_OK;
                }

                else if (idPinNum_u8 == RBA_IOEXTCY327_DIOWAK_PIN2)
                {
                    rba_IoExtCy327_wak2_u8 = RBA_IOEXTCY327_DIOWAK_CLR;
                    retval_u8 = E_OK;
                }

                else if (idPinNum_u8 == RBA_IOEXTCY327_DIOWAK_PIN3)
                {
                    rba_IoExtCy327_wak3_u8 = RBA_IOEXTCY327_DIOWAK_CLR;
                    retval_u8 = E_OK;
                }
                else
                {
                    // Condition should not be reached; to be ensured by the PBCfg that is generating the pin-number.
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                    (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                     RBA_IOEXTCY327_INSTANCE_ID,
                                     RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                                     RBA_IOEXTCY327_E_DIOWAK_PINCFG_INVALID );
#endif
                }

                SchM_Exit_rba_IoExtCy327_GlobalVariables();
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
                rba_IoExtCy327_stDioApiOn_b = TRUE;
#endif
            }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
            else
            {
                // Requested status to be set is invalid for the signal.
                (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                                 RBA_IOEXTCY327_INSTANCE_ID,
                                 RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                                 RBA_IOEXTCY327_E_DIOWAK_SIGRQ_INVALID );
            }
#endif
        }
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
        else
        {
            // invalid signal id.
            (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                             RBA_IOEXTCY327_INSTANCE_ID,
                             RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                             RBA_IOEXTCY327_E_DIOWAK_SIGNAL_RANGE );
        }
#endif
    }
    // Postbuild configuration returns a NULL pointer.
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    else
    {
        (void)Det_ReportError( RBA_IOEXTCY327_MODULE_ID,
                         RBA_IOEXTCY327_INSTANCE_ID,
                         RBA_IOEXTCY327_SERVICE_ID_DIOWAK_SETAPI,
                         RBA_IOEXTCY327_E_SEQ_NO_INIT );
    }
#endif

    return (retval_u8);
}

/* Abstract API to set and get the latched informations for WAKi corresponding to the
 * Signals configured for use via DIO - STMHAL.
 */

/* API to get the latched information on WAK1 pin */
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak1_Event (boolean *isActive_b)
{
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_stDioApiOn_b = TRUE;
#endif

    if (rba_IoExtCy327_wak1_u8 == RBA_IOEXTCY327_WAK_SET)
    {
        *isActive_b = TRUE;
    }
    else
    {
        *isActive_b = FALSE;
    }
    return E_OK;
}

/* API to get the latched information on WAK2 pin */
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak2_Event (boolean *isActive_b)
{
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_stDioApiOn_b = TRUE;
#endif

    if (rba_IoExtCy327_wak2_u8 == RBA_IOEXTCY327_WAK_SET)
    {
        *isActive_b = TRUE;
    }
    else
    {
        *isActive_b = FALSE;
    }
    return E_OK;
}

/* API to get the latched information on WAK3 pin */
static Std_ReturnType rba_IoExtCy327_GetRegDio_R_Wak3_Event (boolean *isActive_b)
{
#if ( RBA_IOEXTCY327_CFG_DEV_ERROR_DETECT == STD_ON )
    rba_IoExtCy327_stDioApiOn_b = TRUE;
#endif

    if (rba_IoExtCy327_wak3_u8 == RBA_IOEXTCY327_WAK_SET)
    {
        *isActive_b = TRUE;
    }
    else
    {
        *isActive_b = FALSE;
    }
    return E_OK;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif /* (RBA_IOEXTCY327_CFG_DIO_API == STD_ON)      */
#endif /* (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) */
//! @}


