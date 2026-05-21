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

//---------------------------------------------------------------------------------------------------------------------
//! \file
//! \defgroup rba_IoSigRtc I/O Signals: Real time clocks
//! \ingroup grp_IoSrv
//! \rba_comp rba_IoSigRtc
//! \brief rba_IoSigRtc top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOSIGRTC_H
#define RBA_IOSIGRTC_H

// Module IDs
#define RBA_IOSIGRTC_VENDOR_ID   (6)
#define RBA_IOSIGRTC_MODULE_ID   (254)
#define RBA_IOSIGRTC_INSTANCE_ID (10)

// AUTOSAR versions
#define RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGRTC_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGRTC_SW_MAJOR_VERSION (6)
#define RBA_IOSIGRTC_SW_MINOR_VERSION (14)
#define RBA_IOSIGRTC_SW_PATCH_VERSION (0)

//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                                                  \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

# include "Dem.h"
# if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DEM_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DEM_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DEM_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

#include "rba_IoSigRtc_Types.h"
#include "rba_IoSigRtc_Cfg.h"
#include "rba_IoSigRtc_PBcfg.h"


#if (RBA_IOSIGRTC_CFG_MODULE_ACTIVE == STD_ON)

#if (RBA_IOSIGRTC_CFG_DEV_ERROR_DETECT == STD_ON)
# include "Det.h"
# if (!defined(DET_AR_RELEASE_MAJOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(DET_AR_RELEASE_MINOR_VERSION) ||                                                                       \
              (DET_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
#endif


//---------------------------------------------------------------------------------------------------------------------
// Defines/Macros
//---------------------------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Bit masks for counter status (rba_IoSigRtc_stCounter_tu32)
//
//                                                                    last diagnosis successful
//                                                                    | all diagnosis steps done once
//                                                                    | | power failed
//                                                                    | | | counter overflow
//                                                                    | | | | counter underflow
//                                                                    | | | | | is counting
//                                                                    | | | | | |
//                                                                    V V V V V V
//               #-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#
//               | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | | |
//               #-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#-+-+-+-+-+-+-+-#
//
//-------------------------------------------------------------------------------------------------

#define RBA_IOSIGRTC_ST_MASK_IS_COUNTING            0x00000001u
#define RBA_IOSIGRTC_ST_MASK_COUNTER_UNDERFLOW      0x00000002u
#define RBA_IOSIGRTC_ST_MASK_COUNTER_OVERFLOW       0x00000004u
#define RBA_IOSIGRTC_ST_MASK_COUNTER_POWER_FAILED   0x00000008u
#define RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_DONE      0x00000010u
#define RBA_IOSIGRTC_ST_MASK_COUNTER_DIAG_SUCCESS   0x00000020u

//---------------------------------------------------------------------------------------------------------------------
// Code
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOSIGRTC_START_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#if (RBA_IOSIGRTC_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoSigRtc_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
#endif

extern void rba_IoSigRtc_Init(const rba_IoSigRtc_ConfigType *idPbConfig_pcu16);
extern void rba_IoSigRtc_Proc(void);
extern void rba_IoSigRtc_Ini(void);

extern void rba_IoSigRtc_ShDwn_FinishCntrDiag(void);
extern void rba_IoSigRtc_ShDwn_QueueBlocksInNvM(void);

//- Calendar API ----------------------------------------------------------------------------------
//extern Std_ReturnType rba_IoSigRtc_GetDate(rba_IoSigRtc_idSignal_tu8   idSignal_u8,
//                                           rba_IoSigRtc_Date_tst      *Date_pst,
//                                           boolean                    *isActive_pb);
//
//extern Std_ReturnType rba_IoSigRtc_SetDate(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
//                                           rba_IoSigRtc_Date_tst      Date_st);
//
//extern Std_ReturnType rba_IoSigRtc_ActivateCalendar(rba_IoSigRtc_idSignal_tu8  idSignal_u8);
//extern Std_ReturnType rba_IoSigRtc_StopCalendar(rba_IoSigRtc_idSignal_tu8  idSignal_u8);

//- Clock API -------------------------------------------------------------------------------------
//extern Std_ReturnType rba_IoSigRtc_GetTime(rba_IoSigRtc_idSignal_tu8   idSignal_u8,
//                                           rba_IoSigRtc_Time_tst      *Time_pst,
//                                           boolean                    *isTicking_pb);
//
//extern Std_ReturnType rba_IoSigRtc_SetTime(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
//                                           rba_IoSigRtc_Time_tst      Time_st);
//
//extern Std_ReturnType rba_IoSigRtc_StartTimer(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
//extern Std_ReturnType rba_IoSigRtc_StopTimer(rba_IoSigRtc_idSignal_tu8 idSignal_u8);

//- Counter API -----------------------------------------------------------------------------------
extern Std_ReturnType rba_IoSigRtc_GetCounter(rba_IoSigRtc_idSignal_tu8     idSignal_u8,
                                                    rba_IoSigRtc_tiCounter_tu32  *tiRemaining_pu32,
                                                    rba_IoSigRtc_stCntrModes_ten *stMode_pen,
                                                    rba_IoSigRtc_stCounter_tu32  *stCounter_pu32);

extern Std_ReturnType rba_IoSigRtc_SetCounter(rba_IoSigRtc_idSignal_tu8    idSignal_u8,
                                                    rba_IoSigRtc_tiCounter_tu32  tiRemaining_u32,
                                                    rba_IoSigRtc_stCntrModes_ten stMode_en);

extern Std_ReturnType rba_IoSigRtc_StartCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8);
extern Std_ReturnType rba_IoSigRtc_StopCounter(rba_IoSigRtc_idSignal_tu8 idSignal_u8);

extern Std_ReturnType rba_IoSigRtc_IsCounterRunng(rba_IoSigRtc_idSignal_tu8  idSignal_u8,
                                                  boolean                   *isRunng_pb);

#define  RBA_IOSIGRTC_STOP_SEC_CODE
#include RBA_IOSIGRTC_MEMMAP_H

#endif

#endif

//! @}

