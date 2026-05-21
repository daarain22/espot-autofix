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
#include "rba_IoDiagAdapt_PwmOut.h"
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
 * \brief Legacy API which returns content of PWM output diagnosis register
 *
 * \param idxArr PWM output signal to read from
 *
 * \return Content of the diagnosis register read from idxArr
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
 * Inside PwmOut_GetErrorInfo() functions of COMP rba_IoDiagPs are used. In case those functions return E_NOT_OK
 * the return value of PwmOut_GetErrorInfo() will be '0'. This indicates to the caller that there is no new error
 * information. Additionally all errors are NOT testable because the tested flags are set to '0'.
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) PwmOut_GetErrorInfo( Pwmout_signal_t idSignal_u16 )
{
    uint32 xReturnValue_u32 = 0uL;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( idSignal_u16, RBA_IODIAGPS_SIGTYPE_PWM, TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( idSignal_u16, RBA_IODIAGPS_SIGTYPE_PWM, &xReturnValue_u32 );

    if (( E_OK == retTmp1_u8 ) && ( E_OK == retTmp2_u8 ))
    {
        /* Convert into legacy return */
        xReturnValue_u32 = rba_IoDiagAdapt_ConvertNewDiagInfoMask2Legacy( xReturnValue_u32 );
    }
    else
    {
        /* something before went wrong - call Det */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PWM_GEI, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return xReturnValue_u32;
}

/*!
 * \brief Request a test pulse
 *
 * This function requests a test pulse.
 *
 * \param idxArr PWM output signal for which test pulse is requested
 *
 * \return 0 (ok) or 3 (test pulse not possible (occupied))
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) PwmOut_TstImp( Pwmout_signal_t idSignal_u16 )
{
    /* uint32 data type used here as this is also used in the Mx17 function */
    uint32 xTmp_u32 = 0x00000003uL;

    if ( E_OK == rba_IoDiagPs_ExeTstPls( idSignal_u16, RBA_IODIAGPS_SIGTYPE_PWM ))
    {
        xTmp_u32 = 0x00000000uL;
    }
    else
    {
        /* something before went wrong - call Det */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PWM_TI, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return xTmp_u32;
}

/**
 ***************************************************************************************************
 * Resets the internal buffered error information.
 *
 * The interface routine calls a ClearErr() function of the external device driver. The name
 * and the parameter for the peripheral ClearErr() function is given by configuration. Called
 * function resets the internal buffered error information.
 *
 * \param      idxSignal          signal structure array index
 * \return     void
 ***************************************************************************************************
 */
FUNC(void, RBA_IODIAGADAPT_CODE) PwmOut_ClearErr( Pwmout_signal_t idSignal_u16 )
{
    uint32 errInfo_u32 = 0;

    /*
     * Deactivate Diagnosis - only GetErrorInfo will be called
     * THEN call diagnosis function - will call correct GetErrorInfo of device
     */
    Std_ReturnType retTmp1_u8 = rba_IoDiagPs_CfgSigDiagDisbl( idSignal_u16, RBA_IODIAGPS_SIGTYPE_PWM, TRUE );
    Std_ReturnType retTmp2_u8 = rba_IoDiagPs_ExeElecDiag( idSignal_u16, RBA_IODIAGPS_SIGTYPE_PWM, &errInfo_u32 );

    if (( E_OK != retTmp1_u8 ) || ( E_OK != retTmp2_u8 ))
    {
        /* something is wrong - call Det */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_PWM_CE, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }
}


#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */


/*
*! @}
*/
