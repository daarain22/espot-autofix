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
*! \rba_comp rba_IoDiagAdapt
*! @{
**********************************************************************************************************************
*/


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "rba_IoDiagAdapt_Dio.h"
#include "rba_IoDiagAdapt_Prv.h"


#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )


#define RBA_IODIAGADAPT_START_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H
/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
/*!
 * \brief Legacy API which returns content of DIO output diagnosis register
 *
 * \param xSignal Dio output signal to read from
 *
 * \return Content of the diagnosis register read from xSignal
 *
 * This function returns content of diagnosis register since the last call of this function.
 * After reading the content of the diagnosis register is cleared.
 *
 * The content of the diagnosis register looks like:
 *
 *   updated since last call
 *   | testimpulse finished
 *   | | testimpulse running
 *   | | | testimpulse requested
 *   | | | | central error flag
 *   | | | | | central overtemp. flag              Errors:
 *   | | | | | |                                   Frequency drift (not supported)
 *   | | | | | | diag running(for tst verify)      | SPI error
 *   | | | | | | | diag requested (for tst verify) | | COM error
 *   | | | | | | | |                               | | | open load (OL)
 *   | | | | | | | |       TestedFlags:            | | | | overload
 *   | | | | | | | |       FD                      | | | | | short to batt
 *   | | | | | | | |       | OL                    | | | | | or overtemperature (SCB || OT)
 *   | | | | | | | |       | | OT                  | | | | | | overtemperature (OT)
 *   | | | | | | | |       | | | SCG               | | | | | | | short to ground (SCG)
 *   | | | | | | | |       | | | | SCB             | | | | | | | | short to batt (SCB)
 *   | | | | | | | |       | | | | |               | | | | | | | | |
 *   V V V V V V V V       V V V V V               V V V V V V V V V
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+ 32-bit
 *  |N| | | | | | | |0|0|0| | | | | |0|0|0|0|0|0|0| | | | | | | | | | valReturn
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |       |       |       |       |       |       |       |       |
 *  3130292827262524....                         ..8 7 6 5 4 3 2 1 0
 *
 * Inside Dio_GetErrorInfo() functions of COMP rba_IoDiagPs are used. In case those functions return E_NOT_OK the
 * return value of Dio_GetErrorInfo() will be '0'. This indicates to the caller that there is no new error
 * information. Additionally all errors are NOT testable because the tested flags are set to '0'.
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_GetErrorInfo( Dio_Signal_t idSignal_u16 )
{
    /* value 0 means
     * - no tested flags set -> error information is not valid
     * - new flag cleared -> no new information in this error information
     * With this value the caller will take no actions
     */
    uint32 xReturn_u32 = 0uL;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, &xReturn_u32 );

    if (( E_OK == retTmp1_u8 ) && ( E_OK == retTmp2_u8 ))
    {
        /* Convert into legacy return */
        xReturn_u32 = rba_IoDiagAdapt_ConvertNewDiagInfoMask2Legacy( xReturn_u32 );
    }
    else
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_DIO_GEI, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return xReturn_u32;
}


/*!
 * \brief Request a test pulse
 *
 * This function requests a test pulse.
 *
 * \param xSignal Dio output signal for which test pulse is requested
 *
 * \return 0 (ok) or 3 (testimpulse not possible (occupied))
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_TstImp( Dio_Signal_t idSignal_u16 )
{
    /* uint32 datatype used here as this is also used in the Mx17 function */
    uint32 xReturn_u32 = 0x00000003uL;

    if ( E_OK == rba_IoDiagPs_ExeTstPls( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO ))
    {
        xReturn_u32 = 0x00000000uL;
    }
    else
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_DIO_TI_TIF, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return xReturn_u32;
}


/*!
 * \brief Request a test pulse
 *
 * This function requests a test pulse.
 *
 * \param xSignal Dio output signal for which test pulse is requested
 *
 * \return 0 (ok) or 3 (testimpulse not possible (occupied))
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_TstImpFunc( Dio_Signal_t idSignal_u16 )
{
    return Dio_TstImp( idSignal_u16 );
}


/*!
 * \brief Legacy API which returns content of DIO output diagnosis register
 *
 * \param xSignal Dio output signal to read from
 *
 * \return Content of the diagnosis register read from xSignal
 *
 * This function returns content of diagnosis register since the last call of this function.
 * After reading the content of the diagnosis register is cleared.
 *
 * The content of the diagnosis register looks like:
 *
 *   updated since last call
 *   | testimpulse finished
 *   | | testimpulse running
 *   | | | testimpulse requested
 *   | | | | central error flag
 *   | | | | | central overtemp. flag              Errors:
 *   | | | | | |                                   Frequency drift (not supported)
 *   | | | | | | diag running(for tst verify)      | SPI error
 *   | | | | | | | diag requested (for tst verify) | | COM error
 *   | | | | | | | |                               | | | open load (OL)
 *   | | | | | | | |       TestedFlags:            | | | | overload
 *   | | | | | | | |       FD                      | | | | | short to batt
 *   | | | | | | | |       | OL                    | | | | | or overtemperature (SCB || OT)
 *   | | | | | | | |       | | OT                  | | | | | | overtemperature (OT)
 *   | | | | | | | |       | | | SCG               | | | | | | | short to ground (SCG)
 *   | | | | | | | |       | | | | SCB             | | | | | | | | short to batt (SCB)
 *   | | | | | | | |       | | | | |               | | | | | | | | |
 *   V V V V V V V V       V V V V V               V V V V V V V V V
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+ 32-bit
 *  |N| | | | | | | |0|0|0| | | | | |0|0|0|0|0|0|0| | | | | | | | | | valReturn
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |       |       |       |       |       |       |       |       |
 *  3130292827262524....                         ..8 7 6 5 4 3 2 1 0
 *
 * Inside Dio_GetErrorInfoFunc() functions of COMP rba_IoDiagPs are used. In case those functions return E_NOT_OK the
 * return value of Dio_GetErrorInfoFunc() will be '0'. This indicates to the caller that there is no new error
 * information. Additionally all errors are NOT testable because the tested flags are set to '0'.
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) Dio_GetErrorInfoFunc( Dio_Signal_t idSignal_u16 )
{
    /* value 0 means
     * - no tested flags set -> error information is not valid
     * - new flag cleared -> no new information in this error information
     * With this value the caller will take no actions
     */
    uint32 xRet_u32 = 0uL;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, &xRet_u32 );

    if (( E_OK == retTmp1_u8 ) && ( E_OK == retTmp2_u8 ))
    {
        /* Convert into legacy return */
        xRet_u32 = rba_IoDiagAdapt_ConvertNewDiagInfoMask2Legacy( xRet_u32 );
    }
    else
    {
        /* something went wrong before - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_DIO_GEIF, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return xRet_u32;
}

/*!
 * \brief Resets the internal buffered error information.
 *
 * This function calls the specific ClearErr() function of external device
 * for the given signal. After the function call the diagnosis register content
 * of the signal is reset.
 *
 * \param xSignal Dio output signal for which ClearErr() function is called.
 */
FUNC(void, RBA_IODIAGADAPT_CODE) Dio_ClearErr( Dio_Signal_t idSignal_u16 )
{
    uint32 errInfo_u32 = 0;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     * Output is discarded - but GetErrorInfo call clears driver diagnosis register
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( idSignal_u16, RBA_IODIAGPS_SIGTYPE_DIO, &errInfo_u32 );

    if (( E_OK != retTmp1_u8 ) || ( E_OK != retTmp2_u8 ))
    {
        /* something is wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_DIO_CE, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }
}


#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


/*
*! @}
*/
