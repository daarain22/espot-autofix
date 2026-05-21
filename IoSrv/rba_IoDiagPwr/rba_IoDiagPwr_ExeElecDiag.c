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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPwr.h"

#if( RBA_IODIAGPWR_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPwr_Prv.h"

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
/* array of pointers to functions returning Std_ReturnType */
static CONST( rba_IoDiagPwr_xExeElecDiag_tpfct, AUTOMATIC )rba_IoDiagPwr_Prv_xExeElecDiag_capfct[] = {
    &rba_IoDiagPwr_Prv_ExeElecDiagMrly,
    &rba_IoDiagPwr_Prv_ExeElecDiagVltSply
};

#define RBA_IODIAGPWR_STOP_SEC_CONFIG_DATA_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/
#define  RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

/**
 * @brief Diagnosis execution for voltage supply and main relay
 * @param idSignal_u16 number of signal
 * @param xSigType_u8 type of signal
 * @param pLstPwrInfo_u32 pointer to an user defined buffer to store read diagnosis info from chip output signal.
 * @return E_OK if diagnosis could be performed; E_NOT_OK when fault
 *
 * This is the function which performs the diagnosis for the signal idxSignal_u16. It checks for electrical errors.
 * Furthermore it is capable of reporting those errors to the Dem (diagnostic event manager).
 */
FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_ExeElecDiag(
      uint16 idSignal_u16,
      uint8 xSigType_u8,
      CONSTP2VAR( uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA ) pLstPwrInfo_cpu32 )
{
    Std_ReturnType xRet_u8 = E_NOT_OK;

    /*
     * API is called from other modules or via RTE => check parameters and post build config first
     */
    if ( NULL_PTR == rba_IoDiagPwr_Prv_PbConfig_pcst )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXEELECDIAG, RBA_IODIAGPWR_E_PARAM_CONFIG )
    }
    else if ( NULL_PTR == pLstPwrInfo_cpu32 )
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXEELECDIAG, RBA_IODIAGPWR_E_PARAM_NULL_PTR )
    }
    else if (( xSigType_u8 != RBA_IODIAGPWR_SIGTYPE_VLTSPLY ) && ( xSigType_u8 != RBA_IODIAGPWR_SIGTYPE_MRLY ))
    {
        RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_EXEELECDIAG, RBA_IODIAGPWR_E_PARAM_INVLD_SIGTYPE )
    }
    else if ((( RBA_IODIAGPWR_SIGTYPE_MRLY == xSigType_u8 )
              && ( ! RBA_IODIAGPWR_MRLY_SIG_ID_IS_IN_RANGE( idSignal_u16 )))
             || (( RBA_IODIAGPWR_SIGTYPE_VLTSPLY == xSigType_u8 )
                 && ( ! RBA_IODIAGPWR_VLTSPLY_SIG_ID_IS_IN_RANGE( idSignal_u16 ))))
    {
        RBA_IODIAGPWR_DET_REPORTERROR(  RBA_IODIAGPWR_SERVICE_ID_EXEELECDIAG, RBA_IODIAGPWR_E_PARAM_INVLD_SIGIDX )
    }
    else
    {
        /* parameters ok => start diagnosis procedure */
        xRet_u8 = rba_IoDiagPwr_Prv_xExeElecDiag_capfct[ xSigType_u8 ]( idSignal_u16, pLstPwrInfo_cpu32 );
    }

    return xRet_u8;
}

#define  RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H

#endif

/*
*! @}
*/
