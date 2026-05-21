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


/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "rba_IoSigDio_DioOverAdc.h"
#include "rba_IoSigDio_Prv.h"
#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || \
    (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || \
    (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif


#if (RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define  RBA_IOSIGDIO_START_SEC_VAR_CLEARED_32
#include RBA_IOSIGDIO_CFG_MEMMAP_H

// Stores the digital state of each DioOverAdc signal as bit information (max. 32 signals possible)
static uint32 rba_IoSigDio_Prv_stSignalDioOverAdc_u32;

#define  RBA_IOSIGDIO_STOP_SEC_VAR_CLEARED_32
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CONST_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

const rba_IoSigDio_DeviceInterface_tst rba_IoSigDio_DioOverAdcInterface_cst =
{
    &rba_IoSigDio_GetAdc,
    &rba_IoSigDio_SetAdc,
    &rba_IoSigDio_SwitchOffAdc,
    &rba_IoSigDio_SetDirAdc
};

#define  RBA_IOSIGDIO_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define  RBA_IOSIGDIO_START_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

/*!
 * \brief Returns the state of the specified analogue input.
 *
 * This function synchronously reads the state of the specified digital input signal of the ECU. This functions
 * supports the use of digital signals connected to analogue inputs. The digital input signal is connected to an
 * ADC channel and the resulting analogue value is compared against two adjustable thresholds (active and idle).
 * These thresholds are used to provide a hysteresis function to set the state of the digital signal to active, in
 * case the read analogue value is equal or higher than the "active threshold". In case the value is less or equal than
 * the "idle threshold" the signal state is set to idle. In case the value is in between the "active" and "idle
 * threshold" the signal state remains unchanged as of the previous call of the function.
 *
 * \param [in]  idSignal_u16 Identifies the ECU input pin whose state shall be read
 * \param [out] stSignal_pu8 Pointer to the variable which receives the ECU pin's logical state
 *
 * \retval E_OK      Signal State is valid
 * \retval E_NOT_OK  Signal State is invalid
 */

Std_ReturnType rba_IoSigDio_GetAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten *stSignal_pen)
{

#if (RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS > 0)

    uint32 stSignalDioOverAdc_u32;
    rba_IoSigDio_idSignal_tu16 idSignal_DioOverAdc_u16;
    rba_IoSigAdc_stSignal_ts16 stSignal_s16 = (sint16)0;
    Std_ReturnType retVal = E_OK;

    // Check for idSignal to be less than the number of configured DioOverAdc signals.
    // The number of DioOverAdc signals is limited to 32, because signal state
    // is stored as bit information to an unit32 variable.
    // The code generator checks the number of configured DioOverAdc signals and will abort
    // the build process with a error message in case the number of signals exceeds 32.
    if (idSignal_u16 >= RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS)
    {
# if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                               RBA_IOSIGDIO_INSTANCE_ID,
                               RBA_IOSIGDIO_SERVICE_ID_GET_ADC,
                               RBA_IOSIGDIO_E_PARAM_SIGNAL);
# endif
        retVal = E_NOT_OK;
    }
    else
    {
        // Get the rba_IoSigAdc signal ID
        idSignal_DioOverAdc_u16 = rba_IoSigDio_DioOverAdc_ConfigSet_acst[idSignal_u16];

        // Read the analogue value of the specified signal.
        // A check of the return value is not required, because the return value stSignal_s16
        // of rba_IoSigAdc_GetRation is not known. E_NOT_OK will returned in case of failed function call.
        retVal = rba_IoSigAdc_GetRatio(idSignal_DioOverAdc_u16, &stSignal_s16);

        // Read the signal state from last call of this function.
        stSignalDioOverAdc_u32 = rba_IoSigDio_Prv_stSignalDioOverAdc_u32;

        // Compare the analogue value against the active threshold
        if (stSignal_s16 >= RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_ACTIVE)
        {
            *stSignal_pen = rba_IoSigDio_stActive_e;
            // Check if the signal state is different to the state since the last call of this function.
            // In case there is no difference, update of state variable with IR locking is avoided
            // to keep code execution time low.
            if (!Bfx_GetBit_u32u8_u8(stSignalDioOverAdc_u32, (uint8)idSignal_u16))
            {
                // Lock the global bitfield due to read-modify-write access
                SchM_Enter_rba_IoSigDio_GlobalVariables();
                Bfx_SetBit_u32u8(&rba_IoSigDio_Prv_stSignalDioOverAdc_u32, (uint8)idSignal_u16);
                SchM_Exit_rba_IoSigDio_GlobalVariables();
            }
        }
        else
        {
            // Compare the analogue value against the idle threshold
            if (stSignal_s16 <= RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_IDLE)
            {
                *stSignal_pen = rba_IoSigDio_stIdle_e;
                // Check if the signal state is different to the state since the last call of this function.
                // In case there is no difference, update of state variable with IR locking is avoided
                // to keep code execution time low.
                if (Bfx_GetBit_u32u8_u8(stSignalDioOverAdc_u32, (uint8)idSignal_u16))
                {
                    // Lock the global bitfield due to read-modify-write access
                    SchM_Enter_rba_IoSigDio_GlobalVariables();
                    Bfx_ClrBit_u32u8(&rba_IoSigDio_Prv_stSignalDioOverAdc_u32, (uint8)idSignal_u16);
                    SchM_Exit_rba_IoSigDio_GlobalVariables();
                }
            }
            else
            {
                // Update the state of the signal as of the previous call
                if (Bfx_GetBit_u32u8_u8(stSignalDioOverAdc_u32, (uint8)idSignal_u16))
                {
                    *stSignal_pen = rba_IoSigDio_stActive_e;
                }
                else
                {
                    *stSignal_pen = rba_IoSigDio_stIdle_e;
                }
            }
        }
    }
#else  //(RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS > 0)

    Std_ReturnType retVal = E_NOT_OK;
    *stSignal_pen = rba_IoSigDio_stIdle_e;              // not used, because no signals are configured
    (void) idSignal_u16;                                // not used, because no signals are configured
    (void) rba_IoSigDio_Prv_stSignalDioOverAdc_u32;     // not used, because no signals are configured

#endif //(RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS > 0)

    return retVal;
}

