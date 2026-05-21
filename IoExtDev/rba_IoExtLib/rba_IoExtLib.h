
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
//! \defgroup rba_IoExtLib I/O External Device: Lib
//! \ingroup grp_IoExtDev
//! \rba_comp rba_IoExtLib
//! \brief rba_IoExtLib top-level header file
//! @{
//---------------------------------------------------------------------------------------------------------------------

#ifndef RBA_IOEXTLIB_H
#define RBA_IOEXTLIB_H

// Module IDs
#define RBA_IOEXTLIB_VENDOR_ID   (6)
#define RBA_IOEXTLIB_MODULE_ID   (254)
#define RBA_IOEXTLIB_INSTANCE_ID (129)

// Autosar versions
#define RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTLIB_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTLIB_SW_MAJOR_VERSION (5)
#define RBA_IOEXTLIB_SW_MINOR_VERSION (13)
#define RBA_IOEXTLIB_SW_PATCH_VERSION (0)

#define RBA_IOEXTLIB_MEMMAP_H                         "rba_IoExtLib_MemMap.h"

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtLib_Cfg.h"

#include "rba_IoExtLib_Types.h"

 #include "Det.h"
 #if (!defined(DET_AR_RELEASE_MAJOR_VERSION) || (DET_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
 #endif
 #if (!defined(DET_AR_RELEASE_MINOR_VERSION) || (DET_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
 #endif


#include "rba_IoExtLib_PBcfg.h"

/*
**********************************************************************************************************************
* Defines
**********************************************************************************************************************
*/

// Service IDs
#define RBA_IOEXTLIB_SERVICE_ID_GETVERSIONINFO             0x01 // Service ID of rba_IoExtLib_GetVersionInfo API
#define RBA_IOEXTLIB_SERVICE_ID_INIT                       0x02 // Service ID of rba_IoExtLib_Init API
#define RBA_IOEXTLIB_SERVICE_ID_PROCINIEND                 0x03 // Service ID of rba_IoExtLib_ProcIniEnd API
#define RBA_IOEXTLIB_SERVICE_ID_KEEPALIVE_PROC             0x04 // Service ID of rba_IoExtLib_KeepAlive_Proc
#define RBA_IOEXTLIB_SERVICE_KEEPALIVEINI                  0x05 // Service ID of rba_IoExtLib_KeepAliveIni
#define RBA_IOEXTLIB_SERVICE_MOINITCHECK                   0x20 // Service ID of rba_IoExtLib_MoInitCheck

#define RBA_IOEXTLIB_SERVICE_TSTDFLG_MEASUREMENT_START     0x06 // Service ID of rba_IoExtLib_TstdFlg_MeasurementStart
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_EDGE_NOTIFIC          0x07 // Service ID of rba_IoExtLib_tstdFlg_EdgeNotification
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_MEASUREMENT_END       0x08 // Service ID of rba_IoExtLib_TstdFlg_MeasurementEnd
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_READ_FLAGS            0x09 // Service ID of rba_IoExtLib_tstdFlg_ReadFlags
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_HBR_DIR_CHNG_NOTIFIC  0x0A // Service ID of rba_IoExtLib_tstdFlg_HbrDirChangeNotification
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_HBR_DIS_CHNG_NOTIFIC  0x0B // Service ID of rba_IoExtLib_tstdFlg_HbrDisableChangeNotification
#define RBA_IOEXTLIB_SERVICE_TSTDFLG_INI                   0x0C // Service ID of rba_IoExtLib_TstdFlg_Ini

#define RBA_IOEXTLIB_SERVICE_ID_TIMER_FETCH                0x11 // Service ID of rba_IoExtLib_Timer_Fetch API
#define RBA_IOEXTLIB_SERVICE_ID_TIMER_START                0x12 // Service ID of rba_IoExtLib_Timer_Start API
#define RBA_IOEXTLIB_SERVICE_ID_TIMER_FREE                 0x13 // Service ID of rba_IoExtLib_Timer_Free API
#define RBA_IOEXTLIB_SERVICE_ID_TIMER_STARTGTM             0x14 // Service ID of rba_IoExtLib_Start_Gtm_Timer

