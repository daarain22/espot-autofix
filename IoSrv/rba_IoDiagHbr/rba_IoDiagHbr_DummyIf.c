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

#include "rba_IoDiagHbr_Prv.h"

/*
**********************************************************************************************************************
* Function prototypes
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_GetDiagInfo_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
        rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stDiagInfo_pu32
    );
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqTstPls_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16
    );
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqSwtOffMode_Diag_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16
    );
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_StSwtOffModeDiag_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
        P2VAR( uint8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stModeSwOffTest_pu8
    );
#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H


/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_START_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H
CONST(rba_IoDiagHbr_DeviceInterface_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED) rba_IoDiagHbr_DummyDeviceInterface_st = {
    &rba_IoDiagHbr_GetDiagInfo_DummyFunc,
    &rba_IoDiagHbr_ReqTstPls_DummyFunc,
    &rba_IoDiagHbr_ReqSwtOffMode_Diag_DummyFunc,
    &rba_IoDiagHbr_StSwtOffModeDiag_DummyFunc
};
#define RBA_IODIAGHBR_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IODIAGHBR_MEMMAP_H


/*
**********************************************************************************************************************
* Code
**********************************************************************************************************************
*/
#define RBA_IODIAGHBR_START_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H
 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagPs with a invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] errorInfo_pu32 Pointer to the error information bitfield
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does Det message - parameters are not used at all */
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_GetDiagInfo_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
        rba_IoDiagHbr_DeviceDiagMode_ten stDiagMode_en,
        P2VAR( uint32, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stDiagInfo_pu32
    )
{
    (void) idSignal_u16;       /* Parameter unused */
    (void) stDiagMode_en;      /* Parameter unused */
    (void) stDiagInfo_pu32;   /* Parameter unused, no output value necessary */

    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_GDI_DF, RBA_IODIAGHBR_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}


 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHbr with an invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqTstPls_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16
    )
{
    (void) idSignal_u16;        /* Parameter unused */

    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_REQTP_DF, RBA_IODIAGHBR_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHbr with an invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 */
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_ReqSwtOffMode_Diag_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16
    )
{
    (void) idSignal_u16;        /* Parameter unused */

    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_REQSWOFF_DF, RBA_IODIAGHBR_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}

 /*!
 * \brief Returns always "error"
 *
 * This function is called when the application called IoDiagHbr with an invalid signal identifier
 *
 * \param [out] Std_ReturnType Value is always E_NOT_OK
 * \param [out] uint8* Value is always 0x00
 */
/* MISRA RULE 16.7 VIOLATION: dummy function which only does Det message - parameters are not used at all */
static FUNC(Std_ReturnType, RBA_IODIAGHBR_CODE) rba_IoDiagHbr_StSwtOffModeDiag_DummyFunc(
        rba_IoDiagHbr_idSignal_tu16 idSignal_u16,
        P2VAR( uint8, AUTOMATIC, RBA_IODIAGHBR_APPL_DATA) stModeSwOffTest_pu8
    )
{
    (void) idSignal_u16;                /* Parameter unused */
    (void) stModeSwOffTest_pu8; /* Parameter unused, no output value necessary */

    RBA_IODIAGHBR_DET_REPORTERROR(RBA_IODIAGHBR_SERVICE_ID_STSWOFFMODE_DF, RBA_IODIAGHBR_E_PARAM_NO_DIAG_SIGNAL)

    return E_NOT_OK;
}
#define RBA_IODIAGHBR_STOP_SEC_CODE
#include RBA_IODIAGHBR_MEMMAP_H


#endif /* RBA_IODIAGHBR_CFG_MODULE_ACTIVE */

