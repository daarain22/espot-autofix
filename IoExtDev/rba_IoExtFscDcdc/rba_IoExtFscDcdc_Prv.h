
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

#ifndef RBA_IOEXTFSCDCDC_PRV_H
#define RBA_IOEXTFSCDCDC_PRV_H

#ifdef RBA_IOEXTFSCDCDC_ACTIVE
/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/
#include "Bfx.h"
#if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) || (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(BFX_AR_RELEASE_MINOR_VERSION) || (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if (RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)

#include "Det.h"
#if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDCDC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT */
#endif

#include "rba_IoExtFscDcdc_Cfg_SchM.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/

#define RBA_IOEXTFSCDCDC_VAR_STATUS_FREE                  0u
#define RBA_IOEXTFSCDCDC_VAR_STATUS_LOCK                  1u
#define RBA_IOEXTFSCDCDC_VAR_STATUS_ERROR                 2u

#define RBA_IOEXTFSCDCDC_POWER_UP_DEACTV                  0u
#define RBA_IOEXTFSCDCDC_POWER_UP_ACTV                    1u
#define RBA_IOEXTFSCDCDC_POWER_UP_OVER                    2u

#define RBA_IOEXTFSCDCDC_POS_STATUSREG_UMAX               0u
#define RBA_IOEXTFSCDCDC_POS_STATUSREG_UBOOST             1u
#define RBA_IOEXTFSCDCDC_POS_STATUSREG_UBOOST_TF          2u

#define RBA_IOEXTFSCDCDC_STATUSREG_UMAX_MSK               ((uint16)(((uint16)1u) << RBA_IOEXTFSCDCDC_POS_STATUSREG_UMAX))
#define RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_MSK             ((uint16)(((uint16)1u) << RBA_IOEXTFSCDCDC_POS_STATUSREG_UBOOST))
#define RBA_IOEXTFSCDCDC_STATUSREG_UBOOST_TF_MSK          ((uint16)(((uint16)1u) << RBA_IOEXTFSCDCDC_POS_STATUSREG_UBOOST_TF))

#define RBA_IOEXTFSCDCDC_POS_CTRLREG_ACT                  0u

#define RBA_IOEXTFSCDCDC_CTRLREG_ACT_MSK                  ((uint16)(((uint16)1u) << RBA_IOEXTFSCDCDC_POS_CTRLREG_ACT))
#define RBA_IOEXTFSCDCDC_CTRLREG_ACT_0                    1u
#define RBA_IOEXTFSCDCDC_CTRLREG_ACT_1                    0u

#if(RBA_IOEXTFSCDCDC_CFG_DEV_ERROR_DETECT == STD_ON)
/* Service IDs                                                                                                        */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETVERSIONINFO        0x01 /* Service ID of rba_IoExtFscDcdc_GetVersionInfo       */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETDIAGCERR           0x02 /* Service ID of rba_IoExtFscDcdc_GetDiagCerr          */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETDIAGPROC_CALLBACK  0x03 /* Service ID of rba_IoExtFscDcdc_GetDiagProc_Callback */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_INIT                  0x04 /* Service ID of rba_IoExtFscDcdc_Init (PROCESS)       */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_INIEND                0x05 /* Service ID of rba_IoExtFscDcdc_ProcIniEnd (PROCESS) */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_PROC                  0x06 /* Service ID of rba_IoExtFscDcdc_Proc (PROCESS)       */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_INIENDCBK             0x07 /* Service ID of rba_IoExtFscDcdc_IniProc_Callback     */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_VARNOK                0x07 /* Service ID of rba_IoExtFscDcdc_VarNOK               */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_INIVARVAL             0x08 /* Service ID of rba_IoExtFscDcdc_IniVarVal            */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC            0x0A /* Service ID of rba_IoExtFscDcdc_SetVarFunc           */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARFUNC_CALLBACK   0x0B /* Service ID of rba_IoExtFscDcdc_SetVarFunc_Callback  */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARVAL             0x0C /* Service ID of rba_IoExtFscDcdc_GetVarVal            */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC            0x0E /* Service ID of rba_IoExtFscDcdc_GetVarFunc           */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARFUNC_CALLBACK   0x0F /* Service ID of rba_IoExtFscDcdc_GetVarFunc_Callback  */

