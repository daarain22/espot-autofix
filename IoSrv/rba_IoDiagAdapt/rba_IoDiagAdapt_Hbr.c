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
#include "rba_IoDiagAdapt_Hbr.h"
#include "rba_IoDiagAdapt_Prv.h"


#if( RBA_IODIAGHBR_CFG_MODULE_ACTIVE == STD_ON )


#define RBA_IODIAGADAPT_START_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H
/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
/**
 ***************************************************************************************************
 * Returns the error information of the signal.
 *
 * The errors are summed up since the last call of the routine and cleared after read. The error
 * information is not directly from the hardware but from a RAM mirror which is updated in
 * background by a scheduled process. So the returned value is not the current value, but the last
 * updated value.
 *
 * \param  signal    Name of signal used for looking up the correct routing
 * \param  swtDiagInfoSel_b Switch to select between Normal diagnosis info
 *                       and test pulse diagnosis information.
 *                       TRUE: Normal Diagnosis Info
 *                       FALSE: Test Pulse Info
 * \return Returns error information of the signal. The return value is a uint32 which is
 *         bit coded. Not used bits are filled with 0. The caller must map out the not
 *         used bits to be future safe.
 *
 * Bit masks for the return error:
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
 *               | | | | | |0| | |0| | | | | | | |0|0|0|0|0| | | | | | | | | | | |
 *               +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *               |       |       |       |       |       |       |       |       |
 *               3130292827262524....                          ...7 6 5 4 3 2 1 0
 *
 *
 ***************************************************************************************************
 */
FUNC(uint32, RBA_IODIAGADAPT_CODE) Hbr_GetDiagInfo( Hbr_Signal_t idSignal_u16, boolean swtDiagInfoSel_b )
{
    uint32 stRetVal_u32 = 0;             /* Local variable for return value */

    /* Call function of "rba_IoDiagHbr" to get the error information */
    if ( E_OK != rba_IoDiagHbr_GetDiagInfo ( idSignal_u16,
                                             (FALSE == swtDiagInfoSel_b)
                                             ? RBA_IODIAGHBR_DIAGMODE_TESTPULSE : RBA_IODIAGHBR_DIAGMODE_NORMAL,
                                             &stRetVal_u32 ))
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_HBR_GDI, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return stRetVal_u32;
}


/**
 ***************************************************************************************************
 * User interface for requesting the test pulse.
 *
 * With this function a test pulse is requested. The Parameter 'signal' is equivalent to the
 * signal name.
 *
 * \param  signal Name of signal used for looking up the correct routing
 * \return Returns the value (TRUE/FALSE) depending on if requested test pulse is started or not
 *         TRUE :- Test-pulse started,
 *         FALSE:- Test-pulse not allowed. (For ex.: When monitoring is active.)
 ***************************************************************************************************
 */
FUNC(boolean, RBA_IODIAGADAPT_CODE) Hbr_ReqTstPulse( Hbr_Signal_t idSignal_u16 )
{
    boolean stRetVal_b = FALSE;       /* Local variable for return value */

    /* Call function of "rba_IoDiagHbr" to request Test pulse */
    if ( E_OK == rba_IoDiagHbr_ReqTstPls( idSignal_u16 ))
    {
        stRetVal_b = TRUE;
    }
    else
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_HBR_RTP, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return stRetVal_b;
}


/**
 ***************************************************************************************************
 * The interface is used to start the Diagnosis by switching off the H-Bridge
 *
 * This function switches off the H-Bridge to start diagnsosis. Parameter 'signal' is equivalent
 * to the signal name.
 *
 * \param  signal Name of signal used for looking up the correct routing
 * \return Returns the value (TRUE/FALSE) depending on requested diagnosis is started or not
 *         TRUE  : SwitchOff mode diagnosis started
 *         FALSE : SwitchOff mode diagnosis not started
 ***************************************************************************************************
 */
FUNC(boolean, RBA_IODIAGADAPT_CODE) Hbr_ReqSwtOffMode_Diag( Hbr_Signal_t idSignal_u16 )
{
    /* Local variable for return value */
    boolean stRetVal_b = FALSE;

    /* Call function of "rba_IoDiagHbr" to request start of "switch off mode diagnosis" */
    if ( E_OK == rba_IoDiagHbr_ReqSwtOffModeDiag (idSignal_u16))
    {
        stRetVal_b = TRUE;
    }
    else
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_HBR_RSOM, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return stRetVal_b;
}

/**
 ***************************************************************************************************
 * Return value indicates the error which caused the H-Bridge switch-off
 *
 * The interface return value indicates the error which caused the switch-off to start diagnosis.
 * Parameter 'signal' is equivalent to the signal name.
 *
 * \param   signal Name of signal used for looking up the correct routing
 * \return  Returns 0x00: No Switch-off diagnosis required or error condition
 *                  0x01: Switch-off diagnosis required for OL detection
 *                  0x02: Switch-off diagnosis required for SCG detection
 *                  0x04: Switch-off diagnosis required for SCB detection
 *                  0x08: Switch-off diagnosis required for SCOL detection
 ***************************************************************************************************
 */
FUNC(uint8, RBA_IODIAGADAPT_CODE) Hbr_StSwtOffModeDiag( Hbr_Signal_t idSignal_u16 )
{
    /* Local variable for return value */
    uint8 stRetVal_u8 = 0x00;

    /* Call function of "rba_IoDiagHbr" which returns whether switch off mode diagnosis is required for
    detection of any error*/
    if ( E_OK != rba_IoDiagHbr_SwtOffModeDiagReqd( idSignal_u16, &stRetVal_u8 ))
    {
        /* something before went wrong - call DET */
        RBA_IODIAGADAPT_DET_REPORTERROR( RBA_IODIAGADAPT_SERVICE_ID_HBR_SSOMD, RBA_IODIAGADAPT_E_PARAM_INTERNAL )
    }

    return stRetVal_u8;
}


#define RBA_IODIAGADAPT_STOP_SEC_CODE
#include RBA_IODIAGADAPT_MEMMAP_H


#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */


/*
*! @}
*/
