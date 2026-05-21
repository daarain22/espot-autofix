/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_MSC_H
#define RBA_MSC_H

/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// vendor and module identification
#define RBA_MSC_VENDOR_ID                   (6u)
#define RBA_MSC_MODULE_ID                   (254u)
#define RBA_MSC_INSTANCE_ID                 (40u)

// AUTOSAR version information
#define RBA_MSC_AR_RELEASE_MAJOR_VERSION    (4u)
#define RBA_MSC_AR_RELEASE_MINOR_VERSION    (0u)
#define RBA_MSC_AR_RELEASE_REVISION_VERSION (2u)

// module version information
#define RBA_MSC_SW_MAJOR_VERSION            (4u)
#define RBA_MSC_SW_MINOR_VERSION            (22u)
#define RBA_MSC_SW_PATCH_VERSION            (0u)


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Std_Types.h"
#if (  !defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) \
    || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_MSC_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (  !defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) \
    || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_MSC_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_Msc_Cfg.h"


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// service IDs for public APIs
#define RBA_MSC_SERVICE_ID_INIT                     (1u)    //!< Service ID for rba_Msc_Init().
#define RBA_MSC_SERVICE_ID_POST_PORT_INIT           (2u)    //!< Service ID for rba_Msc_PostPort_Init().
#define RBA_MSC_SERVICE_ID_END_INIT                 (3u)    //!< Service ID for rba_Msc_End_Init().
#define RBA_MSC_SERVICE_ID_TRANSMIT                 (4u)    //!< Service ID for rba_Msc_Transmit().
#define RBA_MSC_SERVICE_ID_GET_CMD_RESULT           (5u)    //!< Service ID for rba_Msc_GetCmdResult().
#define RBA_MSC_SERVICE_ID_GET_CMD_VAL              (6u)    //!< Service ID for rba_Msc_GetCmdVal().
#define RBA_MSC_SERVICE_ID_SET_CMD_VAL              (7u)    //!< Service ID for rba_Msc_SetCmdVal().
#define RBA_MSC_SERVICE_ID_GET_MUX                  (8u)    //!< Service ID for rba_Msc_GetMux().
#define RBA_MSC_SERVICE_ID_SET_MUX                  (9u)    //!< Service ID for rba_Msc_SetMux().
#define RBA_MSC_SERVICE_ID_GET_SIG_VAL              (10u)   //!< Service ID for rba_Msc_GetSigVal().
#define RBA_MSC_SERVICE_ID_SET_SIG_VAL              (11u)   //!< Service ID for rba_Msc_SetSigVal().
#define RBA_MSC_SERVICE_ID_GET_NR_US_FRM            (12u)   //!< Service ID for rba_Msc_GetNrUsFrm().
#define RBA_MSC_SERVICE_ID_SET_NR_US_FRM            (13u)   //!< Service ID for rba_Msc_SetNrUsFrm().
#define RBA_MSC_SERVICE_ID_GET_US_BUF               (14u)   //!< Service ID for rba_Msc_GetUsBuf().
#define RBA_MSC_SERVICE_ID_SHDWN                    (15u)   //!< Service ID for rba_Msc_ShDwn().
#define RBA_MSC_SERVICE_ID_SWTTOSYNC                (16u)   //!< Service ID for rba_Msc_SwtToSync().

// service IDs for private APIs
#define RBA_MSC_SERVICE_ID_PRV_HNDLR                (50u)   //!< Service ID for rba_Msc_Prv_Hndlr().
#define RBA_MSC_SERVICE_ID_PRV_REMOVE_CMD           (51u)   //!< Service ID for rba_Msc_Prv_RemoveCmd().

// error codes reported to DET
#define RBA_MSC_E_UNINIT                            (1u)    //!< MSC driver is not yet initialized.
#define RBA_MSC_E_ALREADY_INITIALIZED               (2u)    //!< MSC driver is already initialized.
#define RBA_MSC_E_PARAM_IS_NULL                     (3u)    //!< Tested parameter is a NULL pointer.
#define RBA_MSC_E_PARAM_PB_CFG_IDX                  (4u)    //!< Post build configuration index is invalid.
#define RBA_MSC_E_PARAM_CMD_IDX                     (5u)    //!< Parameter command index is invalid.
#define RBA_MSC_E_PARAM_SIG_IDX                     (6u)    //!< Parameter signal index is invalid.
#define RBA_MSC_E_PARAM_MUX_MODE                    (7u)    //!< Parameter multiplexer mode is invalid
#define RBA_MSC_E_PARAM_SIG_VAL                     (8u)    //!< Parameter signal value is invalid
#define RBA_MSC_E_PARAM_MUX_VAL                     (9u)    //!< Parameter MUX value is invalid
#define RBA_MSC_E_PARAM_NR_US_FRM                   (10u)   //!< Parameter number of upstream frames is invalid
#define RBA_MSC_E_CMD_PENDING                       (11u)   //!< Command is already pending.
#define RBA_MSC_E_DMA_INVALID                       (12u)   //!< DMA configuration is invalid.
#define RBA_MSC_E_HNDLR_IS_IDLE                     (13u)   //!< Handler is idle.
#define RBA_MSC_E_HNDLR_INVALID_STATE               (14u)   //!< Handler reached invalid state.
#define RBA_MSC_E_HNDLR_INVALID_CFG                 (15u)   //!< Handler is called with invalid HW unit config.

#define RBA_MSC_MUX_INT                             FALSE   //!< Data frame multiplexer set to internal signal.
#define RBA_MSC_MUX_EXT                             TRUE    //!< Data frame multiplexer set to external signal (eg GTM).


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

// enumeration type containing all possible MSC command results
typedef enum
{
    rba_Msc_CmdOk_e,        // command transmitted successfully
    rba_Msc_CmdPending_e,   // command is pending for transmission
    rba_Msc_CmdFailed_e,    // command failed (e.g. upstream parity error, upstream timeout)
    rba_Msc_CmdNotUsdYet_e, // command not used/transmitted yet
    rba_Msc_CmdNotCfg_e     // command not configured in current PD variant
} rba_Msc_xCmdResult_ten;


/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

// extern declarations are only present if MSC is configured
#ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

extern void rba_Msc_Init(const rba_Msc_ConfigType* xPbCfg_pcen);
extern void rba_Msc_PostPort_Init(void);

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
extern void rba_Msc_End_Init(void);
extern void rba_Msc_SwtToSync(void);
#endif

#define  RBA_MSC_STOP_SEC_CODE_SLOW
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

#define  RBA_MSC_START_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

extern Std_ReturnType rba_Msc_Transmit(rba_Msc_idxCmd_tuo idxCmd_uo);
extern Std_ReturnType rba_Msc_GetCmdResult(rba_Msc_idxCmd_tuo idxCmd_uo, rba_Msc_xCmdResult_ten * xCmdResult_pen);
extern Std_ReturnType rba_Msc_GetCmdVal(rba_Msc_idxCmd_tuo idxCmd_uo, rba_Msc_xCmdVal_tuo* xCmdVal_puo);
extern Std_ReturnType rba_Msc_SetCmdVal(rba_Msc_idxCmd_tuo idxCmd_uo, rba_Msc_xCmdVal_tuo xCmdVal_uo);
extern Std_ReturnType rba_Msc_GetMux(rba_Msc_idxSig_tuo idxSig_uo, boolean * stMux_pb);
extern Std_ReturnType rba_Msc_SetMux(rba_Msc_idxSig_tuo idxSig_uo, boolean stMux_b);
extern Std_ReturnType rba_Msc_GetSigVal(rba_Msc_idxSig_tuo idxSig_uo, boolean * stSig_pb);
extern Std_ReturnType rba_Msc_SetSigVal(rba_Msc_idxSig_tuo idxSig_uo, boolean stSig_b);
extern Std_ReturnType rba_Msc_GetNrUsFrm(rba_Msc_idxCmd_tuo idxCmd_uo, uint32 * nrUsFrm_pu32);
extern Std_ReturnType rba_Msc_SetNrUsFrm(rba_Msc_idxCmd_tuo idxCmd_uo, uint32 nrUsFrm_u32);
extern Std_ReturnType rba_Msc_GetUsBuf(rba_Msc_idxCmd_tuo idxCmd_uo, uint8 ** xUsBuf_ppu8);

#if (RBA_MSC_CFG_ASYNC_MODE == STD_ON)
extern void rba_Msc_ShDwn(void);
#endif

#define  RBA_MSC_STOP_SEC_CODE
#include "rba_Msc_Cfg_MemMap.h"

//----------------------------------------------------------------------------------------------------------------------

// #ifdef RBA_MSC_CFG_MSC_IS_CONFIGURED
#endif

// #ifndef RBA_MSC_H
#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
