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
 * Function prototypes
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
static FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_GetDiagInfo_DummyFuncMrly(
        uint16 idSignal_u16,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) stDiagInfo_pu32
    );
static FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_TstImp_DummyFuncMrly(
        uint16 idSignal_u16
    );
#define RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H


/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H
CONST( rba_IoDiagPwr_DeviceInterfaceMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED )
rba_IoDiagPwr_DummyDeviceInterfaceMrly_cst = {
    &rba_IoDiagPwr_GetDiagInfo_DummyFuncMrly,
    &rba_IoDiagPwr_TstImp_DummyFuncMrly
};
#define RBA_IODIAGPWR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPWR_MEMMAP_H


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#define RBA_IODIAGPWR_START_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H
 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called rba_IoDiagPwr with a invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] stDiagInfo_pu32 Pointer to the error information bitfield
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does DET message - parameters are not used at all */
static FUNC( Std_ReturnType, RBA_IODIAGPWR_CODE ) rba_IoDiagPwr_GetDiagInfo_DummyFuncMrly(
        uint16 idSignal_u16,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGPWR_APPL_DATA) stDiagInfo_pu32
    )
{
    (void) idSignal_u16;        /* Parameter unused */
    (void) stDiagInfo_pu32;     /* Parameter unused */

    RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_GDI_DF_MRLY, RBA_IODIAGPWR_E_PARAM_NO_DIAG_SIGNAL )

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called rba_IoDiagPwr with a invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGPWR_CODE) rba_IoDiagPwr_TstImp_DummyFuncMrly(
        uint16 idSignal_u16
    )
{
    (void) idSignal_u16;        /* Parameter unused */

    RBA_IODIAGPWR_DET_REPORTERROR( RBA_IODIAGPWR_SERVICE_ID_TI_DF_MRLY, RBA_IODIAGPWR_E_PARAM_NO_DIAG_SIGNAL )

    return E_NOT_OK;
}

#define RBA_IODIAGPWR_STOP_SEC_CODE
#include RBA_IODIAGPWR_MEMMAP_H


#endif /* RBA_IODIAGPWR_CFG_MODULE_ACTIVE */


/*
*! @}
*/
