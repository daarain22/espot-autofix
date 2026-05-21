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

/*
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "rba_IoDiagPs.h"

#if( RBA_IODIAGPS_CFG_MODULE_ACTIVE == STD_ON )

#include "rba_IoDiagPs_Prv.h"


/*
 **********************************************************************************************************************
 * Function prototypes
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_GetDiagInfo_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) stDiagInfo_pu32
    );
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_TstImp_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16
    );
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_DioCfgDiagCrnt_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16,
        uint8 stDiagCrnt_u8
    );
#define RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


/*
 **********************************************************************************************************************
 * Constants
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H
CONST(rba_IoDiagPs_DeviceInterfaceDio_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) rba_IoDiagPs_DummyDeviceInterfaceDio_cst = {
    &rba_IoDiagPs_GetDiagInfo_DummyFuncDio,
    &rba_IoDiagPs_TstImp_DummyFuncDio,
    &rba_IoDiagPs_DioCfgDiagCrnt_DummyFuncDio
};
#define RBA_IODIAGPS_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGPS_MEMMAP_H


/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#define RBA_IODIAGPS_START_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H
 /*!
 * \brief Returns always "error"
 *
 * This function is called when no diagnosis has been configured for this signal identifier.
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] stDiagInfo_pu32 Pointer to the error information bitfield
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does Det message - parameters are not used at all */
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_GetDiagInfo_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGPS_APPL_DATA) stDiagInfo_pu32
    )
{
    (void) idSignal_u16;        /* Parameter unused */
    (void) stDiagInfo_pu32;     /* Parameter unused */

    RBA_IODIAGPS_DET_REPORTERROR(RBA_IODIAGPS_SERVICE_ID_GDI_DF_DIO, RBA_IODIAGPS_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when no diagnosis has been configured for this signal identifier.
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_TstImp_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16
    )
{
    (void) idSignal_u16;        /* Parameter unused */

    RBA_IODIAGPS_DET_REPORTERROR(RBA_IODIAGPS_SERVICE_ID_TI_DF_DIO, RBA_IODIAGPS_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when no diagnosis has been configured for this signal identifier.
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGPS_CODE) rba_IoDiagPs_DioCfgDiagCrnt_DummyFuncDio(
        rba_IoSigDio_idSignal_tu16 idSignal_u16,
        uint8 stDiagCrnt_u8
    )
{
    (void) stDiagCrnt_u8;  /* Parameter unused */
    (void) idSignal_u16;   /* Parameter unused */

    RBA_IODIAGPS_DET_REPORTERROR(RBA_IODIAGPS_SERVICE_ID_CDC_DF_DIO, RBA_IODIAGPS_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}
#define RBA_IODIAGPS_STOP_SEC_CODE
#include RBA_IODIAGPS_MEMMAP_H


#endif /* RBA_IODIAGPS_CFG_MODULE_ACTIVE */

/*
*! @}
*/