// Error codes
#define RBA_IOEXTLIB_E_KEEPALIVE_INI                       0x01 // KeepAlive error: init error
#define RBA_IOEXTLIB_E_KEEPALIVE_DRV                       0x02 // KeepAlive error: drv error
#define RBA_IOEXTLIB_E_PBNULLPTR                           0x03 // PostBuild pointer is initialized with NULL_PTR
#define RBA_IOEXTLIB_E_PARAM_TIMEVALUE                     0x04 // Time parameter value is not in a valid range
#define RBA_IOEXTLIB_E_KEEPALIVE_RETURN                    0x05 // Returnvalue of KeepAlive function call is E_NOT_OK
#define RBA_IOEXTLIB_E_KEEPALIVE_NVMERRSTATUS              0x06 // Returnvalue of NvM_GetErrorStatus is E_NOT_OK
#define RBA_IOEXTLIB_E_TSTDFLG_UNKNOWN_DEV_TYPE            0x07 // unknown device type
#define RBA_IOEXTLIB_E_TSTDFLG_DEV_TYPE_NOT_PRESENT        0x08 // device type not present in the active config set
#define RBA_IOEXTLIB_E_TSTDFLG_DEV_NUM_OUT_OF_RANGE        0x09 // device number out of range
#define RBA_IOEXTLIB_E_TSTDFLG_DEV_NUM_NOT_PRESENT         0x0A // device number not present in the active config set
#define RBA_IOEXTLIB_E_TSTDFLG_SIG_ID_OUT_OF_RANGE         0x0B // signal id out of range
#define RBA_IOEXTLIB_E_TSTDFLG_SIG_NOT_PRESENT             0x0C // signal not present in the active config set
#define RBA_IOEXTLIB_E_INIT_PBIDX_NOTVALID                 0x0D // PostBuild index not valid
#define RBA_IOEXTLIB_E_INIT_REINITIALISATION               0x0E // re-initialisation, module is alredy initialized
#define RBA_IOEXTLIB_E_TIMER_SIG_NOT_PRESENT               0x10 // signal ot present in the config set
#define RBA_IOEXTLIB_E_TIMER_SIG_ID_OUT_OF_RANGE           0x11 // signal id out of range
#define RBA_IOEXTLIB_E_TIMER_TIMEOUT_OCCURED               0x12 // Timeout occured
#define RBA_IOEXTLIB_E_TIMER_SETGTM_ENOTOK                 0x13 // GTM Set method returned E_NOT_OK


// Timer
#define RBA_IOEXTLIB_TIMER_MAX_VALUE                       26000u    // Max time value

#ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE


// PB Variables
#define  RBA_IOEXTLIB_START_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