/*!
 * \brief Dummy function for compatiblity reasons
 *
 * SetAdc is just a dummy interface function for compatibility reasons.
 *
 * \param [in] idSignal_u16 Dummy parameter
 * \param [in] stSignal_u8  Dummy parameter
 *
 * \retval E_NOT_OK  Invalid call of this function
 */

Std_ReturnType rba_IoSigDio_SetAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16, rba_IoSigDio_stSignal_ten stSignal_en)
{
    (void) idSignal_u16;    // Parameter unused
    (void) stSignal_en;     // Parameter unused
    // SetAdc is just a dummy interface function for compatibility reasons.
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
    (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                           RBA_IOSIGDIO_INSTANCE_ID,
                           RBA_IOSIGDIO_SERVICE_ID_SET_ADC,
                           RBA_IOSIGDIO_E_FUNC_INVALID_CALL);
#endif
    // Just return an error indication but do nothing else.
    return E_NOT_OK;
}

/*!
 * \brief Dummy function for compatiblity reasons
 *
 * SwitchOffAdc is just a dummy interface function for compatibility reasons.
 *
 * \param [in] idSignal_u16 Dummy parameter
 *
 * \retval E_NOT_OK  Invalid call of this function
 */

Std_ReturnType rba_IoSigDio_SwitchOffAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16)
{
    (void) idSignal_u16; // Parameter unused

    // SwitchOffAdc is just a dummy interface function for compatibility reasons.
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
    (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                           RBA_IOSIGDIO_INSTANCE_ID,
                           RBA_IOSIGDIO_SERVICE_ID_SWITCH_OFF_ADC,
                           RBA_IOSIGDIO_E_FUNC_INVALID_CALL);
#endif
    // Just return an error indication but do nothing else.
    return E_NOT_OK;
}

/*!
 * \brief Dummy function for compatiblity reasons
 *
 * SwitchOffAdc is just a dummy interface function for compatibility reasons.
 *
 * \param [in] idSignal_u16    Dummy parameter
 * \param [in] stDirection_en  Dummy parameter
 *
 * \retval E_NOT_OK  Invalid call of this function
 */


Std_ReturnType rba_IoSigDio_SetDirAdc(rba_IoSigDio_idSignal_tu16 idSignal_u16,
                                      rba_IoSigDio_stDirection_ten stDirection_en)
{
    (void) idSignal_u16;    // Parameter unused
    (void) stDirection_en;  // Parameter unused

    // SetDirAdc is just a dummy interface function for compatibility reasons.
#if (RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT == STD_ON)
    (void) Det_ReportError(RBA_IOSIGDIO_MODULE_ID,
                           RBA_IOSIGDIO_INSTANCE_ID,
                           RBA_IOSIGDIO_SERVICE_ID_SET_DIR_ADC,
                           RBA_IOSIGDIO_E_FUNC_INVALID_CALL);
#endif
    // Just return an error indication but do nothing else.
    return E_NOT_OK;
}

#define  RBA_IOSIGDIO_STOP_SEC_CODE
#include RBA_IOSIGDIO_CFG_MEMMAP_H

#endif //(RBA_IOSIGDIO_CFG_MODULE_ACTIVE == STD_ON)
