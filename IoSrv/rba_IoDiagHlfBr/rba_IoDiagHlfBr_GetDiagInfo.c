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
 *
 *************************************************************************
 </RBHead>*/

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagHlfBr.h"

#if( RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagHlfBr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHLFBR_START_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHlfBr_GetDiagInfo
 * \brief This function is used to read the diagonsic information of HlfBr signal.
 *
 * It indicates the error status, tested status and the test-pulse status both during the normal
 * mode and the test-pulse mode. It also provides switch off mode Diagnosis status at driver and
 * some additional information related to HlfBr signal.
 * The result pointer information is bit-coded. Whenever the information is
 * read through this interface, the internal buffers of the device driver holding the information are
 * cleared. If there is a requirement to clear the error info status in-side driver, call this
 * function and discard the return value.
 *
 * \param[in]       idSignal_cu16    Identifier of the HlfBr signal for which diag info is needed.
 * \param[in]       stDiagMode_cen   Mode (normal/test pulse).
 * \param[in, out]  stDiagInfo_cpu32 Result pointer.
 *
 * \retval E_OK     Result pointer contains a    valid value.
 * \retval E_NOT_OK Result pointer contains an invalid value.
 *
 * stDiagInfo_cpu32:
 *
 *                New information is available since last call
 *                |
 *                |
 *                | Test Pulse state
 *                | ----------------
 *                | Finished since last call
 *                | | Running
 *                | | | Requested
 *                | | | | Aborted
 *                | | | | |
 *                | | | | |
 *                | | | | |
 *                | | | | |                                 TW
 *                | | | | | SwitchOff mode Diag state       | CR
 *                | | | | | -----------------               | | CL
 *                | | | | | Requested                       | | |   COM Error
 *                | | | | | | Aborted                       | | |   |
 *                | | | | | | |                             | | |   | Error bits
 *                | | | | | | |                             | | |   | -----------------
 *                | | | | | | |                             | | |   | UV
 *                | | | | | | |                             | | |   | | OT
 *                | | | | | | |                             | | |   | | | OL
 *                | | | | | | |           TestedFlags       | | |   | | | | SCAL
 *                | | | | | | |           -----------       | | |   | | | | | SCG
 *                | | | | | | |           OL                | | |   | | | | | | SCB
 *                | | | | | | |           | SCAL            | | |   | | | | | | |
 *                | | | | | | |           | | SCG           | | |   | | | | | | |
 *                | | | | | | |           | | | SCB         | | |   | | | | | | |
 *                | | | | | | |           | | | |           | | |   | | | | | | |
 *                V V V V V V V           V V V V           V V V   V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * Retval_u32    | | | | | | | |0|0|0|0|0| | | | |0|0|0|0|0| | | |0| | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               31302928272625...                      ...10 9 8 7 6 5 4 3 2 1 0 *
 *
 *   It's set atleast every 10ms (considering the device driver process is scheduled in 10ms raster) unless
 *   monitoring is active.
 ***************************************************************************************************
 */
FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_GetDiagInfo(
        const rba_IoSigHlfBr_idSignal_tu16 idSignal_cu16,
        const rba_IoDiagHlfBr_stDiagMode_tu8 stDiagMode_cu8,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stDiagInfo_cpu32
    )
{
    Std_ReturnType stRetVal; /* Local variable for return value of this function*/
    uint16 numDiagSig_u16; /* Local variable for diagnosis signal */
    rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en; /* Local variable for diagnosis mode */

    stRetVal = E_NOT_OK; /* Initialise return value to "Result pointer contains an invalid value" */
    stDiagMode_en = rba_IoDiagHlfBr_stNormDiag_e; /* Initialising diagnosis mode as cyclic result */

    /* check diagnosis mode */
    if( ( RBA_IODIAGHLFBR_DIAGMODE_NORMAL == stDiagMode_cu8 )
            || ( RBA_IODIAGHLFBR_DIAGMODE_TESTPULSE == stDiagMode_cu8 ) )
    {
        if( RBA_IODIAGHLFBR_DIAGMODE_NORMAL != stDiagMode_cu8 )
        {
            stDiagMode_en = rba_IoDiagHlfBr_stTestPulseDiag_e;
        }

        stRetVal = E_OK;
    }
    else
    {
        /* diagnosis mode is invalid */
        RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_GETDIAGINFO,
                RBA_IODIAGHLFBR_E_PARAM_INVLDDIAGMODE)
    }

    if ( (NULL_PTR != rba_IoDiagHlfBr_Prv_PbConfig_pcst)
            && (E_NOT_OK != stRetVal) )
    {
        /* set the returned value to error value for other checks */
        stRetVal = E_NOT_OK;

        /* check NULL output pointer */
        if( NULL_PTR != stDiagInfo_cpu32 )
        {
            /* check range of the Signal Id*/
            if ( RBA_IODIAGHLFBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
            {
                /* get diagnosis signal number */
                numDiagSig_u16 = rba_IoDiagHlfBr_Prv_PbConfig_pcst->hlfBrSignalConfig_cpcau16[ idSignal_cu16 ];

                /* Call GetDiagInfo function of the corresponding driver for the particular powerstage */
                stRetVal = rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                           adrDevIf_cpcst->GetDiagInfo_pfct(
                           rba_IoDiagHlfBr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16,
                           stDiagMode_en,
                           stDiagInfo_cpu32 );
            }
            else
            {
                /* Signal Id out of range */
                RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_GETDIAGINFO,
                        RBA_IODIAGHLFBR_E_PARAM_INVLDSIGIDX)
            }
        }
        else
        {
            /* output pointer is NULL */
            RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_GETDIAGINFO,
                    RBA_IODIAGHLFBR_E_PARAM_NULLPOINTER)
        }
    }
    else
    {
        /* Make sure that Det report is called only once */
        if( (NULL_PTR == rba_IoDiagHlfBr_Prv_PbConfig_pcst)
                && (E_NOT_OK != stRetVal) )
        {
            /* Set E_NOT_OK due to NULL pointer to postbuild configset */
            stRetVal = E_NOT_OK;

            /* no post build config set selected */
            RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_GETDIAGINFO,
                    RBA_IODIAGHLFBR_E_PARAM_NOINIT)
        }
    }

    return (stRetVal);

}

#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H

#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