#define RBA_IOEXTFSCDCDC_SERVICE_ID_SETVARCONV            0x10 /* Service ID of rba_IoExtFscDcdc_SetVarConv           */
#define RBA_IOEXTFSCDCDC_SERVICE_ID_GETVARCONV            0x11 /* Service ID of rba_IoExtFscDcdc_GetVarConv           */

/* Error codes                                                                                                        */
#define RBA_IOEXTFSCDCDC_E_SEQ_INIT                       0x01 /* Sequence error: init invoked in wrong driver state  */
#define RBA_IOEXTFSCDCDC_E_SEQ_STATE                      0x02 /* Sequence error: API invoked in wrong driver state   */
#define RBA_IOEXTFSCDCDC_E_SEQ_NOTFREE                    0x03 /* Sequence error: parameter access not free           */
#define RBA_IOEXTFSCDCDC_E_PARAM_CONFIG                   0x10 /* Parameter error: invalid post build pointer         */
#define RBA_IOEXTFSCDCDC_E_PARAM_SIGNAL                   0x11 /* Parameter error: invalid signal                     */
#define RBA_IOEXTFSCDCDC_E_PARAM_UNIT                     0x12 /* Parameter error: unit out of range                  */
#define RBA_IOEXTFSCDCDC_E_SPI_INIT                       0x20 /* SPI error: error during Dram initialization         */
#define RBA_IOEXTFSCDCDC_E_SPI_REQ                        0x21 /* SPI error: error during SPI request                 */
#define RBA_IOEXTFSCDCDC_E_SPI_TX                         0x22 /* SPI error: error during SPI transmission            */

#endif

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

extern VAR(rba_IoExtFscDcdc_stDriver_ten, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_stDriver_en;

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"


#define  RBA_IOEXTFSCDCDC_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

extern VAR(rba_IoExtFscDcdc_InternalBuf_tst, RBA_IOEXTFSCDCDC_VAR) rba_IoExtFscDcdc_InternalBuf_ast[RBA_IOEXTFSCDCDC_ALL_NUM_UNIT];

#define  RBA_IOEXTFSCDCDC_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDcdc_MemMap.h"

/*
 **********************************************************************************************************************
 * Extern declarations
 **********************************************************************************************************************
*/

#define  RBA_IOEXTFSCDCDC_START_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_SetVarFunc_Callback(
    uint16 idxDcdc_u16
);

extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_GetVarFunc_Callback(
    uint16 idxDcdc_u16,
    rba_IoExtFscDcdc_xGetMode_ten xGetMode_en
);

extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_DiagProc_Callback(
    uint16 idxDcdc_u16
);

extern FUNC(void, RBA_IOEXTFSCDCDC_CALLOUT_CODE) rba_IoExtFscDcdc_IniProc_Callback(
    uint16 idxDcdc_u16,
    uint16 idxSignal_u16
);

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CALLOUT_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

#define  RBA_IOEXTFSCDCDC_START_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_SetVarConv(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    sint32 xPhyVal_s32,
    CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) regVal_cpu16
);

extern FUNC(Std_ReturnType, RBA_IOEXTFSCDCDC_CODE) rba_IoExtFscDcdc_GetVarConv(
    uint16 idxDcdc_u16,
    uint16 signal_u16,
    uint16 regVal_u16,
    CONSTP2VAR(sint32, AUTOMATIC, RBA_IOEXTFSCDCDC_APPL_DATA) xPhyVal_cps32
);

/**
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDcdc_SetErrMsk - Function to set Error Mask on data (interrupt save)
 *
 * \param   uint16 * xData_pu16     e.g. &varHugo_u16
 * \param   uint16   xErrorMsk_u16  e.g. 0x02
 *
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE void rba_IoExtFscDcdc_SetErrMsk (uint16 * xData_pu16, uint16 xErrorMsk_u16)
{
    SchM_Enter_rba_IoExtFscDcdc_CErr();
    Bfx_SetBitMask_u16u16(xData_pu16, xErrorMsk_u16);
    SchM_Exit_rba_IoExtFscDcdc_CErr();
}

#define  RBA_IOEXTFSCDCDC_STOP_SEC_CODE
#include "rba_IoExtFscDcdc_MemMap.h"

/* RBA_IOEXTFSCDCDC_ACTIVE */
#endif

/* RBA_IOEXTFSCDCDC_PRV_H */
#endif