extern P2CONST(rba_IoExtLib_KeepAliveFunc_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveIni_Pb_pcst;
extern P2CONST(rba_IoExtLib_KeepAliveFunc_tst, AUTOMATIC, RBA_IOEXTLIB_VAR) rba_IoExtLib_KeepAliveDrv_Pb_pcst;

#define  RBA_IOEXTLIB_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/*
**********************************************************************************************************************
* Interface methods
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


# if (RBA_IOEXTLIB_CFG_VERSION_INFO_API == STD_ON)
// Returns the version information of this module
extern FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_GetVersionInfo(
      CONSTP2VAR(Std_VersionInfoType, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) VersionInfo_cpst
);
# endif

extern FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_Init(
     CONSTP2CONST(rba_IoExtLib_ConfigType, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) PBidx_pca
);

extern FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_ProcIniEnd(
     void
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE) rba_IoExtLib_MoInitCheck(
    CONSTP2CONST(rba_IoExtLib_ConfigType, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) idxPB_cpcu32
);

extern FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_KeepAlive_Proc(
     void
);

extern FUNC(void, RBA_IOEXTLIB_CODE)  rba_IoExtLib_KeepAliveIni(
     void
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_KeepAlive_ReadDem_Drv(
        P2VAR(uint8, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) Buffer
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_KeepAlive_ReadDem_Ini(
        P2VAR(uint8, AUTOMATIC, RBA_IOEXTLIB_APPL_DATA) Buffer
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Fetch(
     uint32 idSignal_u32,
     uint32 nrRequests_u32,
     uint32 timeOut_u32
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Start(
     uint32 idSignal_u32,
     P2FUNC(void, AUTOMATIC, IntHandler_pfct) (void),
     uint32 tiValueUs_u32
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_Timer_Free(
     uint32 idSignal_u32
);

/*===================================================================================================================*/
/* tested flags*/
/*===================================================================================================================*/
extern FUNC(void, RBA_IOEXTLIB_CODE)            rba_IoExtLib_TstdFlg_Ini(
        void
);

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_MeasurementStart(
        uint16 extLibDevType_u16,
        uint16 devNumb_u16
);

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
#define rba_IoExtLib_tstdFlg_EdgeNotification   rba_IoExtLib_TstdFlg_EdgeNotification
extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_EdgeNotification(
        uint16                    extLibDevType_u16,
        uint16                    extLibSigId_u16,
        rba_IoSigDio_stSignal_ten sigState_en
);
#endif

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_tstdFlg_HbrDirChangeNotification(
     uint16                        extLibDevType_u16,
     uint16                        extLibSigId_u16,
     rba_IoExtLib_stHbrSigDir_ten  stSigDirection_en
);

FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_tstdFlg_HbrDisableChangeNotification(
     uint16                        extLibDevType_u16,
     uint16                        extLibSigId_u16,
     rba_IoExtLib_stHbrDisable_ten stHbrDisable_en
);
#endif

extern FUNC(Std_ReturnType, RBA_IOEXTLIB_CODE)  rba_IoExtLib_TstdFlg_MeasurementEnd(
        uint16 extLibDevType_u16,
        uint16 devNumb_u16
);

#define rba_IoExtLib_tstdFlg_ReadFlags          rba_IoExtLib_TstdFlg_ReadFlags
extern FUNC(uint8, RBA_IOEXTLIB_CODE)           rba_IoExtLib_TstdFlg_ReadFlags(
        uint16 extLibDevType_u16,
        uint16 extLibSigId_u16
);




#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H


#define  RBA_IOEXTLIB_START_SEC_CODE_FAST
#include RBA_IOEXTLIB_MEMMAP_H

extern FUNC(void, RBA_IOEXTLIB_CODE) rba_IoExtLib_ISR_Proc(
        void
);

#define  RBA_IOEXTLIB_STOP_SEC_CODE_FAST
#include RBA_IOEXTLIB_MEMMAP_H


/*
**********************************************************************************************************************
* DiagPpty
**********************************************************************************************************************
*/

/*
 **************************************************************************
 * \brief [ xActiveErr_u8 ] and [ xIdleErr_u8 ]
 *
 * If "1" then that case is testable. If "0" then that case is not testable
 *
 *              OL error (open load)
 *              | OT error (over temperature)
 *              | | SCG error (short to ground)
 *              | | | SCB error (short to battery)
 *              | | | |
 *              V V V V
 *     +-+-+-+-+-+-+-+-+
 *     |0|0|0|0| | | | |
 *     +-+-+-+-+-+-+-+-+
 *     |       |       |
 *      7 6 5 4 3 2 1 0
 **************************************************************************
*/

typedef struct
{
    uint16   tiActiveErrDetect_u16;        /* minimum time required to detect errors during Active time at input */
    uint16   tiIdleErrDetect_u16;          /* minimum time required to detect errors during Idle time at input   */
    uint8    xActiveErr_u8;                /* bit coded info for which errors can be detected during Active time */
    uint8    xIdleErr_u8;                  /* bit coded info for which errors can be detected during Idle time   */
} rba_IoExtLib_CdrvDiagPpty_tst;

typedef uint16 rba_IoExtLib_idCdrvSignal_tu16;  /* Type for identifying complex signals (Cdrv) on ECU level */



#endif /* #ifdef RBA_IOEXTLIB_CFG_MODULE_ACTIVE */

#endif /* RBA_IOEXTLIB_H */

