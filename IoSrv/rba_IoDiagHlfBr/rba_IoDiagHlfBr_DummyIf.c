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
* Function prototypes
**********************************************************************************************************************
*/
#define RBA_IODIAGHLFBR_START_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H
static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_GetDiagInfo_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
        rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stDiagInfo_pu32
    );

static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqTstPls_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16
    );

static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqSwtOffModeDiag_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16
    );

static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_SwtOffModeDiagReqd_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
        P2VAR( uint8, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stModeSwOffTest_pu8
    );
#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H


/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
#define RBA_IODIAGHLFBR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H
CONST(rba_IoDiagHlfBr_DeviceInterface_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED)
rba_IoDiagHlfBr_DummyDeviceInterface_st = {
    &rba_IoDiagHlfBr_GetDiagInfo_DummyFunc,
    &rba_IoDiagHlfBr_ReqTstPls_DummyFunc,
    &rba_IoDiagHlfBr_ReqSwtOffModeDiag_DummyFunc,
    &rba_IoDiagHlfBr_SwtOffModeDiagReqd_DummyFunc
};
#define RBA_IODIAGHLFBR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHLFBR_MEMMAP_H


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define RBA_IODIAGHLFBR_START_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H
 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHlfBr
 * with a signal identifier that diagnosis is disabled
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] errorInfo_pu32 Pointer to the error information bitfield
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does Det message - parameters are not used at all */
static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_GetDiagInfo_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
        rba_IoDiagHlfBr_DeviceDiagMode_ten stDiagMode_en,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stDiagInfo_pu32
    )
{
    (void) idSignal_u16;      /* Parameter unused */
    (void) stDiagMode_en;     /* Parameter unused */
    (void) stDiagInfo_pu32;   /* Parameter unused, no output value necessary */

    RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_GDI_DF, RBA_IODIAGHLFBR_E_PARAM_NO_DIAG)

    return E_NOT_OK;
}


 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHlfBr
 * with a signal identifier that diagnosis is disabled
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqTstPls_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16
    )
{
    (void) idSignal_u16;     /* Parameter unused */

    RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_REQTP_DF, RBA_IODIAGHLFBR_E_PARAM_NO_DIAG)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHlfBr
 * with a signal identifier that diagnosis is disabled
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_ReqSwtOffModeDiag_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16
    )
{
    (void) idSignal_u16;      /* Parameter unused */

    RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_REQSWOFF_DF, RBA_IODIAGHLFBR_E_PARAM_NO_DIAG)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHlfBr
 * with a signal identifier that diagnosis is disabled
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] uint8* Value is always 0x00
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does Det message - parameters are not used at all */
static FUNC(Std_ReturnType, RBA_IODIAGHLFBR_CODE) rba_IoDiagHlfBr_SwtOffModeDiagReqd_DummyFunc(
        rba_IoDiagHlfBr_idSignal_tu16 idSignal_u16,
        P2VAR( uint8, AUTOMATIC, RBA_IODIAGHLFBR_APPL_DATA) stModeSwOffTest_pu8
    )
{
    (void) idSignal_u16;        /* Parameter unused */
    (void) stModeSwOffTest_pu8; /* Parameter unused, no output value necessary */

    RBA_IODIAGHLFBR_DET_REPORTERROR(RBA_IODIAGHLFBR_SERVICE_ID_STSWOFFMODE_DF, RBA_IODIAGHLFBR_E_PARAM_NO_DIAG)

    return E_NOT_OK;
}
#define RBA_IODIAGHLFBR_STOP_SEC_CODE
#include RBA_IODIAGHLFBR_MEMMAP_H


#endif /* RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE */

