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

#ifndef RBA_IOEXTCY327_H
#define RBA_IOEXTCY327_H

// Module IDs
#define RBA_IOEXTCY327_VENDOR_ID   (6)
#define RBA_IOEXTCY327_MODULE_ID   (254)
#define RBA_IOEXTCY327_INSTANCE_ID (135)

// Autosar versions
#define RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTCY327_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTCY327_SW_MAJOR_VERSION (5)
#define RBA_IOEXTCY327_SW_MINOR_VERSION (0)
#define RBA_IOEXTCY327_SW_PATCH_VERSION (0)

//--------------------------------------------------------------------------------------------------------------------
// Includes
//--------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||            \
(STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||             \
(STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtCy327_Cfg.h"

#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "Spi.h"
#if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) ||                     \
(SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SPI_AR_RELEASE_MINOR_VERSION) ||                      \
        (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigPwr.h"
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) ||              \
        (RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) ||               \
        (RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigRtc.h"
#if (!defined(RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION) ||                 \
        (RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION) ||                  \
        (RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "WdgIf_Types.h"
#if (!defined(WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION) ||                     \
        (WDGIF_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
#error “AUTOSAR major version undefined or mismatched“
#endif
#if (!defined(WDGIF_TYPES_AR_RELEASE_MINOR_VERSION) ||                      \
        (WDGIF_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
#error “AUTOSAR minor version undefined or mismatched“
#endif

#if ( RBA_IOEXTCY327_CFG_DIAGPWR_API == STD_ON )
#include "rba_IoDiagPwr.h"
#if (!defined(RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION) ||                     \
             (RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION) ||                      \
             (RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#include "rba_IoMcuDio.h"
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION) ||  \
        (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION) ||  \
        (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCY327_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#include "rba_BswSrv.h"
/* no version supervision because of missing defines inside the rba_BswSrv.h */
#include "rba_Reset.h"
/* no version supervision because of missing defines inside the rba_Reset.h */
#include "rba_IoExtCy327_Types.h"
#include "Can_GeneralTypes.h"
// autogenerated header
//Sequence Imp for WdgIf_Types.h

#include "rba_IoExtCy327_PBcfg.h"


//--------------------------------------------------------------------------------------------------------------------
// Macros
//--------------------------------------------------------------------------------------------------------------------

/**
 ***************************************************************************************************
 * \moduledescription : public header for RBA_IOEXTCY327 device driver
 *
 ***************************************************************************************************
 */


//--------------------------------------------------------------------------------------------------------------------
// Constants
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern const rba_IoSigPwr_PwrDeviceInterface_tst     rba_IoExtCy327_PwrInterface_cst;
extern const rba_IoSigRtc_DeviceInterfaceCounter_tst rba_IoExtCy327_StcInterface_cst;
extern const rba_IoSigDio_DeviceInterface_tst        rba_IoExtCy327_DioInterface_cst;
extern const rba_IoSigPwr_SensSplyInterface_tst      rba_IoExtCy327_VltSplyCntrlInterface_cst;

#if ( RBA_IOEXTCY327_CFG_DIAGPWR_API == STD_ON )
extern const rba_IoDiagPwr_DeviceInterfaceMrly_tst   rba_IoExtCy327_MrlyDiagInterface_cst;
extern const rba_IoDiagPwr_DeviceInterfaceVltSply_tst rba_IoExtCy327_VltSplyDiagInterface_cst;
#endif

#define  RBA_IOEXTCY327_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

//--------------------------------------------------------------------------------------------------------------------
// Configuration data
//--------------------------------------------------------------------------------------------------------------------

//--------------------------------------------------------------------------------------------------------------------
// Variables
//--------------------------------------------------------------------------------------------------------------------
#define  RBA_IOEXTCY327_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

extern rba_IoExtCy327_Request_t rba_IoExtCy327_xRequest_s;

#define  RBA_IOEXTCY327_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCY327_MEMMAP_H

//--------------------------------------------------------------------------------------------------------------------
// Code
//--------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

extern       void             rba_IoExtCy327_Init(const rba_IoExtCy327_ConfigType* idxPb_cpcst);
extern       void             rba_IoExtCy327_RxProc(void);
extern       void             rba_IoExtCy327_TxProc(void);

extern       Std_ReturnType rba_IoExtCy327_MoInitCheck(const rba_IoExtCy327_ConfigType *PbConfig_pcst);
//--------------------------------------------------------------------------------------------------------------------
// Begin of power supply interfaces (for rba_IoSigPwr)
//--------------------------------------------------------------------------------------------------------------------


// low-level bit access functions (get register content)
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Bo_On(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Wak_En(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Fin_Wak(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Fin_Wak_E(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Init_Wdr(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Nl(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_NlRst(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Pf_U_Sup(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_PsOff(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_SetMr(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak1_Event(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak2_Event(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak3_Event(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Can(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin1(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin2(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Pin3(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_R_Wak_Stc(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_St(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin1(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin2(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wak_Pin3(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Tdi(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Wda(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Tst0(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Tst1(boolean *isActive_b);


// low-level bit access functions (set register content)
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Boost_TLim(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Bo_En(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Wak_En(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Fin_Wak(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Fin_Wak_E(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Init_Wdr(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Nl(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_NlRst(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Pf_U_Sup(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_PsOff(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak1_Event(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak2_Event(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_R_Wak3_Event(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Tdi(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Tst0(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Tst1(boolean isActive_b);


// End of power supply interfaces (for rba_IoSigPwr)

// End of PWR(Io_Sig_PWR) interfaces.


//-------------------------------------------------------------------------------------------------------------
// Begin of CanTrcv interfaces.
//-------------------------------------------------------------------------------------------------------------
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CanStby(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_GetReg_Can_Wak_Cond(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_SetReg_Can_Wak_Cond(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Set_CanStby(boolean isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SCB(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SCB(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SCG(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SCG(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CH_SVdd(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_CL_SVdd(boolean *isActive_b);
LOCAL_INLINE Std_ReturnType rba_IoExtCy327_Get_Can_TOut(boolean *isActive_b);

extern  void           rba_IoExtCy327_CanTrcvInit( void );
extern  Std_ReturnType rba_IoExtCy327_CanTrcvSetOpMode( CanTrcv_TrcvModeType OpMode_en );
extern  Std_ReturnType rba_IoExtCy327_CanTrcvGetOpMode( CanTrcv_TrcvModeType* OpMode_pen );
extern  Std_ReturnType rba_IoExtCy327_CanTrcvGetBusWuReason( CanTrcv_TrcvWakeupReasonType* reason );
extern  Std_ReturnType rba_IoExtCy327_CanTrcvSetWakeupMode(  CanTrcv_TrcvWakeupModeType TrcvWakeupMode_en);
extern  Std_ReturnType rba_IoExtCy327_CanTrcvCheckWakeup( void );
extern  Std_ReturnType rba_IoExtCy327_CanTrcvGetError(uint32 *Error );

// End of CanTrcv interfaces.

//-------------------------------------------------------------------------------------------------------------
// The External wdg interfaces.
//-------------------------------------------------------------------------------------------------------------
extern Std_ReturnType rba_IoExtCy327_GetRequest(rba_IoExtCy327_Request_t *xRequest_ps);
extern Std_ReturnType rba_IoExtCy327_Transmit(void);
extern Std_ReturnType rba_IoExtCy327_SetRespTime(uint32 tiResp_u32 );
extern Std_ReturnType rba_IoExtCy327_SetResponse(uint32 xResponse_u32);
extern Std_ReturnType rba_IoExtCy327_RequestQuery(void);
extern void    rba_IoExtCy327_WD_Hdl(void);
extern uint32  rba_IoExtCy327_WD_Answer(uint8 xQuery_u8);

// End of External wdg interfaces.

//-------------------------------------------------------------------------------------------------------------
// The External KeepAlive Interface.
//-------------------------------------------------------------------------------------------------------------
extern Std_ReturnType rba_IoExtCy327_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb);
extern Std_ReturnType rba_IoExtCy327_KeepAliveError(uint32 idxDev_u32, boolean* isAliveErr_pb);

// End of External KeepAlive Interface.
// Interface to the version information of this module or device
extern void rba_IoExtCy327_GetVersionInfo       ( Std_VersionInfoType  *VersionInfo_ptr);

//-------------------------------------------------------------------------------------------------------------
// The Stop counter interfaces
//-------------------------------------------------------------------------------------------------------------
extern Std_ReturnType rba_IoExtCy327_GetStc(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                            rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                            rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                            rba_IoSigRtc_stCounter_tu32  *stCounter_pu32);

extern Std_ReturnType rba_IoExtCy327_SetStc(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                            rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                            rba_IoSigRtc_stCntrModes_ten stMode_en);

extern Std_ReturnType rba_IoExtCy327_StartStc(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
extern Std_ReturnType rba_IoExtCy327_StopStc(rba_IoSigRtc_idSignal_tu8  idSignal_u8);


#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#include "rba_IoExtCy327_Inl.h"

#endif /** End of -- #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON) **/
#endif



