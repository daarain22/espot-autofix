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
#include "rba_IoDiagHbr.h"

#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )

#include "Rte_rba_IoDiagHbr.h"
#include "rba_IoDiagHbr_Prv.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/

#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

/*!
 ***************************************************************************************************
 * \rba_IoDiagHbr_GetDiagInfo
 * \brief This function is used to read the diagonsic information of the H-Bridge.
 *
 * It indicates the error status, tested status and the test-pulse status both during the normal
 * mode and the test-pulse mode. Also it provides switch off mode Diagnosis status at driver and
 * some additional information related to H-Bridge.
 * The result pointer information is bit-coded and once the information is
 * read through this interface, the internal buffers of the device driver holding the information are
 * cleared. If there is a requirement to clear the error info status in-side driver then, call this
 * function and discard the return value.
 *
 * \param[in]       idSignal_cu16    Identifier of the Hbr signal for which diag info is needed.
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
 *                | Test Pulse state                        COM Error
 *                | ----------------                        |
 *                | Finished since last call                | Information bits
 *                | | Running                               | ----------
 *                | | | Requested                           | CR
 *                | | | | Aborted                           | | CL
 *                | | | | |                                 | | |
 *                | | | | |   SwitchOff mode Diag state     | | |
 *                | | | | |   ---------                     | | | Error bits
 *                | | | | |   Requested                     | | | -----------------
 *                | | | | |   | Aborted                     | | | UV
 *                | | | | |   | |                           | | | | OT
 *                | | | | |   | |   TestedFlags             | | | | | OL
 *                | | | | |   | |   -----------             | | | | | | SCOL
 *                | | | | |   | |   OT                      | | | | | | | SCG - OUT2
 *                | | | | |   | |   | OL                    | | | | | | | | SCB - OUT2
 *                | | | | |   | |   | | SCOL                | | | | | | | | | SCG - OUT1
 *                | | | | |   | |   | | | SCG2              | | | | | | | | | | SCB - OUT1
 *                | | | | |   | |   | | | | SCB2            | | | | | | | | | | |
 *                | | | | |   | |   | | | | | SCG1          | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | SCB1        | | | | | | | | | | |
 *                | | | | |   | |   | | | | | | |           | | | | | | | | | | |
 *                V V V V V   V V   V V V V V V V           V V V V V V V V V V V
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 * Retval_u32    | | | | | |0| | |0| | | | | | | |0|0|0|0|0| | | | | | | | | | | | valReturn
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....                          ...7 6 5 4 3 2 1 0 *
 * More information on bit31: This bit is set when atleast one of the following conditions is satisfied
 *      ++ Change in test pulse state since last call
 *      ++ Unsuccessful communication with the chip since last call (COM Error is set in this case)
 *      ++ Successful communication with the chip since last call (COM error is not set,
 *         Error and info bits are updated since last call- but this does not imply that there is an error)
 *   It's set atleast every 10ms (considering the device driver process is scheduled in 10ms raster) unless
 *   monitoring is active.
 ***************************************************************************************************
 */
/* MISRA RULE 16.4 VIOLATION: signal id parameter name differs from RTE generated name as it's defined as
 * port-defined argument value */
FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_GetDiagInfo(
        const uint16 idSignal_cu16,
        const rba_IoDiagHbr_stDiagMode_tu8 stDiagMode_cu8,
        CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stDiagInfo_cpu32
    )
{
    Std_ReturnType stRetVal;   /* Local variable for return value of this function*/
    uint16         numDiagSig_u16; /* Local variable for Diagosis Signal */
    rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en; /* Local variable for diagnosis mode */

    stRetVal = E_NOT_OK; /* Initialise return value to "Result pointer contains an invalid value" */
    stDiagMode_en = rba_IoDiagHbr_stNormDiag_e; /* Initialising diagnosis mode as cyclic result */

    if ( NULL_PTR != rba_IoDiagHbr_Prv_PbConfig_pcst )
    {
        /* check NULL output pointer */
        if( NULL_PTR != stDiagInfo_cpu32 )
        {
            /* Initialising result to "no information" */
            *stDiagInfo_cpu32 = RBA_IODIAGHBR_RB_NODIAGINFO;

            /* check range of the Signal Id*/
            if ( RBA_IODIAGHBR_SIG_ID_IS_IN_RANGE( idSignal_cu16 ))
            {
                /* get diagnosis signal number */
                numDiagSig_u16 = rba_IoDiagHbr_Prv_PbConfig_pcst->hbrSignalConfig_cpcau16[ idSignal_cu16 ];

                /* check diagnosis mode */
                if( ( RBA_IODIAGHBR_DIAGMODE_NORMAL == stDiagMode_cu8 )
                        || ( RBA_IODIAGHBR_DIAGMODE_TESTPULSE == stDiagMode_cu8 ) )
                {
                    if( RBA_IODIAGHBR_DIAGMODE_NORMAL != stDiagMode_cu8 )
                    {
                        stDiagMode_en = rba_IoDiagHbr_stTestPulseDiag_e;
                    }
                    else
                    {
                        /* nothing to do */
                    }

                    /* Call GetDiagInfo function of the corresponding driver for the particular powerstage */
                    stRetVal = rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].
                               adrDevIf_cpcst->GetDiagInfo_pfct(
                               rba_IoDiagHbr_DiagSignalConfig_cast[ numDiagSig_u16 ].idxIoExtSig_cu16,
                               stDiagMode_en,
                               stDiagInfo_cpu32 );
                }
                else
                {
                    /* diagnosis mode is invalid */
                    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GETDIAGINFO,
                            RBA_IODIAGHBR_E_PARAM_INVLDDIAGMODE)
                }

            }
            else
            {
                /* Signal Id out of range */
                RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GETDIAGINFO,
                        RBA_IODIAGHBR_E_PARAM_INVLDSIGIDX)
            }
        }
        else
        {
            /* output pointer is NULL */
            RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GETDIAGINFO,
                    RBA_IODIAGHBR_E_PARAM_NULLPOINTER)

        }
    }
    else
    {
        /* no post build config set selected */
        RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GETDIAGINFO,
                RBA_IODIAGHBR_E_PARAM_NOINIT)
    }

    return (stRetVal);

}

#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H

#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */

